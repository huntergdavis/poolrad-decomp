/* OVL_006C_42ED, GAME.OVR unit 6Ch [42EDh,4454h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0A5B)
DOS16_CALL_FAR(0AF8, 0A76)
DOS16_CALL_FAR(0AF8, 0AFC)

enum { PTR_ARG = 0x06, VAL_LO = 0x0A, VAL_HI = 0x0C };
enum { DS_TABLE = 0x0D24, ES_TABLE = 0x0088 };

/* Read DS:[di*4 + 0x0D24] into CX and +2 into BX for the index byte at [bp-3]. */
static void load_divisor(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->cx = rd16(m, c->ds, (uint16_t)(c->di + DS_TABLE));
    c->bx = rd16(m, c->ds, (uint16_t)(c->di + DS_TABLE + 2));
}

/* Load ES:DI = [bp-7] + sign-extend([bp-3]) * 2. */
static void load_entry(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
    c->di = add16(c, c->di, c->ax);
}

/* Test whether signed 32-bit [bp+0x0C]:[bp+0x0A] is strictly positive. */
static bool val_positive(machine *m, cpu *c)
{
    uint16_t hi = rd16(m, c->ss, (uint16_t)(c->bp + VAL_HI));
    cmp16(c, hi, 0);
    if ((int16_t)hi > 0)
        return true;
    if ((int16_t)hi < 0)
        return false;
    uint16_t lo = rd16(m, c->ss, (uint16_t)(c->bp + VAL_LO));
    cmp16(c, lo, 0);
    return lo > 0;
}

static bool body(machine *m, cpu *c)
{
    uint16_t bp_idx = (uint16_t)(c->bp - 3);
    uint16_t bp_qty = (uint16_t)(c->bp - 2);
    uint16_t bp_lo = (uint16_t)(c->bp + VAL_LO);
    uint16_t bp_hi = (uint16_t)(c->bp + VAL_HI);

    c->ax = rd16(m, c->ss, bp_lo);
    c->dx = rd16(m, c->ss, bp_hi);
    c->cx = 0x00C8;
    c->bx = xor16(c, c->bx, c->bx);
    if (!call_0AF8_0A5B(m, c, 0x4303))
        return false;
    wr16(m, c->ss, bp_lo, c->ax);
    wr16(m, c->ss, bp_hi, c->dx);

    wr8(m, c->ss, bp_idx, 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + PTR_ARG));
    wr16(m, c->ss, (uint16_t)(c->bp - 7), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - 5), c->es);

    while (val_positive(m, c)) {
        load_divisor(m, c);
        c->ax = rd16(m, c->ss, bp_lo);
        c->dx = rd16(m, c->ss, bp_hi);
        if (!call_0AF8_0A76(m, c, 0x4347))
            return false;
        c->ax = add16(c, c->ax, 1);
        c->dx = adc16(c, c->dx, 0);
        wr16(m, c->ss, bp_qty, c->ax);

        load_entry(m, c);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + ES_TABLE));
        uint16_t qty = rd16(m, c->ss, bp_qty);
        cmp16(c, c->ax, qty);
        if (c->ax < qty) {
            load_entry(m, c);
            c->ax = rd16(m, c->es, (uint16_t)(c->di + ES_TABLE));
            wr16(m, c->ss, bp_qty, c->ax);
        }

        load_divisor(m, c);
        c->ax = rd16(m, c->ss, bp_qty);
        c->dx = xor16(c, c->dx, c->dx);
        if (!call_0AF8_0A5B(m, c, 0x4394))
            return false;
        wr16(m, c->ss, bp_lo, sub16(c, rd16(m, c->ss, bp_lo), c->ax));
        wr16(m, c->ss, bp_hi, sbb16(c, rd16(m, c->ss, bp_hi), c->dx));

        c->dx = rd16(m, c->ss, bp_qty);
        load_entry(m, c);
        uint16_t cur = rd16(m, c->es, (uint16_t)(c->di + ES_TABLE));
        wr16(m, c->es, (uint16_t)(c->di + ES_TABLE), sub16(c, cur, c->dx));

        set_al(c, rd8(m, c->ss, bp_idx));
        set_al(c, inc8(c, get_al(c)));
        wr8(m, c->ss, bp_idx, get_al(c));
    }

    /* Enter second loop only if signed 32-bit value is negative. */
    uint16_t hi = rd16(m, c->ss, bp_hi);
    cmp16(c, hi, 0);
    bool is_neg = false;
    if ((int16_t)hi < 0) {
        is_neg = true;
    } else if ((int16_t)hi == 0) {
        uint16_t lo = rd16(m, c->ss, bp_lo);
        cmp16(c, lo, 0);
        is_neg = flag_c(c);
    }
    if (!is_neg)
        return true;

    c->ax = rd16(m, c->ss, bp_lo);
    c->dx = rd16(m, c->ss, bp_hi);
    if (!call_0AF8_0AFC(m, c, 0x43D7))
        return false;
    wr16(m, c->ss, bp_lo, c->ax);
    wr16(m, c->ss, bp_hi, c->dx);
    wr8(m, c->ss, bp_idx, 4);

    while (val_positive(m, c)) {
        load_divisor(m, c);
        c->ax = rd16(m, c->ss, bp_lo);
        c->dx = rd16(m, c->ss, bp_hi);
        if (!call_0AF8_0A76(m, c, 0x440C))
            return false;
        wr16(m, c->ss, bp_qty, c->ax);

        load_divisor(m, c);
        c->ax = rd16(m, c->ss, bp_qty);
        c->dx = xor16(c, c->dx, c->dx);
        if (!call_0AF8_0A5B(m, c, 0x442B))
            return false;
        wr16(m, c->ss, bp_lo, sub16(c, rd16(m, c->ss, bp_lo), c->ax));
        wr16(m, c->ss, bp_hi, sbb16(c, rd16(m, c->ss, bp_hi), c->dx));

        c->dx = rd16(m, c->ss, bp_qty);
        load_entry(m, c);
        uint16_t cur = rd16(m, c->es, (uint16_t)(c->di + ES_TABLE));
        wr16(m, c->es, (uint16_t)(c->di + ES_TABLE), add16(c, cur, c->dx));

        set_al(c, rd8(m, c->ss, bp_idx));
        set_al(c, dec8(c, get_al(c)));
        wr8(m, c->ss, bp_idx, get_al(c));
    }

    return true;
}

static void ovl_006c_42ed(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_006c_42ed, 0x42EDu, ovl_006c_42ed)
