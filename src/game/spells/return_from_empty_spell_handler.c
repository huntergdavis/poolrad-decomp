/* OVL_0086_3092, GAME.OVR unit 86h [3092h,3097h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

static void ovl_0086_3092(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_return_from_empty_spell_handler, 0x3092u, ovl_0086_3092)
