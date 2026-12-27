/* OVL_001C_2775, GAME.OVR unit 1Ch [2775h,2AA2h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(002B, 0098)
DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_FAR(00B0, 0039)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(0A40, 029C)
DOS16_CALL_FAR(0709, 0BF5)

/* Negative offsets from BP used more than once. */
static const uint16_t FRAME_B1     = 0x01;
static const uint16_t FRAME_B2     = 0x02;
static const uint16_t FRAME_B3     = 0x03;
static const uint16_t FRAME_B4     = 0x04;
static const uint16_t FRAME_B5     = 0x05;
static const uint16_t FRAME_B6     = 0x06;
static const uint16_t FRAME_B7     = 0x07;
static const uint16_t FRAME_B8     = 0x08;
static const uint16_t FRAME_B9     = 0x09;
static const uint16_t FRAME_BA     = 0x0A;
static const uint16_t FRAME_WC     = 0x0C;
static const uint16_t FRAME_NODE   = 0x10;
static const uint16_t FRAME_SCAN   = 0x14;
static const uint16_t FRAME_SAVED  = 0x18;
static const uint16_t FRAME_B19    = 0x19;
static const uint16_t FRAME_B1A    = 0x1A;
static const uint16_t FRAME_B1B    = 0x1B;
static const uint16_t FRAME_STR_23 = 0x23;
static const uint16_t FRAME_STR_36 = 0x36;
static const uint16_t FRAME_STR_3D = 0x3D;

/* DS addresses used more than once. */
static const uint16_t DS_PTR_49D6  = 0x49D6;
static const uint16_t DS_BYTE_49FF = 0x49FF;
static const uint16_t DS_PTR_5D92  = 0x5D92;
static const uint16_t DS_PTR_5D96  = 0x5D96;

static void wr_frame_ptr(machine *m, cpu *c, uint16_t neg, uint16_t off, uint16_t seg)
{
    wr16(m, c->ss, frame_below(c, neg), off);
    wr16(m, c->ss, (uint16_t)(frame_below(c, neg) + 2), seg);
}

static void push_frame_ptr(machine *m, cpu *c, uint16_t neg)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(frame_below(c, neg) + 2)));
    push16(m, c, rd16(m, c->ss, frame_below(c, neg)));
}

static void push_ds_ptr(machine *m, cpu *c, uint16_t ds_off)
{
    push16(m, c, rd16(m, c->ds, (uint16_t)(ds_off + 2)));
    push16(m, c, rd16(m, c->ds, ds_off));
}

static void copy_ds_ptr_to_frame(machine *m, cpu *c, uint16_t ds_off, uint16_t neg)
{
    c->ax = rd16(m, c->ds, ds_off);
    c->dx = rd16(m, c->ds, (uint16_t)(ds_off + 2));
    wr_frame_ptr(m, c, neg, c->ax, c->dx);
}

static void advance_node_ptr(machine *m, cpu *c, uint16_t neg)
{
    c->di = les(m, c, c->ss, frame_below(c, neg));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
    wr_frame_ptr(m, c, neg, c->ax, c->dx);
}

static bool call_b0_48_pair(machine *m, cpu *c, uint8_t a, uint8_t b, uint16_t ret_ip)
{
    push_byte_arg(m, c, a);
    push_byte_arg(m, c, b);
    return call_00B0_0048(m, c, ret_ip);
}

static bool call_2b_25_to_frame(machine *m, cpu *c, uint8_t arg, uint16_t dst_neg, uint16_t ret_ip)
{
    push_byte_arg(m, c, arg);
    if (!call_002B_0025(m, c, ret_ip))
        return false;
    wr8(m, c->ss, frame_below(c, dst_neg), get_al(c));
    return true;
}

static bool call_2b_98_frame(machine *m, cpu *c, uint16_t ptr_neg, uint16_t ret_ip)
{
    push16(m, c, rd16(m, c->ss, frame_below(c, FRAME_WC)));
    push_frame_ptr(m, c, ptr_neg);
    return call_002B_0098(m, c, ret_ip);
}

