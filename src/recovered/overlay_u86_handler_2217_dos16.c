/* OVL_0086_2217, GAME.OVR unit 86h [2217h,2254h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1FEB)

/* OVL_0086:2217 -- a Turbo Pascal routine with no arguments. It reserves 8 bytes of
 * locals and restores SP from BP at the end, so the words it pushed for calls are
 * simply dropped. Globals used: the far pointer stored at DS:6C95h (offset word
 * at 6C95h, segment word at 6C97h). */

enum { LOCALS = 8, PTR_OFF = 0x6C95, PTR_SEG = 0x6C97 };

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

/* Everything between the prologue and the shared epilogue at 2250h. Returns false
 * when a callee never came back. */
static bool body(machine *m, cpu *c)
{
    push_global_pointer(m, c);
    push_al_value(m, c, 0x21);
    if (!call_00B0_006B(m, c, 0x222D))     /* its 3 pushed words = 6 argument bytes */
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));        /* OR AL,AL: AL stays, FLAGS change */
    if (get_al(c) == 0)
        return true;                                /* JE 2250h */

    /* Arguments for the last call (10 bytes), then the 4 bytes for the runtime call. */
    push_global_pointer(m, c);
    push_al_value(m, c, 1);

    /* LEA DI,[bp-8] computes the address only: the reserved locals, with their segment. */
    c->di = (uint16_t)(c->bp - LOCALS);
    push16(m, c, c->ss);
    push16(m, c, c->di);

    /* MOV DI,220Fh: the offset of a string before this routine, with its segment. */
    c->di = 0x220F;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x224B))
        return false;

    return call_00BA_1FEB(m, c, 0x2250);
}

static void ovl_0086_2217(machine *m, cpu *c)
{
    push16(m, c, c->bp);                 /* PUSH BP */
    c->bp = c->sp;                    /* MOV BP,SP */
    c->sp = sub16(c, c->sp, LOCALS);     /* SUB SP,8 -- its FLAGS reach the first call */
    if (!body(m, c))
        return;                             /* a callee did not come back: change nothing more */
    c->sp = c->bp;                    /* MOV SP,BP: drop the locals and leftover words */
    c->bp = pop16(m, c);              /* POP BP */
    retf(m, c, 0);                    /* RETF: the routine removes no arguments */
}

DOS16_HANDLER(pr_ovl_0086_2217, 0x2217u, ovl_0086_2217)
