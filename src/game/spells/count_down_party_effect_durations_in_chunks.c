/* OVL_007D_0000, GAME.OVR unit 7Dh [0000h,02F2h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(00B0, 002A)

/* Positive stack-frame argument offsets. */
enum {
    ARG_COUNT = 0x06,
    ARG_BASE = 0x08
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_STEP_IDX = 0x01,
    LOC_IDX = 0x02,
    LOC_CHUNK = 0x03,
    LOC_AMOUNT = 0x05,
    LOC_OUTER_OFF = 0x09,
    LOC_OUTER_SEG = 0x07,
    LOC_AT_TAIL = 0x0A,
    LOC_ANY_SET = 0x0B,
    LOC_TAIL_OFF = 0x0F,
    LOC_TAIL_SEG = 0x0D,
    LOC_PREV_OFF = 0x13,
    LOC_PREV_SEG = 0x11,
    LOC_NEXT_OFF = 0x17,
    LOC_NEXT_SEG = 0x15,
    LOC_CUR_OFF = 0x1B,
    LOC_CUR_SEG = 0x19
};

static uint16_t rd_local16(machine *m, cpu *c, uint16_t neg)
{
    return rd16(m, c->ss, frame_below(c, neg));
}

static uint8_t rd_local8(machine *m, cpu *c, uint16_t neg)
{
    return rd8(m, c->ss, frame_below(c, neg));
}

static void wr_local16(machine *m, cpu *c, uint16_t neg, uint16_t val)
{
    wr16(m, c->ss, frame_below(c, neg), val);
}

static void wr_local8(machine *m, cpu *c, uint16_t neg, uint8_t val)
{
    wr8(m, c->ss, frame_below(c, neg), val);
}

static void store_far_local(machine *m, cpu *c, uint16_t off_neg, uint16_t seg_neg,
                            uint16_t off_val, uint16_t seg_val)
{
    wr_local16(m, c, off_neg, off_val);
    wr_local16(m, c, seg_neg, seg_val);
}

static uint16_t load_far_local_or(machine *m, cpu *c, uint16_t off_neg, uint16_t seg_neg)
{
    c->ax = rd_local16(m, c, off_neg);
    c->ax = or16(c, c->ax, rd_local16(m, c, seg_neg));
    return c->ax;
}

static void load_far_field(machine *m, cpu *c, uint16_t ptr_neg, uint16_t field_off)
{
    c->di = les(m, c, c->ss, frame_below(c, ptr_neg));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + field_off));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + field_off + 2));
}

/* Check DS:49F3; if not 2, fill DS:471E (0x48 bytes) with 1, else scan DS:471D+i. */
static int check_or_fill_table(machine *m, cpu *c)
{
    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 2);
    if (mode != 2) {
        c->di = 0x471E;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        c->ax = 0x0048;
        push16(m, c, c->ax);
        set_al(c, 1);
        push16(m, c, c->ax);
        if (!call_0AF8_16A8(m, c, 0x001E))
            return -1;
        return 1;
    }

    wr_local8(m, c, LOC_ANY_SET, 0);
    wr_local8(m, c, LOC_IDX, 1);
    for (;;) {
        set_al(c, rd_local8(m, c, LOC_IDX));
        set_ah(c, 0);
        c->di = c->ax;
        uint8_t entry = rd8(m, c->ds, (uint16_t)(c->di + 0x471D));
        cmp8(c, entry, 0);
        if (entry != 0)
            wr_local8(m, c, LOC_ANY_SET, 1);

        uint8_t next_idx = inc8(c, rd_local8(m, c, LOC_IDX));
        wr_local8(m, c, LOC_IDX, next_idx);

        uint8_t found = rd_local8(m, c, LOC_ANY_SET);
        cmp8(c, found, 0);
        if (found != 0)
            break;

        set_al(c, rd_local8(m, c, LOC_IDX));
        set_ah(c, 0);
        c->di = les(m, c, c->ds, 0x49D6);
        uint16_t limit = rd16(m, c->es, (uint16_t)(c->di + 0x067C));
        cmp16(c, c->ax, limit);
        if (c->ax > limit)
            break;
    }

    uint8_t found = rd_local8(m, c, LOC_ANY_SET);
    cmp8(c, found, 0);
    return (found != 0) ? 1 : 0;
}

