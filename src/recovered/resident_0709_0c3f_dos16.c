/* RES_0709_0C3F, START.EXE segment 709h [0C3Fh,0CABh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0A32, 00A2)
DOS16_CALL_FAR(0AF8, 0A5B)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_RESULT_HI = 0x02,
    LOC_RESULT_LO = 0x04,
    LOC_HOUR = 0x06,
    LOC_MIN = 0x08,
    LOC_SEC = 0x0A,
    LOC_HUND = 0x0C
};

static uint16_t frame_off(cpu *c, uint16_t neg)
{
    return (uint16_t)(c->bp - neg);
}

static void push_ss_local(machine *m, cpu *c, uint16_t neg)
{
    c->di = frame_off(c, neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void add_scaled(machine *m, cpu *c, uint16_t scale, uint16_t local_neg)
{
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = scale;
    mul16(c, rd16(m, c->ss, frame_off(c, local_neg)));
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
}

static bool body(machine *m, cpu *c)
{
    push_ss_local(m, c, LOC_HOUR);
    push_ss_local(m, c, LOC_MIN);
    push_ss_local(m, c, LOC_SEC);
    push_ss_local(m, c, LOC_HUND);
    if (!call_0A32_00A2(m, c, 0x0C5E))
        return false;

    c->ax = rd16(m, c->ss, frame_off(c, LOC_HOUR));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = 0x7E40;
    c->bx = 0x0005;
    if (!call_0AF8_0A5B(m, c, 0x0C6E))
        return false;

    add_scaled(m, c, 0x1770, LOC_MIN);
    add_scaled(m, c, 0x0064, LOC_SEC);

    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = rd16(m, c->ss, frame_off(c, LOC_HUND));
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);

    wr16(m, c->ss, frame_off(c, LOC_RESULT_LO), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_RESULT_HI), c->dx);
    c->ax = rd16(m, c->ss, frame_off(c, LOC_RESULT_LO));
    c->dx = rd16(m, c->ss, frame_off(c, LOC_RESULT_HI));
    return true;
}

static void res_0709_0c3f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_res_0709_0c3f, 0x0C3Fu, res_0709_0c3f)
