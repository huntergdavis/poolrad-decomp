/* RES_08AE_137C, START.EXE segment 8AEh [137Ch,13B1h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

static void res_08ae_137c(machine *m, cpu *c)
{
    push16(m, c, c->ds);
    push16(m, c, c->es);

    c->ax = dos16_seg(m, c, 0x137Fu);
    c->ds = c->ax;

    /* Save existing INT 08h vector at CS:1378 (offset) and CS:137A (segment). */
    c->ax = 0x3508u;
    if (!dos16_int(m, c, 0x21u, 0x1386u, 0x1388u))
        return;
    wr16(m, c->cs, 0x1378u, c->bx);
    wr16(m, c->cs, 0x137Au, c->es);

    /* Install RES_08AE_13EA (08AE:13EA) as the new INT 08h vector. */
    push16(m, c, c->ds);
    c->dx = dos16_seg(m, c, 0x1394u);
    c->ds = c->dx;
    c->dx = 0x13EAu;
    c->ax = 0x2508u;
    if (!dos16_int(m, c, 0x21u, 0x139Eu, 0x13A0u))
        return;
    c->ds = pop16(m, c);

    /* Program PIT channel 0 to mode 3 (square wave) with divisor 0x13B1. */
    set_al(c, 0xB6u);
    if (!dos16_out8(m, c, 0x43u, 0x13A3u, 0x13A5u))
        return;
    c->ax = 0x13B1u;
    if (!dos16_out8(m, c, 0x40u, 0x13A8u, 0x13AAu))
        return;
    set_al(c, get_ah(c));
    if (!dos16_out8(m, c, 0x40u, 0x13ACu, 0x13AEu))
        return;

    c->es = pop16(m, c);
    c->ds = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_install_driver_timer_vector, 0x137Cu, res_08ae_137c)