static bool copy_cs_str(machine *m, cpu *c, uint16_t dst_neg, uint16_t cs_off, uint16_t ret_ip)
{
    c->di = frame_below(c, dst_neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    return call_0AF8_0B0B(m, c, ret_ip);
}

static bool push_box_args(machine *m, cpu *c, uint8_t a4, uint8_t a5, uint16_t str_neg, uint16_t cs_off, uint16_t ret_ip)
{
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, a4);
    push_byte_arg(m, c, a5);
    return copy_cs_str(m, c, str_neg, cs_off, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    copy_ds_ptr_to_frame(m, c, DS_PTR_5D92, FRAME_SAVED);
    wr8(m, c->ss, frame_below(c, FRAME_B19), 0);
    wr8(m, c->ss, frame_below(c, FRAME_B1A), 0);
    copy_ds_ptr_to_frame(m, c, DS_PTR_5D96, FRAME_NODE);

    /* Read five bytes via call_002B_0025 after call_002B_002A(5). */
    push_byte_arg(m, c, 5);
    if (!call_002B_002A(m, c, 0x27A5))
        return false;
    if (!call_2b_25_to_frame(m, c, 1, FRAME_B1, 0x27AD))
        return false;
    if (!call_2b_25_to_frame(m, c, 2, FRAME_B2, 0x27B8))
        return false;
    if (!call_2b_25_to_frame(m, c, 3, FRAME_B3, 0x27C3))
        return false;
    if (!call_2b_25_to_frame(m, c, 4, FRAME_B7, 0x27CE))
        return false;
    if (!call_2b_25_to_frame(m, c, 5, FRAME_B6, 0x27D9))
        return false;

    if (!call_b0_48_pair(m, c, rd8(m, c->ss, frame_below(c, FRAME_B2)),
                         rd8(m, c->ss, frame_below(c, FRAME_B3)), 0x27E9))
        return false;
    set_ah(c, 0);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, frame_below(c, FRAME_B7)));
    set_ah(c, 0);
    c->ax = add16(c, c->ax, c->dx);
    wr16(m, c->ss, frame_below(c, FRAME_WC), c->ax);

    /* Check bit 0x40 of FRAME_B1. */
    set_al(c, rd8(m, c->ss, frame_below(c, FRAME_B1)));
    set_al(c, and8(c, get_al(c), 0x40));
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        wr8(m, c->ss, frame_below(c, FRAME_B1A), 1);
    } else {
        push_byte_arg(m, c, 1);
        c->di = les(m, c, c->ds, DS_PTR_49D6);
        push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x67C)));
        if (!call_00B0_0048(m, c, 0x2818))
            return false;
        wr8(m, c->ss, frame_below(c, FRAME_B8), get_al(c));
    }

    /* Check bit 0x80 of FRAME_B1. */
    set_al(c, rd8(m, c->ss, frame_below(c, FRAME_B1)));
    set_al(c, and8(c, get_al(c), 0x80));
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        set_al(c, rd8(m, c->ss, frame_below(c, FRAME_B1)));
        wr8(m, c->ss, frame_below(c, FRAME_B5), and8(c, get_al(c), 0x1F));
        set_al(c, rd8(m, c->ss, frame_below(c, FRAME_B6)));
        wr8(m, c->ss, frame_below(c, FRAME_B9), and8(c, get_al(c), 0x07));

        uint8_t b1a = rd8(m, c->ss, frame_below(c, FRAME_B1A));
        cmp8(c, b1a, 0);
        if (b1a != 0) {
            for (;;) {
                c->ax = rd16(m, c->ss, frame_below(c, FRAME_NODE));
                c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(frame_below(c, FRAME_NODE) + 2)));
                if (c->ax == 0)
                    break;
                set_al(c, rd8(m, c->ss, frame_below(c, FRAME_B1)));
                set_al(c, and8(c, get_al(c), 0x20));
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) != 0) {
                    if (!call_2b_98_frame(m, c, FRAME_NODE, 0x285C))
                        return false;
                } else {
                    push_frame_ptr(m, c, FRAME_NODE);
                    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, FRAME_B9)));
                    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, FRAME_B5)));
                    if (!call_00B0_0043(m, c, 0x2871))
                        return false;
                    set_al(c, or8(c, get_al(c), get_al(c)));
                    if (get_al(c) == 0) {
                        if (!call_2b_98_frame(m, c, FRAME_NODE, 0x2883))
                            return false;
                    }
                }
                advance_node_ptr(m, c, FRAME_NODE);
            }
        } else {
            set_al(c, rd8(m, c->ss, frame_below(c, FRAME_B6)));
            set_al(c, and8(c, get_al(c), 0x80));
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) != 0) {
                bool do_apply = false;
                uint8_t b9 = rd8(m, c->ss, frame_below(c, FRAME_B9));
                cmp8(c, b9, 0);
                if (b9 == 0) {
                    do_apply = true;
                } else {
                    push_ds_ptr(m, c, DS_PTR_5D92);
                    set_al(c, rd8(m, c->ss, frame_below(c, FRAME_B9)));
                    set_ah(c, 0);
                    c->ax = dec16(c, c->ax);
                    push16(m, c, c->ax);
                    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, FRAME_B5)));
                    if (!call_00B0_0043(m, c, 0x28C2))
                        return false;
                    set_al(c, or8(c, get_al(c), get_al(c)));
                    if (get_al(c) == 0)
                        do_apply = true;
                }
                if (do_apply) {
                    push16(m, c, rd16(m, c->ss, frame_below(c, FRAME_WC)));
                    push_ds_ptr(m, c, DS_PTR_5D92);
                    if (!call_002B_0098(m, c, 0x28D6))
                        return false;
                }
            } else {
                uint8_t lim = rd8(m, c->ss, frame_below(c, FRAME_B8));
                wr8(m, c->ss, frame_below(c, FRAME_B1B), lim);
                set_al(c, 2);
                cmp8(c, 2, lim);
                if (2 <= lim) {
                    wr8(m, c->ss, frame_below(c, FRAME_B4), 2);
                    for (;;) {
                        advance_node_ptr(m, c, FRAME_NODE);
                        uint8_t cur = rd8(m, c->ss, frame_below(c, FRAME_B4));
                        set_al(c, cur);
                        uint8_t end = rd8(m, c->ss, frame_below(c, FRAME_B1B));
                        cmp8(c, cur, end);
                        if (cur == end)
                            break;
                        wr8(m, c->ss, frame_below(c, FRAME_B4), inc8(c, cur));
                    }
                }
                push_frame_ptr(m, c, FRAME_NODE);
                push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, FRAME_B9)));
                push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, FRAME_B5)));
                if (!call_00B0_0043(m, c, 0x291B))
                    return false;
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) == 0) {
                    if (!call_2b_98_frame(m, c, FRAME_NODE, 0x292D))
                        return false;
                }
            }
        }
    } else {
        uint8_t lim = rd8(m, c->ss, frame_below(c, FRAME_B1));
        wr8(m, c->ss, frame_below(c, FRAME_B1B), lim);
        set_al(c, 1);
        cmp8(c, 1, lim);
        if (1 <= lim) {
            wr8(m, c->ss, frame_below(c, FRAME_B4), 1);
            for (;;) {
                copy_ds_ptr_to_frame(m, c, DS_PTR_5D96, FRAME_NODE);
                push_byte_arg(m, c, 1);
                c->di = les(m, c, c->ds, DS_PTR_49D6);
                push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x67C)));
                if (!call_00B0_0048(m, c, 0x2967))
                    return false;
                wr8(m, c->ss, frame_below(c, FRAME_B8), get_al(c));
                wr8(m, c->ss, frame_below(c, FRAME_BA), 1);
                for (;;) {
                    uint8_t a = rd8(m, c->ss, frame_below(c, FRAME_BA));
                    set_al(c, a);
                    uint8_t b = rd8(m, c->ss, frame_below(c, FRAME_B8));
                    cmp8(c, a, b);
                    if (a >= b)
                        break;
                    advance_node_ptr(m, c, FRAME_NODE);
                    wr8(m, c->ss, frame_below(c, FRAME_BA), inc8(c, rd8(m, c->ss, frame_below(c, FRAME_BA))));
                }
                push_frame_ptr(m, c, FRAME_NODE);
                push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, FRAME_B6)));
                if (!call_00B0_0039(m, c, 0x299D))
                    return false;
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) != 0) {
                    if (!call_2b_98_frame(m, c, FRAME_NODE, 0x29AF))
                        return false;
                }
                if (!call_b0_48_pair(m, c, rd8(m, c->ss, frame_below(c, FRAME_B2)),
                                     rd8(m, c->ss, frame_below(c, FRAME_B3)), 0x29BC))
                    return false;
                set_ah(c, 0);
                c->dx = c->ax;
                set_al(c, rd8(m, c->ss, frame_below(c, FRAME_B7)));
                set_ah(c, 0);
                c->ax = add16(c, c->ax, c->dx);
                wr16(m, c->ss, frame_below(c, FRAME_WC), c->ax);

                uint8_t cur = rd8(m, c->ss, frame_below(c, FRAME_B4));
                set_al(c, cur);
                uint8_t end = rd8(m, c->ss, frame_below(c, FRAME_B1B));
                cmp8(c, cur, end);
                if (cur == end)
                    break;
                wr8(m, c->ss, frame_below(c, FRAME_B4), inc8(c, cur));
            }
        }
    }

    /* Check whether any node in DS:5D96 has byte at +0x10D nonzero. */
    copy_ds_ptr_to_frame(m, c, DS_PTR_5D96, FRAME_SCAN);
    wr8(m, c->ds, DS_BYTE_49FF, 1);
    for (;;) {
        c->ax = rd16(m, c->ss, frame_below(c, FRAME_SCAN));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(frame_below(c, FRAME_SCAN) + 2)));
        if (c->ax == 0)
            break;
        c->di = les(m, c, c->ss, frame_below(c, FRAME_SCAN));
        uint8_t fl = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
        cmp8(c, fl, 0);
        if (fl != 0)
            wr8(m, c->ds, DS_BYTE_49FF, 0);
        advance_node_ptr(m, c, FRAME_SCAN);
    }

    uint8_t f49ff = rd8(m, c->ds, DS_BYTE_49FF);
    cmp8(c, f49ff, 0);
    if (f49ff != 0) {
        if (!push_box_args(m, c, 0, 0x0F, FRAME_STR_23, 0x272D, 0x2A3C))
            return false;
        if (!call_03F1_02E8(m, c, 0x2A41))
            return false;
        wr8(m, c->ds, 0x5E24, 2);
        wr8(m, c->ds, 0x5E25, 2);
        if (!push_box_args(m, c, 0x0A, 1, FRAME_STR_36, 0x2736, 0x2A6C))
            return false;
        if (!call_0709_0768(m, c, 0x2A71))
            return false;
        c->ax = 0x0BB8;
        push16(m, c, c->ax);
        if (!call_0A40_029C(m, c, 0x2A7A))
            return false;
    }

    c->ax = rd16(m, c->ss, frame_below(c, FRAME_SAVED));
    c->dx = rd16(m, c->ss, (uint16_t)(frame_below(c, FRAME_SAVED) + 2));
    wr16(m, c->ds, DS_PTR_5D92, c->ax);
    wr16(m, c->ds, (uint16_t)(DS_PTR_5D92 + 2), c->dx);
    push_byte_arg(m, c, 0x0F);
    if (!copy_cs_str(m, c, FRAME_STR_3D, 0x2752, 0x2A99))
        return false;
    return call_0709_0BF5(m, c, 0x2A9E);
}

static void ovl_001c_2775(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x3E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_2775, 0x2775u, ovl_001c_2775)
