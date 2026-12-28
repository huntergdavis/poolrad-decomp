/* OVL_0038_2BC8: effect 120 tests the live member's linked target.
 * If its byte +2Eh matches 57h or 58h, pass BP+Eh, BP+Ch and AX
 * (AL=50) to +0FAC. Discard five argument words on return; no explicit result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0FAC)

enum {
    PR_ARG_PTR_OFF = 0xC, /* Resolved: PR_ARG_PTR_OFF - caller word forwarded after ARG_E to +0FAC */
    PR_ARG_PTR_SEG = 0xE, /* Resolved: PR_ARG_PTR_SEG - first caller word pushed for +0FAC */
    MEMBER_LINK_OFF = 0xCC,
    MEMBER_LINK_SEG = 0xCE,
    SAVED_LINK_OFF = -4,
    SAVED_LINK_SEG = -2,
    PR_SLOT0_ITEM_TYPE = 0x2E, /* Resolved: PR_SLOT0_ITEM_TYPE - Equipped slot-zero item type code with 0x57/0x58 gate. */
};

static bool linked_byte_equals(machine *m, cpu *c, uint8_t expected)
{
    c->di = les(m, c, c->ss, frame_address(c, SAVED_LINK_OFF));
    uint8_t linked_byte = rd8(m, c->es, (uint16_t)(c->di + PR_SLOT0_ITEM_TYPE));
    cmp8(c, linked_byte, expected);
    return linked_byte == expected;
}

static bool linked_target_matches(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ds, PR_LIVE_MEMBER_PTR, MEMBER_LINK_OFF, MEMBER_LINK_SEG);
    frame_store16(m, c, SAVED_LINK_OFF, c->ax);
    frame_store16(m, c, SAVED_LINK_SEG, c->dx);

    /* The high byte of the null test survives into the argument to +0FAC. */
    c->ax = frame_word(m, c, SAVED_LINK_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, SAVED_LINK_SEG));
    if (c->ax == 0)
        return false;

    /* Only a miss on 57h reloads the far pointer and reads the byte again. */
    return linked_byte_equals(m, c, 0x57) || linked_byte_equals(m, c, 0x58);
}

static bool call_0fac_with_threshold(machine *m, cpu *c, uint8_t threshold, uint16_t return_ip)
{
    push_frame_word(m, c, PR_ARG_PTR_SEG);
    push_frame_word(m, c, PR_ARG_PTR_OFF);
    push_byte_arg(m, c, threshold); /* Push AX with AH still live. */
    /* Resolved: roll_for_avoidance_and_clear_pending_damage - takes the two caller words and AX; no result tested here */
    return call_near_0FAC(m, c, return_ip);
}

static void ovl_0038_2bc8(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    if (linked_target_matches(m, c) && !call_0fac_with_threshold(m, c, 50, 0x2C0B))
        return;
    LEAVE_FRAME(m, c, 10);
}

DOS16_HANDLER(pr_gate_avoidance_threshold_50_by_link_byte, 0x2BC8u, ovl_0038_2bc8)
