/* OVL_0086_1439, GAME.OVR unit 86h [1439h,148Dh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(00B0, 004D)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

/* MOV AL,value; PUSH AX. AX is pushed whole, so AH is whatever it held. */
/* XOR AH,AH: the whole word is just the low byte now. */
static void clear_high_byte(cpu *c)
{
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
}

/* XOR AH,AH then SHR AX,1: AX becomes the unsigned half of AL. */
static uint16_t widen_and_halve(cpu *c)
{
    clear_high_byte(c);
    c->ax = shr16(c, c->ax, 1);
    return c->ax;
}

/* The routine's one local byte, at BP-1. */
static uint8_t local_byte(machine *m, cpu *c)
{
    return rd8(m, c->ss, (uint16_t)(c->bp - 1));
}

static void ovl_0086_1439(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);   /* SUB SP,2 sets FLAGS that reach the first call */

    /* Ask 0BA:26C2 for one byte from 0x681B, then keep the answer in the frame. */
    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push16(m, c, c->ax);
    if (!call_00BA_26C2(m, c, 0x1448))
        return;
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    /* 0B0:004D: takes the halved local byte and 4; the spell ID and two words with AL 0 stay for 08C3. */
    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    set_al(c, local_byte(m, c));
    widen_and_halve(c);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 4);
    if (!call_00B0_004D(m, c, 0x1465))
        return;

    /* the result of 00B0:004D, extended with 0, plus half of the local byte; an argument of 08C3. */
    clear_high_byte(c);
    c->dx = c->ax;                         /* MOV DX,AX keeps the callee's AX */
    set_al(c, local_byte(m, c));
    widen_and_halve(c);
    c->ax = add16(c, c->ax, c->dx);        /* ADD AX,DX */
    push16(m, c, c->ax);
    push_byte_arg(m, c, 8);

    /* The frame slot BP-2 is passed as SS:offset, then this unit's code address. */
    c->di = (uint16_t)(c->bp - 2);         /* LEA DI,[BP-2]: the address only */
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x1438;                        /* MOV DI,1438h */
    push16(m, c, c->cs);                   /* PUSH CS then PUSH DI: a far code pointer */
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1485))
        return;

    if (!call_near_08C3(m, c, 0x1489))    /* PUSH CS plus the near call to 08C3h */
        return;

    c->sp = c->bp;                         /* MOV SP,BP drops the locals */
    c->bp = pop16(m, c);                   /* POP BP */
    retf(m, c, 0);                         /* RETF with no argument words */
}

DOS16_HANDLER(pr_cast_magic_missile, 0x1439u, ovl_0086_1439)
