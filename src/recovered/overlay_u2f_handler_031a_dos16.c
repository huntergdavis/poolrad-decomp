/* OVL_002F_031A, GAME.OVR unit 2Fh [031Ah,05F9h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0096, 0039)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_NEAR(0666)
DOS16_CALL_NEAR(09DF)
DOS16_CALL_FAR(0085, 0039)
DOS16_CALL_FAR(0068, 003E)
DOS16_CALL_FAR(00BA, 2B88)
DOS16_CALL_FAR(0068, 0075)
DOS16_CALL_FAR(0085, 003E)
DOS16_CALL_FAR(0068, 006B)
DOS16_CALL_FAR(0068, 004D)
DOS16_CALL_NEAR(122B)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_FAR(0899, 0104)
DOS16_CALL_FAR(0A40, 029C)
DOS16_CALL_FAR(0038, 0025)
DOS16_CALL_NEAR(0E45)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0068, 0098)
DOS16_CALL_FAR(03E0, 007F)
DOS16_CALL_FAR(00BA, 09E3)

/* Positive offsets in this routine's stack frame. */
enum { ARG_PTR = 0x06 };

/* Data-segment and code-segment addresses. */
enum {
    DS_PTR_5D96  = 0x5D96,
    DS_BYTE_6E30 = 0x6E30,
    CS_STR_02F5  = 0x02F5,
    CS_STR_02FE  = 0x02FE,
    CS_STR_0308  = 0x0308,
    FRAME_SZ     = 0x20
};

/* Push a far pointer stored at seg:off (segment word first, then offset word). */
static void push_far_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

/* Push the address of local variable ss:(bp - disp). */
static void push_local_addr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Copy a CS text string into local buffer ss:(bp - disp) and pass it to 00BA:1693. */
static bool show_cs_text(machine *m, cpu *c, uint16_t disp, uint16_t cs_off,
                         uint16_t ret_copy, uint16_t ret_show)
{
    push_local_addr(m, c, disp);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_copy))
        return false;
    return call_00BA_1693(m, c, ret_show);
}

/* Handle 'V' (call_0085_0039) or 'U' (call_0085_003E), then 0068:003E and optionally 00BA:2B88. */
static bool handle_v_or_u(machine *m, cpu *c, bool is_u)
{
    push_local_addr(m, c, 2);
    if (is_u) {
        if (!call_0085_003E(m, c, 0x040A))
            return false;
    } else {
        if (!call_0085_0039(m, c, 0x03BE))
            return false;
    }

    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    if (!call_0068_003E(m, c, is_u ? 0x0415 : 0x03C9))
        return false;

    uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    cmp8(c, done, 0);
    if (done == 0)
        return call_00BA_2B88(m, c, is_u ? 0x0420 : 0x03D4);
    return true;
}

/* Handle '2': toggle byte at DS:6E30 and show CS:02F5 (non-zero) or CS:02FE (zero). */
static bool handle_key_2(machine *m, cpu *c)
{
    uint8_t old = rd8(m, c->ds, DS_BYTE_6E30);
    cmp8(c, old, 0);
    set_al(c, 0);
    if (old == 0)
        c->ax = inc16(c, c->ax);
    wr8(m, c->ds, DS_BYTE_6E30, get_al(c));

    uint8_t cur = rd8(m, c->ds, DS_BYTE_6E30);
    cmp8(c, cur, 0);
    if (cur != 0)
        return show_cs_text(m, c, 0x17, CS_STR_02F5, 0x04CA, 0x04CF);
    return show_cs_text(m, c, 0x18, CS_STR_02FE, 0x04E0, 0x04E5);
}

/* Handle ' ': walk DS:5D96 list via offset 0x104, zeroing byte at 0x10F when byte at 0x84 < 0x80. */
static void handle_space(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_PTR_5D96);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_5D96 + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 6));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
        if (c->ax == 0)
            break;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 6));
        uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 0x84));
        cmp8(c, b, 0x80);
        if (b < 0x80) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 6));
            wr8(m, c->es, (uint16_t)(c->di + 0x10F), 0);
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 6));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - 6), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 4), c->dx);
    }
}

/* Handle 0x10: set byte 3 of sub-pointer 0x108 to 0x14, call near 122B along DS:5D96 list, then finish. */
static bool handle_ctrl_p(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 3), 0x14);

    c->ax = rd16(m, c->ds, DS_PTR_5D96);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_5D96 + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 6));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
        if (c->ax == 0)
            break;

        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp - 6));
        if (!call_near_122B(m, c, 0x055D))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 6));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - 6), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 4), c->dx);
    }

    if (!call_03C5_002F(m, c, 0x0577))
        return false;
    c->ax = 0x00C8;
    push16(m, c, c->ax);
    if (!call_0A40_029C(m, c, 0x0580))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);
    return true;
}

