/* OVL_0077_0EF8, GAME.OVR unit 77h [0EF8h,1494h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(00BA, 0442)
DOS16_CALL_FAR(0709, 0CAB)
DOS16_CALL_FAR(03F1, 0000)
DOS16_CALL_FAR(00BA, 1816)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(03C5, 0034)
DOS16_CALL_NEAR(14D0)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0096, 003E)
DOS16_CALL_NEAR(1A8A)
DOS16_CALL_NEAR(0D70)
DOS16_CALL_NEAR(1734)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(00BA, 1509)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_NEAR(17ED)
DOS16_CALL_NEAR(189D)
DOS16_CALL_NEAR(1CEE)
DOS16_CALL_NEAR(1F52)
DOS16_CALL_FAR(00BA, 0BB8)

/* Stack frame offsets. */
enum {
    ARG_OUT_FLAG  = 0x006,
    LOC_KEY       = 0x001,
    LOC_MENU_BUF  = 0x02A,
    LOC_REDRAW_2C = 0x02C,
    LOC_DIRTY_2D  = 0x02D,
    LOC_NODE_PTR  = 0x031,
    LOC_SEL_PTR   = 0x035,
    LOC_SEL_IDX   = 0x037,
    LOC_REC_PTR   = 0x03F,
    LOC_SAVED_C7  = 0x040,
    LOC_TITLE_42  = 0x042,
    LOC_LBL_47    = 0x047,
    LOC_ASK_4B    = 0x04B,
    LOC_HDR_4C    = 0x04C,
    LOC_ERR_51    = 0x051,
    LOC_LONG_BUF  = 0x141,
    FRAME_SIZE    = 0x142
};

/* Global addresses in DS. */
enum {
    DS_49D2 = 0x49D2,
    DS_5D92 = 0x5D92,
    DS_5D94 = 0x5D94,
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static void push_fp(machine *m, cpu *c, uint16_t disp)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - disp + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - disp)));
}

static bool append_menu_word(machine *m, cpu *c, uint16_t cs_off,
                             uint16_t r1, uint16_t r2, uint16_t r3)
{
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LONG_BUF));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
    if (!call_0AF8_0B0B(m, c, r1))
        return false;
    push_ptr(m, c, c->cs, cs_off);
    if (!call_0AF8_0B98(m, c, r2))
        return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
    c->ax = 0x28;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, r3);
}

static int check_can_keep_going(machine *m, cpu *c)
{
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    push_ptr(m, c, c->cs, 0x0E63);
    if (!call_0AF8_0DC0(m, c, 0x0F3E))
        return -1;
    if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
        return 0;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    uint8_t out = rd8(m, c->es, c->di);
    cmp8(c, out, 0);
    if (out != 0)
        return 0;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    uint8_t c7 = rd8(m, c->es, (uint16_t)(c->di + 0xC7));
    cmp8(c, c7, 0);
    return (c7 > 0) ? 1 : 0;
}

static bool cond_10d_mode(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, b10d, 0);
    if (b10d == 0)
        return false;

    c->di = les(m, c, c->ds, DS_49D2);
    uint16_t w1ca = rd16(m, c->es, (uint16_t)(c->di + 0x1CA));
    cmp16(c, w1ca, 0);
    if (w1ca != 0)
        return false;

    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 2);
    if (mode == 2) return true;
    cmp8(c, mode, 3);
    if (mode == 3) return true;
    cmp8(c, mode, 4);
    if (mode == 4) return true;
    cmp8(c, mode, 5);
    if (mode != 5) return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t b2 = rd8(m, c->es, (uint16_t)(c->di + 2));
    cmp8(c, b2, 0);
    return b2 != 0;
}

static bool cond_84_or_10c(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
    cmp8(c, b84, 0x80);
    if (b84 < 0x80)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, b10d, 0);
    if (b10d == 0)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
    cmp8(c, b10c, 1);
    return b10c == 1;
}

static bool build_menu_string(machine *m, cpu *c)
{
    push_ptr(m, c, c->cs, 0x0E83);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0F8D))
        return false;

    if (cond_10d_mode(m, c)) {
        if (!append_menu_word(m, c, 0x0E89, 0x0FDF, 0x0FE9, 0x0FF7))
            return false;
    }

    if (cond_84_or_10c(m, c)) {
        uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
        cmp8(c, mode, 5);
        if (mode != 5) {
            if (!append_menu_word(m, c, 0x0E8E, 0x102F, 0x1039, 0x1047))
                return false;
        }
    }

    if (!append_menu_word(m, c, 0x0E95, 0x1057, 0x1061, 0x106F))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    uint8_t c7 = rd8(m, c->es, (uint16_t)(c->di + 0xC7));
    cmp8(c, c7, 0x10);
    if (c7 < 0x10) {
        if (!append_menu_word(m, c, 0x0E9B, 0x108A, 0x1094, 0x10A2))
            return false;
    }

    if (!append_menu_word(m, c, 0x0EA2, 0x10B2, 0x10BC, 0x10CA))
        return false;

    if (cond_84_or_10c(m, c)) {
        uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
        cmp8(c, mode, 1);
        if (mode == 1) {
            if (!append_menu_word(m, c, 0x0EA8, 0x1102, 0x110C, 0x111A))
                return false;
        }
    }

    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 1);
    if (mode == 1) {
        if (!append_menu_word(m, c, 0x0EAE, 0x1131, 0x113B, 0x1149))
            return false;
    }
    return true;
}

