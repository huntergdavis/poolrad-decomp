/* OVL_0086_2C43, GAME.OVR unit 86h [2C43h,2DF8h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2F57)
DOS16_CALL_FAR(00AC, 0025)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)

/* Data-segment and code-segment addresses. */
enum {
    DS_TBL_409B = 0x409B,
    DS_PTR_6C95 = 0x6C95,
    CS_STR_2C37 = 0x2C37,
    FRAME_SZ    = 0x1A,
    ROW_STRIDE  = 0x38
};

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Compute table offset DI = ([bp - 0xD] * 0x38) + (([bp - 7] + 1) * 4) for DS:409B. */
static uint16_t table_off(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
    set_al(c, inc8(c, get_al(c)));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->cx = c->ax;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0D)));
    cbw(c);
    c->dx = ROW_STRIDE;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    return c->di;
}

/* Return true when (hi1:lo1) is strictly less than (hi2:lo2) (signed hi, unsigned lo). */
static bool is_lt_32(cpu *c, uint16_t lo1, uint16_t hi1, uint16_t lo2, uint16_t hi2)
{
    cmp16(c, hi1, hi2);
    if ((int16_t)hi1 < (int16_t)hi2)
        return true;
    if ((int16_t)hi1 > (int16_t)hi2)
        return false;
    cmp16(c, lo1, lo2);
    return lo1 < lo2;
}

/* Distribute [bp - 4]+0x75 divided by [bp - 4]+0x74 into offsets 0x32, 0x11B, 0xB1, and decrement 0x74. */
static void apply_division(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x74)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = c->ax;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x75)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    cwd(c);
    idiv16(c, c->cx);
    wr8(m, c->ss, (uint16_t)(c->bp - 5), get_al(c));

    uint8_t q = rd8(m, c->ss, (uint16_t)(c->bp - 5));
    set_al(c, q);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr8(m, c->es, (uint16_t)(c->di + 0x32),
        add8(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)), q));

    q = rd8(m, c->ss, (uint16_t)(c->bp - 5));
    set_al(c, q);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr8(m, c->es, (uint16_t)(c->di + 0x11B),
        add8(c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)), q));

    q = rd8(m, c->ss, (uint16_t)(c->bp - 5));
    set_al(c, q);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr8(m, c->es, (uint16_t)(c->di + 0xB1),
        add8(c, rd8(m, c->es, (uint16_t)(c->di + 0xB1)), q));

    q = rd8(m, c->ss, (uint16_t)(c->bp - 5));
    set_al(c, q);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr8(m, c->es, (uint16_t)(c->di + 0x75),
        sub8(c, rd8(m, c->es, (uint16_t)(c->di + 0x75)), q));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr8(m, c->es, (uint16_t)(c->di + 0x74),
        dec8(c, rd8(m, c->es, (uint16_t)(c->di + 0x74))));
}

/* Scan indices 0..7 for the smallest entry in DS:409B meeting the checks. */
static bool find_best_slot(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 6), 0x0D);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0B), 0x9680);
    wr16(m, c->ss, (uint16_t)(c->bp - 9), 0x0098);

    for (uint8_t i = 0; ; i = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0D)))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x0D), i);
        set_al(c, i);
        cbw(c);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        c->di = add16(c, c->di, c->ax);
        int8_t val = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x96));
        set_al(c, (uint8_t)val);
        wr8(m, c->ss, (uint16_t)(c->bp - 7), (uint8_t)val);

        cmp8(c, (uint8_t)val, 0);
        if (val > 0) {
            int8_t best_val = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - 6));
            cmp8(c, (uint8_t)val, (uint8_t)best_val);
            if (val <= best_val) {
                uint16_t off = table_off(m, c);
                uint16_t lo = rd16(m, c->ds, (uint16_t)(off + DS_TBL_409B));
                uint16_t hi = rd16(m, c->ds, (uint16_t)(off + DS_TBL_409B + 2));
                if (is_lt_32(c, 0, 0, lo, hi)) {
                    off = table_off(m, c);
                    c->ax = rd16(m, c->ds, (uint16_t)(off + DS_TBL_409B));
                    c->dx = rd16(m, c->ds, (uint16_t)(off + DS_TBL_409B + 2));
                    uint16_t best_lo = rd16(m, c->ss, (uint16_t)(c->bp - 0x0B));
                    uint16_t best_hi = rd16(m, c->ss, (uint16_t)(c->bp - 9));
                    if (is_lt_32(c, c->ax, c->dx, best_lo, best_hi)) {
                        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
                        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
                        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0D)));
                        if (!call_00BA_2F57(m, c, 0x2D4F))
                            return false;
                        set_al(c, or8(c, get_al(c), get_al(c)));
                        if (get_al(c) == 0) {
                            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
                            wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));
                            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0D)));
                            wr8(m, c->ss, (uint16_t)(c->bp - 0x0C), get_al(c));
                            off = table_off(m, c);
                            c->ax = rd16(m, c->ds, (uint16_t)(off + DS_TBL_409B));
                            c->dx = rd16(m, c->ds, (uint16_t)(off + DS_TBL_409B + 2));
                            wr16(m, c->ss, (uint16_t)(c->bp - 0x0B), c->ax);
                            wr16(m, c->ss, (uint16_t)(c->bp - 9), c->dx);
                        }
                    }
                }
            }
        }

        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - 0x0D));
        cmp8(c, cur, 7);
        if (cur == 7)
            break;
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    c->ax = rd16(m, c->ds, DS_PTR_6C95);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_6C95 + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    uint8_t b74 = rd8(m, c->es, (uint16_t)(c->di + 0x74));
    cmp8(c, b74, 0);
    if (b74 == 0)
        return true;

    apply_division(m, c);
    if (!find_best_slot(m, c))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0C)));
    cbw(c);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    c->di = add16(c, c->di, c->ax);
    wr8(m, c->es, (uint16_t)(c->di + 0x96),
        inc8(c, rd8(m, c->es, (uint16_t)(c->di + 0x96))));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xAC));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xAE));
    uint16_t best_lo = rd16(m, c->ss, (uint16_t)(c->bp - 0x0B));
    uint16_t best_hi = rd16(m, c->ss, (uint16_t)(c->bp - 9));
    if (is_lt_32(c, c->ax, c->dx, best_lo, best_hi)) {
        c->ax = best_lo;
        c->dx = best_hi;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        wr16(m, c->es, (uint16_t)(c->di + 0xAC), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0xAE), c->dx);
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    if (!call_00AC_0025(m, c, 0x2DD4))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    c->di = (uint16_t)(c->bp - 0x19);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = CS_STR_2C37;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x2DE9))
        return false;
    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    return call_00BA_16EC(m, c, 0x2DF4);
}

static void ovl_0086_2c43(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_2c43, 0x2C43u, ovl_0086_2c43)
