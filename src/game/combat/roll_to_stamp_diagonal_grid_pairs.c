/* OVL_0033_0BDE: On a successful threshold roll, draw a diagonal of
 * horizontal byte pairs in the far grid, stopping when the live row equals 24.
 * No arguments or scalar result. If the pair count is still zero, request two
 * pairs from +0B97 using the saved starting column and a new row roll. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(08A4)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0B97)

enum { THRESHOLD = -1, PAIR_COUNT = -2, START_COLUMN = -3, COLUMN = -4, ROW = -5 };

enum grid_position { CELL_HERE, CELL_ABOVE, CELL_RIGHT };
enum { GRID_POINTER = 0x6716, ROW_STRIDE = 50, CELL_OFFSET = 7,
       LAST_COLUMN = 49, LAST_ROW = 24 };

/* Count and sides each replace AL only; both pushes retain AH. The roll is in AL. */
static bool roll_dice(machine *m, cpu *c, uint8_t count, uint8_t sides, uint16_t return_ip)
{
    PUSH_BYTE_ARGS(m, c, count, sides);
    return call_00B0_0048(m, c, return_ip);
}

/* U33_GRID_BANDS_0E9E identifies +08A4 as the no-argument byte-flags leaf.
 * Leave the masked byte in AL; false means the call did not return. */
static bool read_masked_flags(machine *m, cpu *c, uint8_t mask, uint16_t return_ip)
{
    if (!call_near_08A4(m, c, return_ip))
        return false;
    set_al(c, and8(c, get_al(c), mask));
    test_al(m, c);
    return true;
}

/* Sign-extend the live coordinates before any neighbor adjustment.
 * ES:DI addresses the grid base plus row * 50 + column, not yet the cell byte. */
static void locate_grid_cell(machine *m, cpu *c, int column_slot, int row_slot,
                             enum grid_position position)
{
    set_al(c, frame_byte(m, c, column_slot));
    cbw(c);
    if (position == CELL_RIGHT)
        c->ax = inc16(c, c->ax);
    c->cx = c->ax;
    set_al(c, frame_byte(m, c, row_slot));
    cbw(c);
    if (position == CELL_ABOVE)
        c->ax = dec16(c, c->ax);
    c->dx = ROW_STRIDE;
    mul16(c, c->dx);
    c->di = les(m, c, c->ds, GRID_POINTER);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->cx);
}

static void write_grid_cell(machine *m, cpu *c, int column_slot, int row_slot,
                            enum grid_position position, uint8_t value)
{
    locate_grid_cell(m, c, column_slot, row_slot, position);
    wr8(m, c->es, (uint16_t)(c->di + CELL_OFFSET), value);
}

/* Only equality ends the loop. The increment reads the frame byte again. */
static bool advance_grid_index(machine *m, cpu *c, int slot, uint8_t last)
{
    uint8_t index = frame_byte(m, c, slot);
    cmp8(c, index, last);
    if (index == last)
        return false;
    frame_store8(m, c, slot, inc8(c, frame_byte(m, c, slot)));
    return true;
}

static bool set_threshold_if_flag(machine *m, cpu *c, uint8_t mask, uint8_t threshold,
                                  uint16_t return_ip)
{
    if (!read_masked_flags(m, c, mask, return_ip))
        return false;
    if (get_al(c) != 0)
        frame_store8(m, c, THRESHOLD, threshold);
    return true;
}

/* Start at 34 - 5d4. Lower the column while (column + 2) mod 7 is positive. */
static bool choose_start_column(machine *m, cpu *c)
{
    if (!roll_dice(m, c, 5, 4, 0x0C26))
        return false;
    clear_ah(c);
    c->dx = c->ax;
    c->ax = 34;
    c->ax = sub16(c, c->ax, c->dx);
    frame_store8(m, c, COLUMN, get_al(c));

    for (;;) {
        set_al(c, frame_byte(m, c, COLUMN));
        cbw(c);
        c->ax = inc16(c, c->ax);
        c->ax = inc16(c, c->ax);
        cwd(c);
        c->cx = 7;
        idiv16(c, c->cx);
        uint16_t quotient = c->ax;
        c->ax = c->dx;
        c->dx = quotient;
        c->ax = or16(c, c->ax, c->ax);
        if ((int16_t)c->ax <= 0)
            break;
        frame_store8(m, c, COLUMN, dec8(c, frame_byte(m, c, COLUMN)));
    }
    set_al(c, frame_byte(m, c, COLUMN));
    frame_store8(m, c, START_COLUMN, get_al(c));
    return true;
}

