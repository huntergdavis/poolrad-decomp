/* OVL_002F_0880, GAME.OVR unit 2Fh [0880h,09B4h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(008C, 0025)
DOS16_CALL_FAR(0068, 007F)
DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_FAR(00B0, 0034)
DOS16_CALL_NEAR(0FFF)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(00BA, 23DB)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(03C5, 0039)

/* Positive stack-frame argument offsets. */
enum {
    ARG_OUT_OFF = 0x06
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_NODE_OFF = 0x04,
    LOC_NODE_SEG = 0x02,
    LOC_IDX = 0x06,
    LOC_STR_17 = 0x17,
    LOC_STR_1D = 0x1D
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

static void push_local_and_cs(machine *m, cpu *c, uint16_t loc_neg, uint16_t cs_off)
{
    c->di = frame_off(c, loc_neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static bool walk_party(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    wr8(m, c->ss, frame_off(c, LOC_IDX), 1);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        if (c->ax == 0)
            break;

        push_al(m, c, 0x13);
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_NODE_OFF)));
        if (!call_00B0_002F(m, c, 0x08C1))
            return false;

        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_NODE_OFF)));
        if (!call_00B0_0034(m, c, 0x08CC))
            return false;

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x010C));
        cmp8(c, b10c, 5);
        if (b10c == 5) {
            c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0108));
            wr8(m, c->es, (uint16_t)(c->di + 0x0E),
                inc8(c, rd8(m, c->es, (uint16_t)(c->di + 0x0E))));

            c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0108));
            uint8_t cnt = rd8(m, c->es, (uint16_t)(c->di + 0x0E));
            cmp8(c, cnt, 9);
            if (cnt > 9) {
                c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
                wr8(m, c->es, (uint16_t)(c->di + 0x010C), 6);
            }
        }

        wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, rd8(m, c->ss, frame_off(c, LOC_IDX))));
        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0106));
        wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    push_al(m, c, 1);
    push_al(m, c, 1);
    if (!call_008C_0025(m, c, 0x0891))
        return false;

    wr8(m, c->ds, 0x6DE3, inc8(c, rd8(m, c->ds, 0x6DE3)));
    if (!call_0068_007F(m, c, 0x089A))
        return false;

    if (!walk_party(m, c))
        return false;

    push_al(m, c, 0);
    if (!call_near_0FFF(m, c, 0x091A))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_local_and_cs(m, c, LOC_STR_1D, 0x0858);
        if (!call_0AF8_0B0B(m, c, 0x092D))
            return false;
        if (!call_00BA_1693(m, c, 0x0932))
            return false;
    }

    if (!call_00BA_23DB(m, c, 0x0937))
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
    push_al(m, c, 0xFF);
    push_al(m, c, 8);
    if (!call_03E0_0052(m, c, 0x095C))
        return false;

    uint8_t b6814 = rd8(m, c->ds, 0x6814);
    cmp8(c, b6814, 0);
    bool set_one = (b6814 == 0);
    if (!set_one) {
        uint8_t b6815 = rd8(m, c->ds, 0x6815);
        cmp8(c, b6815, 0);
        if (b6815 == 0)
            set_one = true;
    }
    if (set_one) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
        wr8(m, c->es, c->di, 1);
    }

    b6814 = rd8(m, c->ds, 0x6814);
    cmp8(c, b6814, 0);
    if (b6814 > 0) {
        uint8_t b6815 = rd8(m, c->ds, 0x6815);
        cmp8(c, b6815, 0);
        if (b6815 == 0) {
            uint8_t b49f4 = rd8(m, c->ds, 0x49F4);
            cmp8(c, b49f4, 0);
            if (b49f4 == 0) {
                push_local_and_cs(m, c, LOC_STR_17, 0x086F);
                if (!call_0AF8_0B0B(m, c, 0x0995))
                    return false;
                push_al(m, c, 0x0D);
                push_al(m, c, 0x0A);
                push_al(m, c, 0x0F);
                if (!call_03C5_0039(m, c, 0x09A3))
                    return false;
                cmp8(c, get_al(c), 'Y');
                if (get_al(c) == 'Y') {
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
                    wr8(m, c->es, c->di, 0);
                }
            }
        }
    }
    return true;
}

static void ovl_002f_0880(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x1E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_002f_0880, 0x0880u, ovl_002f_0880)
