/* OVL_03CE_00F1: place one tile in the off-screen object through 0464:08D4.
 * Takes an unused word, a tile byte and two signed byte coordinates.
 * Bit 7 selects the tile set. No separate result is computed here. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0464, 08D4)

enum {
    ARG_UNUSED_WORD = 6, /* doc.md: BP+6 is never read here. Why callers pass it is unknown. */
    ARG_TILE = 8,
    ARG_COORD_A = 0xA,
    ARG_COORD_C = 0xC,
    OFFSCREEN_OBJECT = 0x4A20,
    LOW_TILE_SET = 0x5E52,
    HIGH_TILE_SET = 0x5E56,
    TILE_MASK = 0x7F
};

static void push_coordinate(machine *m, cpu *c, int argument)
{
    set_al(c, frame_byte(m, c, argument));
    cbw(c);
    push16(m, c, c->ax);
}

static bool compose_tile(machine *m, cpu *c)
{
    uint8_t tile = frame_byte(m, c, ARG_TILE);
    cmp8(c, tile, TILE_MASK);
    bool high_set = tile > TILE_MASK;

    push_coordinate(m, c, ARG_COORD_C);
    push_coordinate(m, c, ARG_COORD_A);

    /* Reread the tile after the pushes. Both byte arguments retain AH. */
    set_al(c, frame_byte(m, c, ARG_TILE));
    if (high_set)
        set_al(c, and8(c, get_al(c), TILE_MASK));
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);

    push_far_pointer_at(m, c, c->ds, high_set ? HIGH_TILE_SET : LOW_TILE_SET);
    push_far_pointer_at(m, c, c->ds, OFFSCREEN_OBJECT);
    return call_0464_08D4(m, c, high_set ? 0x0122 : 0x014A);
}

static void ovl_03ce_00f1(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!compose_tile(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_dispatch_offscreen_tile_from_high_bit_selected_set, 0x00F1u, ovl_03ce_00f1)
