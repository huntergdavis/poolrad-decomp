/* UNKNOWN: purpose - OVL_0038_1490 ignores all five caller words.
 * With bit 0 of DS:6819 set, adjust DS:6818 in two-unit steps,
 * add four to DS:6816 and call +0000 if bit 3 is clear.
 * The byte updates wrap; no call result is tested. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6816 - byte increased by 4 even for a zero step count */
/* DS:6818 - byte reduced by 2 and compared with the live minimum */
/* DS:6819 - byte with separate gates for the update and the call */
/* DS:681C - byte supplying both the step count and unsigned minimum */

DOS16_CALL_NEAR(0000)

enum {
    STEP = -1,
    LAST_STEP = -2,
};

static void subtract_two_with_floor(machine *m, cpu *c)
{
    /* The subtraction wraps before the unsigned comparison. */
    wr8(m, c->ds, PR_PENDING_DAMAGE, sub8(c, rd8(m, c->ds, PR_PENDING_DAMAGE), 2));
    set_al(c, rd8(m, c->ds, PR_PENDING_DAMAGE));
    uint8_t minimum = rd8(m, c->ds, PR_DAMAGE_DICE_COUNT);
    cmp8(c, get_al(c), minimum);
    if (get_al(c) < minimum) {
        set_al(c, rd8(m, c->ds, PR_DAMAGE_DICE_COUNT));
        wr8(m, c->ds, PR_PENDING_DAMAGE, get_al(c));
    }
}

static void adjust_6818(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, PR_DAMAGE_DICE_COUNT));
    frame_store8(m, c, LAST_STEP, get_al(c));
    set_al(c, 1);
    uint8_t last = frame_byte(m, c, LAST_STEP);
    cmp8(c, get_al(c), last);
    if (get_al(c) > last)
        return;

    frame_store8(m, c, STEP, get_al(c));
    for (;;) {
        subtract_two_with_floor(m, c);

        set_al(c, frame_byte(m, c, STEP));
        last = frame_byte(m, c, LAST_STEP);
        cmp8(c, get_al(c), last);
        if (get_al(c) == last)
            return;
        frame_store8(m, c, STEP, inc8(c, frame_byte(m, c, STEP)));
    }
}

static bool update_bytes(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS));
    set_al(c, and8(c, get_al(c), 1));
    if (test_al(m, c) == 0)
        return true;

    adjust_6818(m, c);
    wr8(m, c->ds, PR_SAVING_THROW_ROLL, add8(c, rd8(m, c->ds, PR_SAVING_THROW_ROLL), 4));

    set_al(c, rd8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS));
    set_al(c, and8(c, get_al(c), 8));
    if (test_al(m, c) != 0)
        return true;

    push_byte_arg(m, c, 0);
    /* UNKNOWN: call_near_0000 - takes AX with AL zero and AH retained; no result tested */
    return call_near_0000(m, c, 0x14E5);
}

static void ovl_0038_1490(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    if (!update_bytes(m, c))
        return;
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_flag_gated_wrapped_damage_subtraction_and_save_increment, 0x1490u, ovl_0038_1490)
