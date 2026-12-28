/* OVL_007F_0FD2: roll one d20 with no caller arguments. Classify the
 * roll byte from AL and return the class in AL: 1 for 1..14, 2 for
 * 15..19, 3 otherwise (20 on a d20). */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)

enum {
    LOC_CLASS = -1,
    LOC_ROLL = -2,
};

static bool roll_outside_first_class(machine *m, cpu *c)
{
    PUSH_BYTE_ARGS(m, c, 1, 20);
    if (!call_roll_dice(m, c, 0x0FE3))
        return false;

    frame_store8(m, c, LOC_ROLL, get_al(c));
    set_al(c, frame_byte(m, c, LOC_ROLL));
    cmp8(c, get_al(c), 1);
    if (get_al(c) < 1)
        return true;
    cmp8(c, get_al(c), 14);
    return get_al(c) > 14;
}

static bool in_second_class(cpu *c)
{
    cmp8(c, get_al(c), 15);
    if (get_al(c) < 15)
        return false;
    cmp8(c, get_al(c), 19);
    return get_al(c) <= 19;
}

static void ovl_007f_0fd2(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    bool outside_first = roll_outside_first_class(m, c);
    if (m->status != PR_DOS16_OK)
        return;

    if (!outside_first)
        frame_store8(m, c, LOC_CLASS, 1);
    else if (in_second_class(c))
        frame_store8(m, c, LOC_CLASS, 2);
    else
        frame_store8(m, c, LOC_CLASS, 3);
    set_al(c, frame_byte(m, c, LOC_CLASS));
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_roll_d20_and_return_three_band_selector, 0x0FD2u, ovl_007f_0fd2)
