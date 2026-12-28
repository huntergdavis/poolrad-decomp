/* OVL_0086_14C7, GAME.OVR unit 86h [14C7h,150Eh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(00B0, 004D)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

/* Constant string used by the runtime-library call at the end. */
enum { CONST_STRING = 0x14C6 };

/* MOV AL,value; PUSH AX (AX is pushed whole, AH untouched). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* XOR AH,AH: clears the high byte, FLAGS change. */
static void clear_ah(cpu *c)
{
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
}

static bool body(machine *m, cpu *c)
{
    /* The spell ID at 681Bh, AL 0 twice, the spell ID again; 26C2 takes only the last. */
    push_al(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    if (!call_00BA_26C2(m, c, 0x14E0))
        return false;

    /* The last argument is replaced by AX with AH cleared, then two more. */
    clear_ah(c);
    push16(m, c, c->ax);
    push_al(m, c, 1);
    push_al(m, c, 8);
    if (!call_00B0_004D(m, c, 0x14EE))
        return false;

    /* POP DX; ADD AX,DX; push the sum, then AX with AL 0Ch. */
    clear_ah(c);
    c->dx = pop16(m, c);
    c->ax = add16(c, c->ax, c->dx);
    push16(m, c, c->ax);
    push_al(m, c, 0x0C);

    /* LEA DI,[BP-1]: address of this routine's local byte buffer. */
    c->di = (uint16_t)(c->bp - 1);
    push16(m, c, c->ss);
    push16(m, c, c->di);

    /* Far pointer to the constant string: segment word first. */
    c->di = CONST_STRING;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1506))
        return false;

    /* PUSH CS + CALL near 8C3h is one helper. */
    return call_near_08C3(m, c, 0x150A);
}

static void ovl_0086_14c7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_shocking_grasp_spell_wrapper, 0x14C7u, ovl_0086_14c7)
