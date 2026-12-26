/* OVL_03B0_10D1, GAME.OVR unit 3B0h [10D1h,1140h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(03BD)
DOS16_CALL_FAR(0AF8, 0DC0)

/* Frame offsets relative to BP. */
static const uint16_t ARG_6     = 0x0006;
static const uint16_t ARG_8     = 0x0008;
static const uint16_t ARG_A     = 0x000A;
static const uint16_t ARG_STR   = 0x000C;
static const uint16_t LOCAL_RES = (uint16_t)(-0x0001);
static const uint16_t LOCAL_STR = (uint16_t)(-0x002A);
static const uint16_t LOCAL_OUT = (uint16_t)(-0x002B);
static const uint16_t LOCAL_CH  = (uint16_t)(-0x002C);
static const uint16_t LOCAL_TMP = (uint16_t)(-0x0033);

static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_STR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp + LOCAL_STR);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x10EA))
        return false;

    wr8(m, c->ds, 0x6B2B, 2);

    do {
        c->di = (uint16_t)(c->bp + LOCAL_STR);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp + LOCAL_TMP);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x10AA;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x1103))
            return false;

        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_A)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_8)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_6)));
        push_al(m, c, 0);
        push_al(m, c, 0);
        c->di = (uint16_t)(c->bp + LOCAL_OUT);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_near_03BD(m, c, 0x111E))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_CH), get_al(c));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_CH)));
        c->di = 0x10B1;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0DC0(m, c, 0x112F))
            return false;
    } while (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ flag_z(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_CH)));
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_RES), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_RES)));
    return true;
}

static void ovl_03b0_10d1(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0034);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x000A);
}

DOS16_HANDLER(pr_ovl_03b0_10d1, 0x10D1u, ovl_03b0_10d1)
