/* OVL_0033_1403: Test the signed low bytes of two word arguments.
 * Return AL = 1 only if BP+8 is outside [0,11) AND BP+6 is outside [0,6);
 * otherwise return AL = 0. AH is unchanged. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    PR_POSITION_X = 8, /* Resolved: PR_POSITION_X - signed byte tested first, against 0 and 11 */
    PR_ARG_PLACEMENT_Y = 6, /* Resolved: PR_ARG_PLACEMENT_Y - Second signed placement coordinate (Y) in the both-axes-outside predicate. */
    BOTH_OUTSIDE = -1
};

static bool outside_range(machine *m, cpu *c, int slot, uint8_t upper_bound)
{
    uint8_t value = frame_byte(m, c, slot);
    cmp8(c, value, 0);
    if ((int8_t)value < 0)
        return true;

    /* The upper-bound comparison reads the byte again. */
    value = frame_byte(m, c, slot);
    cmp8(c, value, upper_bound);
    return (int8_t)value >= upper_bound;
}

static void ovl_0033_1403(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    bool both_outside = outside_range(m, c, PR_POSITION_X, 11) &&
                        outside_range(m, c, PR_ARG_PLACEMENT_Y, 6);
    frame_store8(m, c, BOTH_OUTSIDE, both_outside ? 1 : 0);
    set_al(c, frame_byte(m, c, BOTH_OUTSIDE));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_test_both_signed_axes_outside_11_by_6, 0x1403u, ovl_0033_1403)