static bool walk_list(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE_PTR + 2), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_NODE_PTR));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_NODE_PTR + 2)));
        if (c->ax == 0)
            return true;

        push_fp(m, c, LOC_REC_PTR);
        push_fp(m, c, LOC_NODE_PTR);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 0);
        if (!call_00BA_0442(m, c, 0x1181))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE_PTR));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE_PTR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE_PTR + 2), c->dx);
    }
}

static bool redraw_screen(machine *m, cpu *c)
{
    if (!call_0709_0CAB(m, c, 0x11A9))
        return false;

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0);
    if (!call_03F1_0000(m, c, 0x11BD))
        return false;

    push_fp(m, c, LOC_REC_PTR);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    if (!call_00BA_1816(m, c, 0x11D1))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    set_al(c, rd8(m, c->es, c->di));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 4);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x0A);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LBL_47));
    push_ptr(m, c, c->cs, 0x0EB2);
    if (!call_0AF8_0B0B(m, c, 0x11F2))
        return false;
    if (!call_0709_0626(m, c, 0x11F7))
        return false;

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 3);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TITLE_42));
    push_ptr(m, c, c->cs, 0x0E64);
    if (!call_0AF8_0B0B(m, c, 0x1218))
        return false;
    if (!call_03F1_02E8(m, c, 0x121D))
        return false;

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 3);
    push_byte_arg(m, c, 0x0F);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HDR_4C));
    push_ptr(m, c, c->cs, 0x0EB8);
    if (!call_0AF8_0B0B(m, c, 0x1235))
        return false;
    if (!call_0709_0626(m, c, 0x123A))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIRTY_2D), 1);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_REDRAW_2C), 0);
    wr8(m, c->ds, PR_IS_CHARACTER_VIEW_REDRAW_PENDING, 0);
    return true;
}

static bool handle_key_u(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SEL_PTR));
    uint8_t b34 = rd8(m, c->es, (uint16_t)(c->di + 0x34));
    cmp8(c, b34, 0);
    if (b34 == 0) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_ERR_51));
        push_ptr(m, c, c->cs, 0x0EC3);
        if (!call_0AF8_0B0B(m, c, 0x12D3))
            return false;
        if (!call_00BA_1693(m, c, 0x12D8))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
        return true;
    }

    push_fp(m, c, LOC_SEL_PTR);
    if (!call_0096_003E(m, c, 0x12E9))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SEL_PTR));
        uint8_t b3d = rd8(m, c->es, (uint16_t)(c->di + 0x3D));
        cmp8(c, b3d, 0);
        if (b3d == 0)
            return true;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SEL_PTR));
        uint8_t b3e = rd8(m, c->es, (uint16_t)(c->di + 0x3E));
        cmp8(c, b3e, 0x80);
        if (b3e >= 0x80)
            return true;
    }

    push_fp(m, c, LOC_SEL_PTR);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    push16(m, c, c->es);
    push16(m, c, c->di);
    if (!call_near_1A8A(m, c, 0x1310))
        return false;

    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 5);
    if (mode != 5) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
        wr8(m, c->es, c->di, 0);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    uint8_t out = rd8(m, c->es, c->di);
    cmp8(c, out, 0);
    if (out == 0)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_REDRAW_2C), 1);
    return true;
}

static bool handle_key_d(machine *m, cpu *c)
{
    push_fp(m, c, LOC_SEL_PTR);
    if (!call_near_0D70(m, c, 0x1368))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
        return true;
    }

    push_fp(m, c, LOC_REC_PTR);
    push_fp(m, c, LOC_SEL_PTR);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    if (!call_00BA_0442(m, c, 0x138C))
        return false;

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x15);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0x0E);
    push_byte_arg(m, c, 1);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LONG_BUF));
    push_ptr(m, c, c->cs, 0x0ED3);
    if (!call_0AF8_0B0B(m, c, 0x13AE))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SEL_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x13B8))
        return false;
    push_ptr(m, c, c->cs, 0x0ED9);
    if (!call_0AF8_0B98(m, c, 0x13C2))
        return false;
    if (!call_0709_0768(m, c, 0x13C7))
        return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_ASK_4B));
    push_ptr(m, c, c->cs, 0x0EEE);
    if (!call_0AF8_0B0B(m, c, 0x13D6))
        return false;

    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    if (!call_03C5_0039(m, c, 0x13E4))
        return false;

    cmp8(c, get_al(c), 0x59);
    if (get_al(c) == 0x59) {
        push16(m, c, rd16(m, c->ds, DS_5D94));
        push16(m, c, rd16(m, c->ds, DS_5D92));
        push_fp(m, c, LOC_SEL_PTR);
        if (!call_00BA_1509(m, c, 0x13FB))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIRTY_2D), 1);
    }

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x15);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    return call_03F1_0137(m, c, 0x1410);
}

