/* OVL_0033_040F: Select a 2 by 2 grid pattern from the caller's SS frame
 * (offset at BP+6) and up to two cell-pair lookups. The clipped writer stamps
 * the glyphs at column deltas 1 and 2, row deltas 0 and 1. No scalar result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(01AD)
DOS16_CALL_NEAR(0221)

enum {
    CALLER_FRAME = 6,
    CALLER_X = -3,
    CALLER_Y = -4,
    CALLER_CATEGORY = -7,
    CALLER_SECONDARY = -8,

    PASS = -1,
    TOP_LEFT = -2,
    BOTTOM_LEFT = -3,
    TOP_RIGHT = -4,
    BOTTOM_RIGHT = -5,
    BOTH_ZERO = -6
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
    /* (x, y-1, facing 6): sign-extend y before the word decrement. */
    push_byte_arg(m, c, caller_byte(m, c, CALLER_X));
    set_al(c, caller_byte(m, c, CALLER_Y));
    cbw(c);
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 6);
    if (!call_near_01AD(m, c, 0x042E))
        return false;
    if (test_al(m, c) != 0)
        return true;

    /* Only a zero in AL reaches (x-1, y, facing 0). */
    set_al(c, caller_byte(m, c, CALLER_X));
    cbw(c);
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, caller_byte(m, c, CALLER_Y));
    push_byte_arg(m, c, 0);
    if (!call_near_01AD(m, c, 0x044B))
        return false;
    return test_al(m, c) != 0;
}

static void select_by_pairs(machine *m, cpu *c, int slot,
                            uint8_t both_zero, uint8_t any_nonzero)
{
    bool nonzero = frame_byte_is(m, c, BOTH_ZERO, 0);
    frame_store8(m, c, slot, nonzero ? any_nonzero : both_zero);
}

static void select_by_category(machine *m, cpu *c, int slot,
                               uint8_t for_zero, uint8_t for_three, uint8_t for_one)
{
    set_al(c, caller_byte(m, c, CALLER_CATEGORY));
    if (al_is(c, 0))
        frame_store8(m, c, slot, for_zero);
    else if (al_is(c, 3))
        frame_store8(m, c, slot, for_three);
    else if (al_is(c, 1))
        frame_store8(m, c, slot, for_one);
}

static void select_top_left(machine *m, cpu *c)
{
    set_al(c, caller_byte(m, c, CALLER_CATEGORY));
    if (al_is(c, 0)) {
        set_al(c, caller_byte(m, c, CALLER_SECONDARY));
        if (al_is(c, 0))
            frame_store8(m, c, TOP_LEFT, 0x16);
        else if (al_is(c, 3))
            frame_store8(m, c, TOP_LEFT, 0x0D);
        else if (al_is(c, 1))
            select_by_pairs(m, c, TOP_LEFT, 0, 0x0D);
        return;
    }

    if (!al_is(c, 3) && !al_is(c, 1))
        return;
    if (caller_byte_is_zero(m, c, CALLER_SECONDARY))
        select_by_pairs(m, c, TOP_LEFT, 0x0F, 5);
    else
        select_by_pairs(m, c, TOP_LEFT, 0x12, 2);
}

static void select_top_right(machine *m, cpu *c)
{
    select_by_category(m, c, TOP_RIGHT, 0x16, 0x11, 5);
}

static void select_bottom_left(machine *m, cpu *c)
{
    set_al(c, caller_byte(m, c, CALLER_SECONDARY));
    if (al_is(c, 0)) {
        if (caller_byte_is_zero(m, c, CALLER_CATEGORY))
            frame_store8(m, c, BOTTOM_LEFT, 0x16);
        else
            select_by_pairs(m, c, BOTTOM_LEFT, 0x10, 0x0A);
    } else if (al_is(c, 3)) {
        select_by_pairs(m, c, BOTTOM_LEFT, 0x14, 7);
    } else if (al_is(c, 1)) {
        select_by_pairs(m, c, BOTTOM_LEFT, 1, 3);
    }
}

static void select_bottom_right(machine *m, cpu *c)
{
    set_al(c, caller_byte(m, c, CALLER_SECONDARY));
    if (al_is(c, 0) || al_is(c, 3))
        select_by_category(m, c, BOTTOM_RIGHT, 0x16, 0x17, 0x0A);
    else if (al_is(c, 1))
        select_by_category(m, c, BOTTOM_RIGHT, 0x0D, 0x15, 6);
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
    return stamp_local(m, c, 1, 0, TOP_LEFT,     0x05DC) &&
           stamp_local(m, c, 2, 0, TOP_RIGHT,    0x05ED) &&
           stamp_local(m, c, 1, 1, BOTTOM_LEFT,  0x05FE) &&
           stamp_local(m, c, 2, 1, BOTTOM_RIGHT, 0x060F);
}

static void ovl_0033_040f(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    bool nonzero = any_pair_nonzero(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    frame_store8(m, c, BOTH_ZERO, nonzero ? 0 : 1);

    select_glyphs(m, c);
    if (!stamp_pattern(m, c))
        return;
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_stamp_grid_pattern_at_column_offsets_1_2, 0x040Fu, ovl_0033_040f)
