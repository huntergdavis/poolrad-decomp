/* OVL_0033_012B: look up a cell using signed x and y bytes and a facing byte.
 * The fourth word (caller's BP) is unused. Returns 0, 1 or 3 in AL;
 * outside the 16 by 16 grid the result depends on party y and facing. */
#include "dos16.h"
#include "ds_names.h"
#include "door_map_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03D5, 002F)
DOS16_CALL_FAR(03D5, 002A)

enum {
    FACING = 8, CELL_Y = 0xA, CELL_X = 0xC,
    RESULT = -1,
};

static bool coordinate_in_grid(machine *m, cpu *c, int slot)
{
    uint8_t coordinate = frame_byte(m, c, slot);
    cmp8(c, coordinate, 0);
    if ((int8_t)coordinate < 0)
        return false;
    coordinate = frame_byte(m, c, slot);
    cmp8(c, coordinate, 15);
    return (int8_t)coordinate <= 15;
}

static uint8_t outside_grid_result(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CELL_Y));
    uint8_t party_y = rd8(m, c->ds, PR_PARTY_MAP_Y);
    cmp8(c, get_al(c), party_y);
    if (get_al(c) != party_y)
        return 1;

    uint8_t facing = frame_byte(m, c, FACING);
    cmp8(c, facing, 2);
    if (facing == 2)
        return 0;
    facing = frame_byte(m, c, FACING);
    cmp8(c, facing, 6);
    return facing == 6 ? 0 : 1;
}

static void push_cell_and_facing(machine *m, cpu *c)
{
    /* Each argument replaces AL only; the full AX word goes on the stack. */
    push_byte_arg(m, c, frame_byte(m, c, CELL_X));
    push_byte_arg(m, c, frame_byte(m, c, CELL_Y));
    push_byte_arg(m, c, frame_byte(m, c, FACING));
}

static bool lookup_in_grid(machine *m, cpu *c)
{
    push_cell_and_facing(m, c);
    /* Resolved: pr_u3bd_entry3 - entry 3 takes x, y, facing; zero in AL selects 1 */
    if (!call_map_effective_door_state(m, c, 0x015A))
        return false;
    if (test_al(m, c) == 0) {
        frame_store8(m, c, RESULT, 1);
        return true;
    }

    push_cell_and_facing(m, c);
    /* Resolved: pr_u3bd_entry2 - entry 2 takes x, y, facing; nonzero AL selects 3 */
    if (!call_map_wall_nibble(m, c, 0x0175))
        return false;
    frame_store8(m, c, RESULT, test_al(m, c) == 0 ? 0 : 3);
    return true;
}

static void ovl_0033_012b(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    if (!coordinate_in_grid(m, c, CELL_X) || !coordinate_in_grid(m, c, CELL_Y))
        frame_store8(m, c, RESULT, outside_grid_result(m, c));
    else if (!lookup_in_grid(m, c))
        return;
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_lookup_facing_cell_code_with_edge_fallback, 0x012Bu, ovl_0033_012b)
