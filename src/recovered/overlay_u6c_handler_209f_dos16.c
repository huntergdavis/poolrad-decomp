/* OVL_006C_209F, GAME.OVR unit 6Ch [209Fh,28EEh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0D68)
DOS16_CALL_FAR(0085, 0025)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_NEAR(2033)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(00AC, 002A)
DOS16_CALL_NEAR(408C)
DOS16_CALL_NEAR(3FB3)
DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(0085, 002A)

enum {
    LOC_ORIG_STATS = 0x06,
    LOC_ORIG_16 = 0x07,
    LOC_ORIG_32 = 0x08,
    LOC_STAT = 0x0A,
    LOC_KEY = 0x0B,
    LOC_DONE = 0x0C,
    LOC_ROW = 0x0D,
    LOC_REC = 0x18,
    LOC_TXT_2B = 0x2B,
    LOC_TXT_35 = 0x35,
    LOC_BUF_114 = 0x114
};

static void push_ss_loc(machine *m, cpu *c, uint16_t loc)
{
    c->di = (uint16_t)(c->bp - loc);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool call_redraw(machine *m, cpu *c, uint8_t flag, uint16_t ret_ip)
{
    push_al(m, c, flag);
    push16(m, c, c->bp);
    return call_near_2033(m, c, ret_ip);
}

static bool call_with_rec(machine *m, cpu *c, bool (*fn)(machine *, cpu *, uint16_t), uint16_t ret_ip)
{
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    return fn(m, c, ret_ip);
}

static uint16_t rec_stat_addr(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STAT)));
    cbw(c);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    c->di = add16(c, c->di, c->ax);
    return c->di;
}

static uint8_t load_class_tbl(machine *m, cpu *c, uint16_t tbl_off)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
    cbw(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return rd8(m, c->ds, (uint16_t)(c->di + tbl_off));
}

static uint8_t load_race_tbl(machine *m, cpu *c, uint16_t tbl_off)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2F)));
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    return rd8(m, c->ds, (uint16_t)(c->di + tbl_off));
}

static uint8_t load_class_sub_tbl(machine *m, cpu *c, uint16_t tbl_off)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x9E)));
    cbw(c);
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
    cbw(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, c->dx);
    return rd8(m, c->ds, (uint16_t)(c->di + tbl_off));
}

static void dec_stat_0(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    uint8_t s16 = rd8(m, c->es, (uint16_t)(c->di + 0x16));
    cmp8(c, s16, 0);
    if (s16 > 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        wr8(m, c->es, (uint16_t)(c->di + 0x16), dec8(c, rd8(m, c->es, (uint16_t)(c->di + 0x16))));
        uint16_t off = rec_stat_addr(m, c);
        wr8(m, c->es, (uint16_t)(off + 0x10), inc8(c, rd8(m, c->es, (uint16_t)(off + 0x10))));
        return;
    }

    uint8_t min_v = load_class_sub_tbl(m, c, 0x3DA3);
    set_dl(c, min_v);
    uint16_t off = rec_stat_addr(m, c);
    uint8_t cur = rd8(m, c->es, (uint16_t)(off + 0x10));
    set_al(c, cur);
    cmp8(c, cur, min_v);
    bool clamp = (cur < min_v);
    if (!clamp) {
        uint8_t floor_v = load_race_tbl(m, c, 0x3F81);
        set_dl(c, floor_v);
        off = rec_stat_addr(m, c);
        cur = rd8(m, c->es, (uint16_t)(off + 0x10));
        set_al(c, cur);
        cmp8(c, cur, floor_v);
        clamp = (cur < floor_v);
    }
    if (clamp) {
        min_v = load_class_sub_tbl(m, c, 0x3DA3);
        set_dl(c, min_v);
        off = rec_stat_addr(m, c);
        wr8(m, c->es, (uint16_t)(off + 0x10), min_v);
    }
}

static void dec_stat_clamped(machine *m, cpu *c, uint16_t min_tbl, uint16_t floor_tbl)
{
    uint8_t min_v = load_class_tbl(m, c, min_tbl);
    set_dl(c, min_v);
    uint16_t off = rec_stat_addr(m, c);
    uint8_t cur = rd8(m, c->es, (uint16_t)(off + 0x10));
    set_al(c, cur);
    cmp8(c, cur, min_v);
    bool clamp = (cur < min_v);
    if (!clamp) {
        uint8_t floor_v = load_race_tbl(m, c, floor_tbl);
        set_dl(c, floor_v);
        off = rec_stat_addr(m, c);
        cur = rd8(m, c->es, (uint16_t)(off + 0x10));
        set_al(c, cur);
        cmp8(c, cur, floor_v);
        clamp = (cur < floor_v);
    }
    if (clamp) {
        min_v = load_class_tbl(m, c, min_tbl);
        set_dl(c, min_v);
        off = rec_stat_addr(m, c);
        wr8(m, c->es, (uint16_t)(off + 0x10), min_v);
    }
}

static void inc_stat_0(machine *m, cpu *c)
{
    uint8_t max_v = load_class_sub_tbl(m, c, 0x3DA5);
    set_dl(c, max_v);
    uint16_t off = rec_stat_addr(m, c);
    uint8_t cur = rd8(m, c->es, (uint16_t)(off + 0x10));
    set_al(c, cur);
    cmp8(c, cur, max_v);
    if (cur <= max_v)
        return;

    off = rec_stat_addr(m, c);
    cur = rd8(m, c->es, (uint16_t)(off + 0x10));
    cmp8(c, cur, 0x12);
    if (cur > 0x12) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        uint8_t b98 = rd8(m, c->es, (uint16_t)(c->di + 0x98));
        cmp8(c, b98, 0);
        if ((int8_t)b98 > 0) {
            uint8_t cap = load_class_sub_tbl(m, c, 0x3DA7);
            set_al(c, cap);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
            uint8_t s16 = rd8(m, c->es, (uint16_t)(c->di + 0x16));
            cmp8(c, cap, s16);
            if (cap > s16) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
                wr8(m, c->es, (uint16_t)(c->di + 0x16), inc8(c, rd8(m, c->es, (uint16_t)(c->di + 0x16))));
            }
        }
    }

    max_v = load_class_sub_tbl(m, c, 0x3DA5);
    set_dl(c, max_v);
    off = rec_stat_addr(m, c);
    wr8(m, c->es, (uint16_t)(off + 0x10), max_v);
}

static void inc_stat_clamped(machine *m, cpu *c, uint16_t max_tbl)
{
    uint8_t max_v = load_class_tbl(m, c, max_tbl);
    set_dl(c, max_v);
    uint16_t off = rec_stat_addr(m, c);
    uint8_t cur = rd8(m, c->es, (uint16_t)(off + 0x10));
    set_al(c, cur);
    cmp8(c, cur, max_v);
    if (cur > max_v) {
        max_v = load_class_tbl(m, c, max_tbl);
        set_dl(c, max_v);
        off = rec_stat_addr(m, c);
        wr8(m, c->es, (uint16_t)(off + 0x10), max_v);
    }
}

static bool clamp_row_6_with_408c(machine *m, cpu *c, uint16_t r1, uint16_t r2)
{
    if (!call_with_rec(m, c, call_near_408C, r1))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0x32));
    cmp8(c, get_al(c), v);
    if (get_al(c) < v) {
        if (!call_with_rec(m, c, call_near_408C, r2))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        wr8(m, c->es, (uint16_t)(c->di + 0x32), get_al(c));
    }
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    wr8(m, c->es, (uint16_t)(c->di + 0x11B), get_al(c));
    return true;
}

static bool clamp_row_6_with_3fb3(machine *m, cpu *c, uint16_t r1, uint16_t r2)
{
    if (!call_with_rec(m, c, call_near_3FB3, r1))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0x32));
    cmp8(c, get_al(c), v);
    if (get_al(c) > v) {
        if (!call_with_rec(m, c, call_near_3FB3, r2))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        wr8(m, c->es, (uint16_t)(c->di + 0x32), get_al(c));
    }
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    wr8(m, c->es, (uint16_t)(c->di + 0x11B), get_al(c));
    return true;
}

static bool handle_left(machine *m, cpu *c)
{
    uint8_t row = rd8(m, c->ss, (uint16_t)(c->bp - LOC_ROW));
    cmp8(c, row, 6);
    if (row >= 6) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        wr8(m, c->es, (uint16_t)(c->di + 0x32), dec8(c, rd8(m, c->es, (uint16_t)(c->di + 0x32))));
        return clamp_row_6_with_3fb3(m, c, 0x2534, 0x2549);
    }

    set_al(c, row);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_STAT), row);
    uint16_t off = rec_stat_addr(m, c);
    wr8(m, c->es, (uint16_t)(off + 0x10), dec8(c, rd8(m, c->es, (uint16_t)(off + 0x10))));

    uint8_t stat = rd8(m, c->ss, (uint16_t)(c->bp - LOC_STAT));
    set_al(c, stat);
    cmp8(c, stat, 0);
    if (stat == 0) {
        dec_stat_0(m, c);
        return true;
    }
    cmp8(c, stat, 1);
    if (stat == 1) {
        dec_stat_clamped(m, c, 0x3DA9, 0x3F82);
        return true;
    }
    cmp8(c, stat, 2);
    if (stat == 2) {
        dec_stat_clamped(m, c, 0x3DAB, 0x3F83);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        uint8_t b2 = rd8(m, c->es, (uint16_t)(c->di + 0xB2));
        cmp8(c, b2, 0);
        if (b2 > 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
            wr8(m, c->es, (uint16_t)(c->di + 0xB2), 1);
        }
        return call_with_rec(m, c, call_00AC_002A, 0x2386);
    }
    cmp8(c, stat, 3);
    if (stat == 3) {
        dec_stat_clamped(m, c, 0x3DAD, 0x3F84);
        return true;
    }
    cmp8(c, stat, 4);
    if (stat == 4) {
        dec_stat_clamped(m, c, 0x3DAF, 0x3F85);
        if (!clamp_row_6_with_408c(m, c, 0x2475, 0x248A))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), 6);
        if (!call_redraw(m, c, 0, 0x24AC))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), 4);
        return true;
    }
    cmp8(c, stat, 5);
    if (stat == 5)
        dec_stat_clamped(m, c, 0x3DB1, 0x3F86);
    return true;
}

static bool handle_right(machine *m, cpu *c)
{
    uint8_t row = rd8(m, c->ss, (uint16_t)(c->bp - LOC_ROW));
    cmp8(c, row, 6);
    if (row >= 6) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        wr8(m, c->es, (uint16_t)(c->di + 0x32), inc8(c, rd8(m, c->es, (uint16_t)(c->di + 0x32))));
        return clamp_row_6_with_408c(m, c, 0x2821, 0x2836);
    }

    set_al(c, row);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_STAT), row);
    uint16_t off = rec_stat_addr(m, c);
    wr8(m, c->es, (uint16_t)(off + 0x10), inc8(c, rd8(m, c->es, (uint16_t)(off + 0x10))));

    uint8_t stat = rd8(m, c->ss, (uint16_t)(c->bp - LOC_STAT));
    set_al(c, stat);
    cmp8(c, stat, 0);
    if (stat == 0) {
        inc_stat_0(m, c);
        return true;
    }
    cmp8(c, stat, 1);
    if (stat == 1) {
        inc_stat_clamped(m, c, 0x3DAA);
        return true;
    }
    cmp8(c, stat, 2);
    if (stat == 2) {
        inc_stat_clamped(m, c, 0x3DAC);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        uint8_t b2 = rd8(m, c->es, (uint16_t)(c->di + 0xB2));
        cmp8(c, b2, 0);
        if (b2 > 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
            wr8(m, c->es, (uint16_t)(c->di + 0xB2), 1);
        }
        return call_with_rec(m, c, call_00AC_002A, 0x26E8);
    }
    cmp8(c, stat, 3);
    if (stat == 3) {
        inc_stat_clamped(m, c, 0x3DAE);
        return true;
    }
    cmp8(c, stat, 4);
    if (stat == 4) {
        inc_stat_clamped(m, c, 0x3DB0);
        if (!clamp_row_6_with_3fb3(m, c, 0x2789, 0x279E))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), 6);
        if (!call_redraw(m, c, 0, 0x27C0))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), 4);
        return true;
    }
    cmp8(c, stat, 5);
    if (stat == 5)
        inc_stat_clamped(m, c, 0x3DB2);
    return true;
}

static bool restore_originals(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_STAT), 0);
    for (;;) {
        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_STAT));
        set_al(c, i);
        cbw(c);
        c->di = c->ax;
        set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_ORIG_STATS)));
        set_al(c, i);
        cbw(c);
        c->di = les(m, c, c->ds, 0x5D92);
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + 0x10), get_dl(c));
        /* Re-read index: es:[di + 0x10] at 2875h may alias [bp - 0Ah]. */
        i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_STAT));
        cmp8(c, i, 5);
        if (i == 5)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STAT), inc8(c, i));
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ORIG_16)));
    c->di = les(m, c, c->ds, 0x5D92);
    wr8(m, c->es, (uint16_t)(c->di + 0x16), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ORIG_32)));
    c->di = les(m, c, c->ds, 0x5D92);
    wr8(m, c->es, (uint16_t)(c->di + 0x32), get_al(c));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
    c->di = les(m, c, c->ds, 0x5D92);
    wr8(m, c->es, (uint16_t)(c->di + 0x11B), get_al(c));
    return call_with_rec(m, c, call_00BA_0BB8, 0x28B2);
}

