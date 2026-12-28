/* OVL_0038_1685, GAME.OVR unit 38h [1685h,1699h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(1545)

enum {
    ARG_REC = 0x0C
};

static void ovl_0038_1685(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC)));
    set_al(c, 2);
    push16(m, c, c->ax);
    if (!call_near_1545(m, c, 0x1695))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_poison_worker_wrapper_mode_2, 0x1685u, ovl_0038_1685)
