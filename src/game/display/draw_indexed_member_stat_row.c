/* OVL_0077_0901: Clear and print a party row for the live member.
 * BP+6 and BP+8 are words: use the low bytes as color selector and
 * signed index. Print the indexed byte in decimal and, for index 0
 * and value 18, show the extension if nonzero. No return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)

#define clear_region call_03F1_0137
#define format_byte  call_00BA_1037
#define print_string call_0709_0626
#define str_store    call_0AF8_0B25
#define str_load     call_0AF8_0B0B
#define str_cat      call_0AF8_0B98

enum {
    ARG_COLOR_SELECTOR = 6,
    ARG_ROW_INDEX = 8,
    EXTENSION_TEXT = -0x29,
    COLUMN = -0x2A,
    COLOR = -0x2B,
    PRINT_BUFFER = -0x12B,
    PR_CHARACTER_STATS_BASE = 0x10, /* Resolved: PR_CHARACTER_STATS_BASE - Indexed character stat display base, with row-zero fixed Strength read. */
    PR_CHARACTER_STRENGTH_SUFFIX = 0x16, /* Resolved: PR_CHARACTER_STRENGTH_SUFFIX - Active character's exceptional Strength display suffix byte. */
    EXTENSION_LIMIT = 40,
    CS_PADDING = 0x08F8,
    CS_EXTENSION_100 = 0x08FA,
    CS_PREFIX = 0x08FD,
    CS_SUFFIX = 0x08FF,
};

static void push_party_row(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, ARG_ROW_INDEX));
    cbw(c);
    c->ax = add16(c, c->ax, 7);
    push16(m, c, c->ax);
}

static uint8_t read_indexed_byte(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, ARG_ROW_INDEX));
    cbw(c);
    load_live_member(m, c);
    c->di = add16(c, c->di, c->ax);
    return rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_STATS_BASE));
}

static bool print_party_value(machine *m, cpu *c)
{
    /* Shift a single digit one column right. */
    uint8_t value = read_indexed_byte(m, c);
    cmp8(c, value, 10);
    if (value < 10)
        frame_store8(m, c, COLUMN, inc8(c, frame_byte(m, c, COLUMN)));

    push_byte_arg(m, c, frame_byte(m, c, COLUMN));
    push_party_row(m, c);
    push_byte_arg(m, c, frame_byte(m, c, COLOR));
    dos16_push_ss_di_offset(m, c, frame_address(c, PRINT_BUFFER));
    push_byte_arg(m, c, read_indexed_byte(m, c));
    if (!format_byte(m, c, 0x0976))
        return false;
    return print_string(m, c, 0x097B);
}

static uint8_t read_extension(machine *m, cpu *c)
{
    load_live_member(m, c);
    return rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_STRENGTH_SUFFIX));
}

static bool store_extension_text(machine *m, cpu *c, uint16_t return_ip)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, EXTENSION_TEXT));
    push_word_arg(m, c, EXTENSION_LIMIT);
    return str_store(m, c, return_ip);
}

static bool append_extension_text(machine *m, cpu *c, uint16_t return_ip)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, EXTENSION_TEXT));
    return str_cat(m, c, return_ip);
}

static bool format_extension(machine *m, cpu *c)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, PRINT_BUFFER));
    dos16_les_di_read_al(m, c, c->ds, PR_LIVE_MEMBER_PTR, PR_CHARACTER_STRENGTH_SUFFIX);
    push16(m, c, c->ax);
    if (!format_byte(m, c, 0x09B4) || !store_extension_text(m, c, 0x09C2))
        return false;

    /* Each formatting decision reads the current extension again. */
    uint8_t extension = read_extension(m, c);
    cmp8(c, extension, 10);
    if (extension < 10) {
        if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, PRINT_BUFFER),
                                                 CS_PADDING, 0x09DD, str_load))
            return false;
        if (!append_extension_text(m, c, 0x09E7) || !store_extension_text(m, c, 0x09F5))
            return false;
    }

    extension = read_extension(m, c);
    cmp8(c, extension, 100);
    if (extension == 100) {
        push_cs_pointer(m, c, CS_EXTENSION_100);
        return store_extension_text(m, c, 0x0A13);
    }
    return true;
}

static bool print_extension_if_present(machine *m, cpu *c)
{
    uint8_t index = frame_byte(m, c, ARG_ROW_INDEX);
    cmp8(c, index, 0);
    if (index != 0)
        return true;

    load_live_member(m, c);
    uint8_t first_value = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_STATS_BASE));
    cmp8(c, first_value, 18);
    if (first_value != 18)
        return true;

    uint8_t extension = read_extension(m, c);
    cmp8(c, extension, 0);
    if (extension == 0)
        return true;
    if (!format_extension(m, c))
        return false;

    /* Surround the formatted extension with the two CS literals. */
    PUSH_BYTE_ARGS(m, c, 7, 7);
    push_byte_arg(m, c, frame_byte(m, c, COLOR));
    if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, PRINT_BUFFER),
                                             CS_PREFIX, 0x0A2D, str_load))
        return false;
    if (!append_extension_text(m, c, 0x0A37))
        return false;
    push_cs_pointer(m, c, CS_SUFFIX);
    if (!str_cat(m, c, 0x0A41))
        return false;
    return print_string(m, c, 0x0A46);
}

static void ovl_0077_0901(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x12C);
    uint8_t selector = frame_byte(m, c, ARG_COLOR_SELECTOR);
    cmp8(c, selector, 0);
    frame_store8(m, c, COLOR, selector ? 13 : 10);
    frame_store8(m, c, COLUMN, 5);

    push_byte_arg(m, c, frame_byte(m, c, COLUMN));
    push_party_row(m, c);
    push_byte_arg(m, c, 11);
    push_party_row(m, c);
    if (!clear_region(m, c, 0x0938))
        return;
    if (!print_party_value(m, c) || !print_extension_if_present(m, c))
        return;
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_draw_indexed_member_stat_row, 0x0901u, ovl_0077_0901)
