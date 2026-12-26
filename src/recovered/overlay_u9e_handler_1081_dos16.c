/* OVL_009E_1081, GAME.OVR unit 9Eh [1081h,10E4h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(0026)

/* Frame offsets relative to BP. */
static const uint16_t ARG_FLAG  = 0x0006;
static const uint16_t ARG_PTR   = 0x0008;
static const uint16_t LOCAL_RES = (uint16_t)(-0x0001);
static const uint16_t LOCAL_OUT = (uint16_t)(-0x0005);
static const uint16_t LOCAL_STR = (uint16_t)(-0x000E);

static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_RES), 0);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG)));
    c->di = (uint16_t)(c->bp + LOCAL_OUT);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x109F))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR)));
        c->di = (uint16_t)(c->bp + LOCAL_STR);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x1078;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x10B8))
            return false;

        push_al(m, c, 0x0A);
        push_al(m, c, 1);
        if (!call_00BA_16EC(m, c, 0x10C3))
            return false;

        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_OUT + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_OUT)));
        if (!call_near_0026(m, c, 0x10D7))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_RES), 1);
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_RES)));
    return true;
}

static void ovl_009e_1081(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x000E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_009e_1081, 0x1081u, ovl_009e_1081)
