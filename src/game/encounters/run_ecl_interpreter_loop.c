/* OVL_001C_3171, GAME.OVR unit 1Ch [3171h,31B3h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(2F2D)

enum {
    ARG_OFFSET = 0x06
};

static bool body(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_OFFSET));
    wr16(m, c->ds, 0x49ED, c->ax);
    wr8(m, c->ds, 0x442E, 0);

    for (;;) {
        uint8_t b442e = rd8(m, c->ds, 0x442E);
        cmp8(c, b442e, 0);
        if (b442e != 0)
            break;
        uint8_t b49ff = rd8(m, c->ds, 0x49FF);
        cmp8(c, b49ff, 0);
        if (b49ff != 0)
            break;

        set_al(c, rd8(m, c->ds, 0x6F7F));
        wr8(m, c->ds, 0x6F7E, get_al(c));
        c->ax = rd16(m, c->ds, 0x49ED);
        c->di = les(m, c, c->ds, 0x49DE);
        c->di = add16(c, c->di, c->ax);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x6700)));
        wr8(m, c->ds, 0x6F7F, get_al(c));
        if (!call_near_2F2D(m, c, 0x31A8))
            return false;
    }

    wr8(m, c->ds, 0x442E, 0);
    return true;
}

static void ovl_001c_3171(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_run_ecl_interpreter_loop, 0x3171u, ovl_001c_3171)
