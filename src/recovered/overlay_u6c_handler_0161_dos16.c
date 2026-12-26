/* OVL_006C_0161, GAME.OVR unit 6Ch [0161h,04F1h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 0B57)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0085, 0052)
DOS16_CALL_NEAR(056C)
DOS16_CALL_NEAR(1F37)
DOS16_CALL_NEAR(209F)
DOS16_CALL_NEAR(29AE)
DOS16_CALL_FAR(0085, 0039)
DOS16_CALL_NEAR(306D)
DOS16_CALL_FAR(007C, 0034)
DOS16_CALL_NEAR(3291)
DOS16_CALL_FAR(007C, 0048)
DOS16_CALL_FAR(007C, 004D)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0AF8, 16BC)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_FAR(00BA, 1693)

/* Stack frame offsets relative to BP. */
enum {
    FP_LOCAL_01 = 0x01,
    FP_LOCAL_02 = 0x02,
    FP_LOCAL_03 = 0x03,
    FP_LOCAL_0E = 0x0E,
    FP_LOCAL_0F = 0x0F,
    FP_LOCAL_10 = 0x10,
    FP_LOCAL_11 = 0x11,
    FP_LOCAL_1D = 0x1D,
    FP_LOCAL_23 = 0x23,
    FP_LOCAL_110 = 0x110,
    FP_LOCAL_128 = 0x128
};

/* DS offsets referenced more than once. */
enum {
    DS_470C = 0x470C,
    DS_49F3 = 0x49F3,
    DS_557D = 0x557D,
    DS_5D92 = 0x5D92,
    DS_5D94 = 0x5D94,
    DS_5D96 = 0x5D96,
    DS_5D98 = 0x5D98
};

/* Set AL and push the whole AX word. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Compute DI = SS:(BP - rel), push SS then DI. */
static void push_ss_ptr(machine *m, cpu *c, uint16_t bp_rel)
{
    c->di = (uint16_t)(c->bp - bp_rel);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Set DI = off, push CS then DI. */
static void push_cs_ptr(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* Push DS:(lo+2) then DS:lo. */
static void push_ds_pair(machine *m, cpu *c, uint16_t lo)
{
    push16(m, c, rd16(m, c->ds, (uint16_t)(lo + 2)));
    push16(m, c, rd16(m, c->ds, lo));
}

/* Push SS:(BP - dst_rel), CS:src_off and call 0AF8:0B0B. */
static bool call_copy_cs_str(machine *m, cpu *c, uint16_t dst_rel, uint16_t src_off, uint16_t ret_ip)
{
    push_ss_ptr(m, c, dst_rel);
    push_cs_ptr(m, c, src_off);
    return call_0AF8_0B0B(m, c, ret_ip);
}

/* Compute DI = [BP-1] * 0x2A using AX and DX. */
static void compute_entry_di(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_01)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 0x002A;
    mul16(c, c->dx);
    c->di = c->ax;
}

/* Compute AX = (int8_t)[BP-0x0E] + 0x0C and push AX. */
static void push_row_coord(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_0E)));
    cbw(c);
    c->ax = add16(c, c->ax, 0x000C);
    push16(m, c, c->ax);
}

static bool test_ds_pair_nz(machine *m, cpu *c, uint16_t lo)
{
    c->ax = rd16(m, c->ds, lo);
    c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(lo + 2)));
    return c->ax != 0;
}

