/* OVL_001E_0401, GAME.OVR unit 1Eh [0401h,04F8h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(00BF)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00B0, 0089)

enum {
    ARG_TIER = 0x06
};

static bool ask_and_grant(machine *m, cpu *c, uint16_t loc_str, uint16_t src_cs_off,
                          uint16_t cost, uint8_t dice, uint8_t bonus,
                          uint16_t r_copy, uint16_t r_ask, uint16_t r_roll, uint16_t r_grant)
{
    uint16_t loc_amount = (uint16_t)(c->bp - 1);
    uint16_t loc_ans = (uint16_t)(c->bp - 2);
    uint16_t loc_res = (uint16_t)(c->bp - 3);

    c->di = loc_str;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = src_cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, r_copy))
        return false;

    c->ax = cost;
    push16(m, c, c->ax);
    if (!call_near_00BF(m, c, r_ask))
        return false;

    wr8(m, c->ss, loc_ans, get_al(c));
    uint8_t answer = rd8(m, c->ss, loc_ans);
    cmp8(c, answer, 0x59); /* 'Y' */
    if (answer != 0x59)
        return true;

    push_byte_arg(m, c, dice);
    push_byte_arg(m, c, 8);
    if (!call_00B0_0048(m, c, r_roll))
        return false;

    if (bonus == 1) {
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = inc16(c, c->ax);
    } else if (bonus != 0) {
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, bonus);
    }
    wr8(m, c->ss, loc_amount, get_al(c));

    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    push_byte_arg(m, c, rd8(m, c->ss, loc_amount));
    push_byte_arg(m, c, 0);
    if (!call_00B0_0089(m, c, r_grant))
        return false;

    wr8(m, c->ss, loc_res, get_al(c));
    return true;
}

static bool body(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_TIER)));
    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1) /* 040C: jne 0456 */
        return ask_and_grant(m, c, (uint16_t)(c->bp - 0x15), 0x03C6,
                             0x0064, 1, 0, 0x041D, 0x0425, 0x0439, 0x0450);

    cmp8(c, get_al(c), 2);
    if (get_al(c) == 2) /* 0458: jne 04A4 */
        return ask_and_grant(m, c, (uint16_t)(c->bp - 0x17), 0x03D8,
                             0x015E, 2, 1, 0x0469, 0x0471, 0x0485, 0x049F);

    cmp8(c, get_al(c), 3);
    if (get_al(c) == 3) /* 04A6: jne 04F2 */
        return ask_and_grant(m, c, (uint16_t)(c->bp - 0x18), 0x03EC,
                             0x0258, 3, 3, 0x04B7, 0x04BF, 0x04D3, 0x04EF);

    return true;
}

static void ovl_001e_0401(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x18);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_offer_tiered_wound_treatment_and_dispatch_rolled_amount, 0x0401u, ovl_001e_0401)
