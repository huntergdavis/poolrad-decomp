/* OVL_03B0_0A08: Print the selected node at the list index word at BP+8
 * in the SS context at BP+6, using the node heading flag to choose color.
 * The bounds come from scans capped at 40 characters; Copy reads the
 * original Pascal string. The result goes to the display. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(08D7)
DOS16_CALL_NEAR(0923)
DOS16_CALL_FAR(0AF8, 0B57)
DOS16_CALL_FAR(0709, 0626)

enum {
    ARG_CONTEXT = 6,
    ARG_INDEX = 8,
    NODE_SEG = -2,
    NODE_OFF = -4,
    FIRST_CHAR = -5,
    COPY_COUNT = -6,
    PRINT_BUFFER = -0x106,

    CTX_HEAD = 0x14,
    CTX_TOP = 0x1C,
    CTX_LEFT = 0x1E,
    CTX_TEXT_COLOR = 0x22,
    CTX_HEADING_COLOR = 0x24,
    NODE_HEADING = 0x29,
    LIST_BASE = 0x6B29
};

/* +0000 takes an index word followed by the live far head, segment first. */
static void push_list_selection(machine *m, cpu *c, uint16_t index)
{
    push16(m, c, index);
    c->di = frame_word(m, c, ARG_CONTEXT);
    push_far_pointer_at_ss(m, c, (uint16_t)(c->di + CTX_HEAD));
}

static uint8_t read_context_byte(machine *m, cpu *c, int field)
{
    c->di = frame_word(m, c, ARG_CONTEXT);
    return rd8(m, c->ss, (uint16_t)(c->di + field));
}

static bool select_node(machine *m, cpu *c)
{
    push_list_selection(m, c, frame_word(m, c, ARG_INDEX));
    if (!call_near_0000(m, c, 0x0A21))
        return false;
    frame_store16(m, c, NODE_OFF, c->ax);
    frame_store16(m, c, NODE_SEG, c->dx);
    return true;
}

static void push_scan_arguments(machine *m, cpu *c)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, NODE_OFF));
    push_frame_word(m, c, ARG_CONTEXT);
}

static bool find_print_range(machine *m, cpu *c)
{
    /* +08D7 returns the leading bound in AL. Save its zero-extended word across +0923. */
    push_scan_arguments(m, c);
    if (!call_near_08D7(m, c, 0x0A33))
        return false;
    frame_store8(m, c, FIRST_CHAR, get_al(c));
    push_zero_extended_byte(m, c, frame_byte(m, c, FIRST_CHAR));

    /* Keep the low byte of trailing - leading + 1, even when the bounds cross. */
    push_scan_arguments(m, c);
    if (!call_near_0923(m, c, 0x0A48))
        return false;
    clear_ah(c);
    c->dx = pop16(m, c);
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = inc16(c, c->ax);
    frame_store8(m, c, COPY_COUNT, get_al(c));
    return true;
}

static void push_print_position(machine *m, cpu *c)
{
    /* x = signed left + first character - 1. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, FIRST_CHAR));
    c->dx = c->ax;
    set_al(c, read_context_byte(m, c, CTX_LEFT));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);

    /* y = signed top + (index - list base), with word wrap. */
    c->ax = frame_word(m, c, ARG_INDEX);
    c->ax = sub16(c, c->ax, rd16(m, c->ds, LIST_BASE));
    c->dx = c->ax;
    set_al(c, read_context_byte(m, c, CTX_TOP));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    push16(m, c, c->ax);
}

static bool copy_and_print(machine *m, cpu *c, int color_field,
                           uint16_t copy_return, uint16_t print_return)
{
    push_print_position(m, c);
    push_byte_arg(m, c, read_context_byte(m, c, color_field));

    /* The local buffer address remains on the stack for the printer after SYSTEM Copy. */
    dos16_push_ss_di_offset(m, c, frame_address(c, PRINT_BUFFER));
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, NODE_OFF));
    push_zero_extended_byte(m, c, frame_byte(m, c, FIRST_CHAR));
    push_zero_extended_byte(m, c, frame_byte(m, c, COPY_COUNT));
    if (!call_0AF8_0B57(m, c, copy_return))
        return false;
    return call_0709_0626(m, c, print_return);
}

static void ovl_03b0_0a08(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x106);
    if (!select_node(m, c) || !find_print_range(m, c))
        return;

    /* Both the color offset and the two return addresses depend on the live flag. */
    c->di = les(m, c, c->ss, frame_address(c, NODE_OFF));
    uint8_t heading = rd8(m, c->es, (uint16_t)(c->di + NODE_HEADING));
    cmp8(c, heading, 0);
    if (heading != 0) {
        if (!copy_and_print(m, c, CTX_HEADING_COLOR, 0x0AA6, 0x0AAB))
            return;
    } else if (!copy_and_print(m, c, CTX_TEXT_COLOR, 0x0AF8, 0x0AFD)) {
        return;
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_draw_trimmed_selected_list_row_with_flagged_color, 0x0A08u, ovl_03b0_0a08)
