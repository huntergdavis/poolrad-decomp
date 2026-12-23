/* OVL_0086_100F, GAME.OVR unit 86h [100Fh,1036h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0F4F)

/* MOV AL,byte at es:[di+0x10e]; PUSH AX. AX is pushed whole, so AH keeps its value. */
static void push_al_from(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    set_al(c, rd8(m, seg, off));
    push16(m, c, c->ax);
}

/* PUSH seg; PUSH off: a far pointer passed as two argument words. */
static void push_far_pointer(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, seg);
    push16(m, c, off);
}

/* Between prologue and epilogue. Returns false when a callee never came back. */
static bool body(machine *m, cpu *c)
{
    /* 1015-101F: read the length-prefixed byte via the global pointer, push it as a word. */
    c->di = les(m, c, c->ds, 0x5D92);
    push_al_from(m, c, c->es, (uint16_t)(c->di + 0x10E));

    /* 101F-1028: the local buffer at bp-0xb, then the constant far pointer 0x1004. */
    c->di = (uint16_t)(c->bp - 0x0B);
    push_far_pointer(m, c, c->ss, c->di);
    c->di = 0x1004;
    push_far_pointer(m, c, c->cs, c->di);
    if (!call_0AF8_0B0B(m, c, 0x102E))
        return false;

    /* 102E-102F: push cs plus a near call is one far call inside this unit. */
    return call_near_0F4F(m, c, 0x1032);
}

static void ovl_0086_100f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0C); /* SUB SP,0C sets FLAGS that reach the first call */

    if (!body(m, c))
        return; /* a callee did not come back: change nothing more */

    c->sp = c->bp; /* 1032: MOV SP,BP drops the locals */
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_100f, 0x100Fu, ovl_0086_100f)
