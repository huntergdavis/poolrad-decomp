/* OVL_0077_1A8A, GAME.OVR unit 77h [1A8Ah,1C8Bh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0096, 003E)
DOS16_CALL_NEAR(299C)
DOS16_CALL_FAR(00BA, 2B88)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(00BA, 0442)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(0096, 0039)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_FAR(0096, 0043)
DOS16_CALL_FAR(00BA, 1509)

static bool body(machine *m, cpu *c)
{
    wr16(m, c->ss, (uint16_t)(c->bp - 3), 0xFFFF);
    wr8(m, c->ds, 0x6DBF, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    if (!call_0096_003E(m, c, 0x1AA9))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 0x0A));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 0x0C));
        wr16(m, c->ds, 0x6B80, c->ax);
        wr16(m, c->ds, 0x6B82, c->dx);
        set_al(c, 2);
        push16(m, c, c->ax);
        set_al(c, 1);
        push16(m, c, c->ax);
        c->di = (uint16_t)(c->bp - 3);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp - 4);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_near_299C(m, c, 0x1ACE))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
        cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x3D)), 0);
        if (rd8(m, c->es, (uint16_t)(c->di + 0x3D)) > 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
            cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x3E)), 0x80);
            if (rd8(m, c->es, (uint16_t)(c->di + 0x3E)) < 0x80) {
                wr8(m, c->ds, 0x6DBF, 1);
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x3D)));
                wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
            }
        }
    }

    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)), 0);
    if (flag_z(c)) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        wr8(m, c->es, c->di, 0);
    } else {
        cmp8(c, rd8(m, c->ds, 0x49F3), 5);
        if (flag_z(c)) {
            c->di = les(m, c, c->ds, 0x5D92);
            cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x10F)), 0);
            if (flag_z(c)) {
                if (!call_00BA_2B88(m, c, 0x1B1E))
                    return false;
            }
        }

        cmp8(c, rd8(m, c->ds, 0x6DBF), 0);
        if (!flag_z(c)) {
            cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)), 0x38);
            if (rd8(m, c->ss, (uint16_t)(c->bp - 1)) > 0x38) {
                wr8(m, c->ss, (uint16_t)(c->bp - 1),
                    sub8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)), 0x17));
            }
            push16(m, c, rd16(m, c->ds, 0x5D94));
            push16(m, c, rd16(m, c->ds, 0x5D92));
            c->di = (uint16_t)(c->bp - 0x11);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x1A77;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x1B49))
                return false;
            set_al(c, 0x0A);
            push16(m, c, c->ax);
            set_al(c, 0);
            push16(m, c, c->ax);
            if (!call_00BA_16EC(m, c, 0x1B54))
                return false;

            cmp8(c, rd8(m, c->ds, 0x49F3), 5);
            if (flag_z(c)) {
                set_al(c, 0);
                push16(m, c, c->ax);
                set_al(c, 0x17);
                push16(m, c, c->ax);
                set_al(c, 0x0A);
                push16(m, c, c->ax);
                c->di = (uint16_t)(c->bp - 0x0A);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                c->di = 0x1A84;
                push16(m, c, c->cs);
                push16(m, c, c->di);
                if (!call_0AF8_0B0B(m, c, 0x1B73))
                    return false;
                if (!call_0709_0626(m, c, 0x1B78))
                    return false;
                push16(m, c, rd16(m, c->ds, 0x5D94));
                push16(m, c, rd16(m, c->ds, 0x5D92));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
                set_al(c, 5);
                push16(m, c, c->ax);
                set_al(c, 0x17);
                push16(m, c, c->ax);
                set_al(c, 0);
                push16(m, c, c->ax);
                set_al(c, 1);
                push16(m, c, c->ax);
                if (!call_00BA_0442(m, c, 0x1B97))
                    return false;
            } else {
                push16(m, c, rd16(m, c->ds, 0x5D94));
                push16(m, c, rd16(m, c->ds, 0x5D92));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
                set_al(c, 1);
                push16(m, c, c->ax);
                set_al(c, 0x16);
                push16(m, c, c->ax);
                set_al(c, 0);
                push16(m, c, c->ax);
                set_al(c, 1);
                push16(m, c, c->ax);
                if (!call_00BA_0442(m, c, 0x1BB8))
                    return false;
            }
            if (!call_0709_0DBE(m, c, 0x1BBD))
                return false;
            if (!call_00BA_17E3(m, c, 0x1BC2))
                return false;
        }

        wr8(m, c->ds, 0x6DBF, 1);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
        push16(m, c, c->ax);
        c->di = les(m, c, c->ds, 0x5D92);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10F)));
        push16(m, c, c->ax);
        set_al(c, 0);
        push16(m, c, c->ax);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0096_0039(m, c, 0x1BE2))
            return false;
        wr8(m, c->ds, 0x6DBF, 0);

        cmp8(c, rd8(m, c->ds, 0x49F3), 5);
        if (flag_z(c)) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_cl(c, 4);
            c->di = shl16(c, c->di, get_cl(c));
            cmp8(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3205)), 0);
            if (!flag_z(c)) {
                push16(m, c, rd16(m, c->ds, 0x5D94));
                push16(m, c, rd16(m, c->ds, 0x5D92));
                if (!call_00BA_2637(m, c, 0x1C0D))
                    return false;
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
                wr8(m, c->es, c->di, get_al(c));
            }
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    cmp8(c, rd8(m, c->es, c->di), 0);
    if (!flag_z(c)) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
        if (!call_0096_003E(m, c, 0x1C27))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push16(m, c, rd16(m, c->ds, 0x5D94));
            push16(m, c, rd16(m, c->ds, 0x5D92));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            push16(m, c, c->ax);
            return call_0096_0043(m, c, 0x1C42);
        } else {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
            cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x3C)), 0);
            if (rd8(m, c->es, (uint16_t)(c->di + 0x3C)) > 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
                cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x39)), 1);
                if (rd8(m, c->es, (uint16_t)(c->di + 0x39)) > 1) {
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
                    wr8(m, c->es, (uint16_t)(c->di + 0x39),
                        dec8(c, rd8(m, c->es, (uint16_t)(c->di + 0x39))));
                } else {
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
                    wr8(m, c->es, (uint16_t)(c->di + 0x3C),
                        dec8(c, rd8(m, c->es, (uint16_t)(c->di + 0x3C))));
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
                    cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x3C)), 0);
                    if (flag_z(c)) {
                        push16(m, c, rd16(m, c->ds, 0x5D94));
                        push16(m, c, rd16(m, c->ds, 0x5D92));
                        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
                        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
                        return call_00BA_1509(m, c, 0x1C85);
                    }
                }
            }
        }
    }
    return true;
}

static void ovl_0077_1a8a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_0077_1a8a, 0x1A8Au, ovl_0077_1a8a)
