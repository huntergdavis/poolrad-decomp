/* OVL_0025_1684, GAME.OVR unit 25h [1684h,1788h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(156D)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0085, 0052)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_FAR(0AF8, 0DC0)

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x14));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x2A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x169E))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x10));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x12A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x16B2))
        return false;

    c->di = (uint16_t)(c->bp - 0x12A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x153);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_156D(m, c, 0x16C2))
        return false;

    for (;;) {
        c->di = (uint16_t)(c->bp - 0x2A);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp - 0x12A);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0E)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0C)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));
        push_al(m, c, 1);
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x06)));
        c->di = (uint16_t)(c->bp - 0x156);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_03C5_002A(m, c, 0x16EB))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp - 0x155), get_al(c));
        uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp - 0x156));
        cmp8(c, flag, 0);
        if (flag != 0) {
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x155)));
            if (!call_0085_0052(m, c, 0x1700))
                return false;
            push16(m, c, rd16(m, c->ds, 0x5D94));
            push16(m, c, rd16(m, c->ds, 0x5D92));
            if (!call_00BA_0767(m, c, 0x170D))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - 0x155), 0);
        }

        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x155)));
        c->di = 0x1664;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0DC0(m, c, 0x1721))
            return false;

        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            break;

        uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - 0x155));
        cmp8(c, key, 0x0D);
        if (key == 0x0D) {
            uint8_t allow_cr = rd8(m, c->ss, (uint16_t)(c->bp + 0x08));
            cmp8(c, allow_cr, 0);
            if (allow_cr != 0)
                break;
        }
    }

    uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - 0x155));
    set_al(c, key);
    cmp8(c, key, 0x0D);
    if (key == 0x0D) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
    } else {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x154), 1);
        for (;;) {
            uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - 0x154));
            set_al(c, i);
            uint8_t len = rd8(m, c->ss, (uint16_t)(c->bp - 0x153));
            cmp8(c, i, len);
            if (i > len)
                break;
            set_al(c, i);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            uint8_t ch = rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x153));
            set_al(c, ch);
            uint8_t target = rd8(m, c->ss, (uint16_t)(c->bp - 0x155));
            cmp8(c, ch, target);
            if (ch == target)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - 0x154), inc8(c, i));
        }

        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - 0x154));
        set_al(c, i);
        uint8_t len = rd8(m, c->ss, (uint16_t)(c->bp - 0x153));
        cmp8(c, i, len);
        if (i <= len) {
            set_al(c, i);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = dec16(c, c->ax);
            wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
        } else {
            wr8(m, c->ss, (uint16_t)(c->bp - 1), 0xFF);
        }
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_0025_1684(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0156);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x12);
}

DOS16_HANDLER(pr_ovl_0025_1684, 0x1684u, ovl_0025_1684)
