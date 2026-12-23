/* OVL_0086_136E, GAME.OVR unit 86h [136Eh,13CCh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)

/* The far pointer kept at 0x6C95/0x6C97: the segment word (higher address) first. */
enum { POINTER_SEG = 0x6C97, POINTER_OFF = 0x6C95 };

static void push_saved_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, POINTER_SEG));
    push16(m, c, rd16(m, c->ds, POINTER_OFF));
}

/* MOV AL,value; PUSH AX. AX is pushed whole, so AH is kept as it was. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Everything between the prologue and the epilogue; false means a callee never returned.
 * Each early return lands on the shared epilogue at 13C8h, so the FLAGS of the last
 * comparison or OR are left for the caller to see. */
static bool body(machine *m, cpu *c)
{
    uint8_t available = rd8(m, c->ds, 0x6C94);
    cmp8(c, available, 0);
    if (available == 0)                 /* JBE 13C8h: nothing buffered */
        return true;

    push_saved_pointer(m, c);
    push_al(m, c, 4);
    push_al(m, c, 0);
    if (!call_00B0_0043(m, c, 0x138E))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0)                 /* JNE 13C8h */
        return true;

    push_saved_pointer(m, c);
    push_al(m, c, 0x0C);
    if (!call_00B0_006B(m, c, 0x13A2))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)                 /* JE 13C8h */
        return true;

    /* A read request: the saved pointer, then the frame slot BP-11H as SS:offset,
     * then this unit's code address CS:135Dh. */
    push_saved_pointer(m, c);
    c->di = (uint16_t)(c->bp - 0x11);   /* LEA DI,[BP-11H]: the address only */
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x135D;                   /* MOV DI,135Dh */
    push16(m, c, c->cs);              /* PUSH CS then PUSH DI: a far code pointer */
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x13BD))
        return false;

    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    return call_00BA_16EC(m, c, 0x13C8);
}

static void ovl_0086_136e(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);     /* SUB SP,12H sets FLAGS; the CMP that follows replaces them */
    if (!body(m, c))
        return;                        /* a callee did not come back: change nothing more */

    c->sp = c->bp;                   /* MOV SP,BP drops the locals */
    c->bp = pop16(m, c);             /* POP BP */
    retf(m, c, 0);                   /* RETF with no argument words */
}

DOS16_HANDLER(pr_ovl_0086_136e, 0x136Eu, ovl_0086_136e)
