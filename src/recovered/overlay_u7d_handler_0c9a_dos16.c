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

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_RESULT = 0x01,
    LOC_NODE_OFF = 0x05,
    LOC_NODE_SEG = 0x03,
    LOC_IDX = 0x0B,
    LOC_BUF_C = 0x0C,
    LOC_TICK = 0x0D,
    LOC_DONE = 0x0E,
    LOC_FLAG_F = 0x0F,
    LOC_STR_1E = 0x1E,
    LOC_STR_30 = 0x30
};

static uint16_t frame_off(cpu *c, uint16_t neg)
{
    return (uint16_t)(c->bp - neg);
}

static void push_al(machine *m, cpu *c, uint8_t val)
{
    set_al(c, val);
    push16(m, c, c->ax);
}

static void push_ss_local(machine *m, cpu *c, uint16_t neg)
{
    c->di = frame_off(c, neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static bool call_0dd3(machine *m, cpu *c, uint16_t ret_ip)
{
    push_al(m, c, 1);
    push_al(m, c, 0x11);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    return call_0709_0DD3(m, c, ret_ip);
}

static bool init_loop_state(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_off(c, LOC_RESULT), 0);
    wr8(m, c->ss, frame_off(c, LOC_FLAG_F), 0);
    wr8(m, c->ss, frame_off(c, LOC_IDX), 1);

    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        if (c->ax == 0)
            break;

        set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
        set_ah(c, 0);
        c->di = c->ax;
        wr8(m, c->ds, (uint16_t)(c->di + 0x6DCF), 0);
        wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, rd8(m, c->ss, frame_off(c, LOC_IDX))));

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0106));
        wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    }

    c->di = 0x471E;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x0048;
    push16(m, c, c->ax);
    push_al(m, c, 1);
    if (!call_0AF8_16A8(m, c, 0x0CF6))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_BUF_C), 0);
    wr8(m, c->ss, frame_off(c, LOC_TICK), 0);
    if (!call_0dd3(m, c, 0x0D0F))
        return false;

    push_al(m, c, 0);
    if (!call_near_05F0(m, c, 0x0D16))
        return false;

    wr8(m, c->ds, 0x6DDA, 1);
    if (!call_near_0721(m, c, 0x0D1F))
        return false;

    uint8_t result = get_al(c);
    set_al(c, or8(c, result, result));
    set_al(c, 0);
    if (result == 0)
        c->ax = inc16(c, c->ax);
    wr8(m, c->ss, frame_off(c, LOC_DONE), get_al(c));
    return true;
}

static bool any_counter_nonzero(machine *m, cpu *c)
{
    static const uint16_t addrs[4] = { 0x6DCA, 0x6DC8, 0x6DC6, 0x6DC4 };
    for (int i = 0; i < 4; i++) {
        uint16_t v = rd16(m, c->ds, addrs[i]);
        cmp16(c, v, 0);
        if (v > 0)
            return true;
    }
    return false;
}

static bool run_tick(machine *m, cpu *c)
{
    if (!any_counter_nonzero(m, c))
        return true;

    if (!call_0A40_02FD(m, c, 0x0D56))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_al(m, c, 0);
        if (!call_near_05F0(m, c, 0x0D61))
            return false;
        push_ss_local(m, c, LOC_STR_1E);
        push_cs_off(m, c, 0x0C6A);
        if (!call_0AF8_0B0B(m, c, 0x0D70))
            return false;
        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        if (!call_03C5_0039(m, c, 0x0D7E))
            return false;
        cmp8(c, get_al(c), 'Y');
        if (get_al(c) == 'Y') {
            wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
        } else {
            if (!call_03C5_002F(m, c, 0x0D8D))
                return false;
        }
    }

    uint8_t done = rd8(m, c->ss, frame_off(c, LOC_DONE));
    cmp8(c, done, 0);
    if (done != 0)
        return true;

    push_al(m, c, 5);
    push_al(m, c, 1);
    if (!call_near_047A(m, c, 0x0DA0))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_TICK), inc8(c, rd8(m, c->ss, frame_off(c, LOC_TICK))));
    uint8_t tick = rd8(m, c->ss, frame_off(c, LOC_TICK));
    cmp8(c, tick, 5);
    if (tick >= 5) {
        push_al(m, c, 0);
        if (!call_near_05F0(m, c, 0x0DB0))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_TICK), 0);
    }

    push_al(m, c, 5);
    push_al(m, c, 1);
    if (!call_near_03D5(m, c, 0x0DBE))
        return false;
    if (!call_near_0871(m, c, 0x0DC2))
        return false;
    if (!call_near_0B0A(m, c, 0x0DC6))
        return false;
    push_ss_local(m, c, LOC_BUF_C);
    if (!call_near_0BB2(m, c, 0x0DCF))
        return false;

    c->di = les(m, c, c->ds, 0x49D6);
    uint16_t lim = rd16(m, c->es, (uint16_t)(c->di + 0x05A4));
    cmp16(c, lim, 0);
    if (lim == 0)
        return true;

    wr16(m, c->ds, 0x49FB, inc16(c, rd16(m, c->ds, 0x49FB)));
    c->ax = rd16(m, c->ds, 0x49FB);
    c->di = les(m, c, c->ds, 0x49D6);
    lim = rd16(m, c->es, (uint16_t)(c->di + 0x05A4));
    cmp16(c, c->ax, lim);
    if (c->ax < lim)
        return true;

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x49FB, c->ax);
    push_al(m, c, 1);
    push_al(m, c, 0x64);
    if (!call_00B0_0048(m, c, 0x0DFD))
        return false;

    set_ah(c, 0);
    c->di = les(m, c, c->ds, 0x49D6);
    uint16_t thresh = rd16(m, c->es, (uint16_t)(c->di + 0x05A6));
    cmp16(c, c->ax, thresh);
    if (c->ax > thresh)
        return true;

    if (!call_00BA_17E3(m, c, 0x0E0F))
        return false;
    push_al(m, c, 0);
    if (!call_near_05F0(m, c, 0x0E16))
        return false;
    push_al(m, c, 1);
    push_al(m, c, 0x13);
    push_al(m, c, 0x0F);
    push_ss_local(m, c, LOC_STR_30);
    push_cs_off(m, c, 0x0C79);
    if (!call_0AF8_0B0B(m, c, 0x0E2E))
        return false;
    if (!call_0709_0626(m, c, 0x0E33))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
    wr8(m, c->ss, frame_off(c, LOC_RESULT), 1);
    return call_0709_0DBE(m, c, 0x0E40);
}

static bool body(machine *m, cpu *c)
{
    if (!init_loop_state(m, c))
        return false;

    for (;;) {
        uint8_t done = rd8(m, c->ss, frame_off(c, LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
        if (!any_counter_nonzero(m, c))
            break;
        if (!run_tick(m, c))
            return false;
    }

    if (!call_0dd3(m, c, 0x0E54))
        return false;
    wr8(m, c->ds, 0x6DDA, 0);
    set_al(c, rd8(m, c->ss, frame_off(c, LOC_RESULT)));
    return true;
}

static void ovl_007d_0c9a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x30);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_007d_0c9a, 0x0C9Au, ovl_007d_0c9a)
