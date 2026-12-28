/* OVL_0038_29B6: five unused argument words, discarded on return.
 * Resolved: clear_pending_on_keys_0bh_or_35h - call +0000 twice with AL set to 0Bh and then 35h.
 * The caller tests neither return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0000)

static void ovl_0038_29b6(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    push_byte_arg(m, c, 0x0B);
    /* Resolved: clear_pending_damage_and_effect_for_zero_or_matching_key - takes the AX word with AH preserved; no result tested. */
    if (!call_near_0000(m, c, 0x29C0))
        return;

    /* The second argument keeps the AH returned by the first call. */
    push_byte_arg(m, c, 0x35);
    if (!call_near_0000(m, c, 0x29C7))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_clear_pending_on_keys_0bh_or_35h, 0x29B6u, ovl_0038_29b6)
