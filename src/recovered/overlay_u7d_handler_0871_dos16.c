/* OVL_007D_0871, GAME.OVR unit 7Dh [0871h,0917h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0089)
DOS16_CALL_NEAR(05F0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(00BA, 17E3)

/* OVL_007D_0871 - Turbo Pascal routine, 0 arguments, 20h bytes of locals.
 * Counts calls in global word 6DD8h; when it reaches 120h the counter is
 * reset (XOR AX,AX then store). While a pair of locals at bp-5/bp-3 is
 * non-zero, walks a pointer chain through 00B0:0089, then runs the tail
 * sequence of 05F0h, 0AF8:0B0B, 0709:0626, 00BA:0767, 0709:0DBEh, 00BA:17E3h. */

/* MOV AL,value; PUSH AX (AX is pushed whole). */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* INC word [6DD8h]; CMP 120h; JAE - below 120h jumps straight to the end */
    wr16(m, c->ds, 0x6DD8, add16(c, rd16(m, c->ds, 0x6DD8), 1));
    uint16_t counter = rd16(m, c->ds, 0x6DD8);
    cmp16(c, counter, 0x120);
    if (counter < 0x120)
        return true;                    /* JMP to 913h */

    /* seed the pointer pair at bp-5/bp-3 from globals 5D96h/5D98h */
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 3), c->dx);

    /* loop at 897h while OR of the pair is non-zero */
    while (1) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 5));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 3)));
        if (c->ax == 0)
            break;
        /* 00B0:0089 with the pair, 1 and 0; a non-zero AL marks bp-1 */
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 3)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 5)));
        push_al(m, c, 1);
        push_al(m, c, 0);
        if (!call_00B0_0089(m, c, 0x08B0))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0)
            wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
        /* follow the pointer in bp-5: fields 104h/106h reseed the pair */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 5));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 3), c->dx);
    }

    /* 8CDh: local routine 05F0h with AL=0 (push cs included) */
    push_al(m, c, 0);
    if (!call_near_05F0(m, c, 0x08D4))
        return false;

    /* 0AF8:0B0B on CS:0857h of the local at bp-1Fh, then 0709:0626h */
    push_al(m, c, 1);
    push_al(m, c, 0x13);
    push_al(m, c, 0x0A);
    c->di = (uint16_t)(c->bp - 0x1F);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x0857;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x08EC))
        return false;
    if (!call_0709_0626(m, c, 0x08F1))
        return false;

    /* if the mark byte at bp-1 is zero, 00BA:0767 is skipped */
    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)), 0);
    if (rd8(m, c->ss, (uint16_t)(c->bp - 1)) != 0) {
        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        if (!call_00BA_0767(m, c, 0x0904))
            return false;
    }

    /* tail: 0709:0DBEh, 00BA:17E3h (no arguments); reset the counter */
    if (!call_0709_0DBE(m, c, 0x0909))
        return false;
    if (!call_00BA_17E3(m, c, 0x090E))
        return false;
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x6DD8, c->ax);
    return true;
}

static void ovl_007d_0871(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x20);   /* SUB SP,20h: the INC that follows replaces most FLAGS */
    if (!body(m, c))
        return;                        /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_007d_0871, 0x0871u, ovl_007d_0871)
