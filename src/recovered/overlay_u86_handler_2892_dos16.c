/* OVL_0086_2892, GAME.OVR unit 86h [2892h,28BCh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(2764)

/*
 * Routine at 2892h.
 *
 * Disassembly:
 *   2892  push bp
 *   2893  mov bp, sp
 *   2895  sub sp, 0xa
 *   2898  mov al, 0x2a
 *   289A  push ax
 *   289B  les di, ptr [0x5d92]
 *   289F  mov al, byte ptr es:[di + 0x10e]
 *   28A4  push ax
 *   28A5  lea di, [bp - 0xa]
 *   28A8  push ss
 *   28A9  push di
 *   28AA  mov di, 0x2888
 *   28AD  push cs
 *   28AE  push di
 *   28AF  lcall 0xaf8, 0xb0b   ; call_0AF8_0B0B(m, c, 0x28B4)
 *   28B4  push cs
 *   28B5  call 0x2764          ; call_near_2764(m, c, 0x28B8) (push cs above is part of it)
 *   28B8  mov sp, bp
 *   28BA  pop bp
 *   28BB  retf
 *
 * It reserves 0xA bytes of locals, then calls the Turbo Pascal protected-call
 * helper with the far pointer of the local slot (SS:BP-0xA) followed by the
 * far pointer CS:2888h, i.e. a nested routine in this unit. Finally it drops
 * the locals by setting SP back to BP, pops BP and returns.
 */

/* The single local slot this routine addresses: BP - 0x0A. */
#define LOCALS_BYTES 0x0A
#define LOCAL_SLOT   ((uint16_t)(-(uint16_t)LOCALS_BYTES))

/* [0x5D92] holds a far pointer; LES leaves ES pointing at its segment word. */
static void set_record_from_global_pointer(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x5D92);
}

static void ovl_0086_2892(machine *m, cpu *c)
{
    push16(m, c, c->bp);                     /* PUSH BP */
    c->bp = c->sp;                             /* MOV BP, SP */
    c->sp = sub16(c, c->sp, LOCALS_BYTES);     /* SUB SP, 0xA (FLAGS reach the first call) */

    /* MOV AL, 2AH ; PUSH AX  - first argument: the selector/size byte. */
    set_al(c, 0x2A);
    push16(m, c, c->ax);

    /* LES DI, PTR [0x5D92] ; MOV AL, ES:[DI+0x10E] ; PUSH AX */
    set_record_from_global_pointer(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10E)));
    push16(m, c, c->ax);

    /* LEA DI, [BP-0xA] - the address of the local slot, not its contents. */
    c->di = (uint16_t)(c->bp + LOCAL_SLOT);

    /* PUSH SS ; PUSH DI : the far pointer of the local slot. */
    push16(m, c, c->ss);
    push16(m, c, c->di);

    /* MOV DI, 2888H ; PUSH CS ; PUSH DI : the far pointer CS:2888h. */
    c->di = 0x2888;
    push16(m, c, c->cs);
    push16(m, c, c->di);

    if (!call_0AF8_0B0B(m, c, 0x28B4))
        return;                     /* the callee never returned: change nothing more */

    /* PUSH CS ; CALL 0x2764 - a far call inside this unit. */
    if (!call_near_2764(m, c, 0x28B8))
        return;

    /* MOV SP, BP ; POP BP ; RETF */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_2892, 0x2892u, ovl_0086_2892)
