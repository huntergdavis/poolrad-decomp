/* OVL_0086_331A, GAME.OVR unit 86h [331Ah,3413h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(00BA, 1816)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(00BA, 17E3)

/* Stack frame offsets relative to BP. */
enum {
    ARG_INDEX = 0x06,
    ARG_PTR_A = 0x08,
    ARG_PTR_B = 0x0C,
    LOCAL_BUF_A = 0x29,
    LOCAL_BUF_B = 0x37,
    LOCAL_BUF_C = 0x129
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_frame_ptr(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

static void push_local_ptr(machine *m, cpu *c, uint16_t neg_off)
{
    c->di = (uint16_t)(c->bp - neg_off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_indexed_entry(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_INDEX)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 0x0029;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, 0x28E9);
    push16(m, c, c->ds);
    push16(m, c, c->di);
}

static bool body(machine *m, cpu *c)
{
    /* 3321..3334 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_A));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_local_ptr(m, c, LOCAL_BUF_A);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x3334)) /* 332F LCALL 0AF8:0B25 */
        return false;

    /* 3334 CMP byte [49F3], 5; 3339 JNE 33A3 */
    uint8_t value = rd8(m, c->ds, 0x49F3);
    cmp8(c, value, 5);
    if (value == 5) {
        /* 333B..3350 */
        push_frame_ptr(m, c, ARG_PTR_B);
        push_local_ptr(m, c, LOCAL_BUF_B);
        c->di = 0x3305;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x3350)) /* 334B LCALL 0AF8:0B0B */
            return false;

        /* 3350..335B */
        push_al(m, c, 0x0A);
        push_al(m, c, 0x01);
        if (!call_00BA_16EC(m, c, 0x335B)) /* 3356 LCALL 00BA:16EC */
            return false;

        /* 335B..336C */
        push_al(m, c, 0x00);
        push_al(m, c, 0x17);
        push_al(m, c, 0x27);
        push_al(m, c, 0x17);
        if (!call_03F1_0137(m, c, 0x336C)) /* 3367 LCALL 03F1:0137 */
            return false;

        /* 336C..3385 */
        push_al(m, c, 0x00);
        push_al(m, c, 0x17);
        push_al(m, c, 0x0A);
        push_local_ptr(m, c, LOCAL_BUF_C);
        c->di = 0x3313;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x3385)) /* 3380 LCALL 0AF8:0B0B */
            return false;

        /* 3385..339C */
        push_indexed_entry(m, c);
        if (!call_0AF8_0B98(m, c, 0x339C)) /* 3397 LCALL 0AF8:0B98 */
            return false;

        /* 339C..33A1 */
        return call_0709_0626(m, c, 0x33A1); /* 339C LCALL 0709:0626 */
    }

    /* 33A3..33B4 */
    push_al(m, c, 0x01);
    push_al(m, c, 0x12);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    if (!call_03F1_0137(m, c, 0x33B4)) /* 33AF LCALL 03F1:0137 */
        return false;

    /* 33B4..33C8 */
    push_frame_ptr(m, c, ARG_PTR_B);
    push_al(m, c, 0x01);
    push_al(m, c, 0x13);
    push_al(m, c, 0x00);
    if (!call_00BA_1816(m, c, 0x33C8)) /* 33C3 LCALL 00BA:1816 */
        return false;

    /* 33C8..33E3 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_B));
    set_al(c, rd8(m, c->es, c->di));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_al(m, c, 0x13);
    push_al(m, c, 0x0A);
    push_local_ptr(m, c, LOCAL_BUF_A);
    if (!call_0709_0626(m, c, 0x33E3)) /* 33DE LCALL 0709:0626 */
        return false;

    /* 33E3..3403 */
    push_al(m, c, 0x01);
    push_al(m, c, 0x14);
    push_al(m, c, 0x0A);
    push_indexed_entry(m, c);
    if (!call_0709_0626(m, c, 0x3403)) /* 33FE LCALL 0709:0626 */
        return false;

    /* 3403..3408 */
    if (!call_0709_0DBE(m, c, 0x3408)) /* 3403 LCALL 0709:0DBE */
        return false;

    /* 3408..340D */
    return call_00BA_17E3(m, c, 0x340D); /* 3408 LCALL 00BA:17E3 */
}

static void ovl_0086_331a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_ovl_0086_331a, 0x331Au, ovl_0086_331a)
