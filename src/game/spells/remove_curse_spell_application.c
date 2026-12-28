/* OVL_0086_2540, GAME.OVR unit 86h [2540h,25F3h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1FEB)

static bool body(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x6C97));
    push16(m, c, rd16(m, c->ds, 0x6C95));
    set_al(c, 0x24);
    push16(m, c, c->ax);
    if (!call_00B0_006B(m, c, 0x2556))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push16(m, c, rd16(m, c->ds, 0x6C97));
        push16(m, c, rd16(m, c->ds, 0x6C95));
        set_al(c, 1);
        push16(m, c, c->ax);
        c->di = (uint16_t)(c->bp - 0x12);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x251E;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x2574))
            return false;
        return call_00BA_1FEB(m, c, 0x2579);
    }

    wr8(m, c->ss, (uint16_t)(c->bp - 5), 0);
    c->di = les(m, c, c->ds, 0x6C95);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
        if (c->ax == 0)
            break;
        uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - 5));
        cmp8(c, found, 0);
        if (found != 0)
            break;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        uint8_t field = rd8(m, c->es, (uint16_t)(c->di + 0x36));
        cmp8(c, field, 0);
        if (field != 0) {
            wr8(m, c->ss, (uint16_t)(c->bp - 5), 1);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            wr8(m, c->es, (uint16_t)(c->di + 0x36), 0);
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);
    }

    uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - 5));
    cmp8(c, found, 0);
    if (found == 0)
        return true;

    push16(m, c, rd16(m, c->ds, 0x6C97));
    push16(m, c, rd16(m, c->ds, 0x6C95));
    set_al(c, 1);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x1A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x252B;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x25EA))
        return false;
    return call_00BA_1FEB(m, c, 0x25EF);
}

static void ovl_0086_2540(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x1A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_remove_curse_spell_application, 0x2540u, ovl_0086_2540)
