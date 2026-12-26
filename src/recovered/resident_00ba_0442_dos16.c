/* RES_00BA_0442, START.EXE segment BAh [0442h,075Bh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_NEAR(1037)
DOS16_CALL_FAR(0709, 0626)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_SHOW = 0x06,
    ARG_FLAG = 0x08,
    ARG_Y    = 0x0A,
    ARG_X    = 0x0C,
    ARG_PTR  = 0x0E
};

/* Data-segment and code-segment addresses. */
enum {
    DS_TBL_10A7 = 0x10A7,
    DS_PTR_5D96 = 0x5D96,
    CS_STR_042D = 0x042D,
    CS_STR_0434 = 0x0434,
    CS_STR_043B = 0x043B,
    CS_STR_043D = 0x043D,
    CS_STR_043F = 0x043F,
    FRAME_SZ    = 0x20C,
    MAX_LEN     = 0x28,
    ENTRY_SIZE  = 0x15
};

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

/* Append a string at cs:cs_off onto far string ARG_PTR via [bp - 0x10C]. */
static bool append_cs_to_arg(machine *m, cpu *c, uint16_t cs_off,
                             uint16_t ret_copy, uint16_t ret_cat, uint16_t ret_store)
{
    push_local_addr(m, c, 0x10C);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_copy))
        return false;

    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, ret_cat))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = MAX_LEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_store);
}

/* Copy CS:cs_off into far string ARG_PTR with max length 0x28. */
static bool copy_cs_to_arg(machine *m, cpu *c, uint16_t cs_off, uint16_t ret_ip)
{
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = MAX_LEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

/* Walk DS:5D96 list calling near 2199 with key 5; sets [bp - 7] = 1 on any non-zero AL. */
static bool scan_5d96(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 7), 0);
    c->ax = rd16(m, c->ds, DS_PTR_5D96);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_5D96 + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0C), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0A), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x0C));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
        if (c->ax == 0)
            return true;
        uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - 7));
        cmp8(c, found, 0);
        if (found != 0)
            return true;

        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0C)));
        push_al(m, c, 5);
        push_local_addr(m, c, 6);
        if (!call_near_2199(m, c, 0x04B9))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0)
            wr8(m, c->ss, (uint16_t)(c->bp - 7), 1);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x0C), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 0x0A), c->dx);
    }
}

/* Build prefix and optional numeric suffix from ARG_PTR bytes 0x32..0x39. */
static bool build_prefix(machine *m, cpu *c)
{
    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, flag, 0);
    if (flag != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        uint8_t b34 = rd8(m, c->es, (uint16_t)(c->di + 0x34));
        cmp8(c, b34, 0);
        if (b34 != 0) {
            if (!copy_cs_to_arg(m, c, CS_STR_042D, 0x0473))
                return false;
        } else {
            if (!copy_cs_to_arg(m, c, CS_STR_0434, 0x0488))
                return false;
        }
    }

    if (!scan_5d96(m, c))
        return false;

    uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - 7));
    cmp8(c, found, 0);
    if (found != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        int8_t b32 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x32));
        cmp8(c, (uint8_t)b32, 0);
        bool add_mark = (b32 > 0);
        if (!add_mark) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            int8_t b33 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x33));
            cmp8(c, (uint8_t)b33, 0);
            add_mark = (b33 > 0);
        }
        if (!add_mark) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            uint8_t b36 = rd8(m, c->es, (uint16_t)(c->di + 0x36));
            cmp8(c, b36, 0);
            add_mark = (b36 != 0);
        }
        if (add_mark) {
            push_local_addr(m, c, 0x10C);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x050A))
                return false;
            c->di = CS_STR_043B;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x0514))
                return false;
            c->di = CS_STR_043D;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x051E))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = MAX_LEN;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x052C))
                return false;
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    uint8_t b39 = rd8(m, c->es, (uint16_t)(c->di + 0x39));
    cmp8(c, b39, 0);
    if (b39 > 0) {
        push_local_addr(m, c, 0x20C);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0546))
            return false;
        push_local_addr(m, c, 0x10C);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x39)));
        if (!call_near_1037(m, c, 0x0558))
            return false;
        if (!call_0AF8_0B98(m, c, 0x055D))
            return false;
        c->di = CS_STR_043D;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B98(m, c, 0x0567))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = MAX_LEN;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x0575))
            return false;
    }
    return true;
}

