/* OVL_0038_1E77, GAME.OVR unit 38h [1E77h,2002h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(0068, 0048)
DOS16_CALL_FAR(03DB, 0039)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 19DE)
DOS16_CALL_FAR(00BA, 1A29)
DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_FAR(00B0, 0084)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(00B0, 0025)

static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0108));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ds, 0x6826, c->ax);
    wr16(m, c->ds, 0x6828, c->dx);

    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    if (!call_03E0_005C(m, c, 0x1EA1))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 7), get_al(c));

    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    if (!call_03E0_0061(m, c, 0x1EB1))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 8), get_al(c));

    push_frame_pointer(m, c, 0x0C);
    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    if (!call_0068_0048(m, c, 0x1EC7))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    push_frame_pointer(m, c, 0x0C);
    if (!call_03E0_005C(m, c, 0x1ED9))
        return false;
    push16(m, c, c->ax);
    push_frame_pointer(m, c, 0x0C);
    if (!call_03E0_0061(m, c, 0x1EE5))
        return false;
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 7);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 8);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 2);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push16(m, c, rd16(m, c->ds, 0x6718));
    push16(m, c, rd16(m, c->ds, 0x6716));
    if (!call_03DB_0039(m, c, 0x1F02))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    push_frame_pointer(m, c, 0x0C);
    c->di = (uint16_t)(c->bp - 0x11);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x1E63;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1F1E))
        return false;
    push_al(m, c, 0x0A);
    push_al(m, c, 0);
    if (!call_00BA_16EC(m, c, 0x1F29))
        return false;
    push_al(m, c, 0x12);
    if (!call_00BA_19DE(m, c, 0x1F31))
        return false;

    push_frame_pointer(m, c, 0x0C);
    if (!call_03E0_005C(m, c, 0x1F3C))
        return false;
    push16(m, c, c->ax);
    push_frame_pointer(m, c, 0x0C);
    if (!call_03E0_0061(m, c, 0x1F48))
        return false;
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    if (!call_03E0_005C(m, c, 0x1F56))
        return false;
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    if (!call_03E0_0061(m, c, 0x1F64))
        return false;
    push16(m, c, c->ax);
    push_al(m, c, 4);
    push_al(m, c, 0x2D);
    if (!call_00BA_1A29(m, c, 0x1F70))
        return false;

    wr8(m, c->ds, 0x681B, 0x0A);
    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    push_al(m, c, 0x0B);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x010E)));
    cbw(c);
    set_cl(c, 7);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->ax = add16(c, c->ax, 0x0C);
    push16(m, c, c->ax);

    push_al(m, c, 1);
    push_al(m, c, 1);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0108));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0C)));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0A)));
    push_al(m, c, 4);
    push_al(m, c, 0xFE);
    if (!call_00B0_0043(m, c, 0x1FB5))
        return false;
    push16(m, c, c->ax);

    c->di = (uint16_t)(c->bp - 0x13);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x1E6C;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1FC5))
        return false;
    if (!call_00B0_0084(m, c, 0x1FCA))
        return false;

    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    push_al(m, c, 0x0B);
    c->di = (uint16_t)(c->bp - 6);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x1FDF))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    push_al(m, c, 0x0B);
    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
    push_al(m, c, 0);
    return call_00B0_0025(m, c, 0x1FFC);
}

static void ovl_0038_1e77(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x14);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_ovl_0038_1e77, 0x1E77u, ovl_0038_1e77)
