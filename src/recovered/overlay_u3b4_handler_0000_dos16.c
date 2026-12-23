/* OVL_03B4_0000, GAME.OVR unit 3B4h [0000h,00C7h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03E9, 0039)
DOS16_CALL_FAR(0464, 1B52)

static bool body(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, 0x49FA));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3C76)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, 0x49D2);
    c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x186)));
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)), 2);
    if (flag_s(c) == flag_o(c)) {
        cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)), 0x2A);
        if (flag_s(c) != flag_o(c)) {
            wr8(m, c->ss, (uint16_t)(c->bp - 1), 2);
        } else {
            cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)), 0x2B);
            if (flag_s(c) != flag_o(c)) {
                wr8(m, c->ss, (uint16_t)(c->bp - 1), 3);
            } else {
                wr8(m, c->ss, (uint16_t)(c->bp - 1), 4);
            }
        }
    }

    c->di = les(m, c, c->ds, 0x49D2);
    cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x188)), 2);
    if (flag_c(c)) {
        c->di = les(m, c, c->ds, 0x49D2);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x188)));
        wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
    } else {
        c->di = les(m, c, c->ds, 0x49D2);
        cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x188)), 0x22);
        if (flag_c(c)) {
            wr8(m, c->ss, (uint16_t)(c->bp - 2), 2);
        } else {
            c->di = les(m, c, c->ds, 0x49D2);
            cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x188)), 0x23);
            if (flag_c(c)) {
                wr8(m, c->ss, (uint16_t)(c->bp - 2), 3);
            } else {
                wr8(m, c->ss, (uint16_t)(c->bp - 2), 4);
            }
        }
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, 0x6AAF));
    push16(m, c, c->ax);

    set_al(c, rd8(m, c->ds, 0x6DDC));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    cwd(c);
    c->cx = 2;
    idiv16(c, c->cx);
    {
        uint16_t tmp = c->dx;
        c->dx = c->ax;
        c->ax = tmp;
    }
    push16(m, c, c->ax);

    set_al(c, rd8(m, c->ds, 0x6DDC));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    c->ax = add16(c, c->ax, 9);
    push16(m, c, c->ax);

    if (!call_03E9_0039(m, c, 0x00AE))
        return false;

    set_al(c, rd8(m, c->ds, 0x6DDC));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    cwd(c);
    c->cx = 6;
    idiv16(c, c->cx);
    {
        uint16_t tmp = c->dx;
        c->dx = c->ax;
        c->ax = tmp;
    }
    wr8(m, c->ds, 0x6DDC, get_al(c));

    return call_0464_1B52(m, c, 0x00C3);
}

static void ovl_03b4_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_03b4_0000, 0x0000u, ovl_03b4_0000)
