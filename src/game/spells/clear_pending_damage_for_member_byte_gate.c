/* OVL_0038_2B7D: a target with nonzero byte +32h blocks the reset.
 * Otherwise clear DS:6818 if the live member's signed byte +2Eh is
 * positive or its signed byte +73h is below four. No caller words are read. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6818 - byte conditionally cleared after target selection */

DOS16_CALL_NEAR(101D)

enum {
    TARGET_OFF = -4,
    TARGET_SEG = -2,
    FIELD_2E = 0x2E, /* UNKNOWN: FIELD_2E - live member byte compared as signed with zero */
    FIELD_32 = 0x32, /* UNKNOWN: FIELD_32 - nonzero target byte prevents clearing DS:6818 */
    FIELD_73 = 0x73, /* UNKNOWN: FIELD_73 - live member byte compared as signed with four */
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
    if (c->ax != 0) {
        c->di = les(m, c, c->ss, frame_address(c, TARGET_OFF));
        uint8_t target_32 = rd8(m, c->es, (uint16_t)(c->di + FIELD_32));
        cmp8(c, target_32, 0);
        if (target_32 != 0)
            return false;
    }

    /* The target stores may have overwritten the live member pointer. */
    load_live_member(m, c);
    uint8_t member_2e = rd8(m, c->es, (uint16_t)(c->di + FIELD_2E));
    cmp8(c, member_2e, 0);
    if ((int8_t)member_2e > 0)
        return true;

    load_live_member(m, c);
    uint8_t member_73 = rd8(m, c->es, (uint16_t)(c->di + FIELD_73));
    cmp8(c, member_73, 4);
    return (int8_t)member_73 < 4;
}

static void ovl_0038_2b7d(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    if (!select_live_member_target(m, c, 0x2B8F))
        return;

    if (should_clear_6818(m, c))
        wr8(m, c->ds, PR_PENDING_DAMAGE, 0);
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_clear_pending_damage_for_member_byte_gate, 0x2B7Du, ovl_0038_2b7d)
