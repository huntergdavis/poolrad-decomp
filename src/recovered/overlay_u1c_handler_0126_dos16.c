/* OVL_001C_0126: ECL COMPARE, two script operands, no stack arguments.
 * If either unsigned tag is at least 80h, compare copies of both strings;
 * otherwise compare the two decoded words. The callee leaves the comparison
 * state in live RAM and registers; there is no separate result store. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(002B, 006B)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 0070)

enum {
    FIRST_WORD = -2,
    SECOND_WORD = -4,
    FIRST_COPY = -0x104,
    SECOND_COPY = -0x204,
    FIRST_TAG = 0x7006,
    SECOND_TAG = 0x7007,
    FIRST_STRING = 0x70C8,
    SECOND_STRING = 0x71C8,
    STRING_TAG_MIN = 0x80,
    STRING_CAPACITY = 0xFF
};

static bool load_ecl_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

static bool read_ecl_slot(machine *m, cpu *c, uint8_t slot, uint16_t return_ip)
{
    push_byte_arg(m, c, slot);
    return call_002B_0025(m, c, return_ip);
}

static void push_ds_address(machine *m, cpu *c, uint16_t offset)
{
    c->di = offset;
    push_far_pointer(m, c, c->ds, c->di);
}

static bool load_word_pair_tags(machine *m, cpu *c)
{
    if (!load_ecl_operands(m, c, 2, 0x0135))
        return false;

    uint8_t first = rd8(m, c->ds, FIRST_TAG);
    cmp8(c, first, STRING_TAG_MIN);
    if (first >= STRING_TAG_MIN)
        return false;

    uint8_t second = rd8(m, c->ds, SECOND_TAG);
    cmp8(c, second, STRING_TAG_MIN);
    return second < STRING_TAG_MIN;
}

static bool copy_operand_string(machine *m, cpu *c, uint16_t source,
                                int destination, uint16_t return_ip)
{
    push_ds_address(m, c, source);
    push_frame_address(m, c, destination);
    push_word_arg(m, c, STRING_CAPACITY);
    return call_0AF8_0B25(m, c, return_ip);
}

static bool compare_strings(machine *m, cpu *c)
{
    if (!copy_operand_string(m, c, FIRST_STRING, FIRST_COPY, 0x0157))
        return false;
    if (!copy_operand_string(m, c, SECOND_STRING, SECOND_COPY, 0x016B))
        return false;

    push_frame_address(m, c, FIRST_COPY);
    push_frame_address(m, c, SECOND_COPY);
    return call_002B_006B(m, c, 0x017C);
}

static bool compare_words(machine *m, cpu *c)
{
    if (!read_ecl_slot(m, c, 1, 0x0186))
        return false;
    frame_store16(m, c, FIRST_WORD, c->ax);
    if (!read_ecl_slot(m, c, 2, 0x0191))
        return false;
    frame_store16(m, c, SECOND_WORD, c->ax);

    push_frame_word(m, c, (uint16_t)FIRST_WORD);
    push_frame_word(m, c, (uint16_t)SECOND_WORD);
    return call_002B_0070(m, c, 0x019F);
}

static void ovl_001c_0126(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x204);
    bool both_words = load_word_pair_tags(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (!(both_words ? compare_words(m, c) : compare_strings(m, c)))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_0126, 0x0126u, ovl_001c_0126)