/* Compute word [bp-5] = [bp+8] * product of DS:[363A + 2*(i-1)] for i = [bp+6] down to 2. */
static void compute_amount(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BASE)));
    set_ah(c, 0);
    wr_local16(m, c, LOC_AMOUNT, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_COUNT)));
    wr_local8(m, c, LOC_STEP_IDX, get_al(c));

    for (;;) {
        int8_t step = (int8_t)rd_local8(m, c, LOC_STEP_IDX);
        cmp8(c, (uint8_t)step, 1);
        if (step <= 1)
            break;

        set_al(c, dec8(c, rd_local8(m, c, LOC_STEP_IDX)));
        cbw(c);
        c->di = shl16(c, c->ax, 1);
        c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x363A));
        mul16(c, rd_local16(m, c, LOC_AMOUNT));
        wr_local16(m, c, LOC_AMOUNT, c->ax);

        set_al(c, dec8(c, rd_local8(m, c, LOC_STEP_IDX)));
        wr_local8(m, c, LOC_STEP_IDX, get_al(c));
    }
}

/* Walk LOC_TAIL along es:[di+5..7] until the next pointer is null. */
static void find_tail(machine *m, cpu *c)
{
    load_far_field(m, c, LOC_OUTER_OFF, 0x7F);
    c->ax = or16(c, c->ax, c->dx);
    if (c->ax == 0)
        return;

    for (;;) {
        load_far_field(m, c, LOC_TAIL_OFF, 5);
        c->ax = or16(c, c->ax, c->dx);
        if (c->ax == 0)
            break;
        load_far_field(m, c, LOC_TAIL_OFF, 5);
        store_far_local(m, c, LOC_TAIL_OFF, LOC_TAIL_SEG, c->ax, c->dx);
    }
}

/* Set LOC_PREV to the node before LOC_CUR (or LOC_CUR itself if at head). */
static void update_prev_node(machine *m, cpu *c)
{
    load_far_field(m, c, LOC_OUTER_OFF, 0x7F);
    store_far_local(m, c, LOC_PREV_OFF, LOC_PREV_SEG, c->ax, c->dx);

    for (;;) {
        if (load_far_local_or(m, c, LOC_PREV_OFF, LOC_PREV_SEG) == 0)
            break;

        c->ax = rd_local16(m, c, LOC_PREV_OFF);
        c->dx = rd_local16(m, c, LOC_PREV_SEG);
        uint16_t cur_seg = rd_local16(m, c, LOC_CUR_SEG);
        cmp16(c, c->dx, cur_seg);
        if (c->dx == cur_seg) {
            uint16_t cur_off = rd_local16(m, c, LOC_CUR_OFF);
            cmp16(c, c->ax, cur_off);
            if (c->ax == cur_off)
                break;
        }

        load_far_field(m, c, LOC_PREV_OFF, 5);
        cur_seg = rd_local16(m, c, LOC_CUR_SEG);
        cmp16(c, c->dx, cur_seg);
        if (c->dx == cur_seg) {
            uint16_t cur_off = rd_local16(m, c, LOC_CUR_OFF);
            cmp16(c, c->ax, cur_off);
            if (c->ax == cur_off)
                break;
        }

        load_far_field(m, c, LOC_PREV_OFF, 5);
        store_far_local(m, c, LOC_PREV_OFF, LOC_PREV_SEG, c->ax, c->dx);
    }
}

