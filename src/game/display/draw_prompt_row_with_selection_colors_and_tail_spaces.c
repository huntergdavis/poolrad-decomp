/* OVL_03B0_01DA: draw the prompt on row 24 using the SS parent frame
 * at BP+6 and the selection byte at BP+8. An empty prompt leaves the
 * row untouched. Otherwise clear the tail only if its start is below
 * column 39. No separate result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0709, 01DF)
DOS16_CALL_FAR(0AF8, 0DC0)

enum {
    ARG_PARENT_BP = 6,
    ARG_SELECTION = 8,
    LOC_POSITION = -1,
    LOC_BOUND = -2,
    ITEM_START = -0x8F,
    ITEM_END = -0x8E,
    START_COLUMN = -0x65,
    PROMPT_LENGTH = -0x64,
    PROMPT_STRING = -0x53,
    SELECTED_COLOR = 0x0E,
    OTHER_COLOR = 0x10,
    CS_SELECTED_COLOR_SET = 0x1BA,
    PROMPT_ROW = 24,
    LAST_COLUMN = 39
};

static uint8_t prompt_byte(machine *m, cpu *c, int field)
{
    c->di = frame_word(m, c, ARG_PARENT_BP);
    return rd8(m, c->ss, (uint16_t)(c->di + field));
}

/* DI addresses the parent frame plus twice the zero-extended item byte.
 * ITEM_START and ITEM_END are relative to that adjusted base. */
static void locate_item_pair(machine *m, cpu *c, int index_slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, index_slot));
    c->ax = shl16(c, c->ax, 1);
    c->di = frame_word(m, c, ARG_PARENT_BP);
    c->di = add16(c, c->di, c->ax);
}

static bool selection_overrides_set(machine *m, cpu *c)
{
    locate_item_pair(m, c, ARG_SELECTION);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->di + ITEM_START)));
    uint8_t position = frame_byte(m, c, LOC_POSITION);
    cmp8(c, get_al(c), position);
    if (get_al(c) > position)
        return false;

    locate_item_pair(m, c, ARG_SELECTION);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->di + ITEM_END)));
    position = frame_byte(m, c, LOC_POSITION);
    cmp8(c, get_al(c), position);
    if (get_al(c) < position)
        return false;

    uint8_t color = prompt_byte(m, c, SELECTED_COLOR);
    cmp8(c, color, 0);
    return color != 0;
}

static void push_prompt_character(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_POSITION));
    c->di = frame_word(m, c, ARG_PARENT_BP);
    c->di = add16(c, c->di, c->ax);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->di + PROMPT_STRING)));
}

static bool draw_prompt_glyph(machine *m, cpu *c, int color_field, uint16_t return_ip)
{
    /* The glyph consumes the low byte of start column + position - 1. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_POSITION));
    c->dx = c->ax;
    dos16_zero_extend_byte_ax(c, prompt_byte(m, c, START_COLUMN));
    c->ax = add16(c, c->ax, c->dx);
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, PROMPT_ROW);
    push_byte_arg(m, c, prompt_byte(m, c, color_field));
    push_byte_arg(m, c, 1);
    push_prompt_character(m, c);
    push_byte_arg(m, c, 1);
    return call_0709_01DF(m, c, return_ip);
}

static bool draw_current_character(machine *m, cpu *c)
{
    if (selection_overrides_set(m, c))
        return draw_prompt_glyph(m, c, SELECTED_COLOR, 0x0278);

    push_prompt_character(m, c);
    push_cs_pointer(m, c, CS_SELECTED_COLOR_SET);
    if (!call_0AF8_0DC0(m, c, 0x0294))
        return false;
    /* FLAGS: SYSTEM set membership returns ZF clear for a member.
     * Members use the selected color even when it is zero. */
    if (!flag_z(c))
        return draw_prompt_glyph(m, c, SELECTED_COLOR, 0x02CF);
    return draw_prompt_glyph(m, c, OTHER_COLOR, 0x030A);
}

static bool draw_prompt_text(machine *m, cpu *c)
{
    set_al(c, prompt_byte(m, c, PROMPT_LENGTH));
    frame_store8(m, c, LOC_BOUND, get_al(c));
    set_al(c, 1);
    uint8_t bound = frame_byte(m, c, LOC_BOUND);
    cmp8(c, get_al(c), bound);
    if (get_al(c) > bound)
        return true;

    frame_store8(m, c, LOC_POSITION, get_al(c));
    for (;;) {
        if (!draw_current_character(m, c))
            return false;
        set_al(c, frame_byte(m, c, LOC_POSITION));
        bound = frame_byte(m, c, LOC_BOUND);
        cmp8(c, get_al(c), bound);
        if (get_al(c) == bound)
            return true;
        frame_store8(m, c, LOC_POSITION, inc8(c, frame_byte(m, c, LOC_POSITION)));
    }
}

static void load_tail_column(machine *m, cpu *c)
{
    dos16_zero_extend_byte_ax(c, prompt_byte(m, c, PROMPT_LENGTH));
    c->dx = c->ax;
    dos16_zero_extend_byte_ax(c, prompt_byte(m, c, START_COLUMN));
    c->ax = add16(c, c->ax, c->dx);
}

static bool clear_prompt_tail(machine *m, cpu *c)
{
    load_tail_column(m, c);
    cmp16(c, c->ax, LAST_COLUMN);
    if ((int16_t)c->ax >= LAST_COLUMN)
        return true;

    load_tail_column(m, c);
    push16(m, c, c->ax);
    PUSH_BYTE_ARGS(m, c, PROMPT_ROW, 0);

    /* Recompute the black-space count through column 39 after the pushes. */
    dos16_zero_extend_byte_ax(c, prompt_byte(m, c, START_COLUMN));
    c->cx = c->ax;
    dos16_zero_extend_byte_ax(c, prompt_byte(m, c, PROMPT_LENGTH));
    c->dx = c->ax;
    c->ax = LAST_COLUMN;
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = sub16(c, c->ax, c->cx);
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    PUSH_BYTE_ARGS(m, c, ' ', 1);
    return call_0709_01DF(m, c, 0x0377);
}

static void ovl_03b0_01da(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    uint8_t length = prompt_byte(m, c, PROMPT_LENGTH);
    cmp8(c, length, 0);
    if (length != 0) {
        if (!draw_prompt_text(m, c) || !clear_prompt_tail(m, c))
            return;
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_draw_prompt_row_with_selection_colors_and_tail_spaces, 0x01DAu, ovl_03b0_01da)
