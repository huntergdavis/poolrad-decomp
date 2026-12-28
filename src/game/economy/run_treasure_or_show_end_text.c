/* OVL_0020_1527, GAME.OVR unit 20h [1527h,1671h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(04C9)
DOS16_CALL_NEAR(11AC)
DOS16_CALL_NEAR(12E8)
DOS16_CALL_NEAR(0916)
DOS16_CALL_NEAR(0ECD)
DOS16_CALL_FAR(0AF8, 0254)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(0709, 0BF5)

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x58E), c->ax);
    wr8(m, c->ds, 0x443A, 0);
    wr8(m, c->ds, PR_GAME_MODE, 6);

    if (!call_near_04C9(m, c, 0x1546))
        return false;
    if (!call_near_11AC(m, c, 0x154A))
        return false;

    bool do_first = false;
    uint8_t b = rd8(m, c->ds, 0x49FF);
    cmp8(c, b, 0);
    if (b == 0) {
        do_first = true;
    } else {
        b = rd8(m, c->ds, 0x84D4);
        cmp8(c, b, 0);
        if (b != 0)
            do_first = true;
    }

    if (do_first) {
        if (!call_near_12E8(m, c, 0x155C))
            return false;
        push16(m, c, rd16(m, c->ds, 0x84D8));
        push16(m, c, rd16(m, c->ds, 0x84D6));
        if (!call_near_0916(m, c, 0x1568))
            return false;
        if (!call_near_0ECD(m, c, 0x156C))
            return false;

        c->ax = rd16(m, c->ds, 0x6810);
        c->dx = rd16(m, c->ds, 0x6812);
        wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);
        for (;;) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
            c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
            if (c->ax == 0)
                break;
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 2));
            wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
            wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 8)));
            c->ax = 0x003F;
            push16(m, c, c->ax);
            if (!call_0AF8_0254(m, c, 0x15AD))
                return false;
        }
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ds, 0x6810, c->ax);
        wr16(m, c->ds, 0x6812, c->ax);
    } else {
        c->di = les(m, c, c->ds, 0x49D6);
        wr16(m, c->es, (uint16_t)(c->di + 0x58E), 0x0080);

        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 0x26);
        push_byte_arg(m, c, 0x16);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0x0F);
        c->di = (uint16_t)(c->bp - 0x11);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x14CE;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x15E5))
            return false;
        if (!call_03F1_02E8(m, c, 0x15EA))
            return false;

        wr8(m, c->ds, 0x5E24, 2);
        wr8(m, c->ds, 0x5E25, 6);

        push_byte_arg(m, c, 2);
        push_byte_arg(m, c, 5);
        push_byte_arg(m, c, 0x25);
        push_byte_arg(m, c, 0x16);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 1);
        c->di = (uint16_t)(c->bp - 0x3E);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x14D7;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x1615))
            return false;
        if (!call_0709_0768(m, c, 0x161A))
            return false;

        push_byte_arg(m, c, 0x0D);
        c->di = (uint16_t)(c->bp - 0x22);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x150D;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x162C))
            return false;
        if (!call_0709_0BF5(m, c, 0x1631))
            return false;
    }

    wr8(m, c->ds, PR_IS_GLYPH_DELAY_ENABLED, 1);
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x6E0), c->ax);
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x6E2), c->ax);
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x6E4), c->ax);
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x5C6), c->ax);
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x5CC), c->ax);
    return true;
}

static void ovl_0020_1527(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x3E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_run_treasure_or_show_end_text, 0x1527u, ovl_0020_1527)
