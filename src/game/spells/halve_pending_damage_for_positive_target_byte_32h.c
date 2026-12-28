/* OVL_0038_2AE6: select a target for the live member. Halve unsigned
 * DS:6818 only for a non-null target whose signed byte +32h is positive.
 * Return discards five unused argument words. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6818 - unsigned amount byte. */

DOS16_CALL_NEAR(101D)

#define select_target call_near_101D

enum {
    LOC_TARGET_OFF = -4,
    LOC_TARGET_SEG = -2,
    PR_ITEM_MODIFIER = 0x32 /* Resolved: PR_ITEM_MODIFIER - Selected equipment item modifier as signed-positive halving gate. */
};

/* Save DX:AX, then test the two live frame words for a nil target. */
static bool select_member_target(machine *m, cpu *c, uint16_t return_ip)
{
    push_live_member(m, c);
    if (!select_target(m, c, return_ip))
        return false;

    frame_store16(m, c, LOC_TARGET_OFF, c->ax);
    frame_store16(m, c, LOC_TARGET_SEG, c->dx);
    c->ax = frame_word(m, c, LOC_TARGET_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, LOC_TARGET_SEG));
    return true;
}

static void halve_amount(machine *m, cpu *c)
{
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, PR_PENDING_DAMAGE));
    c->ax = shr16(c, c->ax, 1);
    wr8(m, c->ds, PR_PENDING_DAMAGE, get_al(c));
}

static bool target_allows_halving(machine *m, cpu *c)
{
    if (c->ax == 0)
        return false;
    c->di = les(m, c, c->ss, frame_address(c, LOC_TARGET_OFF));
    uint8_t byte_32 = rd8(m, c->es, (uint16_t)(c->di + PR_ITEM_MODIFIER));
    cmp8(c, byte_32, 0);
    return (int8_t)byte_32 > 0;
}

static void ovl_0038_2ae6(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    if (!select_member_target(m, c, 0x2AF8))
        return;
    bool halve = target_allows_halving(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (halve)
        halve_amount(m, c);
    LEAVE_FRAME(m, c, 0x0A);
}

DOS16_HANDLER(pr_halve_pending_damage_for_positive_target_byte_32h, 0x2AE6u, ovl_0038_2ae6)
