/* OVL_005E_0E82, GAME.OVR unit 5Eh [0E82h,1085h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 255B)
DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(03E0, 006B)
DOS16_CALL_NEAR(17F6)
DOS16_CALL_NEAR(1884)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_PTR_B = 0x06,
    ARG_PTR_A = 0x0A
};

/* Data-segment and code-segment addresses. */
enum {
    DS_PTR_65B9  = 0x65B9,
    DS_TBL_6DE4  = 0x6DE4,
    DS_BYTE_6DE5 = 0x6DE5,
    DS_WORD_6E31 = 0x6E31,
    CS_STR_0E7B  = 0x0E7B,
    FRAME_SZ     = 0x10
};

/* Push a far pointer stored at ss:off (segment word first, then offset word). */
static void push_ss_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Compute table index DI = DS:6DE4[idx] * 4 for far pointer table DS:65B9. */
static uint16_t table_off_for_slot(machine *m, cpu *c, uint8_t idx)
{
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_6DE4)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    return c->di;
}

/* Initial preconditions: [bp+0xA]+0x113 < [[bp+0xA]+0x108]+5, [bp+6]+0x73 == 0, and 00BA:255B == 1. */
static bool can_proceed(machine *m, cpu *c, bool *ok)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_A));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x113)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_A));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t limit = rd8(m, c->es, (uint16_t)(c->di + 5));
    cmp8(c, get_al(c), limit);
    if (get_al(c) >= limit) {
        *ok = true;
        return false;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_B));
    uint8_t b73 = rd8(m, c->es, (uint16_t)(c->di + 0x73));
    cmp8(c, b73, 0);
    if (b73 != 0) {
        *ok = true;
        return false;
    }

    push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR_A));
    push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR_B));
    if (!call_00BA_255B(m, c, 0x0EC3)) {
        *ok = false;
        return false;
    }
    *ok = true;
    cmp8(c, get_al(c), 1);
    return get_al(c) == 1;
}

/* Count entries 1..[bp-2] with byte 0x73 == 0 into [bp-3], and record index matching ARG_PTR_B in [bp-5]. */
static bool count_entries(machine *m, cpu *c)
{
    push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR_A));
    push_al(m, c, 1);
    if (!call_00BA_2433(m, c, 0x0ED8))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp - 3), 0);

    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0A), limit);
    set_al(c, 1);
    cmp8(c, 1, limit);
    if (1 > limit)
        return true;

    for (uint8_t i = 1; ; i = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 4)))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 4), i);
        uint16_t off = table_off_for_slot(m, c, i);
        c->ax = rd16(m, c->ds, (uint16_t)(off + DS_PTR_65B9));
        c->dx = rd16(m, c->ds, (uint16_t)(off + DS_PTR_65B9 + 2));
        wr16(m, c->ss, (uint16_t)(c->bp - 9), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 7), c->dx);

        uint16_t b_seg = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_B + 2));
        uint16_t b_off = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_B));
        cmp16(c, c->dx, b_seg);
        if (c->dx == b_seg) {
            cmp16(c, c->ax, b_off);
            if (c->ax == b_off)
                wr8(m, c->ss, (uint16_t)(c->bp - 5), rd8(m, c->ss, (uint16_t)(c->bp - 4)));
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 9));
        uint8_t b73 = rd8(m, c->es, (uint16_t)(c->di + 0x73));
        cmp8(c, b73, 0);
        if (b73 == 0)
            wr8(m, c->ss, (uint16_t)(c->bp - 3),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 3))));

        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - 4));
        uint8_t max_i = rd8(m, c->ss, (uint16_t)(c->bp - 0x0A));
        set_al(c, cur);
        cmp8(c, cur, max_i);
        if (cur == max_i)
            break;
    }
    return true;
}

