/* RES_00BA_1816: print a node's Pascal string at (x, y), optionally followed
 * by a two-character literal in the same style. Arguments are the far node
 * pointer, x, y and a suffix flag. AL comes from the last printer call. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 0B0B)

enum {
    ARG_APPEND_SUFFIX = 6,
    ARG_Y = 8,
    ARG_X = 0xA,
    ARG_NODE = 0xC,
    LOCAL_STYLE = -1,
    LOCAL_SUFFIX = -4,
    CS_SUFFIX = 0x1813,
    STRING_LENGTH = 0,
    PR_IS_CHARACTER_ACTIVE_IN_COMBAT = 0x10D, /* zero selects style 0C */
    PR_CHARACTER_COMBAT_SIDE = 0x10E, /* when +10D is nonzero, 1 selects 0E, else 0B */
};

static uint8_t node_print_style(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, ARG_NODE));
    uint8_t field_10d = rd8(m, c->es, (uint16_t)(c->di + PR_IS_CHARACTER_ACTIVE_IN_COMBAT));
    cmp8(c, field_10d, 0);
    if (field_10d == 0)
        return 0x0C;

    c->di = les(m, c, c->ss, frame_address(c, ARG_NODE));
    uint8_t field_10e = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_COMBAT_SIDE));
    cmp8(c, field_10e, 1);
    return field_10e == 1 ? 0x0E : 0x0B;
}

static void push_print_y_and_style(machine *m, cpu *c)
{
    push_byte_arg(m, c, frame_byte(m, c, ARG_Y));
    push_byte_arg(m, c, frame_byte(m, c, LOCAL_STYLE));
}

static bool print_suffix(machine *m, cpu *c)
{
    /* Use the length after printing, adding both zero-extended bytes as words. */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_NODE), STRING_LENGTH);
    clear_ah(c);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_X));
    c->ax = add16(c, c->ax, c->dx);
    push16(m, c, c->ax);
    push_print_y_and_style(m, c);

    /* StrLoad leaves the local string pointer for the second print. */
    return dos16_call_copy_cs_literal_then_call(
        m, c, frame_address(c, LOCAL_SUFFIX), CS_SUFFIX,
        0x1887, call_0AF8_0B0B, 0x188C, call_0709_0626);
}

static void res_00ba_1816(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    frame_store8(m, c, LOCAL_STYLE, node_print_style(m, c));
    push_byte_arg(m, c, frame_byte(m, c, ARG_X));
    push_print_y_and_style(m, c);
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_NODE));
    if (!call_0709_0626(m, c, 0x1858))
        return;

    uint8_t append_suffix = frame_byte(m, c, ARG_APPEND_SUFFIX);
    cmp8(c, append_suffix, 0);
    if (append_suffix != 0 && !print_suffix(m, c))
        return;
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_print_node_text_with_optional_suffix, 0x1816u, res_00ba_1816)
