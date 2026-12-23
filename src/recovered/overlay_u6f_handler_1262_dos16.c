/* OVL_006F_1262, GAME.OVR unit 6Fh [1262h,1426h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_NEAR(0EC4)
DOS16_CALL_FAR(0AF8, 11C0)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(1446)
DOS16_CALL_NEAR(0482)

static bool pick_from_table(machine *m, cpu *c, uint16_t ret_ip, uint16_t table_base)
{
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 5);
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, ret_ip))
        return false;
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x9E)));
    cbw(c);
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    c->di = add16(c, c->di, c->dx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + table_base)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
    wr8(m, c->es, (uint16_t)(c->di + 0xBC), get_al(c));
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49D6);
    cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x67C)), 7);
    if (rd16(m, c->es, (uint16_t)(c->di + 0x67C)) > 7)
        return true;

    c->ax = 0x11D;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x1280))
        return false;

    wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 8)));
    if (!call_near_0EC4(m, c, 0x1294))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x12), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->es);

    c->ax = 0x100;
    push16(m, c, c->ax);
    if (!call_0AF8_11C0(m, c, 0x12A6))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
    wr8(m, c->es, (uint16_t)(c->di + 0xAB), get_al(c));

    wr8(m, c->ss, (uint16_t)(c->bp - 9), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0A), 0);

    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0A)));
        cbw(c);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
        c->di = add16(c, c->di, c->ax);
        cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x96)), 0);
        if (!(flag_z(c) || (flag_s(c) != flag_o(c)))) {
            wr8(m, c->ss, (uint16_t)(c->bp - 9),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 9))));
            set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0A)));
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp + c->di - 0x0F), get_dl(c));
        }

        cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0A)), 6);
        if (flag_z(c))
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x0A),
            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0A))));
    }

    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)), 0);
    if (flag_z(c)) {
        wr8(m, c->ss, (uint16_t)(c->bp - 9), 1);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        wr8(m, c->ss, (uint16_t)(c->bp + c->di - 0x0F), 2);
    }

    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)));
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, 0x1303))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 9), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x0F)));

    cmp8(c, get_al(c), 0);
    if (flag_z(c)) {
        if (!pick_from_table(m, c, 0x131F, 0x8D7))
            return false;
    } else {
        cmp8(c, get_al(c), 5);
        if (flag_z(c)) {
            if (!pick_from_table(m, c, 0x1356, 0x8EB))
                return false;
        } else {
            cmp8(c, get_al(c), 6);
            if (flag_z(c)) {
                if (!pick_from_table(m, c, 0x138C, 0x8F5))
                    return false;
            } else {
                if (!pick_from_table(m, c, 0x13BE, 0x8E1))
                    return false;
            }
        }
    }

    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 8);
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, 0x13EE))
        return false;

    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x9E)));
    cbw(c);
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, c->dx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x8C7)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
    wr8(m, c->es, (uint16_t)(c->di + 0xBB), get_al(c));

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 8)));
    if (!call_near_1446(m, c, 0x1419))
        return false;

    set_al(c, 1);
    push16(m, c, c->ax);
    return call_near_0482(m, c, 0x1420);
}

static void ovl_006f_1262(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_ovl_006f_1262, 0x1262u, ovl_006f_1262)
