/* OVL_001C_10D1, GAME.OVR unit 1Ch [10D1h,125Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(002B, 0061)
DOS16_CALL_FAR(002B, 0052)
DOS16_CALL_FAR(0709, 0DD3)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_VAL_1 = 0x01,
    LOC_RES_2 = 0x02,
    LOC_IDX = 0x03,
    LOC_FLAG_5 = 0x05,
    LOC_STR_38 = 0x38,
    LOC_HANDLE = 0x3A,
    LOC_B3B = 0x3B,
    LOC_B3C = 0x3C,
    LOC_B3D = 0x3D,
    LOC_B3E = 0x3E,
    LOC_LIMIT = 0x3F,
    LOC_STR_13E = 0x13E,
    LOC_STR_13F = 0x13F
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

static void push_ds_table_6fc8(machine *m, cpu *c, uint8_t idx)
{
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 8);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, 0x6FC8);
    push16(m, c, c->ds);
    push16(m, c, c->di);
}

static bool build_menu_string(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame_off(c, LOC_VAL_1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = dec16(c, c->ax);
    wr8(m, c->ss, frame_off(c, LOC_LIMIT), get_al(c));

    set_al(c, 1);
    uint8_t lim = rd8(m, c->ss, frame_off(c, LOC_LIMIT));
    cmp8(c, get_al(c), lim);
    if (get_al(c) <= lim) {
        wr8(m, c->ss, frame_off(c, LOC_IDX), get_al(c));
        for (;;) {
            push_ss_local(m, c, LOC_STR_13F);
            push_ss_local(m, c, LOC_STR_38);
            if (!call_0AF8_0B0B(m, c, 0x1197))
                return false;
            push_cs_off(m, c, 0x10CD);
            if (!call_0AF8_0B98(m, c, 0x11A1))
                return false;
            push_ds_table_6fc8(m, c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
            if (!call_0AF8_0B98(m, c, 0x11B7))
                return false;
            push_cs_off(m, c, 0x10CF);
            if (!call_0AF8_0B98(m, c, 0x11C1))
                return false;
            push_ss_local(m, c, LOC_STR_38);
            c->ax = 0x0032;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x11CF))
                return false;

            uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
            set_al(c, idx);
            lim = rd8(m, c->ss, frame_off(c, LOC_LIMIT));
            cmp8(c, idx, lim);
            if (idx == lim)
                break;
            wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, idx));
        }
    }

    push_ss_local(m, c, LOC_STR_13E);
    push_ss_local(m, c, LOC_STR_38);
    if (!call_0AF8_0B0B(m, c, 0x11E7))
        return false;
    push_cs_off(m, c, 0x10CD);
    if (!call_0AF8_0B98(m, c, 0x11F1))
        return false;
    push_ds_table_6fc8(m, c, rd8(m, c->ss, frame_off(c, LOC_VAL_1)));
    if (!call_0AF8_0B98(m, c, 0x1207))
        return false;
    push_ss_local(m, c, LOC_STR_38);
    c->ax = 0x0032;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, 0x1215);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_off(c, LOC_FLAG_5), 0);
    wr8(m, c->ss, frame_off(c, LOC_STR_38), 0);

    push_al(m, c, 2);
    if (!call_002B_002A(m, c, 0x10E8))
        return false;

    push_al(m, c, rd8(m, c->ds, 0x7086));
    push_al(m, c, rd8(m, c->ds, 0x7046));
    if (!call_002B_004D(m, c, 0x10F5))
        return false;
    wr16(m, c->ss, frame_off(c, LOC_HANDLE), c->ax);

    push_al(m, c, 2);
    if (!call_002B_0025(m, c, 0x1100))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_VAL_1), get_al(c));

    wr16(m, c->ds, 0x49ED, dec16(c, rd16(m, c->ds, 0x49ED)));

    push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_VAL_1)));
    if (!call_002B_002A(m, c, 0x1110))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_STR_38), 0);

    uint8_t val1 = rd8(m, c->ss, frame_off(c, LOC_VAL_1));
    cmp8(c, val1, 1);
    if (val1 == 1) {
        wr8(m, c->ss, frame_off(c, LOC_B3B), 1);
        wr8(m, c->ss, frame_off(c, LOC_B3D), 0x0F);
        wr8(m, c->ss, frame_off(c, LOC_B3E), 0x0F);
        c->di = 0x70C8;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        push_cs_off(m, c, 0x1085);
        if (!call_0AF8_0C10(m, c, 0x1135))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0C10 */ flag_z(c)) {
            push_cs_off(m, c, 0x10AA);
            c->di = 0x70C8;
            push16(m, c, c->ds);
            push16(m, c, c->di);
            c->ax = 0x00FF;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x114A))
                return false;
        }
    } else {
        wr8(m, c->ss, frame_off(c, LOC_B3B), 0);
        wr8(m, c->ss, frame_off(c, LOC_B3D), 0x0F);
        wr8(m, c->ss, frame_off(c, LOC_B3E), 0x0A);
    }

    uint8_t b84e0 = rd8(m, c->ds, 0x84E0);
    cmp8(c, b84e0, 0);
    if (b84e0 == 0) {
        set_al(c, 0);
    } else {
        uint8_t b84e1 = rd8(m, c->ds, 0x84E1);
        cmp8(c, b84e1, 0);
        set_al(c, (b84e1 != 0) ? 1 : 0);
    }
    wr8(m, c->ss, frame_off(c, LOC_B3C), get_al(c));

    if (!build_menu_string(m, c))
        return false;

    push_ss_local(m, c, LOC_FLAG_5);
    push_ss_local(m, c, LOC_STR_38);
    push_al(m, c, 0x0D);
    push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_B3E)));
    push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_B3D)));
    push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_B3B)));
    push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_B3C)));
    if (!call_002B_0061(m, c, 0x1237))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_RES_2), get_al(c));

    push16(m, c, rd16(m, c->ss, frame_off(c, LOC_HANDLE)));
    set_al(c, rd8(m, c->ss, frame_off(c, LOC_RES_2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);
    if (!call_002B_0052(m, c, 0x1248))
        return false;

    push_al(m, c, 0);
    push_al(m, c, 0x18);
    push_al(m, c, 0x27);
    push_al(m, c, 0x18);
    return call_0709_0DD3(m, c, 0x1259);
}

static void ovl_001c_10d1(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0140);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_10d1, 0x10D1u, ovl_001c_10d1)
