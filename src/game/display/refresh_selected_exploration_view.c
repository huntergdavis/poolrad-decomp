/* OVL_03B4_016D, GAME.OVR unit 3B4h [016Dh,02A0h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03D5, 0034)
DOS16_CALL_NEAR(00C7)
DOS16_CALL_NEAR(00FB)
DOS16_CALL_NEAR(012F)
DOS16_CALL_FAR(03D5, 0025)
DOS16_CALL_FAR(03D5, 0039)
DOS16_CALL_FAR(03CD, 0025)
DOS16_CALL_NEAR(0000)

static bool body(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, 0x49FA));
    wr8(m, c->ss, (uint16_t)(c->bp - 3), get_al(c));

    c->di = les(m, c, c->ds, 0x49D2);
    uint16_t flag = rd16(m, c->es, (uint16_t)(c->di + 0x1CC));
    cmp16(c, flag, 0);
    if (flag != 0)
        wr8(m, c->ss, (uint16_t)(c->bp - 3), 1);

    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp - 3));
    set_al(c, mode);
    cmp8(c, mode, 1);
    if (mode == 1) {
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
        if (!call_03D5_0034(m, c, 0x01A0))
            return false;

        wr8(m, c->ds, PR_PARTY_MAP_CELL_BYTE, get_al(c));
        uint8_t tile = rd8(m, c->ds, PR_PARTY_MAP_CELL_BYTE);
        cmp8(c, tile, 0x7F);
        if (tile > 0x7F) {
            c->di = les(m, c, c->ds, 0x49D2);
            c->di = rd16(m, c->es, (uint16_t)(c->di + 0x1FC));
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x0C26)));
            wr8(m, c->ds, 0x6A60, get_al(c));
        } else {
            c->di = les(m, c, c->ds, 0x49D2);
            c->di = rd16(m, c->es, (uint16_t)(c->di + 0x1FA));
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x0C26)));
            wr8(m, c->ds, 0x6A60, get_al(c));
        }

        uint8_t flag2 = rd8(m, c->ds, 0x84E5);
        cmp8(c, flag2, 0);
        if (flag2 != 0) {
            push_byte_arg(m, c, rd8(m, c->ds, 0x6F69));
            push16(m, c, c->bp);
            if (!call_near_00C7(m, c, 0x01DC))
                return false;
            wr8(m, c->ds, 0x6A61, get_al(c));

            push_byte_arg(m, c, rd8(m, c->ds, 0x6F69));
            push16(m, c, c->bp);
            if (!call_near_00FB(m, c, 0x01E8))
                return false;
            wr8(m, c->ds, 0x6A62, get_al(c));

            push_byte_arg(m, c, rd8(m, c->ds, 0x6F68));
            push16(m, c, c->bp);
            if (!call_near_012F(m, c, 0x01F4))
                return false;
            wr8(m, c->ds, 0x6A63, get_al(c));
        }

        push_byte_arg(m, c, rd8(m, c->ds, 0x6A60));
        push_byte_arg(m, c, rd8(m, c->ds, 0x6A61));
        push_byte_arg(m, c, rd8(m, c->ds, 0x6A62));
        push_byte_arg(m, c, rd8(m, c->ds, 0x6A63));
        if (!call_03D5_0025(m, c, 0x020C))
            return false;

        c->di = les(m, c, c->ds, 0x49D2);
        uint16_t f = rd16(m, c->es, (uint16_t)(c->di + 0x1F6));
        cmp16(c, f, 0);
        if (f != 0)
            wr8(m, c->ds, 0x6AAC, 0);

        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
        return call_03D5_0039(m, c, 0x022E);
    }

    cmp8(c, mode, 2);
    if (mode < 2)
        return true;
    cmp8(c, mode, 4);
    if (mode > 4)
        return true;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3C76)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, 0x49D2);
    c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x186)));
    c->ax = dec16(c, c->ax);
    c->ax = dec16(c, c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    uint8_t x = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    cmp8(c, x, 0);
    if ((int8_t)x < 0)
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
    x = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    cmp8(c, x, 0x27);
    if ((int8_t)x > 0x27)
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 0x27);

    c->di = les(m, c, c->ds, 0x49D2);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x188));
    c->ax = dec16(c, c->ax);
    c->ax = dec16(c, c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
    uint8_t y = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    cmp8(c, y, 0);
    if ((int8_t)y < 0)
        wr8(m, c->ss, (uint16_t)(c->bp - 2), 0);
    y = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    cmp8(c, y, 0x1F);
    if ((int8_t)y > 0x1F)
        wr8(m, c->ss, (uint16_t)(c->bp - 2), 0x1F);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    cbw(c);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    cbw(c);
    push16(m, c, c->ax);
    if (!call_03CD_0025(m, c, 0x0298))
        return false;
    return call_near_0000(m, c, 0x029C);
}

static void ovl_03b4_016d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_refresh_selected_exploration_view, 0x016Du, ovl_03b4_016d)
