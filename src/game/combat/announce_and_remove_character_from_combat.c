/* OVL_009E_0F06, GAME.OVR unit 9Eh [0F06h,0FD2h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03E0, 006B)
DOS16_CALL_FAR(03E0, 007F)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(03E0, 0043)
DOS16_CALL_FAR(0464, 1B52)
DOS16_CALL_FAR(03E0, 0039)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_NEAR(100A)

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0F1F))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    uint8_t flag = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, flag, 0);
    if (flag == 0)
        return true;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    if (!call_03E0_006B(m, c, 0x0F38))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x2A), get_al(c));

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    push_byte_arg(m, c, 3);
    push_byte_arg(m, c, 0);
    if (!call_03E0_007F(m, c, 0x0F4C))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x0F62))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x10D), 0);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x10C), get_al(c));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    uint8_t state = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
    cmp8(c, state, 3);
    if (state != 3) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
        wr8(m, c->es, (uint16_t)(c->di + 0x11B), 0);
    }

    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A)));
    if (!call_03E0_0043(m, c, 0x0F99))
        return false;
    if (!call_0464_1B52(m, c, 0x0F9E))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    wr8(m, c->ds, (uint16_t)(c->di + 0x5F2A), 0);

    if (!call_03E0_0039(m, c, 0x0FB3))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    if (!call_00BA_2637(m, c, 0x0FBE))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
        return call_near_100A(m, c, 0x0FCC);
    }
    return true;
}

static void ovl_009e_0f06(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x2A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_announce_and_remove_character_from_combat, 0x0F06u, ovl_009e_0f06)
