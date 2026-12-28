/* OVL_0086_328A, GAME.OVR unit 86h [328Ah,3305h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 1509)

static bool body(machine *m, cpu *c)
{
    uint16_t bp_m1 = (uint16_t)(c->bp - 1);
    uint16_t bp_m2 = (uint16_t)(c->bp - 2);
    uint16_t bp_m3 = (uint16_t)(c->bp - 3);
    uint16_t bp_p8 = (uint16_t)(c->bp + 8);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
    set_al(c, and8(c, get_al(c), 0x7F));
    wr8(m, c->ss, bp_m1, get_al(c));
    wr8(m, c->ss, bp_m3, 0);

    /* Scan slots 1..3 of [bp+8]+0x3b for a masked byte matching [bp-1]. */
    wr8(m, c->ss, bp_m2, 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, bp_m2));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, bp_p8);
        c->di = add16(c, c->di, c->ax);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x3B)));
        set_al(c, and8(c, get_al(c), 0x7F));
        uint8_t target = rd8(m, c->ss, bp_m1);
        cmp8(c, get_al(c), target);
        if (get_al(c) == target) {
            set_al(c, rd8(m, c->ss, bp_m2));
            wr8(m, c->ss, bp_m3, get_al(c));
        }

        uint8_t idx = rd8(m, c->ss, bp_m2);
        cmp8(c, idx, 3);
        if (idx == 3)
            break;
        wr8(m, c->ss, bp_m2, inc8(c, idx));
    }

    uint8_t found = rd8(m, c->ss, bp_m3);
    cmp8(c, found, 0);
    if (found == 0)
        return true;

    /* Clear matched slot and decrement byte at [bp+8]+0x30. */
    set_al(c, found);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, bp_p8);
    c->di = add16(c, c->di, c->ax);
    wr8(m, c->es, (uint16_t)(c->di + 0x3B), 0);

    c->di = les(m, c, c->ss, bp_p8);
    uint16_t off30 = (uint16_t)(c->di + 0x30);
    wr8(m, c->es, off30, dec8(c, rd8(m, c->es, off30)));

    c->di = les(m, c, c->ss, bp_p8);
    uint8_t val = rd8(m, c->es, (uint16_t)(c->di + 0x30));
    cmp8(c, val, 0xD2);
    if (val >= 0xD2)
        return true;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    push16(m, c, rd16(m, c->ss, bp_p8));
    return call_00BA_1509(m, c, 0x32FF);
}

static void ovl_0086_328a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_clear_last_matching_item_spell_slot_and_decrement_byte, 0x328Au, ovl_0086_328a)
