/* OVL_03B9_0070, GAME.OVR unit 3B9h [0070h,0093h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0000)

/* Zero-extends byte arguments at bp+0x0C and bp+0x0A (adding 5 to the
 * second), pushes them with AL=0 and the far pointer at bp+0x06, then
 * calls near 0x0000. */
static void ovl_03b9_0070(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 5);
    push16(m, c, c->ax);

    set_al(c, 0);
    push16(m, c, c->ax);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x08)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x06)));

    if (!call_near_0000(m, c, 0x008F))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_forward_bitmap_draw_with_x_plus_five, 0x0070u, ovl_03b9_0070)
