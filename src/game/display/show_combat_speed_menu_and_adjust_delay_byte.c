/* OVL_002F_10F6, GAME.OVR unit 2Fh [10F6h,122Bh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 002A)

static void push_ss_off(machine *m, cpu *c, uint16_t addr)
{
    c->di = addr;
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static bool append_cs_str_to_29(machine *m, cpu *c, uint16_t str_off,
                                uint16_t ret1, uint16_t ret2, uint16_t ret3)
{
    push_ss_off(m, c, (uint16_t)(c->bp - 0x0153));
    push_ss_off(m, c, (uint16_t)(c->bp - 0x29));
    if (!call_0AF8_0B0B(m, c, ret1))
        return false;
    c->di = str_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, ret2))
        return false;
    push_ss_off(m, c, (uint16_t)(c->bp - 0x29));
    c->ax = 0x28;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret3);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 0x53), 0x20);
    for (;;) {
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x53)));
        c->di = 0x10AF;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0DC0(m, c, 0x110F))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            break;

        push_ss_off(m, c, (uint16_t)(c->bp - 0x0253));
        c->di = 0x10CF;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x1124))
            return false;
        push_ss_off(m, c, (uint16_t)(c->bp - 0x0153));
        push_byte_arg(m, c, rd8(m, c->ds, 0x49E2));
        if (!call_00BA_1037(m, c, 0x1133))
            return false;
        if (!call_0AF8_0B98(m, c, 0x1138))
            return false;
        c->di = 0x10DB;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B98(m, c, 0x1142))
            return false;
        push_ss_off(m, c, (uint16_t)(c->bp - 0x52));
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x1150))
            return false;

        c->di = 0x10DF;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        push_ss_off(m, c, (uint16_t)(c->bp - 0x29));
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x1163))
            return false;

        uint8_t val = rd8(m, c->ds, 0x49E2);
        cmp8(c, val, 9);
        if (val < 9) {
            if (!append_cs_str_to_29(m, c, 0x10E1, 0x117A, 0x1184, 0x1192))
                return false;
        }
        val = rd8(m, c->ds, 0x49E2);
        cmp8(c, val, 0);
        if (val > 0) {
            if (!append_cs_str_to_29(m, c, 0x10E9, 0x11A9, 0x11B3, 0x11C1))
                return false;
        }
        if (!append_cs_str_to_29(m, c, 0x10F1, 0x11D1, 0x11DB, 0x11E9))
            return false;

        push_ss_off(m, c, (uint16_t)(c->bp - 0x52));
        push_ss_off(m, c, (uint16_t)(c->bp - 0x29));
        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0x0F);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        c->di = 0x6E31;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_03C5_002A(m, c, 0x120C))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp - 0x53), get_al(c));
        uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - 0x53));
        set_al(c, key);
        cmp8(c, key, 0x53);
        if (key == 0x53) {
            wr8(m, c->ds, 0x49E2, inc8(c, rd8(m, c->ds, 0x49E2)));
        } else {
            cmp8(c, key, 0x46);
            if (key == 0x46)
                wr8(m, c->ds, 0x49E2, dec8(c, rd8(m, c->ds, 0x49E2)));
        }
    }
    return true;
}

static void ovl_002f_10f6(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0254);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_show_combat_speed_menu_and_adjust_delay_byte, 0x10F6u, ovl_002f_10f6)
