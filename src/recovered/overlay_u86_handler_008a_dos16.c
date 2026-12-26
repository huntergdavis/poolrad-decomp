/* OVL_0086_008A, GAME.OVR unit 86h [008Ah,0287h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(03C5, 0034)
DOS16_CALL_FAR(03C5, 0043)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_PTR  = 0x06,
    ARG_MODE = 0x0A
};

/* Data-segment and code-segment addresses. */
enum {
    DS_PTR_4766 = 0x4766,
    DS_TBL_476A = 0x476A,
    DS_TBL_477F = 0x477F,
    DS_PTR_6B80 = 0x6B80,
    CS_SET_001B = 0x001B,
    CS_STR_001C = 0x001C,
    CS_STR_003B = 0x003B,
    CS_SET_004A = 0x004A,
    CS_SET_006A = 0x006A,
    FRAME_SZ    = 0x62,
    STR_MAX_LEN = 0x28
};

/* Push the address of local variable ss:(bp - disp). */
static void push_local_addr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Push the address of cs:off. */
static void push_cs_addr(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Copy a CS string into local buffer ss:(bp - disp) with max length 0x28. */
static bool copy_cs_str(machine *m, cpu *c, uint16_t cs_off, uint16_t disp, uint16_t ret_ip)
{
    push_cs_addr(m, c, cs_off);
    push_local_addr(m, c, disp);
    c->ax = STR_MAX_LEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

/* Call 0AF8:0DC0 with byte value and CS:cs_off; returns true when ZF is set. */
static bool matches_cs_set(machine *m, cpu *c, uint8_t value, uint16_t cs_off,
                           uint16_t ret_ip, bool *ok)
{
    push_al(m, c, value);
    push_cs_addr(m, c, cs_off);
    if (!call_0AF8_0DC0(m, c, ret_ip)) {
        *ok = false;
        return false;
    }
    *ok = true;
    return /* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ flag_z(c);
}

/* Select CS text offset for ARG_MODE 1..4 and copy into [bp - 0x5B], or clear [bp - 0x5B]. */
static bool init_primary_text(machine *m, cpu *c)
{
    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE));
    set_al(c, mode);
    cmp8(c, mode, 1);
    if (mode == 1)
        return copy_cs_str(m, c, 0x0000, 0x5B, 0x00AA);
    cmp8(c, mode, 2);
    if (mode == 2)
        return copy_cs_str(m, c, 0x0005, 0x5B, 0x00C3);
    cmp8(c, mode, 3);
    if (mode == 3)
        return copy_cs_str(m, c, 0x000E, 0x5B, 0x00DC);
    cmp8(c, mode, 4);
    if (mode == 4)
        return copy_cs_str(m, c, 0x0015, 0x5B, 0x00F5);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x5B), 0);
    return true;
}

/* Set [bp - 0x32], [bp - 0x5E], [bp - 0x60], [bp - 0x61], and draw box if *ARG_PTR < 0. */
static bool init_layout(machine *m, cpu *c)
{
    bool ok = true;
    if (matches_cs_set(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE)), CS_SET_001B, 0x0109, &ok)) {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x32), 0);
    } else {
        if (!ok)
            return false;
        if (!copy_cs_str(m, c, CS_STR_003B, 0x32, 0x011E))
            return false;
    }

    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE));
    cmp8(c, mode, 2);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x5E), (mode == 2) ? 0x0F : 0x16);

    cmp8(c, mode, 4);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x60), (mode == 4) ? 0 : 1);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x61), 0);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    uint16_t val = rd16(m, c->es, c->di);
    cmp16(c, val, 0);
    if ((int16_t)val < 0) {
        push_al(m, c, 0x01);
        push_al(m, c, 0x03);
        push_al(m, c, 0x26);
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x5E)));
        push_al(m, c, 0);
        push_al(m, c, 0);
        push_local_addr(m, c, 0x62);
        push_cs_addr(m, c, CS_STR_001C);
        if (!call_0AF8_0B0B(m, c, 0x0173))
            return false;
        if (!call_03F1_02E8(m, c, 0x0178))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x61), 1);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, c->di, c->ax);
    }

    mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE));
    cmp8(c, mode, 4);
    bool set_flag = (mode == 4);
    if (!set_flag) {
        cmp8(c, mode, 1);
        set_flag = (mode == 1);
    }
    if (set_flag)
        wr8(m, c->ss, (uint16_t)(c->bp - 0x61), 1);
    return true;
}

/* Repeatedly call 03C5:0034 until [bp - 0x5F] is not matched by CS:004A. */
static bool run_selector_loop(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 3), c->ax);

    bool ok = true;
    do {
        push_local_addr(m, c, 0x32);
        push_local_addr(m, c, 0x5B);
        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 0x01);
        push_al(m, c, 0x05);
        push_al(m, c, 0x26);
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x5E)));
        push16(m, c, rd16(m, c->ds, (uint16_t)(DS_PTR_4766 + 2)));
        push16(m, c, rd16(m, c->ds, DS_PTR_4766));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x60)));
        push_local_addr(m, c, 0x61);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        push16(m, c, c->es);
        push16(m, c, c->di);
        push_local_addr(m, c, 5);
        if (!call_03C5_0034(m, c, 0x01DC))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x5F), get_al(c));
    } while (matches_cs_set(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x5F)), CS_SET_004A, 0x01ED, &ok));

    return ok;
}

/* Walk linked far pointers starting at DS:4766 until matching [bp - 5], counting entries with byte 0x29 == 0. */
static void count_until_match(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_PTR_4766);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_4766 + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - 9), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 7), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x5D), 0);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 9));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 7));
        uint16_t target_seg = rd16(m, c->ss, (uint16_t)(c->bp - 3));
        uint16_t target_off = rd16(m, c->ss, (uint16_t)(c->bp - 5));
        cmp16(c, c->dx, target_seg);
        if (c->dx == target_seg) {
            cmp16(c, c->ax, target_off);
            if (c->ax == target_off)
                break;
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 9));
        uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 0x29));
        cmp8(c, b, 0);
        if (b == 0)
            wr8(m, c->ss, (uint16_t)(c->bp - 0x5D),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x5D))));

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 9));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, (uint16_t)(c->bp - 9), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 7), c->dx);
    }
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    if (!init_primary_text(m, c))
        return false;
    if (!init_layout(m, c))
        return false;
    if (!run_selector_loop(m, c))
        return false;
    count_until_match(m, c);

    bool ok = true;
    if (matches_cs_set(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x5F)), CS_SET_006A, 0x023E, &ok)) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x5D)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_476A)));
        wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    } else {
        if (!ok)
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
    }

    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE));
    cmp8(c, mode, 3);
    if (mode == 3) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x5D)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
        c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_TBL_477F));
        c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_TBL_477F + 2));
        wr16(m, c->ds, DS_PTR_6B80, c->ax);
        wr16(m, c->ds, (uint16_t)(DS_PTR_6B80 + 2), c->dx);
    }

    c->di = DS_PTR_4766;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_03C5_0043(m, c, 0x027E))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_0086_008a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_0086_008a, 0x008Au, ovl_0086_008a)
