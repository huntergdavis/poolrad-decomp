/* OVL_0086_19C3, GAME.OVR unit 86h [19C3h,1A09h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)
DOS16_CALL_FAR(00B0, 0025)

/* The routine pushes a VAR-style pointer to its own local buffer (ss:bp-1)
   and a far pointer to a constant string at cs:19C2, then calls the
   runtime library with that string. */

enum { CONST_STRING = 0x19C2 };

static bool body(machine *m, cpu *c)
{
    /* Push the five argument words built with MOV AL / PUSH AX. */
    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);

    /* LEA DI,[BP-1]: the address of this routine's local buffer. */
    c->di = (uint16_t)(c->bp - 1);
    push16(m, c, c->ss);
    push16(m, c, c->di);

    /* The constant string far pointer: segment word first, then offset. */
    c->di = CONST_STRING;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x19E8))
        return false;

    /* PUSH CS + CALL near 8C3h is one helper. */
    if (!call_near_08C3(m, c, 0x19EC))
        return false;

    set_al(c, 0x17);
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ds, 0x6C97));
    push16(m, c, rd16(m, c->ds, 0x6C95));
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    return call_00B0_0025(m, c, 0x1A05);
}

static void ovl_0086_19c3(machine *m, cpu *c)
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

DOS16_HANDLER(pr_spiritual_hammer_spell_wrapper, 0x19C3u, ovl_0086_19c3)
