/* RES_00BA_1FEB, START.EXE segment BAh [1FEBh,2199h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(08AE, 01A5)
DOS16_CALL_NEAR(19DE)
DOS16_CALL_FAR(03E0, 004D)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_NEAR(16EC)
DOS16_CALL_FAR(03E0, 006B)
DOS16_CALL_FAR(0464, 0D71)
DOS16_CALL_FAR(0464, 1B52)
DOS16_CALL_FAR(0A40, 029C)
DOS16_CALL_FAR(0709, 0DBE)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_STR_PTR = 0x06,
    ARG_FLAG    = 0x0A,
    ARG_PTR_C   = 0x0C
};

/* Data-segment addresses and local buffer constants. */
enum {
    DS_WORD_261A = 0x261A,
    DS_WORD_261C = 0x261C,
    DS_BYTE_49E2 = 0x49E2,
    DS_BYTE_49F3 = 0x49F3,
    DS_PTR_4A20  = 0x4A20,
    DS_PTR_4A24  = 0x4A24,
    DS_TBL_604A  = 0x604A,
    DS_TBL_6092  = 0x6092,
    DS_PTR_6E36  = 0x6E36,
    FRAME_SZ     = 0x30,
    COPY_LEN     = 0x28
};

/* Push a far pointer stored at seg:off (segment word first, then offset word). */
static void push_far_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Push the address of local buffer ss:(bp - disp). */
static void push_local_addr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Call near 16EC with [bp+0xC], local buffer address [bp-0x29], byte 0x0A, and mode byte. */
static bool call_16ec_with_local_str(machine *m, cpu *c, uint8_t mode, uint16_t ret_ip)
{
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_C));
    push_local_addr(m, c, 0x29);
    push_al(m, c, 0x0A);
    push_al(m, c, mode);
    return call_near_16EC(m, c, ret_ip);
}

/* Prepare call 08AE:01A5, near 19DE, optional 03E0:0052, and 08AE:00DC. */
static bool setup_mode_5(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    if (!call_08AE_01A5(m, c, 0x2016))
        return false;

    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, flag, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x2C), (flag != 0) ? 0x16 : 0x17);

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2C)));
    if (!call_near_19DE(m, c, 0x202E))
        return false;

    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_C));
    push_al(m, c, 1);
    if (!call_03E0_004D(m, c, 0x203C))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) {
        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_C));
        if (!call_03E0_005C(m, c, 0x204B))
            return false;
        push16(m, c, c->ax);

        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_C));
        if (!call_03E0_0061(m, c, 0x2057))
            return false;
        push16(m, c, c->ax);

        push_al(m, c, 3);
        push_al(m, c, 8);
        if (!call_03E0_0052(m, c, 0x2063))
            return false;
    }

    flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, flag, 0);
    if (flag != 0) {
        push16(m, c, rd16(m, c->ds, DS_WORD_261C));
        return call_08AE_00DC(m, c, 0x2072);
    }
    push16(m, c, rd16(m, c->ds, DS_WORD_261A));
    return call_08AE_00DC(m, c, 0x207D);
}

/* Compute (tbl[call_03E0_006B([bp+0xC])] * 3) as a byte. */
static bool lookup_scaled_coord(machine *m, cpu *c, uint16_t tbl_off, uint16_t ret_ip, uint8_t *out)
{
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_C));
    if (!call_03E0_006B(m, c, ret_ip))
        return false;

    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + tbl_off)));
    cbw(c);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    *out = get_al(c);
    return true;
}

/* Run the nested loops over outer 0..limit and inner 0..3 calling 0464:0D71, 1B52, and 0A40:029C. */
static bool run_draw_loops(machine *m, cpu *c)
{
    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp - 0x2F));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x30), limit);
    set_al(c, 0);
    cmp8(c, 0, limit);
    /* JA after CMP 0, limit is never taken for an unsigned byte. */

    for (uint8_t outer = 0; ; outer = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2E)))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x2E), outer);
        for (uint8_t inner = 0; ; inner = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2D)))) {
            wr8(m, c->ss, (uint16_t)(c->bp - 0x2D), inner);

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A)));
            cbw(c);
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2B)));
            cbw(c);
            push16(m, c, c->ax);
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2D)));
            push_al(m, c, 5);
            push_far_ptr(m, c, c->ds, DS_PTR_6E36);
            push_far_ptr(m, c, c->ds, DS_PTR_4A20);
            if (!call_0464_0D71(m, c, 0x2122))
                return false;
            if (!call_0464_1B52(m, c, 0x2127))
                return false;

            c->ax = 0x0046;
            push16(m, c, c->ax);
            if (!call_0A40_029C(m, c, 0x2130))
                return false;

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A)));
            cbw(c);
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2B)));
            cbw(c);
            push16(m, c, c->ax);
            push_al(m, c, 0);
            push_al(m, c, 0);
            push_far_ptr(m, c, c->ds, DS_PTR_4A24);
            push_far_ptr(m, c, c->ds, DS_PTR_4A20);
            if (!call_0464_0D71(m, c, 0x2155))
                return false;

            uint8_t cur_inner = rd8(m, c->ss, (uint16_t)(c->bp - 0x2D));
            cmp8(c, cur_inner, 3);
            if (cur_inner == 3)
                break;
        }

        uint8_t cur_outer = rd8(m, c->ss, (uint16_t)(c->bp - 0x2E));
        uint8_t cur_limit = rd8(m, c->ss, (uint16_t)(c->bp - 0x30));
        set_al(c, cur_outer);
        cmp8(c, cur_outer, cur_limit);
        if (cur_outer == cur_limit)
            break;
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);

    /* Copy incoming string pointer into local buffer [bp - 0x29]. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_STR_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_local_addr(m, c, 0x29);
    c->ax = COPY_LEN;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x2004))
        return false;

    uint8_t mode = rd8(m, c->ds, DS_BYTE_49F3);
    cmp8(c, mode, 5);
    if (mode != 5)
        return call_16ec_with_local_str(m, c, 1, 0x2193);

    if (!setup_mode_5(m, c))
        return false;
    if (!call_16ec_with_local_str(m, c, 0, 0x2092))
        return false;

    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, flag, 0);
    if (flag != 0) {
        set_al(c, rd8(m, c->ds, DS_BYTE_49E2));
        wr8(m, c->ss, (uint16_t)(c->bp - 0x2F), get_al(c));
    } else {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x2F), 0);
    }

    uint8_t x = 0, y = 0;
    if (!lookup_scaled_coord(m, c, DS_TBL_604A, 0x20AF, &x))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x2A), x);
    if (!lookup_scaled_coord(m, c, DS_TBL_6092, 0x20CC, &y))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x2B), y);

    if (!run_draw_loops(m, c))
        return false;

    c->ax = 0x000A;
    push16(m, c, c->ax);
    if (!call_08AE_01A5(m, c, 0x216C))
        return false;
    if (!call_0464_1B52(m, c, 0x2171))
        return false;

    uint8_t count = rd8(m, c->ss, (uint16_t)(c->bp - 0x2F));
    cmp8(c, count, 0);
    if (count == 0)
        return call_0709_0DBE(m, c, 0x217C);
    return true;
}

static void res_00ba_1feb(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_res_00ba_1feb, 0x1FEBu, res_00ba_1feb)
