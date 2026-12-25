/* OVL_0023_053E, GAME.OVR unit 23h [053Eh,0798h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(00BA, 0442)
DOS16_CALL_FAR(008F, 004D)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_NEAR(0361)
DOS16_CALL_FAR(0085, 0039)
DOS16_CALL_FAR(008F, 0034)
DOS16_CALL_FAR(008F, 002A)
DOS16_CALL_FAR(008F, 002F)
DOS16_CALL_FAR(008F, 0066)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(002B, 0061)
DOS16_CALL_FAR(0709, 0DD3)
DOS16_CALL_FAR(0085, 0052)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_STR_MAIN = 0x29,
    LOC_BUF_2B = 0x2B,
    LOC_FLAG_2C = 0x2C,
    LOC_DONE = 0x2D,
    LOC_KEY = 0x2E,
    LOC_COND_2F = 0x2F,
    LOC_TMP_30 = 0x30,
    LOC_CONFIRM = 0x31,
    LOC_FLAG_32 = 0x32,
    LOC_NODE_OFF = 0x36,
    LOC_NODE_SEG = 0x34,
    LOC_STR_61 = 0x61,
    LOC_STR_89 = 0x89
};

static uint16_t frame_off(cpu *c, uint16_t neg)
{
    return (uint16_t)(c->bp - neg);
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

static void push_al(machine *m, cpu *c, uint8_t val)
{
    set_al(c, val);
    push16(m, c, c->ax);
}

static bool copy_cs_str_to_local(machine *m, cpu *c, uint16_t cs_off, uint16_t neg, uint16_t ret_ip)
{
    push_cs_off(m, c, cs_off);
    push_ss_local(m, c, neg);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool show_box_text(machine *m, cpu *c, uint8_t attr1, uint8_t attr2,
                          uint16_t dst_neg, uint16_t cs_off,
                          uint16_t concat_ret, uint16_t draw_ret)
{
    push_al(m, c, 1);
    push_al(m, c, 0x11);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_al(m, c, attr1);
    push_al(m, c, attr2);
    push_ss_local(m, c, dst_neg);
    push_cs_off(m, c, cs_off);
    if (!call_0AF8_0B0B(m, c, concat_ret))
        return false;
    return call_0709_0768(m, c, draw_ret);
}

static bool init_screen(machine *m, cpu *c)
{
    wr8(m, c->ds, 0x49F3, 1);
    if (!call_00BA_27D9(m, c, 0x054F))
        return false;

    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    if (!call_00BA_0767(m, c, 0x055C))
        return false;

    c->di = 0x67F4;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x001C;
    push16(m, c, c->ax);
    push_al(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x056D))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_BUF_2B), 0);
    wr8(m, c->ds, 0x6DC0, 0);
    wr8(m, c->ss, frame_off(c, LOC_DONE), 0);

    c->ax = rd16(m, c->ds, 0x6810);
    c->dx = rd16(m, c->ds, 0x6812);
    wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        if (c->ax == 0)
            break;

        c->ax = xor16(c, c->ax, c->ax);
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_NODE_OFF)));
        push_al(m, c, 0);
        push_al(m, c, 0);
        push_al(m, c, 0);
        push_al(m, c, 0);
        if (!call_00BA_0442(m, c, 0x05AC))
            return false;

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    }
    return true;
}

static bool handle_exit_key(machine *m, cpu *c)
{
    push_ss_local(m, c, LOC_COND_2F);
    push_ss_local(m, c, LOC_TMP_30);
    if (!call_008F_004D(m, c, 0x0692))
        return false;

    uint8_t flag = rd8(m, c->ss, frame_off(c, LOC_COND_2F));
    cmp8(c, flag, 0);
    if (flag == 0) {
        wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
        return true;
    }

    if (!copy_cs_str_to_local(m, c, 0x04B7, LOC_STR_MAIN, 0x06AE))
        return false;
    if (!show_box_text(m, c, 0x0A, 1, LOC_STR_89, 0x04C0, 0x06D0, 0x06D5))
        return false;
    if (!show_box_text(m, c, 0x0F, 0, LOC_STR_61, 0x0513, 0x06F6, 0x06FB))
        return false;

    push_ss_local(m, c, LOC_BUF_2B);
    push_ss_local(m, c, LOC_STR_MAIN);
    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    push_al(m, c, 0);
    push_al(m, c, 0);
    if (!call_002B_0061(m, c, 0x0719))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_CONFIRM), get_al(c));
    uint8_t confirm = rd8(m, c->ss, frame_off(c, LOC_CONFIRM));
    cmp8(c, confirm, 1);
    if (confirm == 1) {
        wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
        return true;
    }

    push_al(m, c, 1);
    push_al(m, c, 0x11);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    return call_0709_0DD3(m, c, 0x0739);
}

static bool dispatch_key(machine *m, cpu *c)
{
    uint8_t key = rd8(m, c->ss, frame_off(c, LOC_KEY));
    set_al(c, key);

    cmp8(c, key, 'B');
    if (key == 'B')
        return call_near_0361(m, c, 0x062D);

    cmp8(c, key, 'V');
    if (key == 'V') {
        push_ss_local(m, c, LOC_FLAG_2C);
        return call_0085_0039(m, c, 0x063E);
    }

    cmp8(c, key, 'T');
    if (key == 'T')
        return call_008F_0034(m, c, 0x064A);

    cmp8(c, key, 'P');
    if (key == 'P') {
        uint8_t f = rd8(m, c->ss, frame_off(c, LOC_FLAG_2C));
        cmp8(c, f, 0);
        if (f == 0)
            return call_008F_002A(m, c, 0x065C);
        return true;
    }

    cmp8(c, key, 'S');
    if (key == 'S')
        return call_008F_002F(m, c, 0x0668);

    cmp8(c, key, 'A');
    if (key == 'A') {
        push_ss_local(m, c, LOC_FLAG_32);
        return call_008F_0066(m, c, 0x0679);
    }

    cmp8(c, key, 'E');
    if (key == 'E')
        return handle_exit_key(m, c);

    cmp8(c, key, 'G');
    if (key == 'G') {
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_KEY)));
        return call_0085_0052(m, c, 0x074E);
    }

    cmp8(c, key, 'O');
    if (key == 'O') {
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_KEY)));
        return call_0085_0052(m, c, 0x075D);
    }

    return true;
}

static bool menu_iteration(machine *m, cpu *c)
{
    push_ss_local(m, c, LOC_COND_2F);
    push_ss_local(m, c, LOC_TMP_30);
    if (!call_008F_004D(m, c, 0x05CE))
        return false;

    uint8_t flag = rd8(m, c->ss, frame_off(c, LOC_COND_2F));
    cmp8(c, flag, 0);
    if (flag != 0) {
        if (!copy_cs_str_to_local(m, c, 0x0474, LOC_STR_MAIN, 0x05E7))
            return false;
    } else {
        if (!copy_cs_str_to_local(m, c, 0x049B, LOC_STR_MAIN, 0x05FC))
            return false;
    }

    push_ss_local(m, c, LOC_BUF_2B);
    push_ss_local(m, c, LOC_STR_MAIN);
    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    push_al(m, c, 1);
    push_al(m, c, 0);
    push_ss_local(m, c, LOC_FLAG_2C);
    if (!call_03C5_002A(m, c, 0x061F))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_KEY), get_al(c));
    if (!dispatch_key(m, c))
        return false;

    uint8_t key = rd8(m, c->ss, frame_off(c, LOC_KEY));
    set_al(c, key);
    bool do_refresh = false;
    cmp8(c, key, 'B');
    if (key == 'B') {
        do_refresh = true;
    } else {
        cmp8(c, key, 'T');
        if (key == 'T')
            do_refresh = true;
    }
    if (do_refresh) {
        if (!call_00BA_27D9(m, c, 0x076D))
            return false;
    } else {
        cmp8(c, key, 'A');
        if (key == 'A') {
            uint8_t f = rd8(m, c->ss, frame_off(c, LOC_FLAG_32));
            cmp8(c, f, 0);
            if (f != 0) {
                if (!call_00BA_27D9(m, c, 0x077E))
                    return false;
            }
        }
    }

    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    return call_00BA_0767(m, c, 0x078B);
}

static bool body(machine *m, cpu *c)
{
    if (!init_screen(m, c))
        return false;

    for (;;) {
        if (!menu_iteration(m, c))
            return false;
        uint8_t done = rd8(m, c->ss, frame_off(c, LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }
    return true;
}

static void ovl_0023_053e(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x8A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0023_053e, 0x053Eu, ovl_0023_053e)