static bool edit_loop(machine *m, cpu *c)
{
    for (;;) {
        push_ss_loc(m, c, LOC_TXT_2B);
        push_cs_off(m, c, 0x2082);
        if (!call_0AF8_0B0B(m, c, 0x2146))
            return false;
        push_ss_loc(m, c, LOC_TXT_35);
        push_cs_off(m, c, 0x2095);
        if (!call_0AF8_0B0B(m, c, 0x2155))
            return false;

        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 1);
        push_al(m, c, 0);
        push_ss_loc(m, c, LOC_DONE);
        if (!call_03C5_002A(m, c, 0x216E))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));
        if (!call_redraw(m, c, 0, 0x2179))
            return false;

        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0) {
            uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
            set_al(c, key);
            cmp8(c, key, 0x50);
            if (key == 0x50) {
                uint8_t row = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ROW)));
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), row);
                cmp8(c, row, 6);
                if (row > 6)
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), 0);
            } else {
                cmp8(c, key, 0x0D);
                if (key == 0x0D) {
                    uint8_t row = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ROW)));
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), row);
                    cmp8(c, row, 6);
                    if (row > 6)
                        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), 0);
                } else {
                    cmp8(c, key, 0x48);
                    if (key == 0x48) {
                        uint8_t row = dec8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ROW)));
                        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), row);
                        cmp8(c, row, 0xFF);
                        if (row == 0xFF)
                            wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), 6);
                    } else {
                        cmp8(c, key, 0x4B);
                        if (key == 0x4B) {
                            if (!handle_left(m, c))
                                return false;
                        } else {
                            cmp8(c, key, 0x4D);
                            if (key == 0x4D) {
                                if (!handle_right(m, c))
                                    return false;
                            }
                        }
                    }
                }
            }
        } else {
            uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
            set_al(c, key);
            cmp8(c, key, 0x45);
            if (key == 0x45)
                return restore_originals(m, c);
            cmp8(c, key, 0);
            if (key == 0)
                return restore_originals(m, c);
        }

        if (!call_with_rec(m, c, call_00BA_0BB8, 0x28C1))
            return false;
        if (!call_0085_002A(m, c, 0x28C6))
            return false;
        if (!call_redraw(m, c, 1, 0x28CE))
            return false;

        done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
        cmp8(c, done, 0);
        if (done == 0) {
            uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
            cmp8(c, key, 0x4B);
            if (key == 0x4B) {
                c->di = les(m, c, c->ds, 0x5D92);
                wr8(m, c->es, (uint16_t)(c->di + 0x85), 1);
                return true;
            }
        }
    }
}

