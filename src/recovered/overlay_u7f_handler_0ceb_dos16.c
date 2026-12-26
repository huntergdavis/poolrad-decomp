/* OVL_007F_0CEB, GAME.OVR unit 7Fh [0CEBh,0F7Eh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 0034)
DOS16_CALL_NEAR(0B93)
DOS16_CALL_NEAR(0294)
DOS16_CALL_NEAR(0A88)
DOS16_CALL_FAR(03C5, 0043)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_IDX = 0x01,
    LOC_KIND = 0x02,
    LOC_TAIL_OFF = 0x08,
    LOC_TAIL_SEG = 0x06,
    LOC_CUR_OFF = 0x0C,
    LOC_CUR_SEG = 0x0A,
    LOC_HEAD_OFF = 0x10,
    LOC_HEAD_SEG = 0x0E,
    LOC_COUNT = 0x12,
    LOC_ARG_14 = 0x14,
    LOC_STR_114 = 0x114,
    LOC_WORD_116 = 0x116,
    LOC_DONE = 0x117,
    LOC_ARG_118 = 0x118,
    LOC_RES_119 = 0x119,
    LOC_STR_11A = 0x11A,
    LOC_STR_12D = 0x12D,
    LOC_STR_12E = 0x12E,
    LOC_STR_219 = 0x219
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

static uint16_t table_67f4_off(cpu *c, uint8_t idx)
{
    set_al(c, idx);
    cbw(c);
    c->di = shl16(c, c->ax, 1);
    c->di = shl16(c, c->di, 1);
    return c->di;
}

static bool build_currency_list(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, frame_off(c, LOC_TAIL_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_TAIL_SEG), c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, frame_off(c, LOC_CUR_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_CUR_SEG), c->ax);
    wr8(m, c->ss, frame_off(c, LOC_IDX), 6);

    for (;;) {
        uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
        uint16_t di = table_67f4_off(c, idx);
        int16_t hi = (int16_t)rd16(m, c->ds, (uint16_t)(di + 0x67F6));
        bool pos = false;
        cmp16(c, (uint16_t)hi, 0);
        if (hi > 0) {
            pos = true;
        } else if (hi == 0) {
            uint16_t lo = rd16(m, c->ds, (uint16_t)(di + 0x67F4));
            cmp16(c, lo, 0);
            if (lo > 0)
                pos = true;
        }

        if (pos) {
            wr16(m, c->ss, frame_off(c, LOC_COUNT),
                 inc16(c, rd16(m, c->ss, frame_off(c, LOC_COUNT))));

            c->ax = rd16(m, c->ss, frame_off(c, LOC_TAIL_OFF));
            c->ax = or16(c, c->ax, rd16(m, c->ss, frame_off(c, LOC_TAIL_SEG)));
            if (c->ax == 0) {
                c->ax = 0x002E;
                push16(m, c, c->ax);
                if (!call_0AF8_023F(m, c, 0x0D70))
                    return false;
                wr16(m, c->ss, frame_off(c, LOC_TAIL_OFF), c->ax);
                wr16(m, c->ss, frame_off(c, LOC_TAIL_SEG), c->dx);
                c->di = les(m, c, c->ss, frame_off(c, LOC_TAIL_OFF));
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->ax);
            } else {
                c->ax = rd16(m, c->ss, frame_off(c, LOC_TAIL_OFF));
                c->dx = rd16(m, c->ss, frame_off(c, LOC_TAIL_SEG));
                wr16(m, c->ss, frame_off(c, LOC_CUR_OFF), c->ax);
                wr16(m, c->ss, frame_off(c, LOC_CUR_SEG), c->dx);
                c->ax = 0x002E;
                push16(m, c, c->ax);
                if (!call_0AF8_023F(m, c, 0x0D9A))
                    return false;
                wr16(m, c->ss, frame_off(c, LOC_TAIL_OFF), c->ax);
                wr16(m, c->ss, frame_off(c, LOC_TAIL_SEG), c->dx);
                c->ax = rd16(m, c->ss, frame_off(c, LOC_CUR_OFF));
                c->dx = rd16(m, c->ss, frame_off(c, LOC_CUR_SEG));
                c->di = les(m, c, c->ss, frame_off(c, LOC_TAIL_OFF));
                wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->dx);
            }

            di = table_67f4_off(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
            push16(m, c, rd16(m, c->ds, (uint16_t)(di + 0x67F6)));
            push16(m, c, rd16(m, c->ds, (uint16_t)(di + 0x67F4)));
            c->ax = xor16(c, c->ax, c->ax);
            push16(m, c, c->ax);
            push_ss_local(m, c, LOC_STR_114);
            c->ax = 0x00FF;
            push16(m, c, c->ax);
            if (!call_0AF8_1366(m, c, 0x0DD5))
                return false;

            push_ss_local(m, c, LOC_STR_219);
            set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
            cbw(c);
            c->dx = 0x000B;
            mul16(c, c->dx);
            c->di = add16(c, c->ax, 0x0FFA);
            push16(m, c, c->ds);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x0DF1))
                return false;
            push_cs_off(m, c, 0x0CBB);
            if (!call_0AF8_0B98(m, c, 0x0DFB))
                return false;
            push_ss_local(m, c, LOC_STR_114);
            if (!call_0AF8_0B98(m, c, 0x0E06))
                return false;
            c->di = les(m, c, c->ss, frame_off(c, LOC_TAIL_OFF));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = 0x0028;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x0E14))
                return false;

            c->di = les(m, c, c->ss, frame_off(c, LOC_TAIL_OFF));
            wr8(m, c->es, (uint16_t)(c->di + 0x29), 0);
        }

        idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
        cmp8(c, idx, 0);
        if (idx == 0)
            break;
        wr8(m, c->ss, frame_off(c, LOC_IDX), dec8(c, idx));
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    push_al(m, c, 1);
    push_al(m, c, 1);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_al(m, c, 0);
    push_al(m, c, 0x0A);
    push_ss_local(m, c, LOC_STR_11A);
    push_cs_off(m, c, 0x0CBA);
    if (!call_0AF8_0B0B(m, c, 0x0D14))
        return false;
    if (!call_03F1_02E8(m, c, 0x0D19))
        return false;

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, frame_off(c, LOC_ARG_14), c->ax);

    for (;;) {
        wr8(m, c->ss, frame_off(c, LOC_ARG_118), 1);
        if (!build_currency_list(m, c))
            return false;

        c->ax = rd16(m, c->ss, frame_off(c, LOC_TAIL_OFF));
        c->dx = rd16(m, c->ss, frame_off(c, LOC_TAIL_SEG));
        wr16(m, c->ss, frame_off(c, LOC_CUR_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_CUR_SEG), c->dx);
        wr16(m, c->ss, frame_off(c, LOC_HEAD_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_HEAD_SEG), c->dx);

        push_ss_local(m, c, LOC_STR_12D);
        push_cs_off(m, c, 0x0CBD);
        if (!call_0AF8_0B0B(m, c, 0x0E4D))
            return false;
        push_ss_local(m, c, LOC_STR_12E);
        push_cs_off(m, c, 0x0CBA);
        if (!call_0AF8_0B0B(m, c, 0x0E5D))
            return false;

        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 2);
        push_al(m, c, 2);
        push_al(m, c, 0x0F);
        push_al(m, c, 8);
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_TAIL_SEG)));
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_TAIL_OFF)));
        push_al(m, c, 1);
        push_ss_local(m, c, LOC_ARG_118);
        push_ss_local(m, c, LOC_ARG_14);
        push_ss_local(m, c, LOC_CUR_OFF);
        if (!call_03C5_0034(m, c, 0x0E90))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_RES_119), get_al(c));

        c->ax = rd16(m, c->ss, frame_off(c, LOC_CUR_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_off(c, LOC_CUR_SEG)));
        if (c->ax == 0 || (cmp8(c, rd8(m, c->ss, frame_off(c, LOC_RES_119)), 0),
                           rd8(m, c->ss, frame_off(c, LOC_RES_119)) == 0)) {
            wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
            break;
        }

        wr8(m, c->ss, frame_off(c, LOC_DONE), 0);
        c->di = les(m, c, c->ss, frame_off(c, LOC_CUR_OFF));
        push16(m, c, c->es);
        push16(m, c, c->di);
        push_ss_local(m, c, LOC_STR_114);
        if (!call_near_0B93(m, c, 0x0EBF))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_KIND), get_al(c));

        push_ss_local(m, c, LOC_STR_219);
        push_cs_off(m, c, 0x0CD1);
        if (!call_0AF8_0B0B(m, c, 0x0ED2))
            return false;
        push_ss_local(m, c, LOC_STR_114);
        if (!call_0AF8_0B98(m, c, 0x0EDD))
            return false;
        push_cs_off(m, c, 0x0CDB);
        if (!call_0AF8_0B98(m, c, 0x0EE7))
            return false;
        push_ss_local(m, c, LOC_STR_114);
        c->ax = 0x00FF;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x0EF6))
            return false;

        uint16_t di = table_67f4_off(c, rd8(m, c->ss, frame_off(c, LOC_KIND)));
        push16(m, c, rd16(m, c->ds, (uint16_t)(di + 0x67F4)));
        push_ss_local(m, c, LOC_STR_114);
        push_al(m, c, 0x0A);
        if (!call_near_0294(m, c, 0x0F11))
            return false;
        wr16(m, c->ss, frame_off(c, LOC_WORD_116), c->ax);

        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_WORD_116)));
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_KIND)));
        if (!call_near_0A88(m, c, 0x0F29))
            return false;

        push_ss_local(m, c, LOC_HEAD_OFF);
        if (!call_03C5_0043(m, c, 0x0F33))
            return false;

        wr8(m, c->ds, 0x6DC0, 0);
        wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
        wr8(m, c->ss, frame_off(c, LOC_IDX), 0);
        for (;;) {
            uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
            di = table_67f4_off(c, idx);
            int16_t hi = (int16_t)rd16(m, c->ds, (uint16_t)(di + 0x67F6));
            cmp16(c, (uint16_t)hi, 0);
            bool pos = false;
            if (hi > 0) {
                pos = true;
            } else if (hi == 0) {
                uint16_t lo = rd16(m, c->ds, (uint16_t)(di + 0x67F4));
                cmp16(c, lo, 0);
                if (lo > 0)
                    pos = true;
            }
            if (pos) {
                wr8(m, c->ds, 0x6DC0, 1);
                wr8(m, c->ss, frame_off(c, LOC_DONE), 0);
            }
            idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
            cmp8(c, idx, 6);
            if (idx == 6)
                break;
            wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, idx));
        }

        uint8_t done = rd8(m, c->ss, frame_off(c, LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }
    cmp8(c, rd8(m, c->ss, frame_off(c, LOC_DONE)), 0);
    return true;
}

static void ovl_007f_0ceb(machine *m, cpu *c)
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

DOS16_HANDLER(pr_ovl_007f_0ceb, 0x0CEBu, ovl_007f_0ceb)