/* Build 3-bit mask in [bp - 2] from ARG_PTR offsets 0x2E+i and 0x35. */
static void compute_part_mask(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 2), 0);
    for (uint8_t i = 1; ; i = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), i);
        set_al(c, i);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        c->di = add16(c, c->di, c->ax);
        uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
        cmp8(c, b, 0);
        if (b != 0) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->dx = c->ax;
            c->ax = sub16(c, 3, c->dx);
            c->dx = c->ax;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x35)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->cx = c->dx;
            c->ax = shr16(c, c->ax, get_cl(c));
            c->ax = and16(c, c->ax, 1);
            c->ax = or16(c, c->ax, c->ax);
            if (c->ax == 0) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = dec16(c, c->ax);
                c->dx = c->ax;
                c->ax = 1;
                c->cx = c->dx;
                c->ax = shl16(c, c->ax, get_cl(c));
                wr8(m, c->ss, (uint16_t)(c->bp - 2),
                    add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), get_al(c)));
            }
        }
        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - 1));
        cmp8(c, cur, 3);
        if (cur == 3)
            break;
    }
}

/* Return true when separator CS:043F should be appended instead of CS:043D. */
static bool use_alt_sep(machine *m, cpu *c)
{
    uint8_t mask = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    set_al(c, mask);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->bx = c->ax;
    set_al(c, i);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = dec16(c, c->ax);
    c->dx = c->ax;
    c->cx = c->dx;
    c->ax = shl16(c, 1, get_cl(c));
    cmp16(c, c->ax, c->bx);
    if (c->ax == c->bx)
        return true;

    cmp8(c, i, 1);
    if (i == 1) {
        cmp8(c, mask, 4);
        if (mask > 4) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            uint8_t b2e = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
            cmp8(c, b2e, 0x56);
            if (b2e != 0x56)
                return true;
        }
    }

    cmp8(c, i, 2);
    if (i == 2) {
        set_al(c, mask);
        set_al(c, shr8(c, get_al(c), 1));
        if ((mask & 1) == 0)
            return true;
    }

    cmp8(c, i, 3);
    if (i == 3) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        uint8_t b2e = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
        cmp8(c, b2e, 0x56);
        if (b2e == 0x56)
            return true;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    uint8_t b2e = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
    cmp8(c, b2e, 0x49);
    bool match = (b2e == 0x49);
    if (!match) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        b2e = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
        cmp8(c, b2e, 0x1C);
        match = (b2e == 0x1C);
    }
    if (!match)
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    uint8_t b31 = rd8(m, c->es, (uint16_t)(c->di + 0x31));
    cmp8(c, b31, 0xB1);
    return b31 != 0xB1;
}

/* Loop i = 3..1 appending DS:10A7[entry * 0x15] and separator CS:043D or CS:043F. */
static bool append_parts(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 8), 0);
    for (uint8_t i = 3; ; i = dec8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), i);
        set_al(c, i);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = dec16(c, c->ax);
        c->dx = c->ax;
        c->cx = c->dx;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = shr16(c, c->ax, get_cl(c));
        c->ax = and16(c, c->ax, 1);
        c->ax = or16(c, c->ax, c->ax);
        if ((int16_t)c->ax > 0) {
            push_local_addr(m, c, 0x10C);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x0605))
                return false;

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            c->di = add16(c, c->di, c->ax);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->dx = ENTRY_SIZE;
            mul16(c, c->dx);
            c->di = add16(c, c->ax, DS_TBL_10A7);
            push16(m, c, c->ds);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x0627))
                return false;

            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = MAX_LEN;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x0635))
                return false;

            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            uint8_t b39 = rd8(m, c->es, (uint16_t)(c->di + 0x39));
            cmp8(c, b39, 2);
            bool space_only = (b39 < 2);
            if (!space_only) {
                uint8_t used = rd8(m, c->ss, (uint16_t)(c->bp - 8));
                cmp8(c, used, 0);
                space_only = (used != 0);
            }
            if (space_only) {
                if (!append_cs_to_arg(m, c, CS_STR_043D, 0x0655, 0x065F, 0x066D))
                    return false;
            } else if (use_alt_sep(m, c)) {
                if (!append_cs_to_arg(m, c, CS_STR_043F, 0x06EB, 0x06F5, 0x0703))
                    return false;
                wr8(m, c->ss, (uint16_t)(c->bp - 8), 1);
            } else {
                if (!append_cs_to_arg(m, c, CS_STR_043D, 0x0719, 0x0723, 0x0731))
                    return false;
            }
        }

        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - 1));
        cmp8(c, cur, 1);
        if (cur == 1)
            break;
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    wr8(m, c->es, c->di, 0);

    if (!build_prefix(m, c))
        return false;
    compute_part_mask(m, c);
    if (!append_parts(m, c))
        return false;

    uint8_t show = rd8(m, c->ss, (uint16_t)(c->bp + ARG_SHOW));
    cmp8(c, show, 0);
    if (show != 0) {
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_X)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
        push_al(m, c, 0x0A);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        push16(m, c, c->es);
        push16(m, c, c->di);
        return call_0709_0626(m, c, 0x0755);
    }
    return true;
}

static void res_00ba_0442(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x10);
}

DOS16_HANDLER(pr_res_00ba_0442, 0x0442u, res_00ba_0442)
