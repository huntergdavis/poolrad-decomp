/* OVL_001C_0F08, GAME.OVR unit 1Ch [0F08h,1085h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(03C5, 003E)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(002B, 0066)
DOS16_CALL_FAR(002B, 0052)
DOS16_CALL_FAR(03C5, 0043)
DOS16_CALL_FAR(0709, 0DD3)

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, PR_IS_MESSAGE_AREA_CLEARED, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x010F), 1);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x010C), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);

    push_byte_arg(m, c, 3);
    if (!call_002B_002A(m, c, 0x0F2A))
        return false;

    push_byte_arg(m, c, rd8(m, c->ds, 0x7086));
    push_byte_arg(m, c, rd8(m, c->ds, 0x7046));
    if (!call_002B_004D(m, c, 0x0F37))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0111), c->ax);

    c->di = 0x70C8;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x0102);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0xFF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0F4F))
        return false;

    push_byte_arg(m, c, 3);
    if (!call_002B_0025(m, c, 0x0F57))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    wr16(m, c->ds, 0x49ED, dec16(c, rd16(m, c->ds, 0x49ED)));

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    if (!call_002B_002A(m, c, 0x0F67))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x0106);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_003E(m, c, 0x0F78))
        return false;

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x0106));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 0x0104));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x010A), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0108), c->dx);

    wr8(m, c->ds, 0x5E24, 1);
    wr8(m, c->ds, 0x5E25, 0x11);

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x11);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 1);
    c->di = (uint16_t)(c->bp - 0x0102);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0709_0768(m, c, 0x0FAF))
        return false;

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x0106));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x0104)));
        if (c->ax == 0)
            break;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_cl(c, 8);
        c->di = shl16(c, c->di, get_cl(c));
        c->di = add16(c, c->di, 0x6FC8);
        push16(m, c, c->ds);
        push16(m, c, c->di);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0106));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x0FD9))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0106));
        wr8(m, c->es, (uint16_t)(c->di + 0x29), 0);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0106));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x0106), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 0x0104), c->dx);

        wr8(m, c->ss, (uint16_t)(c->bp - 2), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2))));
    }

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x010A));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 0x0108));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0106), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0104), c->dx);

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x010E), c->ax);

    c->di = (uint16_t)(c->bp - 0x010C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x010C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 1);

    set_al(c, rd8(m, c->ds, 0x5E25));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);

    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0104)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0106)));
    push_byte_arg(m, c, 0);

    c->di = (uint16_t)(c->bp - 0x010F);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x010E);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x0106);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_002B_0066(m, c, 0x1058))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0111)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x010E)));
    if (!call_002B_0052(m, c, 0x1065))
        return false;

    c->di = (uint16_t)(c->bp - 0x0106);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_0043(m, c, 0x1070))
        return false;

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x11);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    return call_0709_0DD3(m, c, 0x1081);
}

static void ovl_001c_0f08(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0112);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_run_vertical_menu_and_store_result, 0x0F08u, ovl_001c_0f08)
