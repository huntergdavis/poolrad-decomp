/* OVL_0086_24D6, GAME.OVR unit 86h [24D6h,251Eh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

/* Constant string used by the runtime-library call near the end. */
enum { CONST_STRING = 0x24CB, RECORD_TABLE = 0x5D92 };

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
    /* Two arguments, each read fresh from the current spell ID. */
    push_al(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push_al(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    if (!call_00BA_26C2(m, c, 0x24E9))
        return false;

    /* Build a word argument: (sign-extended byte at es:di+10Eh) << 4 + DX. */
    clear_ah(c);
    c->dx = c->ax;
    c->di = les(m, c, c->ds, RECORD_TABLE);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10E)));
    cbw(c);
    set_cl(c, 4);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->ax = add16(c, c->ax, c->dx);
    push16(m, c, c->ax);

    /* AX three times with AL 0, then the far pointers to the local buffer and the string. */
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, 0);
    c->di = (uint16_t)(c->bp - 0x0B);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = CONST_STRING;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x2516))
        return false;

    /* PUSH CS + CALL near 8C3h is one helper. */
    return call_near_08C3(m, c, 0x251A);
}

static void ovl_0086_24d6(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_prayer_spell_wrapper, 0x24D6u, ovl_0086_24d6)
