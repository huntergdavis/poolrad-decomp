/* OVL_0086_2E4D, GAME.OVR unit 86h [2E4Dh,2ED9h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_FAR(00B0, 002A)
DOS16_CALL_NEAR(228A)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00B0, 0089)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1FEB)

/* OVL_0086_2E4D - Turbo Pascal routine, 0 arguments, 0Ch bytes of locals.
 * Reuses the record pointer kept at DS:6C95h/6C97h as an argument to a
 * chain of 00B0/0AF8/00BA helpers; the flag byte is global 681Fh. */

/* PUSH the far pointer stored at DS:0x6C95: segment word 6C97h first. */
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

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* 00B0:006B with the record pointer and 37h */
    push_global_pointer(m, c);
    push_al(m, c, 0x37);
    if (!call_00B0_006B(m, c, 0x2E63))
        return false;

    /* OR AL,AL; JE - when non-zero set 681Fh, ask 00B0:002A, clear it, done */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        wr8(m, c->ds, 0x681F, 1);
        push_global_pointer(m, c);
        push_al(m, c, 0x16);
        c->ax = xor16(c, c->ax, c->ax);
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        if (!call_00B0_002A(m, c, 0x2E82))
            return false;
        wr8(m, c->ds, 0x681F, 0);
        return true;                    /* JMP to 2ED5h */
    }

    /* local routine 00BA:228Ah (push cs included, no arguments) */
    if (!call_near_228A(m, c, 0x2E8D))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0)
        return true;                    /* JNE to 2ED5h */

    /* 00B0:0048 with 1 and 4; its record-pointer pair stays stacked,
     * then AX = (AX+8), 0 -> 00B0:0089 consumes pointer pair plus those two. */
    push_global_pointer(m, c);
    push_al(m, c, 1);
    push_al(m, c, 4);
    if (!call_00B0_0048(m, c, 0x2EA4))
        return false;
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));   /* XOR AH,AH */
    c->ax = add16(c, c->ax, 8);                 /* ADD AX,8 */
    push16(m, c, c->ax);
    push_al(m, c, 0);
    if (!call_00B0_0089(m, c, 0x2EB2))
        return false;

    /* OR AL,AL; JE - when non-zero, 0AF8:0B0B on CS:2E43h then 00BA:1FEBh */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_global_pointer(m, c);
        push_al(m, c, 1);
        c->di = (uint16_t)(c->bp - 0x0B);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x2E43;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x2ED0))
            return false;
        if (!call_00BA_1FEB(m, c, 0x2ED5))
            return false;
    }
    return true;
}

static void ovl_0086_2e4d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0C);   /* SUB SP,0Ch: FLAGS survive to call 1 */
    if (!body(m, c))
        return;                        /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_2e4d, 0x2E4Du, ovl_0086_2e4d)
