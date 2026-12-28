/* OVL_0038_319B: no-op effect handler for types 5, 13, 19, 24, 27, 60, 63, 92 and 127.
 * Ignores all five argument words and returns no value. The saved BP
 * is still written to the caller's stack and read back. */
#include "dos16.h"

static void ovl_0038_319b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_shared_effect_dispatch_noop, 0x319Bu, ovl_0038_319b)
