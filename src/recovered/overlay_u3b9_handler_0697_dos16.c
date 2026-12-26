/* OVL_03B9_0697, GAME.OVR unit 3B9h [0697h,06E9h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0050)
DOS16_CALL_NEAR(0070)
DOS16_CALL_NEAR(0000)

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void ovl_03b9_0697(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    uint8_t arg = rd8(m, c->ss, (uint16_t)(c->bp + 6));
    cmp8(c, arg, 0);
    if (arg != 0) {
        /* [bp+6] != 0: call near 0x50 then near 0x70. */
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));
        push16(m, c, rd16(m, c->ds, 0x6B03));
        push16(m, c, rd16(m, c->ds, 0x6B01));
        if (!call_near_0050(m, c, 0x06B4))
            return;

        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));
        push16(m, c, rd16(m, c->ds, 0x6B08));
        push16(m, c, rd16(m, c->ds, 0x6B06));
        if (!call_near_0070(m, c, 0x06C8))
            return;
    } else {
        /* [bp+6] == 0: zero-extend [bp+0xA] and [bp+8], push 0, then far ptr at 0x6B01, call near 0x0. */
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        push16(m, c, c->ax);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        push16(m, c, c->ax);
        push_al(m, c, 0);
        push16(m, c, rd16(m, c->ds, 0x6B03));
        push16(m, c, rd16(m, c->ds, 0x6B01));
        if (!call_near_0000(m, c, 0x06E5))
            return;
    }

    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_03b9_0697, 0x0697u, ovl_03b9_0697)
