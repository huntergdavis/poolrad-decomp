/* OVL_0033_0D13: Roll for vertical pairs where both grid cells are eligible.
 * Write the current cell and, for values below 5, the cell above it.
 * No arguments or scalar result. Scan from row 1 in each column; the live
 * row and column bytes end their respective loops at 24 and 49. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(08A4)
DOS16_CALL_FAR(00B0, 0048)

enum { THRESHOLD = -2, PAIR_VALUE = -3, COLUMN = -4, ROW = -5 };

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

/* UNKNOWN: DS_2747 - byte at offset 4 * cell in this table must be 16h for eligibility */
enum { DS_2747 = 0x2747 };

static bool cell_is_eligible(machine *m, cpu *c, enum grid_position position)
{
    locate_grid_cell(m, c, COLUMN, ROW, position);
    dos16_zero_extend_byte_ax(c, rd8(m, c->es, (uint16_t)(c->di + CELL_OFFSET)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    uint8_t entry = rd8(m, c->ds, (uint16_t)(DS_2747 + c->di));
    cmp8(c, entry, 0x16);
    return entry == 0x16;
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

/* Query each bit separately. A later match replaces the earlier threshold. */
static bool choose_threshold(machine *m, cpu *c)
{
    frame_store8(m, c, THRESHOLD, 1);
    return set_threshold_if_flag(m, c, 0x02, 1, 0x0D21) &&
           set_threshold_if_flag(m, c, 0x04, 3, 0x0D2F) &&
           set_threshold_if_flag(m, c, 0x40, 4, 0x0D3D) &&
           set_threshold_if_flag(m, c, 0x08, 7, 0x0D4B) &&
           set_threshold_if_flag(m, c, 0x80, 0, 0x0D59);
}

static bool choose_pair_value(machine *m, cpu *c)
{
    if (!roll_dice(m, c, 1, 10, 0x0DEE))
        return false;
    frame_store8(m, c, PAIR_VALUE, get_al(c));

    /* Halve a roll up to 8, rounding up. Higher rolls select 5 or 6. */
    uint8_t roll = frame_byte(m, c, PAIR_VALUE);
    cmp8(c, roll, 8);
    if (roll > 8) {
        if (!roll_dice(m, c, 1, 2, 0x0E02))
            return false;
        clear_ah(c);
        c->ax = add16(c, c->ax, 4);
    } else {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, PAIR_VALUE));
        c->ax = inc16(c, c->ax);
        c->ax = shr16(c, c->ax, 1);
    }
    frame_store8(m, c, PAIR_VALUE, get_al(c));

    /* A fresh flag test can replace the value with 1d3 + 3. */
    if (!read_masked_flags(m, c, 0x40, 0x0E1B))
        return false;
    if (get_al(c) != 0) {
        if (!roll_dice(m, c, 1, 3, 0x0E2C))
            return false;
        clear_ah(c);
        c->ax = add16(c, c->ax, 3);
        frame_store8(m, c, PAIR_VALUE, get_al(c));
    }
    return true;
}

static void write_vertical_pair(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, PAIR_VALUE));
    c->ax = add16(c, c->ax, 0x1F);
    c->ax = add16(c, c->ax, 4);
    set_bl(c, get_al(c));
    write_grid_cell(m, c, COLUMN, ROW, CELL_HERE, get_bl(c));

    /* Decide about the upper cell only after writing the lower one. */
    uint8_t value = frame_byte(m, c, PAIR_VALUE);
    cmp8(c, value, 5);
    if (value >= 5)
        return;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, PAIR_VALUE));
    c->ax = add16(c, c->ax, 0x1F);
    set_bl(c, get_al(c));
    write_grid_cell(m, c, COLUMN, ROW, CELL_ABOVE, get_bl(c));
}

static bool try_vertical_pair(machine *m, cpu *c)
{
    if (!cell_is_eligible(m, c, CELL_HERE) || !cell_is_eligible(m, c, CELL_ABOVE))
        return true;
    if (!roll_dice(m, c, 1, 100, 0x0DDB))
        return false;
    uint8_t threshold = frame_byte(m, c, THRESHOLD);
    cmp8(c, get_al(c), threshold);
    if (get_al(c) > threshold)
        return true;

    if (!choose_pair_value(m, c))
        return false;
    write_vertical_pair(m, c);
    return true;
}

static void ovl_0033_0d13(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    if (!choose_threshold(m, c))
        return;

    frame_store8(m, c, COLUMN, 0);
    do {
        frame_store8(m, c, ROW, 1);
        do {
            if (!try_vertical_pair(m, c))
                return;
        } while (advance_grid_index(m, c, ROW, LAST_ROW));
    } while (advance_grid_index(m, c, COLUMN, LAST_COLUMN));

    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_roll_to_rewrite_eligible_vertical_grid_pairs, 0x0D13u, ovl_0033_0d13)
