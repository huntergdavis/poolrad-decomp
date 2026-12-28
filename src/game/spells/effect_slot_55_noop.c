/* OVL_0038_135C: no-op effect handler for type 55.
 * Ignores all five argument words and returns no value. The saved BP
 * is still written to the caller's stack and read back. */
#include "dos16.h"

static void ovl_0038_135c(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_effect_slot_55_noop, 0x135Cu, ovl_0038_135c)
