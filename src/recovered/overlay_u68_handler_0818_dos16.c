/* OVL_0068_0818, GAME.OVR unit 68h [0818h,097Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0D68)
DOS16_CALL_FAR(008C, 0025)

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool is_blocked_tile(cpu *c, uint8_t t)
{
    cmp8(c, t, 0x4E);
    if (t == 0x4E) return true;
    cmp8(c, t, 0x7E);
    if (t >= 0x7E) { cmp8(c, t, 0x80); if (t <= 0x80) return true; }
    cmp8(c, t, 0x82);
    if (t >= 0x82) { cmp8(c, t, 0x84); if (t <= 0x84) return true; }
    cmp8(c, t, 0xA8);
    if (t >= 0xA8) { cmp8(c, t, 0xAC); if (t <= 0xAC) return true; }
    cmp8(c, t, 0xAE);
    if (t >= 0xAE) { cmp8(c, t, 0xB3); if (t <= 0xB3) return true; }
    cmp8(c, t, 0xBC);
    if (t == 0xBC) return true;
    cmp8(c, t, 0xDD);
    if (t >= 0xDD) { cmp8(c, t, 0xDE); if (t <= 0xDE) return true; }
    cmp8(c, t, 0xE1);
    if (t >= 0xE1) { cmp8(c, t, 0xE9); if (t <= 0xE9) return true; }
    cmp8(c, t, 0xF5);
    return t == 0xF5;
}

static bool is_water_tile(cpu *c, uint8_t t)
{
    cmp8(c, t, 0x66);
    if (t >= 0x66) { cmp8(c, t, 0x6C); if (t <= 0x6C) return true; }
    cmp8(c, t, 0x72);
    return t == 0x72;
}

static bool body(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, 0x6AAF));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x2736)));
    cbw(c);
    cwd(c);
    c->cx = c->ax;
    c->bx = c->dx;
    c->di = les(m, c, c->ds, 0x49D2);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x186));
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
    wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));

    set_al(c, rd8(m, c->ds, 0x6AAF));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x273F)));
    cbw(c);
    cwd(c);
    c->cx = c->ax;
    c->bx = c->dx;
    c->di = les(m, c, c->ds, 0x49D2);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x188));
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
    wr8(m, c->ss, (uint16_t)(c->bp - 3), get_al(c));

    uint8_t x = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    cmp8(c, x, 0);
    if ((int8_t)x < 0) wr8(m, c->ss, (uint16_t)(c->bp - 2), 0);
    x = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    cmp8(c, x, 0x0F);
    if ((int8_t)x > 0x0F) wr8(m, c->ss, (uint16_t)(c->bp - 2), 0x0F);

    uint8_t y = rd8(m, c->ss, (uint16_t)(c->bp - 3));
    cmp8(c, y, 0);
    if ((int8_t)y < 0) wr8(m, c->ss, (uint16_t)(c->bp - 3), 0);
    y = rd8(m, c->ss, (uint16_t)(c->bp - 3));
    cmp8(c, y, 0x23);
    if ((int8_t)y > 0x23) wr8(m, c->ss, (uint16_t)(c->bp - 3), 0x23);

    set_al(c, rd8(m, c->ds, 0x49FA));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3C76)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    cbw(c);
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    cbw(c);
    c->dx = 0x2C;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    uint8_t tile = rd8(m, c->ds, (uint16_t)(c->di + 0x3648));
    set_al(c, tile);

    if (is_blocked_tile(c, tile))
        return true;

    bool water = is_water_tile(c, tile);
    if (water) {
        c->di = les(m, c, c->ds, 0x49D2);
        uint16_t word344 = rd16(m, c->es, (uint16_t)(c->di + 0x344));
        cmp16(c, word344, 0);
        if (word344 == 0) {
            c->di = (uint16_t)(c->bp - 0x27);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x07F4;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x0920))
                return false;
            push_al(m, c, 0x0E);
            return call_0709_0D68(m, c, 0x0928);
        }
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    cbw(c);
    c->di = les(m, c, c->ds, 0x49D2);
    wr16(m, c->es, (uint16_t)(c->di + 0x186), c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    cbw(c);
    c->di = les(m, c, c->ds, 0x49D2);
    wr16(m, c->es, (uint16_t)(c->di + 0x188), c->ax);

    push_al(m, c, 0x0C);
    push_al(m, c, 3);
    return call_008C_0025(m, c, water ? 0x094F : 0x0976);
}

static void ovl_0068_0818(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x28);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0068_0818, 0x0818u, ovl_0068_0818)
