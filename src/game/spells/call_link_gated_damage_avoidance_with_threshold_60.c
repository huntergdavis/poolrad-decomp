/* OVL_0038_2901, GAME.OVR unit 38h [2901h,2915h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0FAC)

/* Pushes the far pointer at bp+0x0C (seg at bp+0x0E, off at bp+0x0C),
 * sets AL to 0x3C and pushes AX, then calls near 0x0FAC. */
static void ovl_0038_2901(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    set_al(c, 0x3C);
    push16(m, c, c->ax);
    if (!call_near_0FAC(m, c, 0x2911))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_call_link_gated_damage_avoidance_with_threshold_60, 0x2901u, ovl_0038_2901)
