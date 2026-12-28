/* OVL_0038_264B: clear DS:6818 if there is no target or if its
 * byte +32h is zero and +31h is not B1h. The selector takes the live
 * member; the five caller words are unused. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6818 - byte conditionally cleared after target selection */

DOS16_CALL_NEAR(101D)

enum {
    TARGET_OFF = -4,
    TARGET_SEG = -2,
    PR_SELECTED_ITEM_NAME_COMPONENT_THREE = 0x31, /* Resolved: PR_SELECTED_ITEM_NAME_COMPONENT_THREE - Selected equipment item's name-component byte tested for B1h in the damage-clear path. */
    PR_ITEM_MODIFIER = 0x32, /* Resolved: PR_ITEM_MODIFIER - Selected equipment item modifier as nonzero suppressor of clear. */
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

static bool should_clear_6818(machine *m, cpu *c)
{
    if (c->ax == 0)
        return true;

    c->di = les(m, c, c->ss, frame_address(c, TARGET_OFF));
    uint8_t target_32 = rd8(m, c->es, (uint16_t)(c->di + PR_ITEM_MODIFIER));
    cmp8(c, target_32, 0);
    if (target_32 != 0)
        return false;

    c->di = les(m, c, c->ss, frame_address(c, TARGET_OFF));
    uint8_t target_31 = rd8(m, c->es, (uint16_t)(c->di + PR_SELECTED_ITEM_NAME_COMPONENT_THREE));
    cmp8(c, target_31, 0xB1);
    return target_31 != 0xB1;
}

static void ovl_0038_264b(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    if (!select_live_member_target(m, c, 0x265D))
        return;

    if (should_clear_6818(m, c))
        wr8(m, c->ds, PR_PENDING_DAMAGE, 0);
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_clear_pending_damage_unless_target_bytes_block, 0x264Bu, ovl_0038_264b)