static void ovl_006c_209f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0114);

    c->di = les(m, c, c->ds, 0x5D92);
    int16_t hi = (int16_t)rd16(m, c->es, (uint16_t)(c->di + 0xAE));
    cmp16(c, (uint16_t)hi, 0);
    bool nonzero = false;
    if (hi > 0) {
        nonzero = true;
    } else if (hi == 0) {
        uint16_t lo = rd16(m, c->es, (uint16_t)(c->di + 0xAC));
        cmp16(c, lo, 0);
        nonzero = (lo > 0);
    }

    if (nonzero) {
        push_ss_loc(m, c, LOC_BUF_114);
        c->di = les(m, c, c->ds, 0x5D92);
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x20CD))
            return;
        push_cs_off(m, c, 0x206E);
        if (!call_0AF8_0B98(m, c, 0x20D7))
            return;
        push_al(m, c, 0x0E);
        if (!call_0709_0D68(m, c, 0x20DF))
            return;
    } else {
        if (!call_0085_0025(m, c, 0x20E7))
            return;
        c->di = les(m, c, c->ds, 0x5D92);
        c->di = add16(c, c->di, 0x10);
        push16(m, c, c->es);
        push16(m, c, c->di);
        push_ss_loc(m, c, LOC_ORIG_STATS);
        c->ax = 6;
        push16(m, c, c->ax);
        if (!call_0AF8_1685(m, c, 0x20FF))
            return;

        c->di = les(m, c, c->ds, 0x5D92);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ORIG_16), rd8(m, c->es, (uint16_t)(c->di + 0x16)));
        c->di = les(m, c, c->ds, 0x5D92);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ORIG_32), rd8(m, c->es, (uint16_t)(c->di + 0x32)));

        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), 6);
        if (!call_redraw(m, c, 0, 0x2121))
            return;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROW), 0);
        if (!call_redraw(m, c, 1, 0x212D))
            return;

        c->di = les(m, c, c->ds, 0x5D92);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_REC), c->di);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_REC - 2)), c->es);

        if (!edit_loop(m, c))
            return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_006c_209f, 0x209Fu, ovl_006c_209f)
