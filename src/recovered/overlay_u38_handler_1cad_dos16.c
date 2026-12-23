/* OVL_0038_1CAD, GAME.OVR unit 38h [1CADh,1E63h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 19DE)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(00BA, 1A29)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_NEAR(0058)

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ds, 0x6826, c->ax);
    wr16(m, c->ds, 0x6828, c->dx);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    c->di = (uint16_t)(c->bp - 0x12);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x1C8D;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1CDF))
        return false;

    set_al(c, 0x0A);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    if (!call_00BA_16EC(m, c, 0x1CEA))
        return false;

    set_al(c, 0x12);
    push16(m, c, c->ax);
    if (!call_00BA_19DE(m, c, 0x1CF2))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    if (!call_03E0_005C(m, c, 0x1CFD))
        return false;
    push16(m, c, c->ax);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    if (!call_03E0_0061(m, c, 0x1D09))
        return false;
    push16(m, c, c->ax);

    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    if (!call_03E0_005C(m, c, 0x1D17))
        return false;
    push16(m, c, c->ax);

    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    if (!call_03E0_0061(m, c, 0x1D25))
        return false;
    push16(m, c, c->ax);

    set_al(c, 4);
    push16(m, c, c->ax);
    set_al(c, 0x2D);
    push16(m, c, c->ax);
    if (!call_00BA_1A29(m, c, 0x1D31))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    set_al(c, 0x7F);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 9);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x1D44))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - 5), 0);
        c->di = les(m, c, c->ds, 0x6826);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
        wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);

        for (;;) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
            c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
            if (flag_z(c))
                break;
            cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)), 0);
            if (!flag_z(c))
                break;

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x34)), 0);
            if (!flag_z(c)) {
                bool match = false;
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
                cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x2F)), 0x76);
                if (flag_z(c)) {
                    match = true;
                } else {
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
                    cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x30)), 0x76);
                    if (flag_z(c)) {
                        match = true;
                    } else {
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
                        cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x31)), 0x76);
                        if (flag_z(c))
                            match = true;
                    }
                }

                if (match) {
                    push16(m, c, rd16(m, c->ds, 0x6828));
                    push16(m, c, rd16(m, c->ds, 0x6826));
                    c->di = (uint16_t)(c->bp - 0x16);
                    push16(m, c, c->ss);
                    push16(m, c, c->di);
                    c->di = 0x1C96;
                    push16(m, c, c->cs);
                    push16(m, c, c->di);
                    if (!call_0AF8_0B0B(m, c, 0x1DB9))
                        return false;

                    set_al(c, 0x0C);
                    push16(m, c, c->ax);
                    set_al(c, 0);
                    push16(m, c, c->ax);
                    if (!call_00BA_16EC(m, c, 0x1DC4))
                        return false;

                    push16(m, c, rd16(m, c->ds, 0x6828));
                    push16(m, c, rd16(m, c->ds, 0x6826));
                    if (!call_03E0_005C(m, c, 0x1DD1))
                        return false;
                    push16(m, c, c->ax);

                    push16(m, c, rd16(m, c->ds, 0x6828));
                    push16(m, c, rd16(m, c->ds, 0x6826));
                    if (!call_03E0_0061(m, c, 0x1DDF))
                        return false;
                    push16(m, c, c->ax);

                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
                    if (!call_03E0_005C(m, c, 0x1DEB))
                        return false;
                    push16(m, c, c->ax);

                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
                    if (!call_03E0_0061(m, c, 0x1DF7))
                        return false;
                    push16(m, c, c->ax);

                    set_al(c, 4);
                    push16(m, c, c->ax);
                    set_al(c, 0x2D);
                    push16(m, c, c->ax);
                    if (!call_00BA_1A29(m, c, 0x1E03))
                        return false;

                    wr8(m, c->ss, (uint16_t)(c->bp - 5), 1);
                    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 0x0C));
                    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 0x0E));
                    wr16(m, c->ds, 0x6826, c->ax);
                    wr16(m, c->ds, 0x6828, c->dx);
                }
            }

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
            wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);
        }
    }

    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    if (!call_00B0_0043(m, c, 0x1E3B))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) {
        push16(m, c, rd16(m, c->ds, 0x6828));
        push16(m, c, rd16(m, c->ds, 0x6826));
        set_al(c, 7);
        push16(m, c, c->ax);
        c->di = (uint16_t)(c->bp - 0x13);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x1CA3;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x1E59))
            return false;
        return call_near_0058(m, c, 0x1E5D);
    }

    return true;
}

static void ovl_0038_1cad(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x16);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_ovl_0038_1cad, 0x1CADu, ovl_0038_1cad)
