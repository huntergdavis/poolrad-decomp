/* OVL_0086_1F41, GAME.OVR unit 86h [1F41h,2063h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00B0, 007A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(07D6)
DOS16_CALL_FAR(00B0, 0052)

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 5), 0);
    c->ax = rd16(m, c->ds, 0x6C95);
    c->dx = rd16(m, c->ds, 0x6C97);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    uint8_t b9b = rd8(m, c->es, (uint16_t)(c->di + 0x9B));
    cmp8(c, b9b, 0);
    if ((int8_t)b9b > 0) {
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 4);
        if (!call_00B0_0048(m, c, 0x1F6E))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));
    }

    bool roll6 = false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    uint8_t b96 = rd8(m, c->es, (uint16_t)(c->di + 0x96));
    cmp8(c, b96, 0);
    if ((int8_t)b96 > 0) {
        roll6 = true;
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        uint8_t b9c = rd8(m, c->es, (uint16_t)(c->di + 0x9C));
        cmp8(c, b9c, 0);
        if ((int8_t)b9c > 0)
            roll6 = true;
    }
    if (roll6) {
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 6);
        if (!call_00B0_0048(m, c, 0x1F92))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    uint8_t b98 = rd8(m, c->es, (uint16_t)(c->di + 0x98));
    cmp8(c, b98, 0);
    if ((int8_t)b98 > 0) {
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 8);
        if (!call_00B0_0048(m, c, 0x1FAB))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 6)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - 7), get_al(c));

    uint8_t v7 = rd8(m, c->ss, (uint16_t)(c->bp - 7));
    cmp8(c, v7, 0x12);
    if (v7 > 0x12) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        b98 = rd8(m, c->es, (uint16_t)(c->di + 0x98));
        cmp8(c, b98, 0);
        if ((int8_t)b98 > 0) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = sub16(c, c->ax, 0x12);
            c->dx = 0x000A;
            mul16(c, c->dx);
            c->dx = c->ax;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x16)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, c->dx);
            wr8(m, c->ss, (uint16_t)(c->bp - 5), get_al(c));
            uint8_t v5 = rd8(m, c->ss, (uint16_t)(c->bp - 5));
            cmp8(c, v5, 0x64);
            if (v5 > 0x64)
                wr8(m, c->ss, (uint16_t)(c->bp - 5), 0x64);
        }
        wr8(m, c->ss, (uint16_t)(c->bp - 7), 0x12);
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 5)));
    c->di = (uint16_t)(c->bp - 8);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00B0_007A(m, c, 0x201D))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
        c->di = (uint16_t)(c->bp - 0x14);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x1F35;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x2036))
            return false;
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 1);
        if (!call_00BA_16EC(m, c, 0x2041))
            return false;
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    if (!call_near_07D6(m, c, 0x2052))
        return false;
    push16(m, c, c->ax);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 8)));
    push_byte_arg(m, c, 1);
    return call_00B0_0052(m, c, 0x205F);
}

static void ovl_0086_1f41(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x14);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_strength_spell_application, 0x1F41u, ovl_0086_1f41)
