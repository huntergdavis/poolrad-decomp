/* OVL_0033_0615: Select a 2 by 2 grid pattern from the caller's SS frame
 * (offset at BP+6) and two cell-pair lookups. The clipped writer stamps
 * the glyphs at column deltas 5 and 6, row deltas 0 and 1. No scalar result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(01AD)
DOS16_CALL_NEAR(0221)

enum {
    CALLER_FRAME = 6,
    CALLER_X = -3,
    CALLER_Y = -4,
    CALLER_CATEGORY = -7,
    CALLER_SECONDARY = -9,

    PASS = -1,
    TOP_LEFT = -2,
    BOTTOM_LEFT = -3,
    TOP_RIGHT = -4,
    BOTTOM_RIGHT = -5,
    BOTH_ZERO = -6,
    FIRST_PAIR = -7,
    SECOND_PAIR = -8
};

static uint8_t caller_byte(machine *m, cpu *c, int displacement)
{
    c->di = frame_word(m, c, CALLER_FRAME);
    return rd8(m, c->ss, (uint16_t)(c->di + displacement));
}

/* Column and row are already on the stack. Read the link after pushing the glyph. */
static bool write_clipped_glyph(machine *m, cpu *c, uint8_t glyph, uint16_t return_ip)
{
    push_byte_arg(m, c, glyph);
    push_frame_word(m, c, CALLER_FRAME);
    return call_near_0221(m, c, return_ip);
}

static bool stamp_local(machine *m, cpu *c, uint8_t column, uint8_t row,
                        int glyph_slot, uint16_t return_ip)
{
    PUSH_BYTE_ARGS(m, c, column, row);
    return write_clipped_glyph(m, c, frame_byte(m, c, glyph_slot), return_ip);
}

static bool al_is(cpu *c, uint8_t value)
{
    cmp8(c, get_al(c), value);
    return get_al(c) == value;
}

static bool frame_byte_is(machine *m, cpu *c, int slot, uint8_t value)
{
    uint8_t byte = frame_byte(m, c, slot);
    cmp8(c, byte, value);
    return byte == value;
}

/* Unlike loading a selector into AL, a direct comparison leaves AL intact. */
static bool caller_byte_is_zero(machine *m, cpu *c, int displacement)
{
    uint8_t byte = caller_byte(m, c, displacement);
    cmp8(c, byte, 0);
    return byte == 0;
}

static bool any_pair_nonzero(machine *m, cpu *c)
{
    /* Save AL from (x, y-1, facing 2). Sign-extend y before subtracting. */
    push_byte_arg(m, c, caller_byte(m, c, CALLER_X));
    set_al(c, caller_byte(m, c, CALLER_Y));
    cbw(c);
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 2);
    if (!call_near_01AD(m, c, 0x0634))
        return false;
    frame_store8(m, c, FIRST_PAIR, get_al(c));

    /* Always look up (x+1, y, facing 0) before testing either saved byte. */
    set_al(c, caller_byte(m, c, CALLER_X));
    cbw(c);
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, caller_byte(m, c, CALLER_Y));
    push_byte_arg(m, c, 0);
    if (!call_near_01AD(m, c, 0x0650))
        return false;
    frame_store8(m, c, SECOND_PAIR, get_al(c));

    return !frame_byte_is(m, c, FIRST_PAIR, 0) ||
           !frame_byte_is(m, c, SECOND_PAIR, 0);
}

static void select_top_left(machine *m, cpu *c)
{
    set_al(c, caller_byte(m, c, CALLER_CATEGORY));
    if (al_is(c, 0)) {
        bool first_is_one = frame_byte_is(m, c, FIRST_PAIR, 1);
        frame_store8(m, c, TOP_LEFT, first_is_one ? 4 : 0x16);
    } else if (al_is(c, 3)) {
        frame_store8(m, c, TOP_LEFT, 0x0F);
    } else if (al_is(c, 1)) {
        frame_store8(m, c, TOP_LEFT, 5);
    }
}

static bool secondary_zero_and_second_nonzero(machine *m, cpu *c)
{
    return caller_byte_is_zero(m, c, CALLER_SECONDARY) &&
           !frame_byte_is(m, c, SECOND_PAIR, 0);
}

