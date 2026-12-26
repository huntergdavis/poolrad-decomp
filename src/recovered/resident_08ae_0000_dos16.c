/* RES_08AE_0000, START.EXE segment 8AEh [0000h,006Ch).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0A32, 00A2)
DOS16_CALL_FAR(0AF8, 0A5B)

/* Frame offsets: magnitudes subtracted from BP. */
enum {
    LOC_02 = 0x02,
    LOC_04 = 0x04,
    LOC_06 = 0x06,
    LOC_08 = 0x08,
    LOC_0A = 0x0A,
    LOC_0C = 0x0C
};

static void push_local_ptr(machine *m, cpu *c, uint16_t mag)
{
    c->di = (uint16_t)(c->bp - mag);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static bool body(machine *m, cpu *c)
{
    /* Pass pointers to four local words to 0A32:00A2. */
    push_local_ptr(m, c, LOC_06);
    push_local_ptr(m, c, LOC_08);
    push_local_ptr(m, c, LOC_0A);
    push_local_ptr(m, c, LOC_0C);
    if (!call_0A32_00A2(m, c, 0x001F))
        return false;

    /* Call 0AF8:0A5B with DX:AX = LOC_06 and BX:CX = 0x00057E40. */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_06));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = 0x7E40;
    c->bx = 0x0005;
    if (!call_0AF8_0A5B(m, c, 0x002F))
        return false;

    /* Accumulate LOC_08 * 0x1770, LOC_0A * 0x64, and LOC_0C into DX:AX. */
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = 0x1770;
    mul16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_08)));
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);

    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = 0x0064;
    mul16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_0A)));
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);

    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_0C));
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);

    wr16(m, c->ss, (uint16_t)(c->bp - LOC_04), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_02), c->dx);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_04));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_02));
    return true;
}

static void res_08ae_0000(machine *m, cpu *c)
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

DOS16_HANDLER(pr_res_08ae_0000, 0x0000u, res_08ae_0000)
