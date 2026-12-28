/* OVL_0038_1086: effect 41 tests two selections for the live member.
 * If the first is non-null and the second's byte +32h is zero, pass
 * BP+Eh, BP+Ch and AX (AL=100) to +0FAC. Discard five argument words
 * on return; no explicit result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(101D)
DOS16_CALL_NEAR(0FAC)

enum {
    PR_ARG_PTR_OFF = 0xC, /* Resolved: PR_ARG_PTR_OFF - caller word forwarded after ARG_E to +0FAC */
    PR_ARG_PTR_SEG = 0xE, /* Resolved: PR_ARG_PTR_SEG - first caller word pushed for +0FAC */
    FIELD_32 = 0x32, /* UNKNOWN: FIELD_32 - nonzero target byte suppresses +0FAC */
};

static bool select_target_for_live_member(machine *m, cpu *c, uint16_t return_ip)
{
    push_live_member(m, c);
    return call_near_101D(m, c, return_ip); /* Selected far pointer in DX:AX. */
}

static bool skip_0fac_for_target(machine *m, cpu *c)
{
    if (!select_target_for_live_member(m, c, 0x1095))
        return false;
    c->ax = or16(c, c->ax, c->dx);
    if (c->ax == 0)
        return true;

    /* Reread the live member. Even a null second selection reads 0000:0032. */
    if (!select_target_for_live_member(m, c, 0x10A5))
        return false;
    c->di = c->ax;
    c->es = c->dx;
    uint8_t target_byte = rd8(m, c->es, (uint16_t)(c->di + FIELD_32));
    cmp8(c, target_byte, 0);
    return target_byte != 0;
}

static bool call_0fac_with_threshold(machine *m, cpu *c, uint8_t threshold, uint16_t return_ip)
{
    push_frame_word(m, c, PR_ARG_PTR_SEG);
    push_frame_word(m, c, PR_ARG_PTR_OFF);
    push_byte_arg(m, c, threshold); /* Push AX with AH still live. */
    /* Resolved: roll_for_avoidance_and_clear_pending_damage - takes the two caller words and AX; no result tested here */
    return call_near_0FAC(m, c, return_ip);
}

static void ovl_0038_1086(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    bool skip = skip_0fac_for_target(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (!skip && !call_0fac_with_threshold(m, c, 100, 0x10BD))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_gate_threshold_100_avoidance_by_selected_target, 0x1086u, ovl_0038_1086)
