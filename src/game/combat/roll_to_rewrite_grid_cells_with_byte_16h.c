/* OVL_0033_0000: roll dice to replace eligible grid bytes in place. No arguments.
 * Walk down each column until the live row byte equals 24, stopping when
 * the live column byte equals 49. Each roll uses the result in AL. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)

enum {
    COLUMN = -1, ROW = -2, FIRST_ROLL = -3,
    GRID_PTR = 0x6716, GRID_WIDTH = 50, CELL_OFFSET = 7,
    MAP_ID = 0x84DC,
    DS_2747 = 0x2747, /* UNKNOWN: DS_2747 - first byte of each four-byte entry; 16h permits a roll */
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

static uint16_t current_cell(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, COLUMN));
    cbw(c);
    return grid_cell_in_row(m, c);
}

static void replace_cell(machine *m, cpu *c, uint8_t value)
{
    /* Reload both coordinates and the far pointer after the rolls. */
    uint16_t offset = current_cell(m, c);
    wr8(m, c->es, offset, value);
}

static bool roll_one_die(machine *m, cpu *c, uint8_t sides, uint16_t return_ip)
{
    PUSH_BYTE_ARGS(m, c, 1, sides);
    return call_00B0_0048(m, c, return_ip);
}

static bool roll_in_range(cpu *c, uint8_t low, uint8_t high)
{
    cmp8(c, get_al(c), low);
    if (get_al(c) < low)
        return false;
    cmp8(c, get_al(c), high);
    return get_al(c) <= high;
}

static bool first_roll_keeps_cell(machine *m, cpu *c)
{
    if (!roll_one_die(m, c, 100, 0x0050))
        return true;
    frame_store8(m, c, FIRST_ROLL, get_al(c));
    set_al(c, frame_byte(m, c, FIRST_ROLL));
    return roll_in_range(c, 1, 97);
}

/* Only a 100 off map 0Ah followed by a 1 leads to the ten-sided die. */
static bool skip_final_roll(machine *m, cpu *c)
{
    cmp8(c, get_al(c), 100);
    if (get_al(c) != 100)
        return true;
    uint8_t map_id = rd8(m, c->ds, MAP_ID);
    cmp8(c, map_id, 0x0A);
    if (map_id == 0x0A)
        return true;
    if (!roll_one_die(m, c, 100, 0x00BC))
        return false;
    cmp8(c, get_al(c), 1);
    return get_al(c) != 1;
}

static bool roll_for_cell(machine *m, cpu *c)
{
    uint16_t offset = current_cell(m, c);
    dos16_zero_extend_byte_ax(c, rd8(m, c->es, offset));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    uint8_t entry = rd8(m, c->ds, (uint16_t)(c->di + DS_2747));
    cmp8(c, entry, 0x16);
    if (entry != 0x16)
        return true;

    bool keep = first_roll_keeps_cell(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    if (keep)
        return true;
    cmp8(c, get_al(c), 98);
    if (get_al(c) == 98) {
        replace_cell(m, c, 0x1A);
        return true;
    }
    cmp8(c, get_al(c), 99);
    if (get_al(c) == 99) {
        replace_cell(m, c, 0x1B);
        return true;
    }

    bool skip = skip_final_roll(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    if (skip)
        return true;

    bool outside_one_to_six = roll_one_die(m, c, 10, 0x00CB) && !roll_in_range(c, 1, 6);
    if (m->status != PR_DOS16_OK)
        return false;
    if (!outside_one_to_six)
        replace_cell(m, c, 0x1C);
    else if (roll_in_range(c, 7, 10))
        replace_cell(m, c, 0x1D);
    return true;
}

static void ovl_0033_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    frame_store8(m, c, COLUMN, 0);
    for (;;) {
        frame_store8(m, c, ROW, 0);
        for (;;) {
            if (!roll_for_cell(m, c))
                return;
            uint8_t row = frame_byte(m, c, ROW);
            cmp8(c, row, 24);
            if (row == 24)
                break;
            frame_store8(m, c, ROW, inc8(c, frame_byte(m, c, ROW)));
        }
        uint8_t column = frame_byte(m, c, COLUMN);
        cmp8(c, column, 49);
        if (column == 49)
            break;
        frame_store8(m, c, COLUMN, inc8(c, frame_byte(m, c, COLUMN)));
    }
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_roll_to_rewrite_grid_cells_with_byte_16h, 0x0000u, ovl_0033_0000)
