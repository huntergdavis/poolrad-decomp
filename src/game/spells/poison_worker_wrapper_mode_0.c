/* OVL_0038_165D, GAME.OVR unit 38h [165Dh,1671h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(1545)

/* Stack frame offsets. */
enum {
    ARG_PTR_0C = 0x00C
};

static bool body(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_0C + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_0C)));
    set_al(c, 0);
    push16(m, c, c->ax);
    return call_near_1545(m, c, 0x166D);
}

static void ovl_0038_165d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_poison_worker_wrapper_mode_0, 0x165Du, ovl_0038_165d)
