/* RES_08AE_006C, START.EXE segment 8AEh [006Ch,00DCh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0000)

static void res_08ae_006c(machine *m, cpu *c)
{
    const uint16_t arg_off = 6u;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8u);

    const uint16_t target_lo_off = (uint16_t)(c->bp - 4u);
    const uint16_t target_hi_off = (uint16_t)(c->bp - 2u);
    const uint16_t cur_lo_off = (uint16_t)(c->bp - 8u);
    const uint16_t cur_hi_off = (uint16_t)(c->bp - 6u);

    /* Read starting DX:AX from call 0000 and store start + [BP+6] at [BP-2]:[BP-4]. */
    if (!call_near_0000(m, c, 0x0076u))
        return;
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + arg_off));
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
    wr16(m, c->ss, target_lo_off, c->ax);
    wr16(m, c->ss, target_hi_off, c->dx);

    for (;;) {
        if (!call_near_0000(m, c, 0x008Du))
            return;
        wr16(m, c->ss, cur_lo_off, c->ax);
        wr16(m, c->ss, cur_hi_off, c->dx);

        /* Compute target - current; if signed-greater than 0:[BP+6], replace current with target + 1. */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + arg_off));
        c->dx = xor16(c, c->dx, c->dx);
        c->cx = c->ax;
        c->bx = c->dx;
        c->ax = rd16(m, c->ss, target_lo_off);
        c->dx = rd16(m, c->ss, target_hi_off);
        c->ax = sub16(c, c->ax, rd16(m, c->ss, cur_lo_off));
        c->dx = sbb16(c, c->dx, rd16(m, c->ss, cur_hi_off));
        cmp16(c, c->dx, c->bx);
        bool exceeded = false;
        if ((int16_t)c->dx > (int16_t)c->bx) {
            exceeded = true;
        } else if (c->dx == c->bx) {
            cmp16(c, c->ax, c->cx);
            if (c->ax > c->cx)
                exceeded = true;
        }
        if (exceeded) {
            c->ax = rd16(m, c->ss, target_lo_off);
            c->dx = rd16(m, c->ss, target_hi_off);
            c->ax = add16(c, c->ax, 1u);
            c->dx = adc16(c, c->dx, 0u);
            wr16(m, c->ss, cur_lo_off, c->ax);
            wr16(m, c->ss, cur_hi_off, c->dx);
        }

        /* Stop once current >= target (signed high word, unsigned low word). */
        c->ax = rd16(m, c->ss, cur_lo_off);
        c->dx = rd16(m, c->ss, cur_hi_off);
        uint16_t target_hi = rd16(m, c->ss, target_hi_off);
        cmp16(c, c->dx, target_hi);
        if ((int16_t)c->dx > (int16_t)target_hi)
            break;
        if ((int16_t)c->dx == (int16_t)target_hi) {
            uint16_t target_lo = rd16(m, c->ss, target_lo_off);
            cmp16(c, c->ax, target_lo);
            if (c->ax >= target_lo)
                break;
        }
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_wait_driver_clock_interval, 0x006Cu, res_08ae_006c)
