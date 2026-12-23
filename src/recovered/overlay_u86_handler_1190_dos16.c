/* OVL_0086_1190, GAME.OVR unit 86h [1190h,11C4h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

enum {
    FLAG_BYTE = 0x681B,   /* the current spell ID, DS:681Bh */
    OWN_BYTE = 0x118F     /* offset of an empty string in the code segment */
};

/* MOV AL,value; PUSH AX. AH is left as it was, and AX is pushed whole. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void ovl_0086_1190(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);   /* SUB SP,2 sets FLAGS that reach the first call */

    /* 00BA:26C2 takes the last spell ID; the words pushed before it stay for 08C3. */
    push_al(m, c, rd8(m, c->ds, FLAG_BYTE));
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, rd8(m, c->ds, FLAG_BYTE));
    if (!call_00BA_26C2(m, c, 0x11A9))
        return;                   /* the callee never came back */

    /* Far call 0AF8:0B0B: first a far pointer to the byte at bp-1, then the
     * far pointer to this routine's own byte. Segment word first each time. */
    push16(m, c, c->ax);          /* 11A9: push ax -- the callee's AX, unchanged */
    push_al(m, c, 9);
    c->di = (uint16_t)(c->bp - 1);        /* lea di,[bp-1]: address only, no read */
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = OWN_BYTE;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x11BC))
        return;

    /* push cs + call 8c3h is one far call inside this unit. */
    if (!call_near_08C3(m, c, 0x11C0))
        return;

    c->sp = c->bp;                /* mov sp, bp (plain mov: FLAGS untouched) */
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_1190, 0x1190u, ovl_0086_1190)