static bool handle_action(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SEL_PTR));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_SEL_PTR + 2)));
    if (c->ax == 0)
        return true;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    cmp8(c, get_al(c), 0x52);
    if (get_al(c) == 0x52) {
        push_fp(m, c, LOC_SEL_PTR);
        return call_near_14D0(m, c, 0x12B3);
    }

    cmp8(c, get_al(c), 0x55);
    if (get_al(c) == 0x55)
        return handle_key_u(m, c);

    cmp8(c, get_al(c), 0x54);
    if (get_al(c) == 0x54) {
        push_fp(m, c, LOC_SEL_PTR);
        if (!call_near_0D70(m, c, 0x133C))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push_fp(m, c, LOC_SEL_PTR);
            if (!call_near_1734(m, c, 0x134A))
                return false;
        } else {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
        }
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_REDRAW_2C), 1);
        return true;
    }

    cmp8(c, get_al(c), 0x44);
    if (get_al(c) == 0x44)
        return handle_key_d(m, c);

    cmp8(c, get_al(c), 0x48);
    if (get_al(c) == 0x48) {
        push_fp(m, c, LOC_SEL_PTR);
        return call_near_17ED(m, c, 0x1426);
    }

    cmp8(c, get_al(c), 0x4A);
    if (get_al(c) == 0x4A) {
        push_fp(m, c, LOC_SEL_PTR);
        return call_near_189D(m, c, 0x1436);
    }

    cmp8(c, get_al(c), 0x53);
    if (get_al(c) == 0x53) {
        push_fp(m, c, LOC_SEL_PTR);
        if (!call_near_0D70(m, c, 0x1446))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push_fp(m, c, LOC_SEL_PTR);
            return call_near_1CEE(m, c, 0x1454);
        }
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
        return true;
    }

    cmp8(c, get_al(c), 0x49);
    if (get_al(c) == 0x49) {
        push_fp(m, c, LOC_SEL_PTR);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_DIRTY_2D));
        return call_near_1F52(m, c, 0x146F);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_5D92);
    c->dx = rd16(m, c->ds, DS_5D94);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_REC_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_REC_PTR + 2), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEL_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEL_PTR + 2), c->dx);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEL_IDX), c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIRTY_2D), 1);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_REDRAW_2C), 1);

    for (;;) {
        int keep = check_can_keep_going(m, c);
        if (keep < 0)
            return false;
        if (keep == 0)
            return true;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_C7), rd8(m, c->es, (uint16_t)(c->di + 0xC7)));

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCA)));
        if (c->ax != 0) {
            if (!build_menu_string(m, c)) return false;
            if (!walk_list(m, c)) return false;

            uint8_t r2c = rd8(m, c->ss, (uint16_t)(c->bp - LOC_REDRAW_2C));
            cmp8(c, r2c, 0);
            if (r2c != 0 ||
                (cmp8(c, rd8(m, c->ds, PR_IS_CHARACTER_VIEW_REDRAW_PENDING), 0),
                 rd8(m, c->ds, PR_IS_CHARACTER_VIEW_REDRAW_PENDING) != 0)) {
                if (!redraw_screen(m, c)) return false;
            }

            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TITLE_42));
            push_ptr(m, c, c->cs, 0x0E64);
            if (!call_0AF8_0B0B(m, c, 0x1256))
                return false;

            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
            push_byte_arg(m, c, 0x0D);
            push_byte_arg(m, c, 0x0A);
            push_byte_arg(m, c, 0x0F);
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 5);
            push_byte_arg(m, c, 0x26);
            push_byte_arg(m, c, 0x16);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
            push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xCA)));
            push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xC8)));
            push_byte_arg(m, c, 1);
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_DIRTY_2D));
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SEL_IDX));
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SEL_PTR));
            if (!call_03C5_0034(m, c, 0x1294))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));

            if (!handle_action(m, c))
                return false;

            push_fp(m, c, LOC_REC_PTR);
            if (!call_00BA_0BB8(m, c, 0x147A))
                return false;
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xC7)));
        uint8_t saved = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_C7));
        cmp8(c, get_al(c), saved);
        if (get_al(c) != saved)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIRTY_2D), 1);
    }
}

static void ovl_0077_0ef8(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_run_active_character_item_commands_menu, 0x0EF8u, ovl_0077_0ef8)
