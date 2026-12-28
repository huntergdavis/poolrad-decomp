/* OVL_0038_25BC: halve unsigned DS:6818 if a selected target's
 * table byte has bit 7 or bit 0 set. The selector takes the live
 * member, not the five caller words. A null target leaves the byte alone. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:5589 - byte tested at a stride of 16 */
/* DS:6818 - byte halved on a mask hit */

DOS16_CALL_NEAR(101D)

enum {
    TARGET_OFF = -4,
    TARGET_SEG = -2,
    PR_SELECTED_ITEM_TYPE = 0x2E,   /* Resolved: PR_SELECTED_ITEM_TYPE - Selected equipment item type/table index for mask test. */
};

/* Save the selected DX:AX, then test the two words read back from the frame.
 * A zero AX on success means no target. */
static bool select_live_member_target(machine *m, cpu *c, uint16_t return_ip)
{
    push_live_member(m, c);
    if (!call_near_101D(m, c, return_ip))
        return false;

    frame_store16(m, c, TARGET_OFF, c->ax);
    frame_store16(m, c, TARGET_SEG, c->dx);
    c->ax = frame_word(m, c, TARGET_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, TARGET_SEG));
    return true;
}

static bool target_matches_mask(machine *m, cpu *c)
{
    if (c->ax == 0)
        return false;

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, TARGET_OFF), PR_SELECTED_ITEM_TYPE);
    clear_ah(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    set_al(c, rd8(m, c->ds, (uint16_t)(PR_ITEM_EFFECT_HALVING_FLAGS + c->di)));
    set_al(c, and8(c, get_al(c), 0x81));
    return test_al(m, c) != 0;
}

static void ovl_0038_25bc(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    if (!select_live_member_target(m, c, 0x25CE))
        return;

    if (target_matches_mask(m, c)) {
        dos16_zero_extend_byte_ax(c, rd8(m, c->ds, PR_PENDING_DAMAGE));
        c->ax = shr16(c, c->ax, 1);
        wr8(m, c->ds, PR_PENDING_DAMAGE, get_al(c));
    }
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_halve_pending_damage_on_target_mask_81h, 0x25BCu, ovl_0038_25bc)
