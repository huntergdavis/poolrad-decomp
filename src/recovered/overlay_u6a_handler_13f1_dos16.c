/* OVL_006A_13F1, GAME.OVR unit 6Ah [13F1h,14A9h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0085, 0052)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_NEAR(04A1)
DOS16_CALL_NEAR(090A)
DOS16_CALL_NEAR(0B5B)
DOS16_CALL_NEAR(0FBC)
DOS16_CALL_NEAR(077A)

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0x20);

    for (;;) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        cmp8(c, rd8(m, c->es, c->di), 0);
        if (!flag_z(c))
            return true;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
        push16(m, c, c->ax);
        c->di = 0x13D1;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0DC0(m, c, 0x1415))
            return false;
        if (!flag_z(c))
            return true;

        c->di = (uint16_t)(c->bp - 3);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x13D2;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x1429))
            return false;

        c->di = 0x0531;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        set_al(c, 0x0D);
        push16(m, c, c->ax);
        set_al(c, 0x0A);
        push16(m, c, c->ax);
        set_al(c, 0x0F);
        push16(m, c, c->ax);
        set_al(c, 1);
        push16(m, c, c->ax);
        set_al(c, 1);
        push16(m, c, c->ax);
        c->di = (uint16_t)(c->bp - 2);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_03C5_002A(m, c, 0x1447))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
        cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), 0);
        if (!flag_z(c)) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            push16(m, c, c->ax);
            if (!call_0085_0052(m, c, 0x1459))
                return false;
            push16(m, c, rd16(m, c->ds, 0x5D94));
            push16(m, c, rd16(m, c->ds, 0x5D92));
            if (!call_00BA_0767(m, c, 0x1466))
                return false;
        } else {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            cmp8(c, get_al(c), 0x43);
            if (flag_z(c)) {
                if (!call_near_04A1(m, c, 0x1473))
                    return false;
            } else {
                cmp8(c, get_al(c), 0x4D);
                if (flag_z(c)) {
                    if (!call_near_090A(m, c, 0x147D))
                        return false;
                } else {
                    cmp8(c, get_al(c), 0x53);
                    if (flag_z(c)) {
                        if (!call_near_0B5B(m, c, 0x1487))
                            return false;
                    } else {
                        cmp8(c, get_al(c), 0x44);
                        if (flag_z(c)) {
                            if (!call_near_0FBC(m, c, 0x1491))
                                return false;
                        } else {
                            cmp8(c, get_al(c), 0x52);
                            if (flag_z(c)) {
                                c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
                                push16(m, c, c->es);
                                push16(m, c, c->di);
                                if (!call_near_077A(m, c, 0x14A0))
                                    return false;
                            }
                        }
                    }
                }
            }
        }
    }
}

static void ovl_006a_13f1(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_006a_13f1, 0x13F1u, ovl_006a_13f1)
