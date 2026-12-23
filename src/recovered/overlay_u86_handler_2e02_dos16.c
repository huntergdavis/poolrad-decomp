/* OVL_0086_2E02, GAME.OVR unit 86h [2E02h,2E43h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

/* OVL_0086:2E02 -- a Turbo Pascal routine with no arguments (`retf`) that reserves
 * 0Ah bytes of locals and drops every word it pushed by restoring SP from BP. Globals
 * used: the far pointer at DS:6C95h (offset word at 6C95h, segment word at 6C97h) and
 * the byte at DS:681Bh. */

enum { LOCALS = 0x0A, PTR_OFF = 0x6C95, PTR_SEG = 0x6C97, BYTE681B = 0x681B };

/* Push the far pointer kept in the data segment: segment word first, then offset. */
static void push_global_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, PTR_SEG));
    push16(m, c, rd16(m, c->ds, PTR_OFF));
}

/* MOV AL,value; PUSH AX -- AX is pushed whole, so AH keeps whatever it held. */
static void push_al_value(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Everything between the prologue and the shared epilogue at 2E3Fh. Returns false
 * when a callee never came back. */
static bool body(machine *m, cpu *c)
{
    push_global_pointer(m, c);
    push_al_value(m, c, 0x2A);
    if (!call_00B0_006B(m, c, 0x2E18))         /* its 3 pushed words = 6 argument bytes */
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));            /* OR AL,AL */
    if (get_al(c) != 0)
        return true;                                   /* JNE 2E3Fh skips the rest */

    push_al_value(m, c, rd8(m, c->ds, BYTE681B));
    push_al_value(m, c, 0);
    push_al_value(m, c, 0);
    push_al_value(m, c, 0);
    push_al_value(m, c, 0);

    /* The reserved locals as a far pointer: segment pushed first, then offset. */
    c->di = (uint16_t)(c->bp - LOCALS);
    push16(m, c, c->ss);
    push16(m, c, c->di);

    /* A string in the code segment before this routine, as a far pointer too. */
    c->di = 0x2DF8;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x2E3B))         /* removes just these last two words */
        return false;

    return call_near_08C3(m, c, 0x2E3F);
}

static void ovl_0086_2e02(machine *m, cpu *c)
{
    push16(m, c, c->bp);                        /* PUSH BP */
    c->bp = c->sp;                            /* MOV BP,SP */
    c->sp = sub16(c, c->sp, LOCALS);            /* SUB SP,0Ah -- its FLAGS reach the first call */
    if (!body(m, c))
        return;                                /* a callee did not come back: change nothing more */
    c->sp = c->bp;                            /* MOV SP,BP: drop locals and leftover words */
    c->bp = pop16(m, c);                    /* POP BP */
    retf(m, c, 0);                            /* RETF: the routine removes no arguments */
}

DOS16_HANDLER(pr_ovl_0086_2e02, 0x2E02u, ovl_0086_2e02)