/* +0B97 writes 34h/35h and increments PAIR_COUNT through the BP link.
 * These two coordinate pushes load AL without changing AH. */
static bool write_counted_pair(machine *m, cpu *c, uint16_t return_ip)
{
    push_byte_arg(m, c, frame_byte(m, c, ROW));
    push_byte_arg(m, c, frame_byte(m, c, COLUMN));
    push16(m, c, c->bp);
    return call_near_0B97(m, c, return_ip);
}

static bool keep_original_pair(machine *m, cpu *c)
{
    if (!roll_dice(m, c, 1, 20, 0x0CA1))
        return false;
    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1)
        return false;

    uint8_t count = frame_byte(m, c, PAIR_COUNT);
    set_al(c, count);
    set_al(c, shr8(c, get_al(c), 1));
    return (count & 1) == 0;
}

static bool draw_diagonal_row(machine *m, cpu *c)
{
    uint8_t column = frame_byte(m, c, COLUMN);
    cmp8(c, column, LAST_COLUMN);
    if ((int8_t)column > LAST_COLUMN)
        return true;

    write_grid_cell(m, c, COLUMN, ROW, CELL_HERE, 0x32);
    write_grid_cell(m, c, COLUMN, ROW, CELL_RIGHT, 0x33);
    bool keep = keep_original_pair(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    if (!keep && !write_counted_pair(m, c, 0x0CB9))
        return false;
    frame_store8(m, c, COLUMN, inc8(c, frame_byte(m, c, COLUMN)));
    return true;
}

static void push_next_coordinate(machine *m, cpu *c, int slot)
{
    set_al(c, frame_byte(m, c, slot));
    cbw(c);
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
}

static bool write_fallback_pairs(machine *m, cpu *c)
{
    /* Choose a row, then recover its column from the original diagonal. */
    if (!roll_dice(m, c, 1, 9, 0x0CD3))
        return false;
    clear_ah(c);
    c->dx = c->ax;
    c->ax = 12;
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, 4);
    frame_store8(m, c, ROW, get_al(c));
    set_al(c, frame_byte(m, c, ROW));
    cbw(c);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, START_COLUMN));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    frame_store8(m, c, COLUMN, get_al(c));

    if (!write_counted_pair(m, c, 0x0CFE))
        return false;

    /* Only this last call sign-extends and increments both coordinates. */
    push_next_coordinate(m, c, ROW);
    push_next_coordinate(m, c, COLUMN);
    push16(m, c, c->bp);
    return call_near_0B97(m, c, 0x0D0F);
}

static bool draw_diagonal(machine *m, cpu *c)
{
    frame_store8(m, c, THRESHOLD, 0);
    frame_store8(m, c, PAIR_COUNT, 0);
    if (!set_threshold_if_flag(m, c, 0x20, 35, 0x0BF0) ||
        !set_threshold_if_flag(m, c, 0x10, 75, 0x0BFE) ||
        !roll_dice(m, c, 1, 100, 0x0C13))
        return false;
    uint8_t threshold = frame_byte(m, c, THRESHOLD);
    cmp8(c, get_al(c), threshold);
    if (get_al(c) > threshold)
        return true;

    if (!choose_start_column(m, c))
        return false;
    frame_store8(m, c, ROW, 0);
    do {
        if (!draw_diagonal_row(m, c))
            return false;
    } while (advance_grid_index(m, c, ROW, LAST_ROW));

    uint8_t count = frame_byte(m, c, PAIR_COUNT);
    cmp8(c, count, 0);
    return count != 0 || write_fallback_pairs(m, c);
}

static void ovl_0033_0bde(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    if (!draw_diagonal(m, c))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_roll_to_stamp_diagonal_grid_pairs, 0x0BDEu, ovl_0033_0bde)
