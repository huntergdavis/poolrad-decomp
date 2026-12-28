/* OVL_03B0_08D7: Scan leading spaces in a copy of the far Pascal string
 * at BP+8, capped at 40 characters. BP+6 is an unused static link.
 * AL returns the one-based first non-space index, or the copied length
 * for a nonempty all-space string, or one for an empty string. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)

enum {
    ARG_STRING = 8,
    RESULT_INDEX = -1,
    STRING_COPY = -0x2A,
    SCAN_INDEX = -0x2B,
    COPY_LENGTH = -0x2C,
    COPY_LIMIT = 40
};

static bool has_leading_space(machine *m, cpu *c)
{
    /* The final character is the fallback position, not another byte to test. */
    set_al(c, frame_byte(m, c, SCAN_INDEX));
    uint8_t length = frame_byte(m, c, COPY_LENGTH);
    cmp8(c, get_al(c), length);
    if (get_al(c) >= length)
        return false;

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SCAN_INDEX));
    c->di = c->ax;
    uint8_t character = frame_byte(m, c, STRING_COPY + c->di);
    cmp8(c, character, 0x20);
    return character == 0x20;
}

static void ovl_03b0_08d7(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x2C);

    /* SYSTEM string store takes the source, local destination, and word limit. */
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_STRING));
    dos16_push_ss_di_offset(m, c, frame_address(c, STRING_COPY));
    push_word_arg(m, c, COPY_LIMIT);
    if (!call_0AF8_0B25(m, c, 0x08F0))
        return;

    frame_store8(m, c, SCAN_INDEX, 1);
    set_al(c, frame_byte(m, c, STRING_COPY));
    frame_store8(m, c, COPY_LENGTH, get_al(c));
    while (has_leading_space(m, c))
        frame_store8(m, c, SCAN_INDEX, inc8(c, frame_byte(m, c, SCAN_INDEX)));

    set_al(c, frame_byte(m, c, SCAN_INDEX));
    frame_store8(m, c, RESULT_INDEX, get_al(c));
    set_al(c, frame_byte(m, c, RESULT_INDEX));
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_find_leading_space_scan_bound_in_short_string, 0x08D7u, ovl_03b0_08d7)
