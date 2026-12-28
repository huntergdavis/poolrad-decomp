#include "dos16.h" /* OVL_0038_0000: Step 4 stable address. */
#include "ds_names.h"

/* Clears the byte pair at DS:6817/6818 when the argument is 0 or matches DS:6817. */
static void ovl_0038_0000(machine *m, cpu *c)
{
    uint8_t arg;

    push16(m, c, c->bp);
    c->bp = c->sp;
    arg = rd8(m, c->ss, (uint16_t)(c->bp + 6u));
    cmp8(c, arg, 0u);
    bool clear = arg == 0u;
    if (!clear) {
        set_al(c, rd8(m, c->ds, PR_PENDING_EFFECT_ID));
        arg = rd8(m, c->ss, (uint16_t)(c->bp + 6u));
        cmp8(c, get_al(c), arg);
        clear = get_al(c) == arg;
    }
    if (clear) {
        wr8(m, c->ds, PR_PENDING_DAMAGE, 0u);
        wr8(m, c->ds, PR_PENDING_EFFECT_ID, 0u);
    }
    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_clear_pending_damage_and_effect_for_zero_or_matching_key, 0x0000u, ovl_0038_0000)
