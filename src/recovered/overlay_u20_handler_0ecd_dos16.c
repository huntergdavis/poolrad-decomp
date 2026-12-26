/* OVL_0020_0ECD, GAME.OVR unit 20h [0ECDh,11ACh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(008F, 004D)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0085, 0039)
DOS16_CALL_NEAR(0D38)
DOS16_CALL_FAR(008F, 002A)
DOS16_CALL_FAR(008F, 002F)
DOS16_CALL_FAR(0096, 0039)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(002B, 0061)
DOS16_CALL_FAR(0709, 0DD3)
DOS16_CALL_FAR(0085, 0052)
DOS16_CALL_FAR(00BA, 0767)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_FLAG_1 = 0x01,
    LOC_FLAG_2 = 0x02,
    LOC_STR_103 = 0x103,
    LOC_KEY = 0x104,
    LOC_DONE = 0x105,
    LOC_FLAG_106 = 0x106,
    LOC_BUF_108 = 0x108,
    LOC_CONFIRM = 0x109,
    LOC_IDX = 0x10A,
    LOC_ITEM_VAL = 0x10B,
    LOC_FOUND = 0x10C,
    LOC_STR_11A = 0x11A,
    LOC_STR_13A = 0x13A,
    LOC_STR_14A = 0x14A,
    LOC_STR_21A = 0x21A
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

static bool copy_cs_str(machine *m, cpu *c, uint16_t cs_off, uint16_t dst_neg,
                        uint16_t len, uint16_t ret_ip)
{
    push_cs_off(m, c, cs_off);
    push_ss_local(m, c, dst_neg);
    c->ax = len;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool concat_and_copy(machine *m, cpu *c, uint16_t dst_neg, uint16_t cs_off,
                            uint16_t r_b0b, uint16_t r_b98, uint16_t r_b25)
{
    push_ss_local(m, c, dst_neg);
    push_cs_off(m, c, cs_off);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    push_ss_local(m, c, LOC_STR_11A);
    if (!call_0AF8_0B98(m, c, r_b98))
        return false;
    push_ss_local(m, c, LOC_STR_103);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, r_b25);
}

static bool show_box_text(machine *m, cpu *c, uint8_t attr1, uint8_t attr2,
                          uint16_t dst_neg, uint16_t cs_off,
                          uint16_t r_b0b, uint16_t r_draw)
{
    push_al(m, c, 1);
    push_al(m, c, 0x11);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_al(m, c, attr1);
    push_al(m, c, attr2);
    push_ss_local(m, c, dst_neg);
    push_cs_off(m, c, cs_off);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    return call_0709_0768(m, c, r_draw);
}

static void find_matching_entry(machine *m, cpu *c)
{
    uint8_t flag2 = rd8(m, c->ss, frame_off(c, LOC_FLAG_2));
    cmp8(c, flag2, 0);
    if (flag2 == 0)
        return;

    for (;;) {
        uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
        cmp8(c, idx, 0x14);
        if (idx > 0x14)
            break;
        uint8_t found = rd8(m, c->ss, frame_off(c, LOC_FOUND));
        cmp8(c, found, 0);
        if (found != 0)
            break;

        set_al(c, idx);
        set_ah(c, 0);
        c->di = les(m, c, c->ds, 0x5D92);
        c->di = add16(c, c->di, c->ax);
        uint8_t val = rd8(m, c->es, (uint16_t)(c->di + 0x17));
        bool match = false;
        cmp8(c, val, 5);
        if (val == 5) {
            match = true;
        } else {
            set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
            set_ah(c, 0);
            c->di = les(m, c, c->ds, 0x5D92);
            c->di = add16(c, c->di, c->ax);
            val = rd8(m, c->es, (uint16_t)(c->di + 0x17));
            cmp8(c, val, 0x0B);
            if (val == 0x0B)
                match = true;
        }

        if (match) {
            wr8(m, c->ss, frame_off(c, LOC_FOUND), 1);
            set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
            set_ah(c, 0);
            c->di = les(m, c, c->ds, 0x5D92);
            c->di = add16(c, c->di, c->ax);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
            wr8(m, c->ss, frame_off(c, LOC_ITEM_VAL), get_al(c));
        }

        wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, rd8(m, c->ss, frame_off(c, LOC_IDX))));
    }
}

static bool handle_exit_key(machine *m, cpu *c)
{
    push_ss_local(m, c, LOC_FLAG_1);
    push_ss_local(m, c, LOC_FLAG_2);
    if (!call_008F_004D(m, c, 0x10A9))
        return false;

    uint8_t f1 = rd8(m, c->ss, frame_off(c, LOC_FLAG_1));
    uint8_t f2 = rd8(m, c->ss, frame_off(c, LOC_FLAG_2));
    cmp8(c, f1, 0);
    if (f1 == 0) {
        cmp8(c, f2, 0);
        if (f2 == 0) {
            wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
            return true;
        }
    }

    if (!copy_cs_str(m, c, 0x0E74, LOC_STR_103, 0x00FF, 0x10CC))
        return false;
    if (!show_box_text(m, c, 0x0A, 1, LOC_STR_13A, 0x0E7D, 0x10EE, 0x10F3))
        return false;
    if (!show_box_text(m, c, 0x0F, 0, LOC_STR_14A, 0x0E9D, 0x1115, 0x111A))
        return false;

    push_ss_local(m, c, LOC_BUF_108);
    push_ss_local(m, c, LOC_STR_103);
    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    push_al(m, c, 0);
    push_al(m, c, 0);
    if (!call_002B_0061(m, c, 0x113A))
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
    return call_0709_0DD3(m, c, 0x115D);
}

static bool dispatch_key(machine *m, cpu *c)
{
    uint8_t key = rd8(m, c->ss, frame_off(c, LOC_KEY));
    set_al(c, key);

    cmp8(c, key, 'V');
    if (key == 'V') {
        push_ss_local(m, c, LOC_FLAG_106);
        return call_0085_0039(m, c, 0x103B);
    }

    cmp8(c, key, 'T');
    if (key == 'T') {
        push_ss_local(m, c, LOC_FLAG_1);
        push_ss_local(m, c, LOC_FLAG_2);
        return call_near_0D38(m, c, 0x1050);
    }

    cmp8(c, key, 'P');
    if (key == 'P') {
        uint8_t f = rd8(m, c->ss, frame_off(c, LOC_FLAG_106));
        cmp8(c, f, 0);
        if (f == 0)
            return call_008F_002A(m, c, 0x1063);
        return true;
    }

    cmp8(c, key, 'S');
    if (key == 'S')
        return call_008F_002F(m, c, 0x106F);

    cmp8(c, key, 'D');
    if (key == 'D') {
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_ITEM_VAL)));
        push_al(m, c, 0);
        push_al(m, c, 0);
        push_ss_local(m, c, LOC_FLAG_106);
        return call_0096_0039(m, c, 0x108C);
    }

    cmp8(c, key, 'E');
    if (key == 'E')
        return handle_exit_key(m, c);
    cmp8(c, key, 0);
    if (key == 0)
        return handle_exit_key(m, c);

    cmp8(c, key, 'G');
    if (key == 'G') {
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_KEY)));
        if (!call_0085_0052(m, c, 0x1174))
            return false;
        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        return call_00BA_0767(m, c, 0x1181);
    }

    cmp8(c, key, 'O');
    if (key == 'O') {
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_KEY)));
        if (!call_0085_0052(m, c, 0x1191))
            return false;
        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        return call_00BA_0767(m, c, 0x119E);
    }

    return true;
}

static bool menu_iteration(machine *m, cpu *c)
{
    push_ss_local(m, c, LOC_FLAG_1);
    push_ss_local(m, c, LOC_FLAG_2);
    if (!call_008F_004D(m, c, 0x0EF6))
        return false;

    if (!copy_cs_str(m, c, 0x0E2E, LOC_STR_103, 0x00FF, 0x0F0A))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_IDX), 0);
    if (!copy_cs_str(m, c, 0x0E3D, LOC_STR_11A, 0x000D, 0x0F23))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_FOUND), 0);

    find_matching_entry(m, c);

    uint8_t found = rd8(m, c->ss, frame_off(c, LOC_FOUND));
    cmp8(c, found, 0);
    if (found != 0) {
        if (!copy_cs_str(m, c, 0x0E43, LOC_STR_11A, 0x000D, 0x0F9C))
            return false;
    }

    uint8_t f1 = rd8(m, c->ss, frame_off(c, LOC_FLAG_1));
    cmp8(c, f1, 0);
    if (f1 != 0) {
        if (!concat_and_copy(m, c, LOC_STR_21A, 0x0E50, 0x0FB2, 0x0FBD, 0x0FCC))
            return false;
    } else {
        uint8_t f2 = rd8(m, c->ss, frame_off(c, LOC_FLAG_2));
        cmp8(c, f2, 0);
        if (f2 != 0) {
            if (!concat_and_copy(m, c, LOC_STR_21A, 0x0E65, 0x0FE4, 0x0FEF, 0x0FFE))
                return false;
        }
    }

    push_ss_local(m, c, LOC_BUF_108);
    push_ss_local(m, c, LOC_STR_103);
    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    push_al(m, c, 1);
    push_al(m, c, 1);
    push_ss_local(m, c, LOC_FLAG_106);
    if (!call_03C5_002A(m, c, 0x1024))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_KEY), get_al(c));
    return dispatch_key(m, c);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_off(c, LOC_BUF_108), 0);
    wr8(m, c->ss, frame_off(c, LOC_DONE), 0);
    if (!call_00BA_27D9(m, c, 0x0EE3))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_FLAG_1), 0);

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

static void ovl_0020_0ecd(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x021A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0020_0ecd, 0x0ECDu, ovl_0020_0ecd)
