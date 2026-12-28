/* OVL_0033_0E9E: Use five cumulative dice bands to rewrite eligible grid cells.
 * No arguments or scalar result. A roll above all bands leaves the cell alone.
 * Scan by column from (0,0); the live row and column bytes end their respective
 * loops when they equal 24 and 49. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(08A4)
DOS16_CALL_FAR(00B0, 0048)

enum {
    WIDTH_1 = -1, WIDTH_2 = -2, WIDTH_3 = -3, WIDTH_4 = -5, WIDTH_5 = -4,
    ROLL = -6, COLUMN = -7, ROW = -8
};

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

static bool choose_band_widths(machine *m, cpu *c)
{
    /* Widths are numbered by selection order, not by stack position. */
    frame_store8(m, c, WIDTH_1, 0);
    frame_store8(m, c, WIDTH_2, 6);
    frame_store8(m, c, WIDTH_3, 15);
    frame_store8(m, c, WIDTH_5, 40);
    frame_store8(m, c, WIDTH_4, 0);

    if (!read_masked_flags(m, c, 0x02, 0x0EBC))
        return false;
    if (get_al(c) != 0) {
        frame_store8(m, c, WIDTH_3, 45);
        frame_store8(m, c, WIDTH_5, 10);
    }
    if (!read_masked_flags(m, c, 0x04, 0x0ECE))
        return false;
    if (get_al(c) != 0)
        frame_store8(m, c, WIDTH_3, 25);

    if (!read_masked_flags(m, c, 0x40, 0x0EDC))
        return false;
    if (get_al(c) != 0) {
        frame_store8(m, c, WIDTH_5, 5);
        frame_store8(m, c, WIDTH_4, 30);
    }
    if (!read_masked_flags(m, c, 0x80, 0x0EEE))
        return false;
    if (get_al(c) != 0) {
        frame_store8(m, c, WIDTH_1, 15);
        frame_store8(m, c, WIDTH_5, 25);
        frame_store8(m, c, WIDTH_3, 10);
    }
    return true;
}

/* Band one compares unsigned bytes. Each later test rebuilds its own limit
 * in AX from zero-extended bytes, then compares signed words. */
static bool in_first_band(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, ROLL));
    uint8_t width = frame_byte(m, c, WIDTH_1);
    cmp8(c, get_al(c), width);
    return get_al(c) <= width;
}

static bool roll_within_limit(machine *m, cpu *c)
{
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ROLL));
    cmp16(c, c->ax, c->dx);
    return (int16_t)c->ax <= (int16_t)c->dx;
}

static bool within_second_band(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_1));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_2));
    c->ax = add16(c, c->ax, c->dx);
    return roll_within_limit(m, c);
}

static bool within_third_band(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_2));
    c->cx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_1));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_3));
    c->ax = add16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    return roll_within_limit(m, c);
}

static bool within_fourth_band(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_2));
    c->bx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_1));
    c->cx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_3));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_4));
    c->ax = add16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->ax = add16(c, c->ax, c->bx);
    return roll_within_limit(m, c);
}

static bool within_fifth_band(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_1));
    c->bx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_3));
    c->cx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_4));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_5));
    c->ax = add16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->ax = add16(c, c->ax, c->bx);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WIDTH_2));
    c->ax = add16(c, c->ax, c->dx);
    return roll_within_limit(m, c);
}

/* AX holds the widened roll. Keep the two additions separate. */
static void write_band_value(machine *m, cpu *c, uint16_t band_offset)
{
    c->ax = add16(c, c->ax, 0x1F);
    c->ax = add16(c, c->ax, band_offset);
    set_bl(c, get_al(c));
    write_grid_cell(m, c, COLUMN, ROW, CELL_HERE, get_bl(c));
}

static bool first_band_pair_fits(machine *m, cpu *c)
{
    uint8_t roll = frame_byte(m, c, ROLL);
    cmp8(c, roll, 4);
    if (roll != 4)
        return false;
    uint8_t row = frame_byte(m, c, ROW);
    cmp8(c, row, 0);
    return (int8_t)row > 0 && cell_is_eligible(m, c, CELL_ABOVE);
}

