/* OVL_0077_0AB3, GAME.OVR unit 77h [0AB3h,0D20h).
 * Written by Gemini Helium (a rewrite of Qwen3.8-Flash-Next Coder's C) from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03E0, 002F)
DOS16_CALL_NEAR(004A)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_NEAR(0EF8)
DOS16_CALL_NEAR(299C)
DOS16_CALL_NEAR(2156)
DOS16_CALL_NEAR(24A7)
DOS16_CALL_NEAR(050D)
DOS16_CALL_FAR(03E0, 002A)
DOS16_CALL_FAR(00BA, 27D9)

enum {
    ARG_FLAG = 0x06,
    LOC_KEY = 0x01,
    LOC_MENU = 0x2B,
    LOC_HAS_B = 0x2C,
    LOC_HAS_A = 0x2D,
    LOC_MENU_OUT = 0x2E,
    LOC_I = 0x2F,
    LOC_J = 0x30,
    LOC_RES = 0x32,
    LOC_TITLE = 0x38,
    LOC_TMP_132 = 0x132
};

static void push_ss_loc(machine *m, cpu *c, uint16_t loc)
{
    c->di = (uint16_t)(c->bp - loc);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool append_menu_item(machine *m, cpu *c, uint16_t cs_off,
                             uint16_t r_copy, uint16_t r_cat, uint16_t r_store)
{
    push_ss_loc(m, c, LOC_TMP_132);
    push_ss_loc(m, c, LOC_MENU);
    if (!call_0AF8_0B0B(m, c, r_copy)) return false;
    push_cs_off(m, c, cs_off);
    if (!call_0AF8_0B98(m, c, r_cat)) return false;
    push_ss_loc(m, c, LOC_MENU);
    c->ax = 0x28;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, r_store);
}

static void scan_flags(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_MENU), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_A), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_B), 0);

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), 0);
    for (;;) {
        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_I));
        set_al(c, i);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ds, 0x4716);
        c->di = add16(c, c->di, c->ax);
        uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0x17));
        cmp8(c, v, 0);
        if (v > 0)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_A), 1);
        cmp8(c, i, 0x14);
        if (i == 0x14)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), inc8(c, i));
    }

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_J), 0);
    for (;;) {
        uint8_t j = rd8(m, c->ss, (uint16_t)(c->bp - LOC_J));
        set_al(c, j);
        cbw(c);
        c->ax = shl16(c, c->ax, 1);
        c->di = les(m, c, c->ds, 0x4716);
        c->di = add16(c, c->di, c->ax);
        uint16_t w = rd16(m, c->es, (uint16_t)(c->di + 0x88));
        cmp16(c, w, 0);
        if (w > 0)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_B), 1);
        cmp8(c, j, 6);
        if (j == 6)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_J), inc8(c, j));
    }
}

static bool menu_step(machine *m, cpu *c)
{
    scan_flags(m, c);

    c->di = les(m, c, c->ds, 0x4716);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCA)));
    if (c->ax != 0) {
        if (!append_menu_item(m, c, 0x0A6C, 0x0B7A, 0x0B84, 0x0B92))
            return false;
    }

    uint8_t has_a = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_A));
    cmp8(c, has_a, 0);
    if (has_a != 0) {
        if (!append_menu_item(m, c, 0x0A73, 0x0BA8, 0x0BB2, 0x0BC0))
            return false;
    }

    c->di = les(m, c, c->ds, 0x4716);
    uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
    cmp8(c, b84, 0x80);
    bool skip_trade = false;
    if (b84 >= 0x80) {
        c->di = les(m, c, c->ds, 0x4716);
        uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
        cmp8(c, b10d, 0);
        if (b10d != 0) {
            c->di = les(m, c, c->ds, 0x4716);
            uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
            cmp8(c, b10c, 1);
            if (b10c != 1)
                skip_trade = true;
        }
    }
    if (!skip_trade) {
        uint8_t has_b = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_B));
        cmp8(c, has_b, 0);
        if (has_b != 0) {
            uint8_t mode = rd8(m, c->ds, 0x49F3);
            cmp8(c, mode, 5);
            if (mode != 5) {
                if (!append_menu_item(m, c, 0x0A7B, 0x0C01, 0x0C0B, 0x0C19))
                    return false;
            }
        }
    }

    uint8_t has_b = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_B));
    cmp8(c, has_b, 0);
    if (has_b != 0) {
        if (!append_menu_item(m, c, 0x0A82, 0x0C2F, 0x0C39, 0x0C47))
            return false;
    }

    if (!append_menu_item(m, c, 0x0A88, 0x0C57, 0x0C61, 0x0C6F))
        return false;

    push_ss_loc(m, c, LOC_TITLE);
    push_cs_off(m, c, 0x0A8D);
    if (!call_0AF8_0B0B(m, c, 0x0C7E)) return false;

    push_ss_loc(m, c, LOC_MENU);
    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_ss_loc(m, c, LOC_MENU_OUT);
    if (!call_03C5_002A(m, c, 0x0C9C)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_RES), 0xFFFF);

    uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
    set_al(c, key);
    cmp8(c, key, 0x49);
    if (key == 0x49) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_near_0EF8(m, c, 0x0CB4)) return false;
    } else {
        cmp8(c, key, 0x53);
        if (key == 0x53) {
            push_al(m, c, 0);
            push_al(m, c, 0);
            push_ss_loc(m, c, LOC_RES);
            push_ss_loc(m, c, LOC_HAS_A);
            if (!call_near_299C(m, c, 0x0CCE)) return false;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), get_al(c));
        } else {
            cmp8(c, key, 0x54);
            if (key == 0x54) {
                if (!call_near_2156(m, c, 0x0CDB)) return false;
            } else {
                cmp8(c, key, 0x44);
                if (key == 0x44) {
                    if (!call_near_24A7(m, c, 0x0CE5)) return false;
                    if (!call_near_050D(m, c, 0x0CE9)) return false;
                }
            }
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    uint8_t flag = rd8(m, c->es, c->di);
    cmp8(c, flag, 0);
    if (flag == 0) {
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
        push_cs_off(m, c, 0x0A93);
        if (!call_0AF8_0DC0(m, c, 0x0D00)) return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
            if (!call_near_004A(m, c, 0x0D06)) return false;
        }
    }
    return true;
}

static void ovl_0077_0ab3(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0132);

    uint8_t mode = rd8(m, c->ds, 0x49F3);
    cmp8(c, mode, 5);
    if (mode == 5) {
        if (!call_03E0_002F(m, c, 0x0AC6)) return;
    }

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    wr8(m, c->es, c->di, 0);
    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ds, 0x471A, c->ax);
    wr16(m, c->ds, 0x471C, c->dx);
    if (!call_near_004A(m, c, 0x0AE3)) return;

    for (;;) {
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
        push_cs_off(m, c, 0x0A4C);
        if (!call_0AF8_0DC0(m, c, 0x0AF1)) return;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            break;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG));
        uint8_t flag = rd8(m, c->es, c->di);
        cmp8(c, flag, 0);
        if (flag != 0)
            break;
        if (!menu_step(m, c))
            return;
    }

    mode = rd8(m, c->ds, 0x49F3);
    cmp8(c, mode, 5);
    if (mode == 5) {
        if (!call_03E0_002A(m, c, 0x0D15)) return;
    }
    if (!call_00BA_27D9(m, c, 0x0D1A)) return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_0077_0ab3, 0x0AB3u, ovl_0077_0ab3)
