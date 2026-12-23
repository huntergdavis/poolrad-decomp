/* OVL_0086_2FD0, GAME.OVR unit 86h [2FD0h,301Dh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00B0, 0089)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1FEB)

/* MOV AL,value; PUSH AX. AX is pushed whole, so AH is kept as it was. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* The far pointer held at 0x6C95/0x6C97: the segment word (higher address) first. */
static void push_saved_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x6C97));
    push16(m, c, rd16(m, c->ds, 0x6C95));
}

/* Everything between the prologue and the epilogue; false means a callee never came back. */
static bool body(machine *m, cpu *c)
{
    push_saved_pointer(m, c);
    push_al(m, c, 2);
    push_al(m, c, 4);
    if (!call_00B0_0048(m, c, 0x2FE9))
        return false;

    set_ah(c, xor8(c, get_ah(c), get_ah(c)));   /* XOR AH,AH clears AH and sets FLAGS */
    c->ax = inc16(c, c->ax);                   /* two INC AX, CF kept */
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_al(m, c, 0);
    if (!call_00B0_0089(m, c, 0x2FF6))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));    /* OR AL,AL feeds the JE below */
    if (get_al(c) == 0)
        return true;                          /* JE 3019h: skip to the epilogue */

    push_saved_pointer(m, c);
    push_al(m, c, 1);
    c->di = (uint16_t)(c->bp - 0x0A);          /* LEA DI,[BP-0AH]: the address only */
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x2FC6;                            /* MOV DI,2FC6h: an offset in this unit */
    push16(m, c, c->cs);                       /* PUSH CS then PUSH DI: a code pointer */
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x3014))
        return false;

    return call_00BA_1FEB(m, c, 0x3019);
}

static void ovl_0086_2fd0(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0A);             /* SUB SP,0AH sets FLAGS seen by the first call */
    if (!body(m, c))
        return;                                /* a callee did not come back: change nothing more */

    c->sp = c->bp;                         /* MOV SP,BP drops the locals */
    c->bp = pop16(m, c);                   /* POP BP */
    retf(m, c, 0);                         /* RETF with no argument words */
}

DOS16_HANDLER(pr_ovl_0086_2fd0, 0x2FD0u, ovl_0086_2fd0)
