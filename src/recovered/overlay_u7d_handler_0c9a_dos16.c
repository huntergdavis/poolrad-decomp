/* OVL_007D_0C9A, GAME.OVR unit 7Dh [0C9Ah,0E60h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0709, 0DD3)
DOS16_CALL_NEAR(05F0)
DOS16_CALL_NEAR(0721)
DOS16_CALL_FAR(0A40, 02FD)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_NEAR(047A)
DOS16_CALL_NEAR(03D5)
DOS16_CALL_NEAR(0871)
DOS16_CALL_NEAR(0B0A)
DOS16_CALL_NEAR(0BB2)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0709, 0DBE)

/* MOV AL, value; PUSH AX (preserves AH). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool has_positive_global_word(machine *m, cpu *c)
{
    uint16_t w;
    w = rd16(m, c->ds, 0x6DCA);
    cmp16(c, w, 0);
    if (w > 0)
        return true;
    w = rd16(m, c->ds, 0x6DC8);
    cmp16(c, w, 0);
    if (w > 0)
        return true;
    w = rd16(m, c->ds, 0x6DC6);
    cmp16(c, w, 0);
    if (w > 0)
        return true;
    w = rd16(m, c->ds, 0x6DC4);
    cmp16(c, w, 0);
    return w > 0;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, 0x30);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x01), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0F), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0B), 1);

    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x05), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x03), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x05));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x03)));
        if (c->ax == 0)
            break;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0B)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        wr8(m, c->ds, (uint16_t)(c->di + 0x6DCF), 0);
        wr8(m, c->ss, (uint16_t)(c->bp - 0x0B),
            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0B))));

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x05));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0106));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x05), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 0x03), c->dx);
    }

    c->di = 0x471E;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x0048;
    push16(m, c, c->ax);
    push_al(m, c, 1);
    if (!call_0AF8_16A8(m, c, 0x0CF6))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 0x0C), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0D), 0);

    push_al(m, c, 1);
    push_al(m, c, 0x11);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    if (!call_0709_0DD3(m, c, 0x0D0F))
        return false;

    push_al(m, c, 0);
    if (!call_near_05F0(m, c, 0x0D16))
        return false;

    wr8(m, c->ds, 0x6DDA, 1);
    if (!call_near_0721(m, c, 0x0D1F))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    bool nz = !flag_z(c);
    set_al(c, 0);
    if (!nz)
        c->ax = inc16(c, c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0E), get_al(c));

    for (;;) {
        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - 0x0E));
        cmp8(c, done, 0);
        if (done != 0)
            break;
        if (!has_positive_global_word(m, c))
            break;

        if (!call_0A40_02FD(m, c, 0x0D56))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push_al(m, c, 0);
            if (!call_near_05F0(m, c, 0x0D61))
                return false;

            c->di = (uint16_t)(c->bp - 0x1E);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x0C6A;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x0D70))
                return false;

            push_al(m, c, 0x0D);
            push_al(m, c, 0x0A);
            push_al(m, c, 0x0F);
            if (!call_03C5_0039(m, c, 0x0D7E))
                return false;

            cmp8(c, get_al(c), 0x59);
            if (get_al(c) == 0x59) {
                wr8(m, c->ss, (uint16_t)(c->bp - 0x0E), 1);
            } else {
                if (!call_03C5_002F(m, c, 0x0D8D))
                    return false;
            }
        }

        done = rd8(m, c->ss, (uint16_t)(c->bp - 0x0E));
        cmp8(c, done, 0);
        if (done != 0)
            continue;

        push_al(m, c, 5);
        push_al(m, c, 1);
        if (!call_near_047A(m, c, 0x0DA0))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp - 0x0D),
            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0D))));
        uint8_t step = rd8(m, c->ss, (uint16_t)(c->bp - 0x0D));
        cmp8(c, step, 5);
        if (step >= 5) {
            push_al(m, c, 0);
            if (!call_near_05F0(m, c, 0x0DB0))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - 0x0D), 0);
        }

        push_al(m, c, 5);
        push_al(m, c, 1);
        if (!call_near_03D5(m, c, 0x0DBE))
            return false;
        if (!call_near_0871(m, c, 0x0DC2))
            return false;
        if (!call_near_0B0A(m, c, 0x0DC6))
            return false;

        c->di = (uint16_t)(c->bp - 0x0C);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_near_0BB2(m, c, 0x0DCF))
            return false;

        c->di = les(m, c, c->ds, 0x49D6);
        uint16_t thresh = rd16(m, c->es, (uint16_t)(c->di + 0x05A4));
        cmp16(c, thresh, 0);
        if (thresh == 0)
            continue;

        wr16(m, c->ds, 0x49FB, inc16(c, rd16(m, c->ds, 0x49FB)));
        c->ax = rd16(m, c->ds, 0x49FB);
        c->di = les(m, c, c->ds, 0x49D6);
        thresh = rd16(m, c->es, (uint16_t)(c->di + 0x05A4));
        cmp16(c, c->ax, thresh);
        if (c->ax < thresh)
            continue;

        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ds, 0x49FB, c->ax);
        push_al(m, c, 1);
        push_al(m, c, 0x64);
        if (!call_00B0_0048(m, c, 0x0DFD))
            return false;

        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ds, 0x49D6);
        uint16_t limit = rd16(m, c->es, (uint16_t)(c->di + 0x05A6));
        cmp16(c, c->ax, limit);
        if (c->ax > limit)
            continue;

        if (!call_00BA_17E3(m, c, 0x0E0F))
            return false;
        push_al(m, c, 0);
        if (!call_near_05F0(m, c, 0x0E16))
            return false;

        push_al(m, c, 1);
        push_al(m, c, 0x13);
        push_al(m, c, 0x0F);
        c->di = (uint16_t)(c->bp - 0x30);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0C79;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0E2E))
            return false;
        if (!call_0709_0626(m, c, 0x0E33))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp - 0x0E), 1);
        wr8(m, c->ss, (uint16_t)(c->bp - 0x01), 1);
        if (!call_0709_0DBE(m, c, 0x0E40))
            return false;
    }

    push_al(m, c, 1);
    push_al(m, c, 0x11);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    if (!call_0709_0DD3(m, c, 0x0E54))
        return false;

    wr8(m, c->ds, 0x6DDA, 0);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x01)));
    return true;
}

static void ovl_007d_0c9a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_007d_0c9a, 0x0C9Au, ovl_007d_0c9a)
