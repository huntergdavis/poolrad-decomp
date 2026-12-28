/* OVL_0038_2992: on an unsigned 1d100 roll of at most 90,
 * try the latch keys 0x35 then 0x0B. Ignores all five caller
 * argument words and returns no explicit result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0000)

enum { ROLL_LIMIT = 90 };

/* +0000 clears DS:6817 and DS:6818 if the key is zero or matches DS:6817. */
static bool clear_latch_for_key(machine *m, cpu *c, uint8_t key, uint16_t return_ip)
{
    push_byte_arg(m, c, key); /* Retain AH from the preceding operation. */
    return call_near_0000(m, c, return_ip);
}

static bool roll_and_clear_latch(machine *m, cpu *c)
{
    /* roll_dice takes the count and sides in the low bytes and returns the roll in AL. */
    PUSH_BYTE_ARGS(m, c, 1, 100);
    if (!call_00B0_0048(m, c, 0x29A0))
        return false;
    cmp8(c, get_al(c), ROLL_LIMIT);
    if (get_al(c) > ROLL_LIMIT)
        return true;

    if (!clear_latch_for_key(m, c, 0x35, 0x29AB))
        return false;
    return clear_latch_for_key(m, c, 0x0B, 0x29B2);
}

static void ovl_0038_2992(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!roll_and_clear_latch(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_roll_90_or_less_roll_clears_matching_pending_keys, 0x2992u, ovl_0038_2992)
