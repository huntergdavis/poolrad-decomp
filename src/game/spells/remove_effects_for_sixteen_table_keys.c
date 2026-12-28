/* OVL_009E_100A, GAME.OVR unit 9Eh [100Ah,1041h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0026)

enum {
    BP_M01 = 0x01
};

static void ovl_009e_100a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    /* Loop byte at bp-1 from 1 through 0x10 inclusive. */
    wr8(m, c->ss, (uint16_t)(c->bp - BP_M01), 1);
    for (;;) {
        /* Push far pointer [bp+6], ds:[0x0C13 + idx], and 0:0 to call_near_0026. */
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 8)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 6)));

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - BP_M01)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x0C13)));
        push16(m, c, c->ax);

        c->ax = xor16(c, c->ax, c->ax);
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        if (!call_near_0026(m, c, 0x1035))
            return;

        /* Stop when byte at bp-1 equals 0x10; otherwise increment it. */
        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - BP_M01));
        cmp8(c, idx, 0x10);
        if (idx == 0x10)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - BP_M01), inc8(c, idx));
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_remove_effects_for_sixteen_table_keys, 0x100Au, ovl_009e_100a)