/* Refresh the display header and entries when [BP-0x0F] != 0. */
static bool refresh_screen(machine *m, cpu *c)
{
    push_al(m, c, 1);
    push_al(m, c, 1);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_al(m, c, 0);
    push_al(m, c, 0);
    if (!call_copy_cs_str(m, c, FP_LOCAL_11, 0x00E2, 0x01A9))
        return false;
    if (!call_03F1_02E8(m, c, 0x01AE))
        return false;

    if (test_ds_pair_nz(m, c, DS_5D92)) {
        push_ds_pair(m, c, DS_5D92);
        if (!call_00BA_0767(m, c, 0x01C4))
            return false;
        wr8(m, c->ds, 0x066C, 1);
        wr8(m, c->ds, 0x0696, 1);
        c->di = les(m, c, c->ds, 0x49D6);
        uint16_t v = rd16(m, c->es, (uint16_t)(c->di + 0x0550));
        cmp16(c, v, 0);
        if (v > 0) {
            wr8(m, c->ds, 0x06C0, 1);
        } else {
            uint8_t b = rd8(m, c->ds, DS_470C);
            cmp8(c, b, 0);
            if (b != 0)
                wr8(m, c->ds, 0x06C0, 1);
        }
        wr8(m, c->ds, 0x06EA, 1);
        wr8(m, c->ds, 0x073E, 1);
        wr8(m, c->ds, 0x0768, 0);
        wr8(m, c->ds, 0x0792, 1);
        wr8(m, c->ds, 0x07BC, 1);
    } else {
        wr8(m, c->ds, 0x066C, 0);
        wr8(m, c->ds, 0x0696, 0);
        wr8(m, c->ds, 0x06C0, 0);
        wr8(m, c->ds, 0x06EA, 0);
        wr8(m, c->ds, 0x073E, 0);
        wr8(m, c->ds, 0x0768, 1);
        wr8(m, c->ds, 0x0792, 0);
        wr8(m, c->ds, 0x07BC, 0);
    }

    wr8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_0E), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_01), 0);
    for (;;) {
        compute_entry_di(m, c);
        uint8_t active = rd8(m, c->ds, (uint16_t)(c->di + 0x0642));
        cmp8(c, active, 0);
        if (active != 0) {
            push_al(m, c, 2);
            push_row_coord(m, c);
            push_al(m, c, 0x0F);
            push_ss_ptr(m, c, FP_LOCAL_110);
            compute_entry_di(m, c);
            push_al(m, c, rd8(m, c->ds, (uint16_t)(c->di + 0x061A)));
            if (!call_0AF8_0C3B(m, c, 0x0273))
                return false;
            if (!call_0709_0626(m, c, 0x0278))
                return false;

            push_al(m, c, 3);
            push_row_coord(m, c);
            push_al(m, c, 0x0A);
            push_ss_ptr(m, c, FP_LOCAL_110);
            compute_entry_di(m, c);
            c->di = add16(c, c->di, 0x0619);
            push16(m, c, c->ds);
            push16(m, c, c->di);
            c->ax = 2;
            push16(m, c, c->ax);
            compute_entry_di(m, c);
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x0619)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = dec16(c, c->ax);
            push16(m, c, c->ax);
            if (!call_0AF8_0B57(m, c, 0x02BB))
                return false;
            if (!call_0709_0626(m, c, 0x02C0))
                return false;

            uint8_t row = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_0E)));
            wr8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_0E), row);
        }

        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_01));
        cmp8(c, idx, 0x0A);
        if (idx == 0x0A)
            break;
        idx = inc8(c, idx);
        wr8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_01), idx);
    }
    wr8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_0F), 0);
    return true;
}

