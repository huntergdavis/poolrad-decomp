/* OVL_006F_0010, GAME.OVR unit 6Fh [0010h,0197h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(02AE)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0802, 02EB)
DOS16_CALL_FAR(0AF8, 04F7)
DOS16_CALL_FAR(0AF8, 0567)
DOS16_CALL_FAR(0AF8, 0A04)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0AF8, 08E1)
DOS16_CALL_FAR(0AF8, 081C)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 05C1)

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->ax);

    if (!call_near_02AE(m, c, 0x0027))
        return false;

    c->di = (uint16_t)(c->bp - 0x020C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x537A;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0037))
        return false;
    c->di = 0;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x0041))
        return false;
    if (!call_0802_02EB(m, c, 0x0046))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    c->di = (uint16_t)(c->bp - 0x010C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x020C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x537A;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0063))
        return false;
    c->di = 0;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x006D))
        return false;
    if (!call_0AF8_04F7(m, c, 0x0072))
        return false;

    c->di = (uint16_t)(c->bp - 0x010C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0AF8_0567(m, c, 0x007D))
        return false;

    for (;;) {
        c->di = (uint16_t)(c->bp - 0x010C);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_0AF8_0A04(m, c, 0x0088))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0)
            break;

        c->ax = 0x2E;
        push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, 0x0098))
            return false;
        wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x2E;
        push16(m, c, c->ax);
        push_al(m, c, 0);
        if (!call_0AF8_16A8(m, c, 0x00AF))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        c->ax = rd16(m, c->es, c->di);
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 2)));
        if (c->ax == 0) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 2));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
            wr16(m, c->es, c->di, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);

            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
            c->ax = rd16(m, c->es, c->di);
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 2));
            wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);
        } else {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 2));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
            wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->dx);

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
            wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);
        }

        c->di = (uint16_t)(c->bp - 0x010C);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_08E1(m, c, 0x0113))
            return false;
        if (!call_0AF8_081C(m, c, 0x0118))
            return false;

        c->ax = rd16(m, c->ds, 0x5D96);
        c->dx = rd16(m, c->ds, 0x5D98);
        wr16(m, c->ss, (uint16_t)(c->bp - 0x0C), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 0x0A), c->dx);

        for (;;) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x0C));
            c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
            if (c->ax == 0)
                break;

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_0AF8_0C10(m, c, 0x013C))
                return false;
            if (/* FLAGS: ZF returned by 0AF8:0C10 */ flag_z(c))
                break;

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0104));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0106));
            wr16(m, c->ss, (uint16_t)(c->bp - 0x0C), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 0x0A), c->dx);
        }

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x0C));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
        if (c->ax != 0) {
            c->di = (uint16_t)(c->bp - 0x020C);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x0D;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x016B))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x0175))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = 0x28;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x0183))
                return false;
        }
    }

    c->di = (uint16_t)(c->bp - 0x010C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_0AF8_05C1(m, c, 0x0191);
}

static void ovl_006f_0010(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x020C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_006f_0010, 0x0010u, ovl_006f_0010)
