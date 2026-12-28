/* OVL_0020_0B14, GAME.OVR unit 20h [0B14h,0C06h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(00BA, 0442)
DOS16_CALL_FAR(03C5, 0034)

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 0x18), 1);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0x0F);
    c->di = (uint16_t)(c->bp - 0x21);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x0B02;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0B3F))
        return false;
    if (!call_03F1_02E8(m, c, 0x0B44))
        return false;

    c->ax = rd16(m, c->ds, 0x6810);
    c->dx = rd16(m, c->ds, 0x6812);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x1C), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x1A), c->dx);
    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x1C));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x1A)));
        if (c->ax == 0)
            break;
        c->ax = xor16(c, c->ax, c->ax);
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x1A)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x1C)));
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        if (!call_00BA_0442(m, c, 0x0B76))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x1C));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x1C), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 0x1A), c->dx);
    }

    c->ax = rd16(m, c->ds, 0x6810);
    c->dx = rd16(m, c->ds, 0x6812);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);

    c->di = (uint16_t)(c->bp - 0x24);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x0B07;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0BA5))
        return false;

    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x0B0F;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0BB4))
        return false;

    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 4);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    push_byte_arg(m, c, 1);
    c->di = (uint16_t)(c->bp - 0x18);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
    push16(m, c, c->es);
    push16(m, c, c->di);
    if (!call_03C5_0034(m, c, 0x0BE6))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x12));
    wr8(m, c->es, c->di, get_al(c));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
    c->ax = rd16(m, c->es, c->di);
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 2));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0E));
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);
    return true;
}

static void ovl_0020_0b14(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x2A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x10);
}

DOS16_HANDLER(pr_show_loot_picker_and_write_selection, 0x0B14u, ovl_0020_0b14)
