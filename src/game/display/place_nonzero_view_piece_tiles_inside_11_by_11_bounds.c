/* OVL_03BD_0211: place nonzero pieces of a view at signed x,y origins.
 * The four argument low bytes supply x, y, slice and view. Only cells in
 * 0..10 on both axes reach the tile routine, at (x+2,y+2). No value result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0428, 002A)

enum {
    VIEW = 6, SLICE = 8, Y_ORIGIN = 0xA, X_ORIGIN = 0xC,
    LAST_X = -2, LAST_Y = -4, X = -6, Y = -8,
    PIECE_CURSOR = -9, Y_LIMIT = -0xB, X_LIMIT = -0xD,

    VIEW_STARTS = 0x0C8C, VIEW_COLUMNS = 0x0C96, VIEW_ROWS = 0x0CA0,
    WALL_PIECES = 0x6A58, SLICE_BYTES = 156,
    LAST_VISIBLE = 10
};

static uint8_t view_byte(machine *m, cpu *c, uint16_t table)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, VIEW));
    c->di = c->ax;
    return rd8(m, c->ds, (uint16_t)(c->di + table));
}

static void set_last_coordinate(machine *m, cpu *c, int origin, uint16_t counts, int last)
{
    /* Inclusive end = sign-extended origin + zero-extended count - 1. */
    set_al(c, frame_byte(m, c, origin));
    cbw(c);
    c->dx = c->ax;
    dos16_zero_extend_byte_ax(c, view_byte(m, c, counts));
    c->ax = add16(c, c->ax, c->dx);
    c->ax = dec16(c, c->ax);
    frame_store16(m, c, last, c->ax);
}

static bool start_axis(machine *m, cpu *c, int last, int limit, int origin, int position)
{
    c->ax = frame_word(m, c, last);
    frame_store16(m, c, limit, c->ax);
    set_al(c, frame_byte(m, c, origin));
    cbw(c);
    uint16_t end = frame_word(m, c, limit);
    cmp16(c, c->ax, end);
    if ((int16_t)c->ax > (int16_t)end)
        return false;
    frame_store16(m, c, position, c->ax);
    return true;
}

static bool advance_axis(machine *m, cpu *c, int position, int limit)
{
    c->ax = frame_word(m, c, position);
    uint16_t end = frame_word(m, c, limit);
    cmp16(c, c->ax, end);
    if (c->ax == end)
        return false;
    frame_store16(m, c, position, inc16(c, frame_word(m, c, position)));
    return true;
}

static bool visible_coordinate(machine *m, cpu *c, int position)
{
    uint16_t coordinate = frame_word(m, c, position);
    cmp16(c, coordinate, 0);
    if ((int16_t)coordinate < 0)
        return false;
    coordinate = frame_word(m, c, position);
    cmp16(c, coordinate, LAST_VISIBLE);
    return (int16_t)coordinate <= LAST_VISIBLE;
}

static uint8_t read_piece(machine *m, cpu *c)
{
    /* Slices start at one; the byte cursor is relative to that slice. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, PIECE_CURSOR));
    c->cx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SLICE));
    c->dx = SLICE_BYTES;
    mul16(c, c->dx);
    c->di = les(m, c, c->ds, WALL_PIECES);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->cx);
    return rd8(m, c->es, (uint16_t)(c->di - SLICE_BYTES));
}

static void push_tile_coordinate(machine *m, cpu *c, int position)
{
    c->ax = frame_word(m, c, position);
    c->ax = add16(c, c->ax, 3);
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);
}

static bool place_cell(machine *m, cpu *c)
{
    if (!visible_coordinate(m, c, Y) || !visible_coordinate(m, c, X))
        return true;
    uint8_t piece = read_piece(m, c);
    cmp8(c, piece, 0);
    if (piece == 0)
        return true;

    /* The tile call takes a fresh piece byte after the two coordinate pushes. */
    push_tile_coordinate(m, c, X);
    push_tile_coordinate(m, c, Y);
    push_zero_extended_byte(m, c, read_piece(m, c));
    PUSH_BYTE_ARGS(m, c, 1, 1);
    return call_0428_002A(m, c, 0x0300);
}

static bool place_row(machine *m, cpu *c)
{
    if (!start_axis(m, c, LAST_X, X_LIMIT, X_ORIGIN, X))
        return true;
    do {
        if (!place_cell(m, c))
            return false;
        /* Clipped and empty cells still consume a cursor position. */
        frame_store8(m, c, PIECE_CURSOR, inc8(c, frame_byte(m, c, PIECE_CURSOR)));
    } while (advance_axis(m, c, X, X_LIMIT));
    return true;
}

static void ovl_03bd_0211(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xE);
    set_al(c, view_byte(m, c, VIEW_STARTS));
    frame_store8(m, c, PIECE_CURSOR, get_al(c));
    set_last_coordinate(m, c, X_ORIGIN, VIEW_COLUMNS, LAST_X);
    set_last_coordinate(m, c, Y_ORIGIN, VIEW_ROWS, LAST_Y);

    if (start_axis(m, c, LAST_Y, Y_LIMIT, Y_ORIGIN, Y)) {
        do {
            if (!place_row(m, c))
                return;
        } while (advance_axis(m, c, Y, Y_LIMIT));
    }
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_place_nonzero_view_piece_tiles_inside_11_by_11_bounds, 0x0211u, ovl_03bd_0211)