/* Main loop body. Returns false if a callee did not return. */
static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, 0x5376, 3);
    wr8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_10), 4);
    wr8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_0F), 1);
    wr8(m, c->ds, DS_470C, 0);
    wr8(m, c->ds, DS_49F3, 0);

    for (;;) {
        uint8_t redraw = rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_0F));
        cmp8(c, redraw, 0);
        if (redraw != 0) {
            if (!refresh_screen(m, c))
                return false;
        }

        /* Read one menu key via 03C5:002A. */
        if (!call_copy_cs_str(m, c, FP_LOCAL_23, 0x00E3, 0x02DF))
            return false;
        c->di = 0x05F0;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        push_al(m, c, 0x0D);
        push_al(m, c, 0);
        push_al(m, c, 0);
        push_al(m, c, 1);
        push_al(m, c, 0);
        push_ss_ptr(m, c, FP_LOCAL_03);
        if (!call_03C5_002A(m, c, 0x02FD))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_02), get_al(c));
        if (!call_03C5_002F(m, c, 0x0305))
            return false;

        uint8_t special = rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_03));
        cmp8(c, special, 0);
        if (special != 0) {
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_02)));
            push_cs_ptr(m, c, 0x00F6);
            if (!call_0AF8_0DC0(m, c, 0x0319))
                return false;
            if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
                push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_02)));
                if (!call_0085_0052(m, c, 0x0324))
                    return false;
                push_ds_pair(m, c, DS_5D92);
                if (!call_00BA_0767(m, c, 0x0331))
                    return false;
            }
            continue;
        }

        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_02)));
        push_cs_ptr(m, c, 0x0116);
        if (!call_0AF8_0DC0(m, c, 0x0342))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ flag_z(c))
            wr8(m, c->ds, DS_557D, 0);

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_02)));
        uint8_t key = get_al(c);

        cmp8(c, key, 0x43);
        if (key == 0x43) {
            uint8_t en = rd8(m, c->ds, 0x0642);
            cmp8(c, en, 0);
            if (en != 0 && !call_near_056C(m, c, 0x035B))
                return false;
        } else if ((cmp8(c, key, 0x44), key == 0x44)) {
            uint8_t en = rd8(m, c->ds, 0x066C);
            cmp8(c, en, 0);
            if (en != 0 && !call_near_1F37(m, c, 0x036D))
                return false;
        } else if ((cmp8(c, key, 0x4D), key == 0x4D)) {
            uint8_t en = rd8(m, c->ds, 0x0696);
            cmp8(c, en, 0);
            if (en != 0 && !call_near_209F(m, c, 0x037F))
                return false;
        } else if ((cmp8(c, key, 0x54), key == 0x54)) {
            uint8_t en = rd8(m, c->ds, 0x06C0);
            cmp8(c, en, 0);
            if (en != 0 && !call_near_29AE(m, c, 0x0391))
                return false;
        } else if ((cmp8(c, key, 0x56), key == 0x56)) {
            uint8_t en = rd8(m, c->ds, 0x06EA);
            cmp8(c, en, 0);
            if (en != 0) {
                push_ss_ptr(m, c, 0x04);
                if (!call_0085_0039(m, c, 0x03A9))
                    return false;
            }
        } else if ((cmp8(c, key, 0x41), key == 0x41)) {
            uint8_t en = rd8(m, c->ds, 0x0714);
            cmp8(c, en, 0);
            if (en != 0 && !call_near_306D(m, c, 0x03BB))
                return false;
        } else if ((cmp8(c, key, 0x52), key == 0x52)) {
            uint8_t en = rd8(m, c->ds, 0x073E);
            cmp8(c, en, 0);
            if (en != 0 && test_ds_pair_nz(m, c, DS_5D92)) {
                push_ds_pair(m, c, DS_5D92);
                if (!call_copy_cs_str(m, c, FP_LOCAL_11, 0x00E2, 0x03E9))
                    return false;
                if (!call_007C_0034(m, c, 0x03EE))
                    return false;
                push_al(m, c, 0);
                push_al(m, c, 1);
                if (!call_near_3291(m, c, 0x03F8))
                    return false;
            }
        } else if ((cmp8(c, key, 0x4C), key == 0x4C)) {
            uint8_t en = rd8(m, c->ds, 0x0768);
            cmp8(c, en, 0);
            if (en != 0) {
                if (!call_007C_0048(m, c, 0x040B))
                    return false;
                uint8_t r = rd8(m, c->ds, DS_49F3);
                cmp8(c, r, 0);
                if (r != 0) {
                    wr8(m, c->ds, 0x49F8, 1);
                    return true;
                }
            }
        } else if ((cmp8(c, key, 0x53), key == 0x53)) {
            uint8_t en = rd8(m, c->ds, 0x0792);
            cmp8(c, en, 0);
            if (en != 0 && test_ds_pair_nz(m, c, DS_5D96)) {
                if (!call_007C_004D(m, c, 0x0436))
                    return false;
            }
        } else if ((cmp8(c, key, 0x42), key == 0x42)) {
            uint8_t en = rd8(m, c->ds, 0x07BC);
            cmp8(c, en, 0);
            if (en != 0 && test_ds_pair_nz(m, c, DS_5D96)) {
                uint8_t v = rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_10));
                set_al(c, v);
                wr8(m, c->ds, DS_49F3, v);
                if (!call_03C5_002F(m, c, 0x0458))
                    return false;
                return true;
            }
        } else if ((cmp8(c, key, 0x45), key == 0x45)) {
            uint8_t en = rd8(m, c->ds, 0x07E6);
            cmp8(c, en, 0);
            if (en != 0) {
                if (!call_copy_cs_str(m, c, FP_LOCAL_1D, 0x0136, 0x0478))
                    return false;
                push_al(m, c, 0x0E);
                push_al(m, c, 0x0A);
                push_al(m, c, 0x0F);
                if (!call_03C5_0039(m, c, 0x0486))
                    return false;
                wr8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_02), get_al(c));
                uint8_t ans = rd8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_02));
                cmp8(c, ans, 0x59);
                if (ans == 0x59) {
                    for (;;) {
                        uint8_t s = rd8(m, c->ds, DS_557D);
                        cmp8(c, s, 0);
                        if (s != 0)
                            break;
                        if (!test_ds_pair_nz(m, c, DS_5D96))
                            break;
                        if (!call_007C_004D(m, c, 0x04A4))
                            return false;
                    }
                    if (!call_0899_0000(m, c, 0x04AB))
                        return false;
                }
            }
        } else if ((cmp8(c, key, 0x4A), key == 0x4A)) {
            push_ss_ptr(m, c, FP_LOCAL_110);
            c->ax = 1;
            push16(m, c, c->ax);
            if (!call_0AF8_16BC(m, c, 0x04C0))
                return false;
            push_cs_ptr(m, c, 0x0143);
            if (!call_0AF8_0C10(m, c, 0x04CA))
                return false;
            if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
                wr8(m, c->ds, DS_470C, 1);
                if (!call_copy_cs_str(m, c, FP_LOCAL_128, 0x0149, 0x04E1))
                    return false;
                if (!call_00BA_1693(m, c, 0x04E6))
                    return false;
            }
        }

        wr8(m, c->ss, (uint16_t)(c->bp - FP_LOCAL_0F), 1);
    }
}

static void ovl_006c_0161(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0128);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_006c_0161, 0x0161u, ovl_006c_0161)
