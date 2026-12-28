/* OVL_006F_22D5, GAME.OVR unit 6Fh [22D5h,23E0h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0802, 02EB)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0802, 095D)
DOS16_CALL_NEAR(1D58)
DOS16_CALL_FAR(0899, 0000)

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x06));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x22EF))
        return false;

    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0802_02EB(m, c, 0x22F9))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0)
        return true;

    set_al(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x54);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x231A))
        return false;

    c->di = (uint16_t)(c->bp - 0x156);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x22B7;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x232A))
        return false;

    c->di = (uint16_t)(c->bp - 0x54);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x2334))
        return false;

    c->di = (uint16_t)(c->bp - 0x52);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x2342))
        return false;

    c->di = (uint16_t)(c->bp - 0x57);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x22D4;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x2351))
        return false;

    c->di = (uint16_t)(c->bp - 0x52);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    c->di = (uint16_t)(c->bp - 0x56);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_002A(m, c, 0x236F))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 0x55), get_al(c));
    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp - 0x56));
    cmp8(c, flag, 0);
    if (flag != 0)
        return true;

    uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - 0x55));
    cmp8(c, key, 0x53);
    if (key != 0x53)
        return true;

    set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x2736)));
    uint8_t x = sub8(c, rd8(m, c->ds, PR_PARTY_MAP_X), get_al(c));
    wr8(m, c->ds, PR_PARTY_MAP_X, x);
    cmp8(c, x, 0);
    if ((int8_t)x < 0)
        wr8(m, c->ds, PR_PARTY_MAP_X, 0x0F);
    x = rd8(m, c->ds, PR_PARTY_MAP_X);
    cmp8(c, x, 0x0F);
    if ((int8_t)x > 0x0F)
        wr8(m, c->ds, PR_PARTY_MAP_X, 0);

    set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x273F)));
    uint8_t y = sub8(c, rd8(m, c->ds, PR_PARTY_MAP_Y), get_al(c));
    wr8(m, c->ds, PR_PARTY_MAP_Y, y);
    cmp8(c, y, 0);
    if ((int8_t)y < 0)
        wr8(m, c->ds, PR_PARTY_MAP_Y, 0x0F);
    y = rd8(m, c->ds, PR_PARTY_MAP_Y);
    cmp8(c, y, 0x0F);
    if ((int8_t)y > 0x0F)
        wr8(m, c->ds, PR_PARTY_MAP_Y, 0);

    if (!call_0802_095D(m, c, 0x23D1))
        return false;
    if (!call_near_1D58(m, c, 0x23D5))
        return false;
    return call_0899_0000(m, c, 0x23DA);
}

static void ovl_006f_22d5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0156);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_prompt_area_transition, 0x22D5u, ovl_006f_22d5)
