/* OVL_007D_09E7, GAME.OVR unit 7Dh [09E7h,0B0Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0096, 003E)
DOS16_CALL_FAR(0096, 0043)
DOS16_CALL_NEAR(05F0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0096, 0048)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_FLAG = 0x06,
    ARG_PTR  = 0x0A
};

/* Data-segment and code-segment addresses. */
enum {
    DS_TBL_31FB = 0x31FB,
    CS_STR_09DB = 0x09DB,
    FRAME_SZ    = 0x14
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

/* Process one byte slot [bp - 2] in [bp - 8] + 0x3B + slot. */
static bool process_slot(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
    c->di = add16(c, c->di, c->ax);
    uint8_t val = rd8(m, c->es, (uint16_t)(c->di + 0x3B));
    cmp8(c, val, 0x80);
    if (val <= 0x80)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    uint8_t flag = rd8(m, c->es, c->di);
    cmp8(c, flag, 0);
    if (flag != 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
        c->di = add16(c, c->di, c->ax);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x3B)));
        set_al(c, and8(c, get_al(c), 0x7F));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_cl(c, 4);
        c->di = shl16(c, c->di, get_cl(c));
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_31FB)));
        wr8(m, c->ss, (uint16_t)(c->bp - 4), get_al(c));
        return true;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
    c->di = add16(c, c->di, c->ax);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x3B)));
    set_al(c, and8(c, get_al(c), 0x7F));
    wr8(m, c->ss, (uint16_t)(c->bp - 3), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->di = add16(c, c->di, c->ax);
    wr8(m, c->es, (uint16_t)(c->di + 0x32), 1);

    push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR));
    push_ss_ptr(m, c, (uint16_t)(c->bp - 8));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    if (!call_0096_0043(m, c, 0x0AB5))
        return false;

    push_al(m, c, 0);
    if (!call_near_05F0(m, c, 0x0ABC))
        return false;

    push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR));
    c->di = (uint16_t)(c->bp - 0x14);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = CS_STR_09DB;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0AD1))
        return false;

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    if (!call_0096_0048(m, c, 0x0ADA))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    wr8(m, c->es, c->di, 1);
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    wr8(m, c->ss, (uint16_t)(c->bp - 4), 0);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
    wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 8));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
        if (c->ax == 0)
            break;

        uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - 4));
        cmp8(c, found, 0);
        if (found != 0)
            break;

        wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);
        push_ss_ptr(m, c, (uint16_t)(c->bp - 8));
        if (!call_0096_003E(m, c, 0x0A27))
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            for (;;) {
                uint8_t slot = rd8(m, c->ss, (uint16_t)(c->bp - 2));
                cmp8(c, slot, 3);
                if (slot > 3)
                    break;

                found = rd8(m, c->ss, (uint16_t)(c->bp - 4));
                cmp8(c, found, 0);
                if (found != 0)
                    break;

                if (!process_slot(m, c))
                    return false;
                wr8(m, c->ss, (uint16_t)(c->bp - 2),
                    inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2))));
            }
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_007d_09e7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_007d_09e7, 0x09E7u, ovl_007d_09e7)
