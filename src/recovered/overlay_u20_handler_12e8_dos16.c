/* OVL_0020_12E8, GAME.OVR unit 20h [12E8h,14CEh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0A76)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(03C5, 002A)

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 0x13), 0);
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - 5), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 6), 0);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
        if (flag_z(c))
            break;

        bool matched = false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x84)), 0x7F);
        if (rd8(m, c->es, (uint16_t)(c->di + 0x84)) > 0x7F) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)), 0);
            if (flag_z(c))
                matched = true;
        }

        if (matched) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x85)));
            set_al(c, and8(c, get_al(c), 7));
            wr8(m, c->ss, (uint16_t)(c->bp - 5),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)), get_al(c)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x85)));
            set_al(c, and8(c, get_al(c), 7));
            wr8(m, c->ss, (uint16_t)(c->bp - 6),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 6)), get_al(c)));
        } else {
            wr8(m, c->ss, (uint16_t)(c->bp - 6),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 6))));
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);
    }

    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)), 0);
    if (rd8(m, c->ss, (uint16_t)(c->bp - 5)) > 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - 9), 0);
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)));
            cbw(c);
            c->di = c->ax;
            c->di = shl16(c, c->di, 1);
            c->di = shl16(c, c->di, 1);

            bool positive = false;
            cmp16(c, rd16(m, c->ds, (uint16_t)(c->di + 0x67F6)), 0);
            if (!flag_z(c) && (flag_s(c) == flag_o(c))) {
                positive = true;
            } else if (flag_s(c) == flag_o(c)) {
                cmp16(c, rd16(m, c->ds, (uint16_t)(c->di + 0x67F4)), 0);
                if (!(flag_c(c) || flag_z(c)))
                    positive = true;
            }

            if (positive) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 6)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->dx = xor16(c, c->dx, c->dx);
                c->cx = c->ax;
                c->bx = c->dx;
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)));
                cbw(c);
                c->di = c->ax;
                c->di = shl16(c, c->di, 1);
                c->di = shl16(c, c->di, 1);
                c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x67F4));
                c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x67F6));
                if (!call_0AF8_0A76(m, c, 0x13A5))
                    return false;
                wr8(m, c->ss, (uint16_t)(c->bp - 7), get_al(c));
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->dx = c->ax;
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                mul16(c, c->dx);
                cwd(c);
                c->cx = c->ax;
                c->bx = c->dx;
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)));
                cbw(c);
                c->di = c->ax;
                c->di = shl16(c, c->di, 1);
                c->di = shl16(c, c->di, 1);
                wr16(m, c->ds, (uint16_t)(c->di + 0x67F4),
                     sub16(c, rd16(m, c->ds, (uint16_t)(c->di + 0x67F4)), c->cx));
                wr16(m, c->ds, (uint16_t)(c->di + 0x67F6),
                     sbb16(c, rd16(m, c->ds, (uint16_t)(c->di + 0x67F6)), c->bx));
                wr8(m, c->ss, (uint16_t)(c->bp - 0x13), 1);
            }

            cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)), 6);
            if (flag_z(c))
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - 9),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 9))));
        }
    }

    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13)), 0);
    if (flag_z(c))
        return true;

    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0x26);
    push16(m, c, c->ax);
    set_al(c, 0x16);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x0F);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x16);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x12A8;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1401))
        return false;
    if (!call_03F1_02E8(m, c, 0x1406))
        return false;

    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - 8), 0);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
        if (flag_z(c))
            break;

        bool print = false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x84)), 0x7F);
        if (rd8(m, c->es, (uint16_t)(c->di + 0x84)) > 0x7F) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)), 0);
            if (flag_z(c)) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
                cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x85)), 0);
                if (rd8(m, c->es, (uint16_t)(c->di + 0x85)) > 0)
                    print = true;
            }
        }

        if (print) {
            set_al(c, 5);
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 8)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 5);
            push16(m, c, c->ax);
            set_al(c, 0x22);
            push16(m, c, c->ax);
            set_al(c, 0x16);
            push16(m, c, c->ax);
            set_al(c, 0x0A);
            push16(m, c, c->ax);
            set_al(c, 1);
            push16(m, c, c->ax);
            c->di = (uint16_t)(c->bp - 0x115);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x1468))
                return false;
            c->di = 0x12A9;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x1472))
                return false;
            if (!call_0709_0768(m, c, 0x1477))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - 8),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 8)), 2));
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);
    }

    c->di = (uint16_t)(c->bp - 0x16);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x12A8;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x149F))
        return false;

    c->di = (uint16_t)(c->bp - 0x39);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x12C5;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x14AE))
        return false;

    set_al(c, 0x0F);
    push16(m, c, c->ax);
    set_al(c, 0x0F);
    push16(m, c, c->ax);
    set_al(c, 0x0F);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x14);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_002A(m, c, 0x14C7))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 0x15), get_al(c));
    return true;
}

static void ovl_0020_12e8(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x116);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0020_12e8, 0x12E8u, ovl_0020_12e8)
