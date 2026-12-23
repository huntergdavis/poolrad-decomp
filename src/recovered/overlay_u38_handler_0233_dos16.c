/* OVL_0038_0233, GAME.OVR unit 38h [0233h,0377h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00B0, 0052)

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    c->di = (uint16_t)(c->bp - 0x0E);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x0228;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x024E))
        return false;
    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x0259))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x14), inc8(c, rd8(m, c->es, (uint16_t)(c->di + 0x14))));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    uint8_t b14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
    cmp8(c, b14, 0x14);
    if (b14 >= 0x14) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
        push_al(m, c, 0x3E);
        c->ax = 0x003C;
        push16(m, c, c->ax);
        push_al(m, c, 0xFF);
        push_al(m, c, 1);
        return call_00B0_0052(m, c, 0x0282);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xB1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = sub16(c, c->ax, c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp - 2), 0);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    b14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
    cmp8(c, b14, 0x0F);
    if (b14 < 0x0F)
        return true;

    for (wr8(m, c->ss, (uint16_t)(c->bp - 3), 0); ;
         wr8(m, c->ss, (uint16_t)(c->bp - 3), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 3))))) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
        cbw(c);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
        c->di = add16(c, c->di, c->ax);
        uint8_t val = rd8(m, c->es, (uint16_t)(c->di + 0x96));
        cmp8(c, val, 0);
        if ((int8_t)val > 0) {
            uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - 3));
            cmp8(c, idx, 2);
            if (idx == 2) {
                set_al(c, idx);
                cbw(c);
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
                c->di = add16(c, c->di, c->ax);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x96)));
                cbw(c);
                c->dx = c->ax;
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x14)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = sub16(c, c->ax, 0x0F);
                mul16(c, c->dx);
                wr8(m, c->ss, (uint16_t)(c->bp - 2), add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), get_al(c)));
            } else {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
                b14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
                cmp8(c, b14, 0x0F);
                if (b14 > 0x0F) {
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
                    cbw(c);
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
                    c->di = add16(c, c->di, c->ax);
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x96)));
                    cbw(c);
                    c->ax = shl16(c, c->ax, 1);
                    wr8(m, c->ss, (uint16_t)(c->bp - 2), add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), get_al(c)));
                } else {
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
                    cbw(c);
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
                    c->di = add16(c, c->di, c->ax);
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x96)));
                    wr8(m, c->ss, (uint16_t)(c->bp - 2), add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), get_al(c)));
                }
            }
        }
        uint8_t step = rd8(m, c->ss, (uint16_t)(c->bp - 3));
        cmp8(c, step, 7);
        if (step == 7)
            break;
    }

    uint8_t d = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    cmp8(c, d, 0);
    if (d == 0)
        wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    cwd(c);
    idiv16(c, c->cx);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    b14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
    cmp8(c, b14, 0x11);
    if (b14 >= 0x11) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
        uint8_t b98 = rd8(m, c->es, (uint16_t)(c->di + 0x98));
        cmp8(c, b98, 0);
        if ((int8_t)b98 <= 0)
            return true;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x32), add8(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)), get_al(c)));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x11B), add8(c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)), get_al(c)));
    return true;
}

static void ovl_0038_0233(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_ovl_0038_0233, 0x0233u, ovl_0038_0233)
