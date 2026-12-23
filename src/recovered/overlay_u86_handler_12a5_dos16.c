/* OVL_0086_12A5, GAME.OVR unit 86h [12A5h,135Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(00B0, 007A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(07D6)
DOS16_CALL_FAR(00B0, 0052)

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, 0x4844, 0x12);
    set_al(c, rd8(m, c->ds, 0x681B));
    push16(m, c, c->ax);
    if (!call_00BA_26C2(m, c, 0x12B9))
        return false;

    cmp8(c, get_al(c), 1);
    if (flag_z(c)) {
        wr8(m, c->ds, 0x4845, 0);
    } else {
        cmp8(c, get_al(c), 2);
        if (flag_z(c)) {
            wr8(m, c->ds, 0x4845, 1);
        } else {
            cmp8(c, get_al(c), 3);
            if (flag_z(c)) {
                wr8(m, c->ds, 0x4845, 0x33);
            } else {
                cmp8(c, get_al(c), 4);
                if (flag_z(c)) {
                    wr8(m, c->ds, 0x4845, 0x4C);
                } else {
                    cmp8(c, get_al(c), 5);
                    if (flag_z(c)) {
                        wr8(m, c->ds, 0x4845, 0x5B);
                    } else {
                        cmp8(c, get_al(c), 6);
                        if (flag_z(c)) {
                            wr8(m, c->ds, 0x4845, 0x64);
                        }
                    }
                }
            }
        }
    }

    push16(m, c, rd16(m, c->ds, 0x6C97));
    push16(m, c, rd16(m, c->ds, 0x6C95));
    set_al(c, rd8(m, c->ds, 0x4844));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, 0x4845));
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00B0_007A(m, c, 0x1313))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push16(m, c, rd16(m, c->ds, 0x6C97));
        push16(m, c, rd16(m, c->ds, 0x6C95));
        c->di = (uint16_t)(c->bp - 0x0D);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x1299;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x132E))
            return false;
        set_al(c, 0x0A);
        push16(m, c, c->ax);
        set_al(c, 1);
        push16(m, c, c->ax);
        if (!call_00BA_16EC(m, c, 0x1339))
            return false;
    }

    push16(m, c, rd16(m, c->ds, 0x6C97));
    push16(m, c, rd16(m, c->ds, 0x6C95));
    set_al(c, 0x0C);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, 0x681B));
    push16(m, c, c->ax);
    if (!call_near_07D6(m, c, 0x134C))
        return false;
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    return call_00B0_0052(m, c, 0x1359);
}

static void ovl_0086_12a5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_12a5, 0x12A5u, ovl_0086_12a5)
