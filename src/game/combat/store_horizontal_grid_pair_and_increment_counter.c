/* OVL_0033_0B97: write 34h at (x,y) and 35h at (x+1,y) in the grid.
 * Arguments: near pointer P in SS and signed column x and row y bytes.
 * The last effect is to increment the byte at SS:[P-2]. No scalar result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    NEAR_PTR = 6, COLUMN = 8, ROW = 0xA,
    GRID_PTR = 0x6716, GRID_WIDTH = 50, CELL_OFFSET = 7,
    PR_CALLER_TILE_PAIR_WRITE_COUNT = -2, /* Resolved: PR_CALLER_TILE_PAIR_WRITE_COUNT - Caller-frame count of invoked tile-pair writes, incremented through near static link. */
};

/* AX holds the signed column. MUL uses the sign-extended row as an unsigned word. */
static uint16_t grid_cell_in_row(machine *m, cpu *c)
{
    c->cx = c->ax;
    set_al(c, frame_byte(m, c, ROW));
    cbw(c);
    c->dx = GRID_WIDTH;
    mul16(c, c->dx);
    c->di = les(m, c, c->ds, GRID_PTR);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->cx);
    return (uint16_t)(c->di + CELL_OFFSET);
}

static void ovl_0033_0b97(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    set_al(c, frame_byte(m, c, COLUMN));
    cbw(c);
    uint16_t offset = grid_cell_in_row(m, c);
    wr8(m, c->es, offset, 0x34);

    /* Reread both coordinates and the pointer; add one to x after widening. */
    set_al(c, frame_byte(m, c, COLUMN));
    cbw(c);
    c->ax = inc16(c, c->ax);
    offset = grid_cell_in_row(m, c);
    wr8(m, c->es, offset, 0x35);

    c->di = frame_word(m, c, NEAR_PTR);
    uint16_t field = (uint16_t)(c->di + PR_CALLER_TILE_PAIR_WRITE_COUNT);
    wr8(m, c->ss, field, inc8(c, rd8(m, c->ss, field)));

    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_store_horizontal_grid_pair_and_increment_counter, 0x0B97u, ovl_0033_0b97)
