/* OVL_03C6_0E11, GAME.OVR unit 3C6h [0E11h,10A7h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(08AE, 01A5)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_NEAR(0C5F)
DOS16_CALL_NEAR(0BE7)
DOS16_CALL_NEAR(0C0F)
DOS16_CALL_NEAR(071A)
DOS16_CALL_NEAR(0996)
DOS16_CALL_NEAR(052B)
DOS16_CALL_NEAR(0000)
DOS16_CALL_FAR(0464, 0D71)
DOS16_CALL_FAR(0464, 1B52)
DOS16_CALL_NEAR(03A0)

/* Positive stack-frame argument offsets. */
enum {
    ARG_PTR_OFF = 0x06,
    ARG_PTR_SEG = 0x08
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_VAL_1 = 0x01,
    LOC_IDX = 0x02,
    LOC_OUT_3 = 0x03,
    LOC_OUT_4 = 0x04,
    LOC_BASE_5 = 0x05,
    LOC_BASE_6 = 0x06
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

static void push_al(machine *m, cpu *c, uint8_t val)
{
    set_al(c, val);
    push16(m, c, c->ax);
}

static void push_arg_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_OFF)));
}

static uint16_t mul7_di(cpu *c, uint8_t idx, bool sign_ext)
{
    set_al(c, idx);
    if (sign_ext)
        cbw(c);
    else
        set_ah(c, 0);
    c->dx = 7;
    mul16(c, c->dx);
    c->di = c->ax;
    return c->di;
}

static uint16_t cell_offset(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame_off(c, LOC_BASE_5)));
    cbw(c);
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, frame_off(c, LOC_BASE_6)));
    cbw(c);
    c->dx = 0x32;
    mul16(c, c->dx);
    c->di = les(m, c, c->ds, 0x6716);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->cx);
    return c->di;
}

static uint16_t mul3_coord(machine *m, cpu *c, uint16_t local_neg, uint16_t table_base)
{
    set_al(c, rd8(m, c->ss, frame_off(c, local_neg)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, frame_off(c, LOC_VAL_1)));
    set_ah(c, 0);
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + table_base)));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    return c->ax;
}

static bool search_existing(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_off(c, LOC_IDX), 1);
    for (;;) {
        uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
        cmp8(c, idx, 9);
        if (idx >= 9)
            break;

        mul7_di(c, rd8(m, c->ds, 0x70C7), true);
        c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x66D6));
        c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x66D8));
        uint16_t arg_seg = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_SEG));
        cmp16(c, c->dx, arg_seg);
        if (c->dx == arg_seg) {
            uint16_t arg_off = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_OFF));
            cmp16(c, c->ax, arg_off);
            if (c->ax == arg_off)
                break;
        }
        wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, rd8(m, c->ss, frame_off(c, LOC_IDX))));
    }
    uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
    cmp8(c, idx, 9);
    return idx >= 9;
}

static bool draw_cells(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_off(c, LOC_IDX), 0);
    for (;;) {
        set_al(c, rd8(m, c->ss, frame_off(c, LOC_VAL_1)));
        set_ah(c, 0);
        c->di = shl16(c, c->ax, 1);
        c->di = shl16(c, c->di, 1);
        push_al(m, c, rd8(m, c->ds, (uint16_t)(c->di + 0x5F2A)));
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
        push_ss_local(m, c, LOC_OUT_3);
        push_ss_local(m, c, LOC_OUT_4);
        if (!call_near_0000(m, c, 0x0EEF))
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push16(m, c, mul3_coord(m, c, LOC_OUT_3, 0x604A));
            push16(m, c, mul3_coord(m, c, LOC_OUT_4, 0x6092));
            push_al(m, c, 0);
            push_al(m, c, 5);
            push16(m, c, rd16(m, c->ds, 0x5F1C));
            push16(m, c, rd16(m, c->ds, 0x5F1A));
            push16(m, c, rd16(m, c->ds, 0x4A22));
            push16(m, c, rd16(m, c->ds, 0x4A20));
            if (!call_0464_0D71(m, c, 0x0F44))
                return false;
        }

        uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
        cmp8(c, idx, 3);
        if (idx == 3)
            break;
        wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, idx));
    }
    return call_0464_1B52(m, c, 0x0F4F);
}

