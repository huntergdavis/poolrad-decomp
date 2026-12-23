/* OVL_005E_0C6A, GAME.OVR unit 5Eh [0C6Ah,0D23h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_NEAR(0123)
DOS16_CALL_NEAR(2908)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00B0, 0057)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(00BA, 2637)

/* Frame slots: the pair of words read together, and the four local bytes. */
enum { PAIR_LO = 0x06, PAIR_HI = 0x08, L1 = 0x01, L2 = 0x02, L3 = 0x03, L4 = 0x04, FRAME = 0x16 };

/* PUSH word ptr [bp+8]; PUSH word ptr [bp+6] : the higher-address word first. */
static void push_pair(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + PAIR_HI)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + PAIR_LO)));
}

/* MOV AL,value; PUSH AX. AH stays whatever the last call left there. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* 0C8Ch..0CCFh: two near calls, then the compares of the bytes at bp-3 and bp-4.
 * Returns false when a callee did not come back. */
static bool compare_stage(machine *m, cpu *c)
{
    push_pair(m, c);
    if (!call_near_0123(m, c, 0x0C96))
        return false;

    set_ah(c, xor8(c, get_ah(c), get_ah(c))); /* XOR AH,AH: AH becomes 0 */
    c->ax = shr16(c, c->ax, 1);              /* SHR AX,1 */
    wr8(m, c->ss, (uint16_t)(c->bp - L4), get_al(c));

    push_pair(m, c);
    if (!call_near_2908(m, c, 0x0CA7))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - L3), get_al(c));

    /* 0CAA: MOV AL,[bp-3]; CMP AL,[bp-4]; JAE 0CB8h skips the write of 1. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - L3)));
    uint8_t second = rd8(m, c->ss, (uint16_t)(c->bp - L4));
    cmp8(c, get_al(c), second);
    if (get_al(c) < second) {
        wr8(m, c->ss, (uint16_t)(c->bp - L2), 1);
        return true; /* JMP 0CD3h */
    }

    /* 0CB8: MOV AL,[bp-3]; CMP AL,[bp-4]; JNE 0CD3h */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - L3)));
    second = rd8(m, c->ss, (uint16_t)(c->bp - L4));
    cmp8(c, get_al(c), second);
    if (get_al(c) != second)
        return true;

    push_al(m, c, 1);
    push_al(m, c, 2);
    if (!call_00B0_0048(m, c, 0x0CCB))
        return false;

    cmp8(c, get_al(c), 1); /* 0CCB: CMP AL,1 */
    if (get_al(c) != 1)
        return true; /* JNE 0CD3h */

    wr8(m, c->ss, (uint16_t)(c->bp - L2), 1);
    return true;
}

/* Everything between the prologue and the epilogue. */
static bool body(machine *m, cpu *c)
{
    push_pair(m, c);
    push_al(m, c, 0xFF);
    if (!call_00BA_2433(m, c, 0x0C82))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c))); /* OR AL,AL: AL stays, FLAGS change */
    if (get_al(c) == 0) {                   /* JNE 0C8Ch not taken */
        wr8(m, c->ss, (uint16_t)(c->bp - L2), 1);
    } else if (!compare_stage(m, c)) {
        return false;
    }

    /* 0CD3: CMP byte ptr [bp-2],0; JE 0CF8h takes the other branch. */
    uint8_t marker = rd8(m, c->ss, (uint16_t)(c->bp - L2));
    cmp8(c, marker, 0);
    if (marker != 0) {
        /* 0CD9: the pair, AL=3, then the frame offset bp-0Dh and the word 0C4Fh. */
        push_pair(m, c);
        push_al(m, c, 3);
        c->di = (uint16_t)(c->bp - 0x0D);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0C4F;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0CF1))
            return false;
        if (!call_00B0_0057(m, c, 0x0CF6)) /* 0CF1 */
            return false;
    } else {
        /* 0CF8: LEA DI,[bp-16h], then the word 0C58h. */
        c->di = (uint16_t)(c->bp - 0x16);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0C58;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0D07))
            return false;
        if (!call_00BA_1693(m, c, 0x0D0C)) /* 0D07 */
            return false;
    }

    /* 0D0C */
    push_pair(m, c);
    if (!call_00BA_2637(m, c, 0x0D17))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - L1), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - L1)));
    return true;
}

static void ovl_005e_0c6a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME);
    wr8(m, c->ss, (uint16_t)(c->bp - L2), 0);

    if (!body(m, c))
        return; /* a callee did not come back: change nothing more */

    c->sp = c->bp;   /* MOV SP,BP at 0D1Dh */
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_005e_0c6a, 0x0C6Au, ovl_005e_0c6a)
