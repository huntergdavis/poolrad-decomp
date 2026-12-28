/* OVL_0038_1355: no-op effect handler for type 54.
 * Ignores all five argument words and returns no value. The saved BP
 * is still written to the caller's stack and read back. */
#include "dos16.h"

static void ovl_0038_1355(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_effect_slot_54_noop, 0x1355u, ovl_0038_1355)
