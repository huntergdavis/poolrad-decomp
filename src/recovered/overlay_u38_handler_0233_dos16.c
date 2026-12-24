/* OVL_0038_0233, GAME.OVR unit 38h [0233h,0377h).
 * Written by Gemini Helium from the disassembly, then made more readable;
 * checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00B0, 0052)

enum {
    REC_CON_14    = 0x0014,
    REC_BYTE_32   = 0x0032,
    REC_LEVEL_96  = 0x0096,
    REC_LEVEL_98  = 0x0098,
    REC_BYTE_B1   = 0x00B1,
    REC_BYTE_11B  = 0x011B,

    MSG_STR_OFF   = 0x0228,
};

static const uint16_t ARG_REC      = 0x000C;
static const uint16_t LOCAL_DELTA  = (uint16_t)(-0x0001);
static const uint16_t LOCAL_WEIGHT = (uint16_t)(-0x0002);
static const uint16_t LOCAL_IDX    = (uint16_t)(-0x0003);
static const uint16_t LOCAL_BUF    = (uint16_t)(-0x000E);

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static uint8_t compute_weight(machine *m, cpu *c)
{
    for (wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX), 0); ;
         wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX),
             inc8(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX))))) {
        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX));
        set_al(c, idx);
        cbw(c);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = add16(c, c->di, c->ax);
        uint8_t lvl = rd8(m, c->es, (uint16_t)(c->di + REC_LEVEL_96));
        cmp8(c, lvl, 0);
        if ((int8_t)lvl > 0) {
            idx = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX));
            cmp8(c, idx, 2);
            if (idx == 2) {
                set_al(c, idx);
                cbw(c);
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
                c->di = add16(c, c->di, c->ax);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_LEVEL_96)));
                cbw(c);
                c->dx = c->ax;
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_CON_14)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = sub16(c, c->ax, 0x0F);
                mul16(c, c->dx);
                wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_WEIGHT),
                    add8(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_WEIGHT)), get_al(c)));
            } else {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
                uint8_t con = rd8(m, c->es, (uint16_t)(c->di + REC_CON_14));
                cmp8(c, con, 0x0F);
                if (con > 0x0F) {
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX)));
                    cbw(c);
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
                    c->di = add16(c, c->di, c->ax);
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_LEVEL_96)));
                    cbw(c);
                    c->ax = shl16(c, c->ax, 1);
                    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_WEIGHT),
                        add8(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_WEIGHT)), get_al(c)));
                } else {
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX)));
                    cbw(c);
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
                    c->di = add16(c, c->di, c->ax);
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_LEVEL_96)));
                    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_WEIGHT),
                        add8(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_WEIGHT)), get_al(c)));
                }
            }
        }
        uint8_t step = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX));
        cmp8(c, step, 7);
        if (step == 7)
            break;
    }

    uint8_t weight = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_WEIGHT));
    cmp8(c, weight, 0);
    if (weight == 0)
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_WEIGHT), 1);
    return rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_WEIGHT));
}

static bool body(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC)));
    c->di = (uint16_t)(c->bp + LOCAL_BUF);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = MSG_STR_OFF;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x024E))
        return false;
    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x0259))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    wr8(m, c->es, (uint16_t)(c->di + REC_CON_14),
        inc8(c, rd8(m, c->es, (uint16_t)(c->di + REC_CON_14))));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    uint8_t con = rd8(m, c->es, (uint16_t)(c->di + REC_CON_14));
    cmp8(c, con, 0x14);
    if (con >= 0x14) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC)));
        push_al(m, c, 0x3E);
        c->ax = 0x003C;
        push16(m, c, c->ax);
        push_al(m, c, 0xFF);
        push_al(m, c, 1);
        return call_00B0_0052(m, c, 0x0282);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_B1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_32)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = sub16(c, c->ax, c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DELTA), get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_WEIGHT), 0);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    con = rd8(m, c->es, (uint16_t)(c->di + REC_CON_14));
    cmp8(c, con, 0x0F);
    if (con < 0x0F)
        return true;

    uint8_t weight = compute_weight(m, c);

    set_al(c, weight);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_DELTA)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    cwd(c);
    idiv16(c, c->cx);
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DELTA), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    con = rd8(m, c->es, (uint16_t)(c->di + REC_CON_14));
    cmp8(c, con, 0x11);
    if (con >= 0x11) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        uint8_t lvl2 = rd8(m, c->es, (uint16_t)(c->di + REC_LEVEL_98));
        cmp8(c, lvl2, 0);
        if ((int8_t)lvl2 <= 0)
            return true;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_DELTA)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    wr8(m, c->es, (uint16_t)(c->di + REC_BYTE_32),
        add8(c, rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_32)), get_al(c)));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_DELTA)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    wr8(m, c->es, (uint16_t)(c->di + REC_BYTE_11B),
        add8(c, rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_11B)), get_al(c)));
    return true;
}

static void ovl_0038_0233(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_ovl_0038_0233, 0x0233u, ovl_0038_0233)
