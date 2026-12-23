/* OVL_0086_106B, GAME.OVR unit 86h [106Bh,10A6h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00B0, 0089)
DOS16_CALL_FAR(00BA, 234A)

/* OVL_0086:106B -- a Turbo Pascal routine that takes no arguments (plain `retf`).
 * It reads the flag byte at DS:6C94h and the far pointer stored at DS:6C95h
 * (offset word at 6C95h, segment word at 6C97h). */

enum { FLAG = 0x6C94, PTR_OFF = 0x6C95, PTR_SEG = 0x6C97 };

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

/* Everything between the prologue and the shared epilogue (10A4h). Returns false
 * when a callee never came back. */
static bool body(machine *m, cpu *c)
{
    /* CMP BYTE [6C94],0 ; JNE 1077h -> fall through only when the flag byte is non-zero. */
    uint8_t flag = rd8(m, c->ds, FLAG);
    cmp8(c, flag, 0);
    if (flag == 0)
        return true;                    /* JMP 10A4h */

    push_global_pointer(m, c);
    push_al_value(m, c, 1);
    push_al_value(m, c, 8);
    if (!call_00B0_0048(m, c, 0x108A))
        return false;

    push16(m, c, c->ax);                /* PUSH AX: the value the call just left in AX */
    push_al_value(m, c, 0);
    if (!call_00B0_0089(m, c, 0x1093))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));    /* OR AL,AL: AL stays, FLAGS change */
    if (get_al(c) != 0) {               /* JE 10A4h -> continue only when AL is non-zero */
        push_global_pointer(m, c);
        return call_00BA_234A(m, c, 0x10A4);
    }
    return true;
}

static void ovl_0086_106b(machine *m, cpu *c)
{
    push16(m, c, c->bp);                /* PUSH BP */
    c->bp = c->sp;                    /* MOV BP,SP */
    if (!body(m, c))
        return;                        /* a callee did not come back: change nothing more */
    c->bp = pop16(m, c);              /* POP BP */
    retf(m, c, 0);                    /* RETF: the routine removes no arguments */
}

DOS16_HANDLER(pr_ovl_0086_106b, 0x106Bu, ovl_0086_106b)
