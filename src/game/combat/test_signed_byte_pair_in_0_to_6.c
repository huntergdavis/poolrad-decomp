/* OVL_03C6_06E9: test two signed byte arguments, BP+8 first.
 * Return 1 in AL if both are in the inclusive range 0..6, else 0. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    PR_GRID_X = 8, /* Resolved: PR_GRID_X - signed byte tested first against 0 and 6. */
    PR_GRID_Y = 6, /* Resolved: PR_GRID_Y - signed byte tested only if BP+8 is in range. */
    RESULT_BYTE = -1
};

static bool signed_byte_in_range(machine *m, cpu *c, int argument, uint8_t maximum)
{
    uint8_t value = frame_byte(m, c, argument);
    cmp8(c, value, 0);
    if ((int8_t)value < 0)
        return false;

    value = frame_byte(m, c, argument);
    cmp8(c, value, maximum);
    return (int8_t)value <= (int8_t)maximum;
}

static void ovl_03c6_06e9(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    bool in_range = signed_byte_in_range(m, c, PR_GRID_X, 6) &&
                    signed_byte_in_range(m, c, PR_GRID_Y, 6);
    frame_store8(m, c, RESULT_BYTE, in_range ? 1 : 0);
    set_al(c, frame_byte(m, c, RESULT_BYTE));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_test_signed_byte_pair_in_0_to_6, 0x06E9u, ovl_03c6_06e9)
