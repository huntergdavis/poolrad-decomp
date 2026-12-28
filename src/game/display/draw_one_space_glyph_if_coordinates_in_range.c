/* RES_0709_05EB draws a space at (column, row) if the unsigned coordinates
 * fit the 40 by 25 grid. Reads the low bytes of four argument words:
 * column, row, ARG_8 and ARG_6. No scalar result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(01DF)

enum {
    COLUMN = 0xC,
    ROW = 0xA,
    PR_COLOR = 8, /* Resolved: PR_COLOR - byte passed third to the glyph routine */
    PR_REPEATS = 6, /* Resolved: PR_REPEATS - byte passed fourth to the glyph routine */
};

static bool position_on_screen(machine *m, cpu *c)
{
    /* Neither unsigned byte can be below zero. Keep both reads per axis. */
    cmp8(c, frame_byte(m, c, COLUMN), 0);
    uint8_t column = frame_byte(m, c, COLUMN);
    cmp8(c, column, 0x27);
    if (column > 0x27)
        return false;

    cmp8(c, frame_byte(m, c, ROW), 0);
    uint8_t row = frame_byte(m, c, ROW);
    cmp8(c, row, 0x18);
    return row <= 0x18;
}

static bool draw_space(machine *m, cpu *c)
{
    push_byte_arg(m, c, frame_byte(m, c, COLUMN));
    push_byte_arg(m, c, frame_byte(m, c, ROW));
    push_byte_arg(m, c, frame_byte(m, c, PR_COLOR));
    push_byte_arg(m, c, frame_byte(m, c, PR_REPEATS));
    PUSH_BYTE_ARGS(m, c, 0x20, 1);
    return call_near_01DF(m, c, 0x0622); /* Glyph (RES_0709_06A7). */
}

static void res_0709_05eb(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (position_on_screen(m, c) && !draw_space(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_draw_one_space_glyph_if_coordinates_in_range, 0x05EBu, res_0709_05eb)
