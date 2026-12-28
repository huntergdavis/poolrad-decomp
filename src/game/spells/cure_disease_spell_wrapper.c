/* OVL_0086_232F, GAME.OVR unit 86h [232Fh,2340h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(228A)

/* Constants. */
enum { FRAME_SZ = 2 };

static void ovl_0086_232f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SZ);

    if (!call_near_228A(m, c, 0x2339))
        return;

    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_cure_disease_spell_wrapper, 0x232Fu, ovl_0086_232f)
