/* OVL_0025_20CC, GAME.OVR unit 25h [20CCh,2215h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0709, 0BF5)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(00BA, 2228)
DOS16_CALL_FAR(0709, 0DD3)
DOS16_CALL_FAR(00BA, 0767)

/* Offsets in this routine's stack frame. */
enum {
    ARG_ACTOR  = 0x06,    /* bp + 0x06: far pointer to actor record */
    ARG_AMOUNT = 0x0A,    /* bp + 0x0A: word amount */
};

/* Push a far pointer stored at seg:off (segment first, then offset). */
static void push_far_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

/* MOV AL, value; PUSH AX (preserving whatever AH currently holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* PUSH SS; PUSH DI after LEA DI, [bp - offset]. */
static void push_local_ptr(machine *m, cpu *c, uint16_t bp_minus)
{
    c->di = (uint16_t)(c->bp - bp_minus);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV DI, off; PUSH CS; PUSH DI. */
static void push_cs_ptr(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static bool body(machine *m, cpu *c)
{
    /* 20D3-20DE: skip everything if actor->[0x10C] == 6 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    uint8_t cls = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
    cmp8(c, cls, 6);
    if (cls == 6)
        return true;

    /* 20E1-20FA: clear local flag [bp-0x106] and convert ARG_AMOUNT to string at [bp-0x105] */
    wr8(m, c->ss, (uint16_t)(c->bp - 0x106), 0);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT));
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_local_ptr(m, c, 0x105);
    c->ax = 3;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x20FF))
        return false;

    /* 20FF-218E: format message into [bp-0x101] depending on (actor->[0x11B] + 10) vs ARG_AMOUNT */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0x0A);
    cmp16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT)));
    if (c->ax < rd16(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT))) {
        /* 2111-2144 */
        push_local_ptr(m, c, 0x206);
        push_cs_ptr(m, c, 0x207E);
        if (!call_0AF8_0B0B(m, c, 0x2121))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0AF8_0B98(m, c, 0x212B))
            return false;
        push_cs_ptr(m, c, 0x2081);
        if (!call_0AF8_0B98(m, c, 0x2135))
            return false;
        push_local_ptr(m, c, 0x101);
        c->ax = 0xFF;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x2144))
            return false;
    } else {
        /* 2146-218E */
        push_local_ptr(m, c, 0x206);
        push_cs_ptr(m, c, 0x207E);
        if (!call_0AF8_0B0B(m, c, 0x2156))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0AF8_0B98(m, c, 0x2160))
            return false;
        push_cs_ptr(m, c, 0x2089);
        if (!call_0AF8_0B98(m, c, 0x216A))
            return false;
        push_local_ptr(m, c, 0x105);
        if (!call_0AF8_0B98(m, c, 0x2175))
            return false;
        push_cs_ptr(m, c, 0x2096);
        if (!call_0AF8_0B98(m, c, 0x217F))
            return false;
        push_local_ptr(m, c, 0x101);
        c->ax = 0xFF;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x218E))
            return false;
    }

    /* 218E-21BE: handle screen row wrap at ds:0x5E25 > 0x16 */
    uint8_t row = rd8(m, c->ds, 0x5E25);
    cmp8(c, row, 0x16);
    if (row > 0x16) {
        wr8(m, c->ds, 0x5E25, 0x11);
        wr8(m, c->ss, (uint16_t)(c->bp - 0x106), 1);
        push_al(m, c, 0x0F);
        push_local_ptr(m, c, 0x129);
        push_cs_ptr(m, c, 0x20A9);
        if (!call_0AF8_0B0B(m, c, 0x21B2))
            return false;
        if (!call_0709_0BF5(m, c, 0x21B7))
            return false;
    } else {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x106), 0);
    }

    /* 21BE-21DD: display message box */
    wr8(m, c->ds, 0x5E24, 0x26);
    push_al(m, c, 1);
    push_al(m, c, 0x11);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_al(m, c, 0x0F);
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x106)));
    push_local_ptr(m, c, 0x101);
    if (!call_0709_0768(m, c, 0x21E2))
        return false;

    /* 21E2-21EC */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT)));
    if (!call_00BA_2228(m, c, 0x21F1))
        return false;

    /* 21F1-21FD */
    push_al(m, c, 0x11);
    push_al(m, c, 1);
    push_al(m, c, 0x26);
    push_al(m, c, 0x0F);
    if (!call_0709_0DD3(m, c, 0x2202))
        return false;

    /* 2202-220A */
    push_far_ptr(m, c, c->ds, 0x5D92);
    return call_00BA_0767(m, c, 0x220F);
}

static void ovl_0025_20cc(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x206);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_0025_20cc, 0x20CCu, ovl_0025_20cc)