/* Dispatch one command byte read into [bp - 1]. */
static bool dispatch_cmd(machine *m, cpu *c, uint8_t cmd)
{
    cmp8(c, cmd, 0x4D);
    if (cmd == 0x4D) {
        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        push_local_addr(m, c, 2);
        return call_near_09DF(m, c, 0x03AD);
    }
    cmp8(c, cmd, 0x56);
    if (cmd == 0x56)
        return handle_v_or_u(m, c, false);

    cmp8(c, cmd, 0x41);
    if (cmd == 0x41) {
        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        push_al(m, c, 0xFF);
        push_al(m, c, 1);
        push_al(m, c, 0);
        push_local_addr(m, c, 2);
        push_local_addr(m, c, 0x0D);
        return call_0068_0075(m, c, 0x03F9);
    }
    cmp8(c, cmd, 0x55);
    if (cmd == 0x55)
        return handle_v_or_u(m, c, true);

    cmp8(c, cmd, 0x43);
    if (cmd == 0x43) {
        push_al(m, c, 0);
        push_al(m, c, 0);
        push_local_addr(m, c, 2);
        return call_0068_006B(m, c, 0x0437);
    }
    cmp8(c, cmd, 0x54);
    if (cmd == 0x54) {
        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        if (!call_0068_004D(m, c, 0x0449))
            return false;
        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        if (!call_00BA_2637(m, c, 0x0454))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
        return true;
    }
    cmp8(c, cmd, 0x51);
    if (cmd == 0x51) {
        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        if (!call_near_122B(m, c, 0x0468))
            return false;
        if (!call_03C5_002F(m, c, 0x046D))
            return false;
        if (!call_0899_0104(m, c, 0x0472))
            return false;
        c->ax = 0x00C8;
        push16(m, c, c->ax);
        if (!call_0A40_029C(m, c, 0x047B))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);
        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        return call_0038_0025(m, c, 0x048A);
    }
    cmp8(c, cmd, 0x44);
    if (cmd == 0x44) {
        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        push_local_addr(m, c, 2);
        return call_near_0E45(m, c, 0x04A0);
    }
    cmp8(c, cmd, 0x32);
    if (cmd == 0x32)
        return handle_key_2(m, c);

    cmp8(c, cmd, 0x20);
    if (cmd == 0x20) {
        handle_space(m, c);
        return true;
    }
    cmp8(c, cmd, 0x10);
    if (cmd == 0x10)
        return handle_ctrl_p(m, c);

    cmp8(c, cmd, 0x2D);
    if (cmd == 0x2D) {
        if (!call_0068_0098(m, c, 0x058F))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            push_al(m, c, 3);
            push_al(m, c, 0);
            if (!call_03E0_007F(m, c, 0x05A4))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);
            return true;
        }
        return show_cs_text(m, c, 0x20, CS_STR_0308, 0x05B9, 0x05BE);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    uint8_t active = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, active, 0);
    if (active == 0) {
        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        if (!call_00BA_2637(m, c, 0x05F0))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
        return true;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t count = rd8(m, c->es, c->di);
    cmp8(c, count, 0);
    if (count > 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        set_al(c, rd8(m, c->es, c->di));
        wr8(m, c->ss, (uint16_t)(c->bp - 0x0E), get_al(c));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, c->di, 0);

        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0E)));
        push_al(m, c, 0);
        push_al(m, c, 1);
        push_local_addr(m, c, 2);
        if (!call_0096_0039(m, c, 0x036A))
            return false;

        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        if (!call_00BA_2637(m, c, 0x0375))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
        return true;
    }

    wr8(m, c->ss, (uint16_t)(c->bp - 2), 0);
    for (;;) {
        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - 2));
        cmp8(c, done, 0);
        if (done != 0)
            break;

        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        push_local_addr(m, c, 1);
        if (!call_near_0666(m, c, 0x0397))
            return false;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
        if (!dispatch_cmd(m, c, get_al(c)))
            return false;

        done = rd8(m, c->ss, (uint16_t)(c->bp - 2));
        cmp8(c, done, 0);
        if (done == 0) {
            push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            push_al(m, c, 2);
            push_al(m, c, 1);
            if (!call_03E0_007F(m, c, 0x05D5))
                return false;
            push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            if (!call_00BA_09E3(m, c, 0x05E0))
                return false;
        }
    }
    return true;
}

static void ovl_002f_031a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_002f_031a, 0x031Au, ovl_002f_031a)
