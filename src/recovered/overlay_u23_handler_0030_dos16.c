/* OVL_0023_0030, GAME.OVR unit 23h [0030h,022Eh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(03C5, 0034)
DOS16_CALL_FAR(00BA, 0442)

/* Positive stack-frame argument offsets. */
enum {
    ARG_FLAG_6 = 0x06,
    ARG_CUR_A = 0x0A,
    ARG_OUT_E = 0x0E,
    ARG_RES_12 = 0x12
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_HEAD_OFF = 0x04,
    LOC_HEAD_SEG = 0x02,
    LOC_NODE_OFF = 0x08,
    LOC_NODE_SEG = 0x06,
    LOC_STR_19 = 0x19,
    LOC_STR_38 = 0x38,
    LOC_LEN = 0x39,
    LOC_IDX = 0x3A,
    LOC_ARG_3B = 0x3B,
    LOC_LIMIT = 0x3C,
    LOC_STR_40 = 0x40,
    LOC_STR_43 = 0x43,
    LOC_STR_47 = 0x47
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

static bool format_node_labels(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, 0x6810);
    c->dx = rd16(m, c->ds, 0x6812);
    wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        if (c->ax == 0)
            break;

        push_cs_off(m, c, 0);
        push_ss_local(m, c, LOC_STR_38);
        c->ax = 0x001E;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x0065))
            return false;

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        uint16_t qty = rd16(m, c->es, (uint16_t)(c->di + 0x3A));
        cmp16(c, qty, 0);
        if (qty == 0) {
            c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
            wr16(m, c->es, (uint16_t)(c->di + 0x3A), 1);
        }

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x3A));
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        push_ss_local(m, c, LOC_STR_19);
        c->ax = 0x0010;
        push16(m, c, c->ax);
        if (!call_0AF8_1366(m, c, 0x0094))
            return false;

        set_al(c, rd8(m, c->ss, frame_off(c, LOC_STR_19)));
        wr8(m, c->ss, frame_off(c, LOC_LEN), get_al(c));
        wr8(m, c->ss, frame_off(c, LOC_LIMIT), get_al(c));
        set_al(c, 1);
        uint8_t lim = rd8(m, c->ss, frame_off(c, LOC_LIMIT));
        cmp8(c, get_al(c), lim);
        if (get_al(c) <= lim) {
            wr8(m, c->ss, frame_off(c, LOC_IDX), get_al(c));
            for (;;) {
                set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                set_bl(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x19)));

                set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->cx = c->ax;
                set_al(c, rd8(m, c->ss, frame_off(c, LOC_LEN)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->dx = c->ax;
                c->ax = sub16(c, 0x001E, c->dx);
                c->ax = add16(c, c->ax, c->cx);
                c->di = c->ax;
                wr8(m, c->ss, (uint16_t)(c->bp + c->di - 0x38), get_bl(c));

                uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
                set_al(c, idx);
                lim = rd8(m, c->ss, frame_off(c, LOC_LIMIT));
                cmp8(c, idx, lim);
                if (idx == lim)
                    break;
                wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, idx));
            }
        }

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        set_al(c, rd8(m, c->es, c->di));
        wr8(m, c->ss, frame_off(c, LOC_LEN), get_al(c));
        wr8(m, c->ss, frame_off(c, LOC_LIMIT), get_al(c));
        set_al(c, 1);
        lim = rd8(m, c->ss, frame_off(c, LOC_LIMIT));
        cmp8(c, get_al(c), lim);
        if (get_al(c) <= lim) {
            wr8(m, c->ss, frame_off(c, LOC_IDX), get_al(c));
            for (;;) {
                set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
                c->di = add16(c, c->di, c->ax);
                set_dl(c, rd8(m, c->es, c->di));
                set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                wr8(m, c->ss, (uint16_t)(c->bp + c->di - 0x38), get_dl(c));

                uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
                set_al(c, idx);
                lim = rd8(m, c->ss, frame_off(c, LOC_LIMIT));
                cmp8(c, idx, lim);
                if (idx == lim)
                    break;
                wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, idx));
            }
        }

        push_ss_local(m, c, LOC_STR_38);
        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x0028;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x012B))
            return false;

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        wr8(m, c->es, c->di, 0x1E);
        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_off(c, LOC_ARG_3B), 1);
    if (!format_node_labels(m, c))
        return false;

    push_al(m, c, 1);
    push_al(m, c, 1);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_al(m, c, 0);
    push_al(m, c, 0x0F);
    push_ss_local(m, c, LOC_STR_40);
    push_cs_off(m, c, 0x1F);
    if (!call_0AF8_0B0B(m, c, 0x0167))
        return false;
    if (!call_03F1_02E8(m, c, 0x016C))
        return false;

    c->ax = rd16(m, c->ds, 0x6810);
    c->dx = rd16(m, c->ds, 0x6812);
    wr16(m, c->ss, frame_off(c, LOC_HEAD_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_HEAD_SEG), c->dx);

    push_ss_local(m, c, LOC_STR_43);
    push_cs_off(m, c, 0x24);
    if (!call_0AF8_0B0B(m, c, 0x0188))
        return false;
    push_ss_local(m, c, LOC_STR_47);
    push_cs_off(m, c, 0x2C);
    if (!call_0AF8_0B0B(m, c, 0x0197))
        return false;

    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    push_al(m, c, 1);
    push_al(m, c, 4);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push16(m, c, rd16(m, c->ss, frame_off(c, LOC_HEAD_SEG)));
    push16(m, c, rd16(m, c->ss, frame_off(c, LOC_HEAD_OFF)));
    push_al(m, c, 1);
    push_ss_local(m, c, LOC_ARG_3B);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_CUR_A));
    push16(m, c, c->es);
    push16(m, c, c->di);
    if (!call_03C5_0034(m, c, 0x01C9))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_RES_12));
    wr8(m, c->es, c->di, get_al(c));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_CUR_A));
    c->ax = rd16(m, c->es, c->di);
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 2));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_E));
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);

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
        if (!call_00BA_0442(m, c, 0x0215))
            return false;

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    }
    return true;
}

static void ovl_0023_0030(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x48);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x10);
}

DOS16_HANDLER(pr_ovl_0023_0030, 0x0030u, ovl_0023_0030)
