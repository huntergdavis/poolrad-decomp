/* OVL_002F_0666, GAME.OVR unit 2Fh [0666h,0858h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0AF8, 0DC0)

/* Offsets inside this routine's own frame; the frame lives in SS and offsets wrap. */
static uint16_t fr(cpu *c, int off)
{
    return (uint16_t)(c->bp + off);
}

static uint8_t local8(machine *m, cpu *c, int off)
{
    return rd8(m, c->ss, fr(c, off));
}

static void store8(machine *m, cpu *c, int off, uint8_t v)
{
    wr8(m, c->ss, fr(c, off), v);
}

/* MOV AL,value; PUSH AX - the high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* LES DI, PTR [bp + 0xa]; LES DI, PTR ES:[DI + 0x108] - the record inside the
 * record that the byte at 0x108 into it points at. */
static void follow_far(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0xa));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
}

/* The three calls that take the address bp - 0x12b with the address bp - 0x29,
 * then CS with that code offset, then that address again with 0x28. */
static bool trio(machine *m, cpu *c, uint16_t code, uint16_t r1, uint16_t r2, uint16_t r3)
{
    c->di = fr(c, -0x12b);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = fr(c, -0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, r1))
        return false;

    c->di = code;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, r2))
        return false;

    c->di = fr(c, -0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, r3))
        return false;
    return true;
}

/* The byte at bp - 0x2a counts up to 0x14; a slot that is not zero puts 1 at
 * bp - 0x2b. The first pass enters with the byte already zero. */
static bool scan(machine *m, cpu *c)
{
    store8(m, c, -0x2b, 0);
    store8(m, c, -0x2a, 0);
    for (int first_pass = 1; ; ) {
        if (!first_pass)
            store8(m, c, -0x2a, inc8(c, local8(m, c, -0x2a)));
        first_pass = 0;

        set_al(c, local8(m, c, -0x2a));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0xa));
        c->di = add16(c, c->di, c->ax);

        uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0x17));
        cmp8(c, v, 0);
        if (v != 0)
            store8(m, c, -0x2b, 1);

        uint8_t n = local8(m, c, -0x2a);
        cmp8(c, n, 0x14);
        if (n == 0x14)
            break;
    }
    return true;
}

/* The loop from 07ech. It runs again while the last call leaves zero in AL. */
static bool tail_loop(machine *m, cpu *c)
{
    for ( ; ; ) {
        /* The call at 07f6h takes the address bp - 0x2c with CS and 0x625h. */
        c->di = fr(c, -0x2c);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x625;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x07FB))
            return false;

        /* The call at 0814h takes the address bp - 0x29, then 0dh, 0ah, 0fh,
         * 1 and 0, then the address bp - 0x2b. */
        c->di = fr(c, -0x29);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        push_al(m, c, 0xd);
        push_al(m, c, 0xa);
        push_al(m, c, 0xf);
        push_al(m, c, 1);
        push_al(m, c, 0);
        c->di = fr(c, -0x2b);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_03C5_002A(m, c, 0x0819))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        wr8(m, c->es, (uint16_t)(c->di), get_al(c));

        uint8_t flag = local8(m, c, -0x2b);
        cmp8(c, flag, 0);
        if (flag != 0) {
            /* The call at 0831h takes that record's byte, then CS with 0x626h. */
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di)));
            push16(m, c, c->ax);
            c->di = 0x626;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0DC0(m, c, 0x0836))
                return false;
            if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ flag_z(c)) { /* the jne at 0836h tests the
                                                * flags that call left */
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
                wr8(m, c->es, (uint16_t)(c->di), 0);
            }
        }

        /* The call at 084bh takes that record's byte, then CS with 0x646h. */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di)));
        push16(m, c, c->ax);
        c->di = 0x646;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0DC0(m, c, 0x0850))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) /* the je at 0850h tests the flags
                                                * that call left */
            break;
    }
    return true;
}

/* Everything between the prologue and the epilogue. */
static bool body(machine *m, cpu *c)
{
    /* The call at 0676h takes 0fh and the two words at bp + 0xc and bp + 0xa. */
    push_al(m, c, 0xf);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0xc)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0xa)));
    if (!call_00B0_002F(m, c, 0x067B))
        return false;

    store8(m, c, -0x29, 0);

    follow_far(m, c);
    uint8_t first = rd8(m, c->es, (uint16_t)(c->di + 6));
    cmp8(c, first, 0);
    if (first != 0) {
        if (!trio(m, c, 0x5f9, 0x069E, 0x06A8, 0x06B6))
            return false;
    }

    if (!trio(m, c, 0x5ff, 0x06C6, 0x06D0, 0x06DE))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0xa));
    uint8_t second = rd8(m, c->es, (uint16_t)(c->di + 0xc7));
    cmp8(c, second, 0);
    if (second != 0) {
        if (!trio(m, c, 0x609, 0x06F9, 0x0703, 0x0711))
            return false;
    }

    if (!scan(m, c))
        return false;

    uint8_t flag = local8(m, c, -0x2b);
    cmp8(c, flag, 0);
    if (flag != 0) {
        follow_far(m, c);
        uint8_t third = rd8(m, c->es, (uint16_t)(c->di + 1));
        cmp8(c, third, 0);
        if (third != 0) {
            c->di = les(m, c, c->ds, 0x49d2);
            uint16_t word = rd16(m, c->es, (uint16_t)(c->di + 0x1ca));
            cmp16(c, word, 0);
            if (word == 0) {
                if (!trio(m, c, 0x60e, 0x076A, 0x0774, 0x0782))
                    return false;
            }
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0xa));
    uint8_t fourth = rd8(m, c->es, (uint16_t)(c->di + 0x96));
    cmp8(c, fourth, 0);
    if ((int8_t)fourth > 0) {
        follow_far(m, c);
        uint16_t word = rd8(m, c->es, (uint16_t)(c->di + 0x11));
        cmp8(c, word, 0);
        if (word == 0) {
            if (!trio(m, c, 0x614, 0x07AC, 0x07B6, 0x07C4))
                return false;
        }
    }

    if (!trio(m, c, 0x61a, 0x07D4, 0x07DE, 0x07EC))
        return false;

    return tail_loop(m, c);
}

static void ovl_002f_0666(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12c);
    if (!body(m, c))
        return;                                   /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_002f_0666, 0x0666u, ovl_002f_0666)
