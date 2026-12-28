/* OVL_0086_28BC, GAME.OVR unit 86h [28BCh,295Bh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 003E)
DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_FAR(00B0, 007F)
DOS16_CALL_FAR(00BA, 19DE)

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    wr8(m, c->es, c->di, 0);

    /* Args for call_03E0_003E: [bp+10h], [bp+0Eh], ss:[bp-5], ss:[bp-6]. */
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x10)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    c->di = (uint16_t)(c->bp - 5);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 6);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03E0_003E(m, c, 0x28E0))
        return false;

    uint8_t v6 = rd8(m, c->ss, (uint16_t)(c->bp - 6));
    cmp8(c, v6, 0);
    if (v6 > 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 6)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
        uint8_t b = rd8(m, c->ds, (uint16_t)(c->di + 0x2744));
        cmp8(c, b, 0xFF);
        if (b == 0xFF) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
            wr8(m, c->es, c->di, 1);
        }
    }

    uint8_t v5 = rd8(m, c->ss, (uint16_t)(c->bp - 5));
    cmp8(c, v5, 0);
    if (v5 > 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
        c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x65B9));
        c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x65BB));
        wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);
        wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, 0x0C);

        /* Args for call_00B0_007F (outer) and call_00B0_0043 (inner). */
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0C)));
        push_byte_arg(m, c, 2);
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));
        push_byte_arg(m, c, 0);
        if (!call_00B0_0043(m, c, 0x2942))
            return false;

        push16(m, c, c->ax);
        if (!call_00B0_007F(m, c, 0x2948))
            return false;

        push_byte_arg(m, c, 0x13);
        if (!call_00BA_19DE(m, c, 0x2950))
            return false;

        wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, 0);
    }

    return true;
}

static void ovl_0086_28bc(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0C);
}

DOS16_HANDLER(pr_apply_square_damage_after_save_and_flag_cell, 0x28BCu, ovl_0086_28bc)
