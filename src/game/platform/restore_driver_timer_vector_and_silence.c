/* RES_08AE_13B1, START.EXE segment 8AEh [13B1h,13EAh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

static void res_08ae_13b1(machine *m, cpu *c)
{
    push16(m, c, c->ds);

    c->ax = dos16_seg(m, c, 0x13B3u);
    c->ds = c->ax;

    /* Restore original INT 08h vector from CS:1378 (offset) and CS:137A (segment). */
    push16(m, c, c->ds);
    c->dx = rd16(m, c->cs, 0x1378u);
    c->ax = rd16(m, c->cs, 0x137Au);
    c->ds = c->ax;
    c->ax = 0x2508u;
    if (!dos16_int(m, c, 0x21u, 0x13C6u, 0x13C8u))
        return;
    c->ds = pop16(m, c);

    /* Reset PIT channel 0 divisor to 0xFFFF. */
    c->ax = 0xFFFFu;
    if (!dos16_out8(m, c, 0x40u, 0x13CCu, 0x13CEu))
        return;
    set_al(c, get_ah(c));
    if (!dos16_out8(m, c, 0x40u, 0x13D0u, 0x13D2u))
        return;

    /* Disable PC speaker gate/data bits on port 0x61. */
    if (!dos16_in8(m, c, 0x61u, 0x13D2u, 0x13D4u))
        return;
    set_al(c, and8(c, get_al(c), 0xFCu));
    if (!dos16_out8(m, c, 0x61u, 0x13D6u, 0x13D8u))
        return;

    /* Mute all four PSG channels via port 0xC0. */
    set_al(c, 0x9Fu);
    if (!dos16_out8(m, c, 0xC0u, 0x13DAu, 0x13DCu))
        return;
    set_al(c, 0xBFu);
    if (!dos16_out8(m, c, 0xC0u, 0x13DEu, 0x13E0u))
        return;
    set_al(c, 0xDFu);
    if (!dos16_out8(m, c, 0xC0u, 0x13E2u, 0x13E4u))
        return;
    set_al(c, 0xFFu);
    if (!dos16_out8(m, c, 0xC0u, 0x13E6u, 0x13E8u))
        return;

    c->ds = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_restore_driver_timer_vector_and_silence, 0x13B1u, res_08ae_13b1)