static void select_top_right(machine *m, cpu *c)
{
    if (caller_byte_is_zero(m, c, CALLER_CATEGORY)) {
        set_al(c, frame_byte(m, c, FIRST_PAIR));
        if (al_is(c, 0)) {
            frame_store8(m, c, TOP_RIGHT, 0x16);
        } else if (al_is(c, 3)) {
            bool alternate = secondary_zero_and_second_nonzero(m, c);
            frame_store8(m, c, TOP_RIGHT, alternate ? 0x18 : 1);
        } else if (al_is(c, 1)) {
            bool alternate = secondary_zero_and_second_nonzero(m, c);
            frame_store8(m, c, TOP_RIGHT, alternate ? 0x0B : 3);
        }
        return;
    }

    if (!caller_byte_is_zero(m, c, CALLER_SECONDARY))
        frame_store8(m, c, TOP_RIGHT, 9);
    else if (!frame_byte_is(m, c, SECOND_PAIR, 0))
        frame_store8(m, c, TOP_RIGHT, 5);
    else if (!frame_byte_is(m, c, BOTH_ZERO, 0))
        frame_store8(m, c, TOP_RIGHT, 0x11);
    else
        frame_store8(m, c, TOP_RIGHT, 0x13);
}

static void select_bottom_left(machine *m, cpu *c)
{
    set_al(c, caller_byte(m, c, CALLER_CATEGORY));
    if (al_is(c, 0))
        frame_store8(m, c, BOTTOM_LEFT, 0x16);
    else if (al_is(c, 3))
        frame_store8(m, c, BOTTOM_LEFT, 0x10);
    else if (al_is(c, 1))
        frame_store8(m, c, BOTTOM_LEFT, 0x0A);
}

static void select_bottom_right(machine *m, cpu *c)
{
    bool category_zero = caller_byte_is_zero(m, c, CALLER_CATEGORY);
    if (category_zero && frame_byte_is(m, c, FIRST_PAIR, 0))
        frame_store8(m, c, BOTTOM_RIGHT, 0x16);
    else if (!caller_byte_is_zero(m, c, CALLER_SECONDARY))
        frame_store8(m, c, BOTTOM_RIGHT, category_zero ? 4 : 0x0E);
    else if (frame_byte_is(m, c, SECOND_PAIR, 0))
        frame_store8(m, c, BOTTOM_RIGHT, category_zero ? 8 : 0x17);
    else
        frame_store8(m, c, BOTTOM_RIGHT, category_zero ? 0x0C : 0x0A);
}

/* Read the selectors anew on each pass. Unmatched cases leave the glyph in RAM. */
static void select_glyphs(machine *m, cpu *c)
{
    frame_store8(m, c, PASS, 1);
    for (;;) {
        set_al(c, frame_byte(m, c, PASS));
        if (al_is(c, 1))
            select_top_left(m, c);
        else if (al_is(c, 2))
            select_top_right(m, c);
        else if (al_is(c, 3))
            select_bottom_left(m, c);
        else if (al_is(c, 4))
            select_bottom_right(m, c);

        if (frame_byte_is(m, c, PASS, 4))
            return;
        frame_store8(m, c, PASS, inc8(c, frame_byte(m, c, PASS)));
    }
}

static bool stamp_pattern(machine *m, cpu *c)
{
    return stamp_local(m, c, 5, 0, TOP_LEFT,     0x07D7) &&
           stamp_local(m, c, 6, 0, TOP_RIGHT,    0x07E8) &&
           stamp_local(m, c, 5, 1, BOTTOM_LEFT,  0x07F9) &&
           stamp_local(m, c, 6, 1, BOTTOM_RIGHT, 0x080A);
}

static void ovl_0033_0615(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    bool nonzero = any_pair_nonzero(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    frame_store8(m, c, BOTH_ZERO, nonzero ? 0 : 1);

    select_glyphs(m, c);
    if (!stamp_pattern(m, c))
        return;
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_stamp_grid_pattern_at_column_offsets_5_6, 0x0615u, ovl_0033_0615)
