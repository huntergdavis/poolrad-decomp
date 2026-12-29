#include "../common/runtime.h"
#include <assert.h>
#include <string.h>



enum {
    ECL_TEXT_CONTROL_MAX = 31,
    ECL_TEXT_ASCII_SHIFT = 64,
    ECL_MAX_COMPARE_STRING = 255,

    /* Numeric boundaries of the four script variable windows (not host pointers). */
    WINDOW_0_FIRST = 18688,
    WINDOW_0_LAST  = 19711,
    WINDOW_1_FIRST = 27392,
    WINDOW_1_LAST  = 28415,
    WINDOW_2_FIRST = 38656,
    WINDOW_2_LAST  = 39167,
    WINDOW_3_FIRST = 39168,
    WINDOW_3_LAST  = 46847,
    WINDOW_OUTSIDE = 4
};

/* Advance the encounter script after a print-return step and update print tracking. */
void ecl_print_return(struct encounter *encounter)
{
    assert(encounter != NULL);

    encounter->next_instruction++;
    /* The exact meanings of these three print-tracking bytes are not known yet. */
    if (current_vm.glyph_box_active != 0)
        current_vm.glyph_box_active = 0;

    current_vm.text_cursor_x = 1;
    current_vm.text_cursor_y++;
}

/* Combine a low and high operand byte into an unsigned 16-bit word. */
uint16_t ecl_operand_word(uint8_t low, uint8_t high)
{
    return (uint16_t)(((unsigned)high << 8) + (unsigned)low);
}

/* Shift packed ECL text codes 0 through 31 into the printable ASCII range. */
uint8_t ecl_remap_text_code(uint8_t code)
{
    if (code <= ECL_TEXT_CONTROL_MAX)
        return (uint8_t)((unsigned)code + ECL_TEXT_ASCII_SHIFT);
    return code;
}

/* Identify the script variable's window, or return WINDOW_OUTSIDE if none matches. */
uint8_t ecl_classify_address_window(uint16_t address)
{
    uint8_t result = WINDOW_OUTSIDE;
    if (address >= WINDOW_0_FIRST && address <= WINDOW_0_LAST)
        result = 0;
    if (address >= WINDOW_1_FIRST && address <= WINDOW_1_LAST)
        result = 1;
    if (address >= WINDOW_2_FIRST && address <= WINDOW_2_LAST)
        result = 2;
    if (address >= WINDOW_3_FIRST && address <= WINDOW_3_LAST)
        result = 3;
    return result;
}

/* Set the script's six comparison results from the operand ordering. */
static void record_comparison(struct script_comparison *comparison, int order)
{
    comparison->equal = (uint8_t)(order == 0);
    comparison->unequal = (uint8_t)(order != 0);
    comparison->less = (uint8_t)(order < 0);
    comparison->greater = (uint8_t)(order > 0);
    comparison->less_or_equal = (uint8_t)(order <= 0);
    comparison->greater_or_equal = (uint8_t)(order >= 0);
}

/* Compare two byte strings using unsigned Turbo Pascal lexicographic ordering. */
static int compare_pascal_bytes(const char *first, size_t first_len,
                                const char *second, size_t second_len)
{
    size_t common_len = first_len < second_len ? first_len : second_len;
    for (size_t i = 0; i < common_len; i++) {
        unsigned char first_byte = (unsigned char)first[i];
        unsigned char second_byte = (unsigned char)second[i];
        if (first_byte != second_byte)
            return first_byte < second_byte ? -1 : 1;
    }
    if (first_len == second_len)
        return 0;
    return first_len < second_len ? -1 : 1;
}

/* Compare two strings as unsigned Pascal bytes and record all six comparison flags. */
void ecl_compare_strings(struct script_comparison *comparison,
                         const char *first, size_t first_len,
                         const char *second, size_t second_len)
{
    char copy_a[ECL_MAX_COMPARE_STRING];
    char copy_b[ECL_MAX_COMPARE_STRING];

    assert(comparison != NULL);
    assert(first != NULL || first_len == 0);
    assert(second != NULL || second_len == 0);

    /* Copy both inputs before updating flags in case either input aliases comparison. */
    if (first_len > ECL_MAX_COMPARE_STRING)
        first_len = ECL_MAX_COMPARE_STRING;
    if (second_len > ECL_MAX_COMPARE_STRING)
        second_len = ECL_MAX_COMPARE_STRING;
    if (first_len > 0)
        memcpy(copy_a, first, first_len);
    if (second_len > 0)
        memcpy(copy_b, second, second_len);

    int order = compare_pascal_bytes(copy_a, first_len, copy_b, second_len);
    record_comparison(comparison, order);
}

/* Compare two unsigned 16-bit values and record all six comparison flags. */
void ecl_compare_words(struct script_comparison *comparison, uint16_t first, uint16_t second)
{
    assert(comparison != NULL);

    int order = (first < second) ? -1 : (first > second) ? 1 : 0;
    record_comparison(comparison, order);
}
