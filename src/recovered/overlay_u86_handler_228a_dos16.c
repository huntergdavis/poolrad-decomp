/* OVL_0086_228A, GAME.OVR unit 86h [228Ah,232Fh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_FAR(00B0, 002A)

/* OVL_0086_228A - Turbo Pascal routine, 0 arguments, 2 bytes of locals.
 * Runs a fixed sequence of 00B0 library calls with the record pointer at
 * DS:6C95h/6C97h; every failed OR AL,AL test flips the local byte at bp-1. */

/* PUSH the far pointer stored at DS:6C95h: segment word 6C97h first. */
static void push_global_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x6C97));
    push16(m, c, rd16(m, c->ds, 0x6C95));
}

/* MOV AL,value; PUSH AX (AX is pushed whole). */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* XOR AX,AX; XOR DX,DX; PUSH DX; PUSH AX - the zero pair for 00B0:002A. */
static void push_zero_pair(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
}

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
    wr8(m, c->ds, 0x681F, 1);

    /* 00B0:006B with 22h; non-zero result marks bp-1 */
    push_global_pointer(m, c);
    push_al(m, c, 0x22);
    if (!call_00B0_006B(m, c, 0x22A9))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        ;   /* JE skips the mark */
    else
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);

    /* 00B0:006B with 2Bh; on a non-zero result run the 02A pair block */
    push_global_pointer(m, c);
    push_al(m, c, 0x2B);
    if (!call_00B0_006B(m, c, 0x22C1))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
        push_global_pointer(m, c);
        push_al(m, c, 0x2C);
        push_zero_pair(m, c);
        if (!call_00B0_002A(m, c, 0x22DF))
            return false;
        push_global_pointer(m, c);
        push_al(m, c, 0x1F);
        push_zero_pair(m, c);
        if (!call_00B0_002A(m, c, 0x22F5))
            return false;
    }

    /* 00B0:006B with 32h; non-zero marks bp-1 and asks 00B0:002A with 39h */
    push_global_pointer(m, c);
    push_al(m, c, 0x32);
    if (!call_00B0_006B(m, c, 0x2305))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
        push_global_pointer(m, c);
        push_al(m, c, 0x39);
        push_zero_pair(m, c);
        if (!call_00B0_002A(m, c, 0x2323))
            return false;
    }

    /* flag 681Fh off, AL = the local mark byte */
    wr8(m, c->ds, 0x681F, 0);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_0086_228a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);   /* SUB SP,2 sets FLAGS that survive to call 1 */
    if (!body(m, c))
        return;                        /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_228a, 0x228Au, ovl_0086_228a)
