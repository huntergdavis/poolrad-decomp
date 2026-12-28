/* OVL_03B0_07A4: Clear and redraw the list viewport in the SS context
 * at BP+6, starting at the index word at BP+8. Print each node and pad
 * short rows until the pointer is nil or the signed row exceeds the bottom.
 * Results go to the display; the second traversal is saved but not drawn. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(0711)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0709, 01DF)

enum {
    ARG_CONTEXT = 6,
    ARG_INDEX = 8,
    NODE_SEG = -2,
    NODE_OFF = -4,
    TRAVERSAL_SEG = -6,
    TRAVERSAL_OFF = -8,
    ROW = -9,

    CTX_HEAD = 0x14,
    CTX_BOTTOM = 0x18,
    CTX_RIGHT = 0x1A,
    CTX_TOP = 0x1C,
    CTX_LEFT = 0x1E,
    CTX_TEXT_COLOR = 0x22,
    CTX_HEADING_COLOR = 0x24,
    CTX_WIDTH = -0x54,

    NODE_LENGTH = 0,
    NODE_HEADING = 0x29,
    NODE_NEXT_OFF = 0x2A,
    NODE_NEXT_SEG = 0x2C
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

static bool clear_viewport(machine *m, cpu *c)
{
    push_byte_arg(m, c, read_context_byte(m, c, CTX_LEFT));
    push_byte_arg(m, c, read_context_byte(m, c, CTX_TOP));
    push_byte_arg(m, c, read_context_byte(m, c, CTX_RIGHT));
    push_byte_arg(m, c, read_context_byte(m, c, CTX_BOTTOM));
    return call_03F1_0137(m, c, 0x07CF);
}

static bool select_first_row(machine *m, cpu *c)
{
    push_list_selection(m, c, frame_word(m, c, ARG_INDEX));
    if (!call_near_0000(m, c, 0x07E1))
        return false;
    frame_store16(m, c, NODE_OFF, c->ax);
    frame_store16(m, c, NODE_SEG, c->dx);

    /* +0711 repeats the selection arguments with a static link for the flagged-node walk. */
    push_list_selection(m, c, frame_word(m, c, ARG_INDEX));
    push_frame_word(m, c, ARG_CONTEXT);
    if (!call_near_0711(m, c, 0x07FC))
        return false;
    frame_store16(m, c, TRAVERSAL_OFF, c->ax);
    frame_store16(m, c, TRAVERSAL_SEG, c->dx);

    set_al(c, read_context_byte(m, c, CTX_TOP));
    frame_store8(m, c, ROW, get_al(c));
    return true;
}

static bool row_is_visible(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, NODE_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, NODE_SEG));
    if (c->ax == 0)
        return false;

    set_al(c, frame_byte(m, c, ROW));
    uint8_t bottom = read_context_byte(m, c, CTX_BOTTOM);
    cmp8(c, get_al(c), bottom);
    return (int8_t)get_al(c) <= (int8_t)bottom;
}

static bool print_node(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, NODE_OFF));
    uint8_t heading = rd8(m, c->es, (uint16_t)(c->di + NODE_HEADING));
    cmp8(c, heading, 0);
    int color_field = heading ? CTX_HEADING_COLOR : CTX_TEXT_COLOR;

    push_byte_arg(m, c, read_context_byte(m, c, CTX_LEFT));
    push_byte_arg(m, c, frame_byte(m, c, ROW));
    push_byte_arg(m, c, read_context_byte(m, c, color_field));
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, NODE_OFF));
    return call_0709_0626(m, c, heading ? 0x084E : 0x086E);
}

static void load_length_into_dx(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, NODE_OFF), NODE_LENGTH);
    clear_ah(c);
    c->dx = c->ax;
}

static bool pad_short_row(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, NODE_OFF), NODE_LENGTH);
    uint8_t width = read_context_byte(m, c, CTX_WIDTH);
    cmp8(c, get_al(c), width);
    if (get_al(c) >= width)
        return true;

    /* Start at signed left + unsigned length, on this row, with color zero. */
    load_length_into_dx(m, c);
    set_al(c, read_context_byte(m, c, CTX_LEFT));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    push16(m, c, c->ax);
    push_byte_arg(m, c, frame_byte(m, c, ROW));
    push_byte_arg(m, c, 0);

    /* Recompute the glyph count after the pushes; draw spaces with transform one. */
    load_length_into_dx(m, c);
    dos16_zero_extend_byte_ax(c, read_context_byte(m, c, CTX_WIDTH));
    c->ax = sub16(c, c->ax, c->dx);
    push16(m, c, c->ax);
    PUSH_BYTE_ARGS(m, c, 0x20, 1);
    return call_0709_01DF(m, c, 0x08BA);
}

static void ovl_03b0_07a4(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    if (!clear_viewport(m, c) || !select_first_row(m, c))
        return;

    while (row_is_visible(m, c)) {
        if (!print_node(m, c) || !pad_short_row(m, c))
            return;

        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, NODE_OFF),
                               NODE_NEXT_OFF, NODE_NEXT_SEG);
        frame_store16(m, c, NODE_OFF, c->ax);
        frame_store16(m, c, NODE_SEG, c->dx);
        frame_store8(m, c, ROW, inc8(c, frame_byte(m, c, ROW)));
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_redraw_list_viewport_with_row_padding, 0x07A4u, ovl_03b0_07a4)