static void record_entry(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_OFF));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t flag = rd8(m, c->es, (uint16_t)(c->di + 0x13));
    cmp8(c, flag, 0);
    if (flag != 0)
        return;

    wr8(m, c->ds, 0x6715, inc8(c, rd8(m, c->ds, 0x6715)));
    cell_offset(m, c);
    set_cl(c, rd8(m, c->es, (uint16_t)(c->di + 7)));
    mul7_di(c, rd8(m, c->ds, 0x6715), false);
    wr8(m, c->ds, (uint16_t)(c->di + 0x66DC), get_cl(c));

    cell_offset(m, c);
    uint8_t cell = rd8(m, c->es, (uint16_t)(c->di + 7));
    cmp8(c, cell, 0x1E);
    if (cell != 0x1E) {
        cell_offset(m, c);
        wr8(m, c->es, (uint16_t)(c->di + 7), 0x1F);
    }

    c->cx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_OFF));
    c->bx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_SEG));
    mul7_di(c, rd8(m, c->ds, 0x6715), false);
    wr16(m, c->ds, (uint16_t)(c->di + 0x66D6), c->cx);
    wr16(m, c->ds, (uint16_t)(c->di + 0x66D8), c->bx);

    set_cl(c, rd8(m, c->ss, frame_off(c, LOC_BASE_5)));
    mul7_di(c, rd8(m, c->ds, 0x6715), false);
    wr8(m, c->ds, (uint16_t)(c->di + 0x66DA), get_cl(c));

    set_cl(c, rd8(m, c->ss, frame_off(c, LOC_BASE_6)));
    mul7_di(c, rd8(m, c->ds, 0x6715), false);
    wr8(m, c->ds, (uint16_t)(c->di + 0x66DB), get_cl(c));
}

static void clear_arg_fields(machine *m, cpu *c)
{
    static const uint16_t offs[4] = { 3, 6, 0, 7 };
    for (int i = 0; i < 4; i++) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_OFF));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + offs[i]), 0);
    }
}

static bool body(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    if (!call_08AE_01A5(m, c, 0x0E1F))
        return false;

    uint8_t mode = rd8(m, c->ds, 0x49F3);
    cmp8(c, mode, 5);
    if (mode != 5) {
        push16(m, c, rd16(m, c->ds, 0x261E));
        if (!call_08AE_00DC(m, c, 0x0E2F))
            return false;
        if (!call_0709_0DBE(m, c, 0x0E34))
            return false;
        c->ax = 0x000A;
        push16(m, c, c->ax);
        return call_08AE_01A5(m, c, 0x10A1);
    }

    if (!search_existing(m, c))
        return true;

    push_arg_ptr(m, c);
    if (!call_near_0C5F(m, c, 0x0E76))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_VAL_1), get_al(c));

    push_arg_ptr(m, c);
    if (!call_near_0BE7(m, c, 0x0E83))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_BASE_5), get_al(c));

    push_arg_ptr(m, c);
    if (!call_near_0C0F(m, c, 0x0E90))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_BASE_6), get_al(c));

    push_arg_ptr(m, c);
    push_al(m, c, 1);
    if (!call_near_071A(m, c, 0x0EA0))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) {
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_BASE_5)));
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_BASE_6)));
        push_al(m, c, 3);
        push_al(m, c, 8);
        if (!call_near_0996(m, c, 0x0EB6))
            return false;
    }

    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_VAL_1)));
    if (!call_near_052B(m, c, 0x0EC4))
        return false;

    if (!draw_cells(m, c))
        return false;

    record_entry(m, c);

    push16(m, c, rd16(m, c->ds, 0x261E));
    if (!call_08AE_00DC(m, c, 0x1013))
        return false;
    if (!call_0709_0DBE(m, c, 0x1018))
        return false;

    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_VAL_1)));
    if (!call_near_052B(m, c, 0x1026))
        return false;

    push_arg_ptr(m, c);
    if (!call_near_0C5F(m, c, 0x1030))
        return false;
    set_ah(c, 0);
    c->di = shl16(c, c->ax, 1);
    c->di = shl16(c, c->di, 1);
    wr8(m, c->ds, (uint16_t)(c->di + 0x5F2A), 0);

    if (!call_near_03A0(m, c, 0x1041))
        return false;

    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2)));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);

    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);
    push_al(m, c, 3);
    push_al(m, c, 8);
    if (!call_near_0996(m, c, 0x1065))
        return false;

    clear_arg_fields(m, c);

    c->ax = 0x000A;
    push16(m, c, c->ax);
    return call_08AE_01A5(m, c, 0x10A1);
}

static void ovl_03c6_0e11(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_03c6_0e11, 0x0E11u, ovl_03c6_0e11)
