/* OVL_0038_2EDA, GAME.OVR unit 38h [2EDAh,2F4Bh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 002A)
DOS16_CALL_FAR(00B0, 0052)
DOS16_CALL_FAR(00B0, 0025)

/* Frame offsets relative to BP. */
static const uint16_t ARG_FLAG  = 0x0006;
static const uint16_t ARG_PTR8  = 0x0008;
static const uint16_t ARG_REC   = 0x000C;
static const uint16_t LOCAL_PTR = (uint16_t)(-0x0004);

static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

static void push_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off)));
}

static bool body(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR8));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR8 + 2));
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2), c->dx);

    uint8_t arg_flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, arg_flag, 0);
    if (arg_flag != 0) {
        push_ptr(m, c, ARG_REC);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
        push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x003D)));
        c->ax = xor16(c, c->ax, c->ax);
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        return call_00B0_002A(m, c, 0x2F0B);
    }

    push_ptr(m, c, ARG_REC);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
    push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x003D)));
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_al(m, c, 0x0C);
    push_al(m, c, 0);
    if (!call_00B0_0052(m, c, 0x2F29))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
    push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x003D)));
    push_ptr(m, c, ARG_REC);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    push_al(m, c, 0);
    return call_00B0_0025(m, c, 0x2F45);
}

static void ovl_0038_2eda(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x000A);
}

DOS16_HANDLER(pr_ovl_0038_2eda, 0x2EDAu, ovl_0038_2eda)