/* If DS:65B9[DS:6DE5] != ARG_PTR_B, place DS:6DE5 at [bp-5] and update DS:6DE5 via 03E0:006B. */
static bool sync_first_slot(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, DS_BYTE_6DE5));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_PTR_65B9));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_PTR_65B9 + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - 9), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 7), c->dx);

    uint16_t b_seg = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_B + 2));
    uint16_t b_off = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_B));
    cmp16(c, c->dx, b_seg);
    if (c->dx == b_seg) {
        cmp16(c, c->ax, b_off);
        if (c->ax == b_off)
            return true;
    }

    set_dl(c, rd8(m, c->ds, DS_BYTE_6DE5));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    wr8(m, c->ds, (uint16_t)(c->di + DS_TBL_6DE4), get_dl(c));

    push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR_B));
    if (!call_03E0_006B(m, c, 0x0FD3))
        return false;
    wr8(m, c->ds, DS_BYTE_6DE5, get_al(c));
    return true;
}

/* Loop 1..[bp-2] calling near 17F6 and near 1884 for entries with byte 0x73 == 0 until [bp-3] reaches 0. */
static bool process_entries(machine *m, cpu *c)
{
    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0A), limit);
    set_al(c, 1);
    cmp8(c, 1, limit);
    if (1 > limit)
        return true;

    for (uint8_t i = 1; ; i = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 4)))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 4), i);
        uint8_t rem = rd8(m, c->ss, (uint16_t)(c->bp - 3));
        cmp8(c, rem, 0);
        if (rem > 0) {
            uint16_t off = table_off_for_slot(m, c, i);
            c->di = les(m, c, c->ds, (uint16_t)(off + DS_PTR_65B9));
            uint8_t b73 = rd8(m, c->es, (uint16_t)(c->di + 0x73));
            cmp8(c, b73, 0);
            if (b73 == 0) {
                off = table_off_for_slot(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));
                c->ax = rd16(m, c->ds, (uint16_t)(off + DS_PTR_65B9));
                c->dx = rd16(m, c->ds, (uint16_t)(off + DS_PTR_65B9 + 2));
                wr16(m, c->ss, (uint16_t)(c->bp - 9), c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp - 7), c->dx);

                push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR_A));
                push_ss_ptr(m, c, (uint16_t)(c->bp - 9));
                if (!call_near_17F6(m, c, 0x1043))
                    return false;

                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_A));
                wr8(m, c->es, (uint16_t)(c->di + 0x113), 1);

                push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR_A));
                push_ss_ptr(m, c, (uint16_t)(c->bp - 9));
                push_al(m, c, 0);
                c->ax = xor16(c, c->ax, c->ax);
                c->dx = xor16(c, c->dx, c->dx);
                push16(m, c, c->dx);
                push16(m, c, c->ax);
                c->di = DS_WORD_6E31;
                push16(m, c, c->ds);
                push16(m, c, c->di);
                if (!call_near_1884(m, c, 0x106A))
                    return false;

                wr8(m, c->ss, (uint16_t)(c->bp - 3),
                    dec8(c, rd8(m, c->ss, (uint16_t)(c->bp - 3))));
            }
        }

        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - 4));
        uint8_t max_i = rd8(m, c->ss, (uint16_t)(c->bp - 0x0A));
        set_al(c, cur);
        cmp8(c, cur, max_i);
        if (cur == max_i)
            break;
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);

    bool ok = true;
    if (!can_proceed(m, c, &ok)) {
        if (!ok)
            return false;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
        return true;
    }

    if (!count_entries(m, c))
        return false;

    uint8_t count = rd8(m, c->ss, (uint16_t)(c->bp - 3));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_A));
    uint8_t needed = rd8(m, c->es, (uint16_t)(c->di + 0x113));
    set_al(c, count);
    cmp8(c, count, needed);
    if (count <= needed) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
        return true;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_A));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t cap = rd8(m, c->es, (uint16_t)(c->di + 5));
    set_al(c, count);
    cmp8(c, count, cap);
    if (count > cap) {
        set_al(c, cap);
        wr8(m, c->ss, (uint16_t)(c->bp - 3), get_al(c));
    }

    push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR_A));
    c->di = (uint16_t)(c->bp - 0x10);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = CS_STR_0E7B;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0F85))
        return false;
    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x0F90))
        return false;

    if (!sync_first_slot(m, c))
        return false;
    if (!process_entries(m, c))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_005e_0e82(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_005e_0e82, 0x0E82u, ovl_005e_0e82)