/* Process one outer node's inner list (0x00C5..0x02BF). */
static bool process_outer_node(machine *m, cpu *c)
{
    set_al(c, rd_local8(m, c, LOC_IDX));
    set_ah(c, 0);
    c->di = c->ax;
    uint8_t flag = rd8(m, c->ds, (uint16_t)(c->di + 0x471D));
    cmp8(c, flag, 0);
    if (flag == 0)
        return true;

    set_al(c, rd_local8(m, c, LOC_IDX));
    set_ah(c, 0);
    c->di = c->ax;
    wr8(m, c->ds, (uint16_t)(c->di + 0x471D), 0);

    load_far_field(m, c, LOC_OUTER_OFF, 0x7F);
    store_far_local(m, c, LOC_CUR_OFF, LOC_CUR_SEG, c->ax, c->dx);
    load_far_field(m, c, LOC_OUTER_OFF, 0x7F);
    store_far_local(m, c, LOC_TAIL_OFF, LOC_TAIL_SEG, c->ax, c->dx);
    load_far_field(m, c, LOC_OUTER_OFF, 0x7F);
    store_far_local(m, c, LOC_PREV_OFF, LOC_PREV_SEG, c->ax, c->dx);
    load_far_field(m, c, LOC_PREV_OFF, 5);
    store_far_local(m, c, LOC_NEXT_OFF, LOC_NEXT_SEG, c->ax, c->dx);

    find_tail(m, c);
    wr_local8(m, c, LOC_AT_TAIL, 0);

    for (;;) {
        if (load_far_local_or(m, c, LOC_CUR_OFF, LOC_CUR_SEG) == 0)
            break;
        uint8_t at_tail = rd_local8(m, c, LOC_AT_TAIL);
        cmp8(c, at_tail, 0);
        if (at_tail != 0)
            break;

        c->ax = rd_local16(m, c, LOC_CUR_OFF);
        c->dx = rd_local16(m, c, LOC_CUR_SEG);
        uint16_t tail_seg = rd_local16(m, c, LOC_TAIL_SEG);
        cmp16(c, c->dx, tail_seg);
        if (c->dx == tail_seg) {
            uint16_t tail_off = rd_local16(m, c, LOC_TAIL_OFF);
            cmp16(c, c->ax, tail_off);
            if (c->ax == tail_off)
                wr_local8(m, c, LOC_AT_TAIL, 1);
        }

        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        uint16_t cur_val = rd16(m, c->es, (uint16_t)(c->di + 1));
        cmp16(c, cur_val, 0);
        if (cur_val == 0) {
            load_far_field(m, c, LOC_CUR_OFF, 5);
            store_far_local(m, c, LOC_CUR_OFF, LOC_CUR_SEG, c->ax, c->dx);
        } else {
            set_al(c, rd_local8(m, c, LOC_CHUNK));
            set_ah(c, 0);
            c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
            cur_val = rd16(m, c->es, (uint16_t)(c->di + 1));
            cmp16(c, c->ax, cur_val);
            if (c->ax < cur_val) {
                set_al(c, rd_local8(m, c, LOC_CHUNK));
                set_ah(c, 0);
                c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
                uint16_t rem = sub16(c, rd16(m, c->es, (uint16_t)(c->di + 1)), c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 1), rem);
                set_al(c, rd_local8(m, c, LOC_IDX));
                set_ah(c, 0);
                c->di = c->ax;
                wr8(m, c->ds, (uint16_t)(c->di + 0x471D), 1);
                load_far_field(m, c, LOC_CUR_OFF, 5);
                store_far_local(m, c, LOC_CUR_OFF, LOC_CUR_SEG, c->ax, c->dx);
            } else {
                load_far_field(m, c, LOC_CUR_OFF, 5);
                store_far_local(m, c, LOC_NEXT_OFF, LOC_NEXT_SEG, c->ax, c->dx);
                push16(m, c, rd_local16(m, c, LOC_OUTER_SEG));
                push16(m, c, rd_local16(m, c, LOC_OUTER_OFF));
                c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
                set_al(c, rd8(m, c->es, c->di));
                push16(m, c, c->ax);
                push16(m, c, rd_local16(m, c, LOC_CUR_SEG));
                push16(m, c, rd_local16(m, c, LOC_CUR_OFF));
                if (!call_00B0_002A(m, c, 0x0203))
                    return false;

                c->ax = rd_local16(m, c, LOC_PREV_OFF);
                c->dx = rd_local16(m, c, LOC_PREV_SEG);
                c->di = les(m, c, c->ss, frame_below(c, LOC_OUTER_OFF));
                uint16_t head_seg = rd16(m, c->es, (uint16_t)(c->di + 0x81));
                uint16_t head_off;
                bool same = false;
                cmp16(c, c->dx, head_seg);
                if (c->dx == head_seg) {
                    head_off = rd16(m, c->es, (uint16_t)(c->di + 0x7F));
                    cmp16(c, c->ax, head_off);
                    if (c->ax == head_off)
                        same = true;
                }
                if (same) {
                    load_far_field(m, c, LOC_OUTER_OFF, 0x7F);
                    store_far_local(m, c, LOC_CUR_OFF, LOC_CUR_SEG, c->ax, c->dx);
                } else {
                    c->ax = rd_local16(m, c, LOC_NEXT_OFF);
                    c->dx = rd_local16(m, c, LOC_NEXT_SEG);
                    store_far_local(m, c, LOC_CUR_OFF, LOC_CUR_SEG, c->ax, c->dx);
                }
            }
        }
        update_prev_node(m, c);
    }

    while (load_far_local_or(m, c, LOC_CUR_OFF, LOC_CUR_SEG) != 0) {
        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        uint16_t cur_val = rd16(m, c->es, (uint16_t)(c->di + 1));
        cmp16(c, cur_val, 0);
        if (cur_val > 0) {
            set_al(c, rd_local8(m, c, LOC_IDX));
            set_ah(c, 0);
            c->di = c->ax;
            wr8(m, c->ds, (uint16_t)(c->di + 0x471D), 1);
        }
        load_far_field(m, c, LOC_CUR_OFF, 5);
        store_far_local(m, c, LOC_CUR_OFF, LOC_CUR_SEG, c->ax, c->dx);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    int ok = check_or_fill_table(m, c);
    if (ok < 0)
        return false;
    if (ok == 0)
        return true;

    compute_amount(m, c);

    for (;;) {
        uint16_t amount = rd_local16(m, c, LOC_AMOUNT);
        cmp16(c, amount, 0);
        if (amount == 0)
            break;

        cmp16(c, amount, 10);
        if (amount > 10) {
            wr_local8(m, c, LOC_CHUNK, 10);
        } else {
            set_al(c, (uint8_t)amount);
            wr_local8(m, c, LOC_CHUNK, get_al(c));
        }

        wr_local8(m, c, LOC_IDX, 1);
        c->ax = rd16(m, c->ds, 0x5D96);
        c->dx = rd16(m, c->ds, 0x5D98);
        store_far_local(m, c, LOC_OUTER_OFF, LOC_OUTER_SEG, c->ax, c->dx);

        while (load_far_local_or(m, c, LOC_OUTER_OFF, LOC_OUTER_SEG) != 0) {
            if (!process_outer_node(m, c))
                return false;
            set_al(c, inc8(c, rd_local8(m, c, LOC_IDX)));
            wr_local8(m, c, LOC_IDX, get_al(c));
            load_far_field(m, c, LOC_OUTER_OFF, 0x0104);
            store_far_local(m, c, LOC_OUTER_OFF, LOC_OUTER_SEG, c->ax, c->dx);
        }

        amount = rd_local16(m, c, LOC_AMOUNT);
        cmp16(c, amount, 10);
        if (amount > 10) {
            wr_local16(m, c, LOC_AMOUNT, sub16(c, amount, 10));
        } else {
            c->ax = xor16(c, c->ax, c->ax);
            wr_local16(m, c, LOC_AMOUNT, c->ax);
        }
    }
    return true;
}

static void ovl_007d_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x1C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_count_down_party_effect_durations_in_chunks, 0x0000u, ovl_007d_0000)
