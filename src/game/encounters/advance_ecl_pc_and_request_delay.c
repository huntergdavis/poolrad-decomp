/* OVL_001C_271F: ECL delay, no arguments or explicit result.
 * Advance the script PC and invoke the resident delay wrapper, which
 * uses the byte at DS:49E2 multiplied by 225 as the CRT delay argument. */
#include "dos16.h"

DOS16_CALL_FAR(0709, 0DBE)

enum { ECL_PC = 0x49ED };

static void ovl_001c_271f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    wr16(m, c->ds, ECL_PC, inc16(c, rd16(m, c->ds, ECL_PC)));
    if (!call_0709_0DBE(m, c, 0x272B))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_advance_ecl_pc_and_request_delay, 0x271Fu, ovl_001c_271f)
