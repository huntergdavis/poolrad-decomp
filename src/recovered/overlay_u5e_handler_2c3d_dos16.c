/* OVL_005E_2C3D, GAME.OVR unit 5Eh [2C3Dh,2DA7h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(2998)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_NEAR(0E82)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_NEAR(17F6)
DOS16_CALL_FAR(00BA, 2E03)
DOS16_CALL_FAR(00BA, 2E8B)
DOS16_CALL_FAR(00BA, 2E46)
DOS16_CALL_FAR(00BA, 255B)
DOS16_CALL_NEAR(1884)
DOS16_CALL_FAR(0AF8, 16A8)

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 3), c->ax);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
    wr8(m, c->es, c->di, 1);

    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + 0x0E));
    cmp8(c, mode, 1);
    if (mode == 1) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x16)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x14)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x12)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
        if (!call_near_2998(m, c, 0x2C68))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
            wr8(m, c->es, c->di, 0);
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
    uint8_t ok = rd8(m, c->es, c->di);
    cmp8(c, ok, 0);
    if (ok == 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 7;
        push16(m, c, c->ax);
        push_al(m, c, 0);
        return call_0AF8_16A8(m, c, 0x2DA1);
    }

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 0x10));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 0x12));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x12)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
    if (!call_03E0_005C(m, c, 0x2C9A))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    wr8(m, c->es, (uint16_t)(c->di + 4), get_al(c));

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x12)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
    if (!call_03E0_0061(m, c, 0x2CAC))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    wr8(m, c->es, (uint16_t)(c->di + 5), get_al(c));

    c->di = les(m, c, c->ds, 0x6716);
    wr8(m, c->es, (uint16_t)(c->di + 4), 0);

    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2)));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);

    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);

    push_al(m, c, 3);
    push_al(m, c, 8);
    if (!call_03E0_0052(m, c, 0x2CE1))
        return false;

    mode = rd8(m, c->ss, (uint16_t)(c->bp + 0x0E));
    cmp8(c, mode, 1);
    if (mode != 1)
        return true;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x16)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x14)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x12)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
    if (!call_near_0E82(m, c, 0x2CFA))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x16)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x14)));
        if (!call_00BA_2637(m, c, 0x2D09))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
        wr8(m, c->es, c->di, get_al(c));
        return true;
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x16)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x14)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x12)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
    if (!call_near_17F6(m, c, 0x2D21))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x16)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x14)));
    if (!call_00BA_2E03(m, c, 0x2D2C))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x16)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x14)));
        c->di = (uint16_t)(c->bp - 5);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_00BA_2E8B(m, c, 0x2D40))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x16)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x14)));
            if (!call_00BA_2E46(m, c, 0x2D4F))
                return false;
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) != 0) {
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x16)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x14)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x12)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
                if (!call_00BA_255B(m, c, 0x2D64))
                    return false;
                cmp8(c, get_al(c), 1);
                if (get_al(c) == 1) {
                    c->ax = xor16(c, c->ax, c->ax);
                    wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
                    wr16(m, c->ss, (uint16_t)(c->bp - 3), c->ax);
                }
            }
        }
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x16)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x14)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x12)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
    push_al(m, c, 0);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 3)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 5)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
    push16(m, c, c->es);
    push16(m, c, c->di);
    return call_near_1884(m, c, 0x2D8E);
}

static void ovl_005e_2c3d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x12);
}

DOS16_HANDLER(pr_ovl_005e_2c3d, 0x2C3Du, ovl_005e_2c3d)
