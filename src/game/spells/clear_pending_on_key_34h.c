/* Resolved: clear_pending_on_key_34h - OVL_0038_29CB passes 34h in AL to +0000.
 * All five argument words are unused. The pushed AX retains incoming AH.
 * Return without testing or replacing the callee's result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0000)

static void ovl_0038_29cb(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    push_byte_arg(m, c, 0x34);
    /* Resolved: clear_pending_damage_and_effect_for_zero_or_matching_key - receives the AX word with AL = 34h; no result tested. */
    if (!call_near_0000(m, c, 0x29D5))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_clear_pending_on_key_34h, 0x29CBu, ovl_0038_29cb)
