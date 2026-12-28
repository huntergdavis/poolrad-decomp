/* OVL_0038_2A11: five unused argument words, discarded on return.
 * Resolved: flag_bit_0_unconditional_pending_clear - if bit 0 of DS:6819 is set, call +0000 with AL zero.
 * The caller tests no return value. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6819 - byte whose bit 0 enables the call. */

DOS16_CALL_NEAR(0000)

enum {
    CALL_MASK = 0x01
};

static void ovl_0038_2a11(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    set_al(c, rd8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS));
    set_al(c, and8(c, get_al(c), CALL_MASK));
    if (test_al(m, c) != 0) {
        push_byte_arg(m, c, 0);
        /* Resolved: clear_pending_damage_and_effect_for_zero_or_matching_key - takes the AX word with AH preserved; no result tested. */
        if (!call_near_0000(m, c, 0x2A24))
            return;
    }

    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_flag_bit_0_unconditional_pending_clear, 0x2A11u, ovl_0038_2a11)
