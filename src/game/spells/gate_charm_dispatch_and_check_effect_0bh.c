/* OVL_0086_11DD, GAME.OVR unit 86h [11DDh,1299h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_NEAR(08C3)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(00B0, 0025)

static bool body(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, 0x6C95);
    c->dx = rd16(m, c->ds, 0x6C97);
    wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);

    bool too_many = false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
    cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x9F)), 1);
    if (rd8(m, c->es, (uint16_t)(c->di + 0x9F)) > 1) {
        too_many = true;
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
        cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x6C)), 1);
        if (rd8(m, c->es, (uint16_t)(c->di + 0x6C)) > 1)
            too_many = true;
    }

    if (too_many) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 8)));
        c->di = (uint16_t)(c->bp - 0x16);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x11C4;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x121A))
            return false;
        set_al(c, 0x0A);
        push16(m, c, c->ax);
        set_al(c, 1);
        push16(m, c, c->ax);
        return call_00BA_16EC(m, c, 0x1225);
    }

    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push16(m, c, c->ax);
    if (!call_00BA_26C2(m, c, 0x1234))
        return false;

    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ds, 0x5D92);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10E)));
    cbw(c);
    set_cl(c, 7);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->ax = add16(c, c->ax, c->dx);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x13);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x11D2;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1261))
        return false;
    if (!call_near_08C3(m, c, 0x1265))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 8)));
    set_al(c, 0x0B);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 4);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x1278))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    set_al(c, 0x0B);
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ds, 0x6C97));
    push16(m, c, rd16(m, c->ds, 0x6C95));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    set_al(c, 0);
    push16(m, c, c->ax);
    return call_00B0_0025(m, c, 0x1295);
}

static void ovl_0086_11dd(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x16);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_gate_charm_dispatch_and_check_effect_0bh, 0x11DDu, ovl_0086_11dd)