static bool apply_first_band(machine *m, cpu *c)
{
    if (!roll_dice(m, c, 1, 4, 0x0F63))
        return false;
    frame_store8(m, c, ROLL, get_al(c));
    bool place_pair = first_band_pair_fits(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    if (place_pair) {
        write_grid_cell(m, c, COLUMN, ROW, CELL_ABOVE, 0x41);
        write_grid_cell(m, c, COLUMN, ROW, CELL_HERE, 0x40);
    }

    /* This test rereads the roll even if both cells were just written. */
    uint8_t roll = frame_byte(m, c, ROLL);
    cmp8(c, roll, 4);
    if (roll < 4) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ROLL));
        write_band_value(m, c, 0x1D);
    }
    return true;
}

static bool roll_and_write_cell(machine *m, cpu *c, uint8_t sides, uint16_t return_ip,
                                uint16_t band_offset)
{
    if (!roll_dice(m, c, 1, sides, return_ip))
        return false;
    clear_ah(c);
    write_band_value(m, c, band_offset);
    return true;
}

static bool apply_fourth_band(machine *m, cpu *c)
{
    /* Group 1d10 into threes using unsigned DIV after sign-extending roll - 1. */
    if (!roll_dice(m, c, 1, 10, 0x10DE))
        return false;
    clear_ah(c);
    c->ax = dec16(c, c->ax);
    cwd(c);
    c->cx = 3;
    /* If AL from the roll were zero, the quotient would overflow. The original
     * stops with a divide error in that case; dos16.h does not model it. */
    div16(c, c->cx);
    c->ax = inc16(c, c->ax);
    frame_store8(m, c, ROLL, get_al(c));
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ROLL));
    write_band_value(m, c, 0x19);
    return true;
}

static bool keep_fifth_band_roll(machine *m, cpu *c)
{
    if (!roll_dice(m, c, 1, 4, 0x1155))
        return false;
    frame_store8(m, c, ROLL, get_al(c));
    uint8_t roll = frame_byte(m, c, ROLL);
    cmp8(c, roll, 4);
    if (roll != 4)
        return true;
    if (!read_masked_flags(m, c, 0x40, 0x1162))
        return false;
    return get_al(c) != 0;
}

static bool apply_fifth_band(machine *m, cpu *c)
{
    /* Reroll a four on 1d3 only when flag 40h is clear. */
    bool keep = keep_fifth_band_roll(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    if (!keep) {
        if (!roll_dice(m, c, 1, 3, 0x1173))
            return false;
        frame_store8(m, c, ROLL, get_al(c));
    }
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ROLL));
    write_band_value(m, c, 0x0E);
    return true;
}

static bool apply_cell_band(machine *m, cpu *c)
{
    if (!cell_is_eligible(m, c, CELL_HERE))
        return true;
    if (!roll_dice(m, c, 1, 255, 0x0F4A))
        return false;
    frame_store8(m, c, ROLL, get_al(c));

    if (in_first_band(m, c))
        return apply_first_band(m, c);
    if (within_second_band(m, c))
        return roll_and_write_cell(m, c, 3, 0x102B, 0x17);
    if (within_third_band(m, c))
        return roll_and_write_cell(m, c, 4, 0x1080, 0x0A);
    if (within_fourth_band(m, c))
        return apply_fourth_band(m, c);
    if (within_fifth_band(m, c))
        return apply_fifth_band(m, c);
    return true;
}

static void ovl_0033_0e9e(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    if (!choose_band_widths(m, c))
        return;

    frame_store8(m, c, COLUMN, 0);
    do {
        frame_store8(m, c, ROW, 0);
        do {
            if (!apply_cell_band(m, c))
                return;
        } while (advance_grid_index(m, c, ROW, LAST_ROW));
    } while (advance_grid_index(m, c, COLUMN, LAST_COLUMN));

    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_rewrite_eligible_grid_cells_by_dice_bands, 0x0E9Eu, ovl_0033_0e9e)
