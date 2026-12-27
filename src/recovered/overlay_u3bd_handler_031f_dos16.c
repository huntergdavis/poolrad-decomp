/* OVL_03BD_031F: test the signed low bytes of the x and y argument words
 * against the 16-by-16 grid. AL is 1 inside, 0 outside; AH is unchanged. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum { GRID_X = 8, GRID_Y = 6, IN_GRID = -1, LAST_COORDINATE = 15 };

static bool coordinate_in_grid(machine *m, cpu *c, int slot)
{
    uint8_t coordinate = frame_byte(m, c, slot);
    cmp8(c, coordinate, LAST_COORDINATE);
    if ((int8_t)coordinate > LAST_COORDINATE)
        return false;

    coordinate = frame_byte(m, c, slot);
    cmp8(c, coordinate, 0);
    return (int8_t)coordinate >= 0;
}

static void ovl_03bd_031f(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    /* A failed x test skips y, leaving the failing comparison's flags. */
    bool inside = coordinate_in_grid(m, c, GRID_X) && coordinate_in_grid(m, c, GRID_Y);
    frame_store8(m, c, IN_GRID, inside ? 1 : 0);
    set_al(c, frame_byte(m, c, IN_GRID));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_ovl_03bd_031f, 0x031Fu, ovl_03bd_031f)
