/* OVL_001E_09D7, GAME.OVR unit 1Eh [09D7h,0C3Fh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03C5, 003E)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0709, 0DD3)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(03C5, 0034)
DOS16_CALL_NEAR(0249)
DOS16_CALL_NEAR(02ED)
DOS16_CALL_NEAR(0401)
DOS16_CALL_NEAR(0751)
DOS16_CALL_NEAR(0510)
DOS16_CALL_NEAR(083A)
DOS16_CALL_NEAR(0928)
DOS16_CALL_FAR(03C5, 0043)
DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(00BA, 0767)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_CUR_OFF = 0x04,
    LOC_CUR_SEG = 0x02,
    LOC_HEAD_OFF = 0x08,
    LOC_HEAD_SEG = 0x06,
    LOC_FLAG_9 = 0x09,
    LOC_IDX = 0x0A,
    LOC_SEL = 0x0C,
    LOC_DONE = 0x0D,
    LOC_STR_36 = 0x36,
    LOC_KEY = 0x37,
    LOC_STR_38 = 0x38,
    LOC_STR_42 = 0x42,
    LOC_STR_137 = 0x137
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

static bool draw_frame(machine *m, cpu *c, uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                       uint8_t a1, uint8_t a2, uint16_t r_b0b, uint16_t r_2e8)
{
    push_al(m, c, x1);
    push_al(m, c, y1);
    push_al(m, c, x2);
    push_al(m, c, y2);
    push_al(m, c, a1);
    push_al(m, c, a2);
    push_ss_local(m, c, LOC_STR_38);
    push_cs_off(m, c, 0x09B5);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    return call_03F1_02E8(m, c, r_2e8);
}

static bool clear_rect(machine *m, cpu *c, uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                       uint16_t ret_ip)
{
    push_al(m, c, x1);
    push_al(m, c, y1);
    push_al(m, c, x2);
    push_al(m, c, y2);
    return call_0709_0DD3(m, c, ret_ip);
}

static bool init_menu_list(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_off(c, LOC_DONE), 0);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, frame_off(c, LOC_CUR_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_CUR_SEG), c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, frame_off(c, LOC_HEAD_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_HEAD_SEG), c->ax);

    c->ax = 0x000A;
    push16(m, c, c->ax);
    push_ss_local(m, c, LOC_CUR_OFF);
    if (!call_03C5_003E(m, c, 0x0A00))
        return false;

    c->ax = rd16(m, c->ss, frame_off(c, LOC_CUR_OFF));
    c->dx = rd16(m, c->ss, frame_off(c, LOC_CUR_SEG));
    wr16(m, c->ss, frame_off(c, LOC_HEAD_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_HEAD_SEG), c->dx);
    wr8(m, c->ss, frame_off(c, LOC_IDX), 1);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_off(c, LOC_CUR_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_off(c, LOC_CUR_SEG)));
        if (c->ax == 0)
            break;

        set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = 0x0029;
        mul16(c, c->dx);
        c->di = add16(c, c->ax, 0x00F1);
        push16(m, c, c->ds);
        push16(m, c, c->di);
        c->di = les(m, c, c->ss, frame_off(c, LOC_CUR_OFF));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x0028;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x0A38))
            return false;

        c->di = les(m, c, c->ss, frame_off(c, LOC_CUR_OFF));
        wr8(m, c->es, (uint16_t)(c->di + 0x29), 0);
        c->di = les(m, c, c->ss, frame_off(c, LOC_CUR_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, frame_off(c, LOC_CUR_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_CUR_SEG), c->dx);
        wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, rd8(m, c->ss, frame_off(c, LOC_IDX))));
    }

    c->ax = rd16(m, c->ss, frame_off(c, LOC_HEAD_OFF));
    c->dx = rd16(m, c->ss, frame_off(c, LOC_HEAD_SEG));
    wr16(m, c->ss, frame_off(c, LOC_CUR_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_CUR_SEG), c->dx);
    return true;
}

static bool dispatch_selection(machine *m, cpu *c)
{
    uint16_t sel = rd16(m, c->ss, frame_off(c, LOC_SEL));
    c->ax = sel;
    cmp16(c, sel, 0); if (sel == 0) return call_near_0249(m, c, 0x0B8F);
    cmp16(c, sel, 1); if (sel == 1) return call_near_02ED(m, c, 0x0B9A);
    cmp16(c, sel, 2); if (sel == 2) { push_al(m, c, 1); return call_near_0401(m, c, 0x0BA8); }
    cmp16(c, sel, 3); if (sel == 3) { push_al(m, c, 2); return call_near_0401(m, c, 0x0BB6); }
    cmp16(c, sel, 4); if (sel == 4) { push_al(m, c, 3); return call_near_0401(m, c, 0x0BC4); }
    cmp16(c, sel, 5); if (sel == 5) return call_near_0751(m, c, 0x0BCF);
    cmp16(c, sel, 6); if (sel == 6) return call_near_0510(m, c, 0x0BDA);
    cmp16(c, sel, 7); if (sel == 7) return call_near_083A(m, c, 0x0BE5);
    cmp16(c, sel, 8); if (sel == 8) return call_near_0928(m, c, 0x0BF0);
    cmp16(c, sel, 9); if (sel == 9) wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
    return true;
}

static bool body(machine *m, cpu *c)
{
    if (!init_menu_list(m, c))
        return false;
    if (!clear_rect(m, c, 0, 0x18, 0x27, 0x18, 0x0A73))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_FLAG_9), 1);
    if (!draw_frame(m, c, 1, 1, 0x26, 0x16, 0, 0x0F, 0x0A98, 0x0A9D))
        return false;
    if (!draw_frame(m, c, 1, 1, 0x26, 1, 0, 0x0F, 0x0ABE, 0x0AC3))
        return false;

    for (;;) {
        push_ss_local(m, c, LOC_STR_137);
        c->di = les(m, c, c->ds, 0x5D92);
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0AD4))
            return false;
        push_cs_off(m, c, 0x09B6);
        if (!call_0AF8_0B98(m, c, 0x0ADE))
            return false;
        push_ss_local(m, c, LOC_STR_36);
        c->ax = 0x0028;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x0AEC))
            return false;

        push_al(m, c, 1);
        push_al(m, c, 1);
        push_al(m, c, 0x0F);
        push_ss_local(m, c, LOC_STR_36);
        if (!call_0709_0626(m, c, 0x0AFF))
            return false;

        if (!draw_frame(m, c, 1, 0x11, 0x26, 0x16, 0, 0x0F, 0x0B20, 0x0B25))
            return false;

        push_ss_local(m, c, LOC_STR_38);
        push_cs_off(m, c, 0x09B5);
        if (!call_0AF8_0B0B(m, c, 0x0B34))
            return false;
        push_ss_local(m, c, LOC_STR_42);
        push_cs_off(m, c, 0x09CD);
        if (!call_0AF8_0B0B(m, c, 0x0B43))
            return false;

        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 2);
        push_al(m, c, 4);
        push_al(m, c, 0x26);
        push_al(m, c, 0x0F);
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_CUR_SEG)));
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_CUR_OFF)));
        push_al(m, c, 0);
        push_ss_local(m, c, LOC_FLAG_9);
        push_ss_local(m, c, LOC_SEL);
        push_ss_local(m, c, LOC_HEAD_OFF);
        if (!call_03C5_0034(m, c, 0x0B75))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_KEY), get_al(c));

        uint8_t key = rd8(m, c->ss, frame_off(c, LOC_KEY));
        set_al(c, key);
        if ((cmp8(c, key, 'H'), key == 'H') || (cmp8(c, key, 0x0D), key == 0x0D)) {
            if (!dispatch_selection(m, c))
                return false;
        } else {
            cmp8(c, key, 0);
            if (key == 0)
                wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
        }

        uint8_t done = rd8(m, c->ss, frame_off(c, LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }

    push_ss_local(m, c, LOC_CUR_OFF);
    if (!call_03C5_0043(m, c, 0x0C18))
        return false;
    if (!clear_rect(m, c, 0, 0, 0x27, 0x18, 0x0C29))
        return false;
    if (!call_00BA_27D9(m, c, 0x0C2E))
        return false;

    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    return call_00BA_0767(m, c, 0x0C3B);
}

static void ovl_001e_09d7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0138);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001e_09d7, 0x09D7u, ovl_001e_09d7)
