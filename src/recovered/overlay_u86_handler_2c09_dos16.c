/* OVL_0086_2C09, GAME.OVR unit 86h [2C09h,2C37h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 23B7)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(2764)

/*
 * Routine at 2C09h.
 *
 * Disassembly:
 *   2C09  push bp
 *   2C0A  mov bp, sp
 *   2C0C  sub sp, 0xa
 *   2C0F  mov al, 0x27
 *   2C11  push ax
 *   2C12  push word ptr [0x5d94]
 *   2C16  push word ptr [0x5d92]
 *   2C1A  lcall 0xba, 0x23b7   ; call_00BA_23B7(m, c, 0x2C1F)
 *   2C1F  push ax
 *   2C20  lea di, [bp - 0xa]
 *   2C23  push ss
 *   2C24  push di
 *   2C25  mov di, 0x2bff
 *   2C28  push cs
 *   2C29  push di
 *   2C2A  lcall 0xaf8, 0xb0b   ; call_0AF8_0B0B(m, c, 0x2C2F)
 *   2C2F  push cs
 *   2C30  call 0x2764          ; call_near_2764(m, c, 0x2C33) (push cs above is part of it)
 *   2C33  mov sp, bp
 *   2C35  pop bp
 *   2C36  retf
 *
 * Same shape as the sibling routines: reserve 0xA bytes of locals, call
 * 00BA:23B7 with the selector byte 27h and the far pointer stored at 0x5D92,
 * pass that call's AX on, then run the nested routine at CS:2BFFh through the
 * Turbo Pascal protected-call helper 0AF8:0B0B, and finish with a far call
 * to 2764h inside this unit.
 */

#define LOCALS_BYTES 0x0A      /* SUB SP, 0xA */
#define LOCAL_SLOT   0xFFF6u   /* BP - 0xA, wrapped to 16 bits */
#define SELECTOR     0x27      /* MOV AL, 27H before the first call */
#define NESTED_IP    0x2BFF    /* the nested routine called through 0AF8:0B0B */

/* Push the far pointer kept at 0x5D92: segment word first, then the offset word. */
static void push_global_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x5D94));   /* segment (higher address) */
    push16(m, c, rd16(m, c->ds, 0x5D92));   /* offset */
}

/* Push a far pointer given as (segment, offset), in the original's order. */
static void push_far_pointer(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, seg);
    push16(m, c, off);
}

/* MOV AL, SELECTOR ; PUSH AX - AX is pushed whole, so AL must really change. */
static void push_selector(machine *m, cpu *c)
{
    set_al(c, SELECTOR);
    push16(m, c, c->ax);
}

static void ovl_0086_2c09(machine *m, cpu *c)
{
    push16(m, c, c->bp);                     /* PUSH BP */
    c->bp = c->sp;                             /* MOV BP, SP */
    c->sp = sub16(c, c->sp, LOCALS_BYTES);     /* SUB SP, 0xA (FLAGS reach the first call) */

    /* Selector byte, then the far pointer at 0x5D92, then 00BA:23B7. */
    push_selector(m, c);
    push_global_pointer(m, c);
    if (!call_00BA_23B7(m, c, 0x2C1F))
        return;

    /* PUSH AX: whatever the callee left in AX. */
    push16(m, c, c->ax);

    /* LEA DI, [BP-0xA] - the address of the local slot, then SS:DI. */
    c->di = (uint16_t)(c->bp + LOCAL_SLOT);
    push_far_pointer(m, c, c->ss, c->di);

    /* MOV DI, 2BFFH ; PUSH CS ; PUSH DI - the far pointer of the nested routine. */
    c->di = NESTED_IP;
    push_far_pointer(m, c, c->cs, c->di);

    if (!call_0AF8_0B0B(m, c, 0x2C2F))
        return;

    /* PUSH CS ; CALL 2764h - a far call inside this unit. */
    if (!call_near_2764(m, c, 0x2C33))
        return;

    /* MOV SP, BP ; POP BP ; RETF */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_2c09, 0x2C09u, ovl_0086_2c09)
