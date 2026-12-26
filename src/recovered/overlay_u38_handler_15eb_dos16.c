/* OVL_0038_15EB, GAME.OVR unit 38h [15EBh,165Dh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1FEB)
DOS16_CALL_FAR(00B0, 0052)

/*
 * ovl_0038_15eb -- Turbo Pascal routine with four argument words.
 *
 * It copies two words out of a record reached through the far pointer at
 * BP+0A (then +0x108) into the globals 6826h/6828h, and keeps handing that
 * pair to further routines.
 */

enum { REC_ARG = 0x0A, PTR_ARG = 0x08 };   /* frame arguments: record pointer, then a word passed on */

/* PUSH word [6828h] ; PUSH word [6826h] -- the two globals, higher address first. */
static void push_global_pair(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
}

/* MOV AL,value ; PUSH AX -- AX is pushed whole, AH is left untouched. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* 15F1 .. 1652.  False = a callee never came back, so nothing more may change. */
static bool body(machine *m, cpu *c)
{
    /* LES DI, PTR [BP+0A] ; LES DI, PTR ES:[DI+0x108]
     * MOV AX, ES:[DI+0A] ; MOV DX, ES:[DI+0C]
     * MOV WORD [6826h], AX ; MOV WORD [6828h], DX */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_ARG));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ds, 0x6826, c->ax);
    wr16(m, c->ds, 0x6828, c->dx);

    /* PUSH [6828h] ; PUSH [6826h] ; MOV AL, 0 ; PUSH AX ; MOV AL, 0 ; PUSH AX */
    push_global_pair(m, c);
    push_al(m, c, 0);
    push_al(m, c, 0);
    if (!call_00B0_0043(m, c, 0x161B))
        return false;

    /* OR AL, AL ; JNE 1657 -- a result other than 0 leaves immediately. */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0)
        return true;

    /* PUSH [6828h] ; PUSH [6826h] ; MOV AL, 1 ; PUSH AX
     *  LEA DI, [BP-0D] ; PUSH SS ; PUSH DI ; MOV DI, 15DEh ; PUSH CS ; PUSH DI */
    push_global_pair(m, c);
    push_al(m, c, 1);
    c->di = (uint16_t)(c->bp - 0x0D);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x15DE;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1639))
        return false;

    /* 1639: a call straight on with the arguments still on the stack. */
    if (!call_00BA_1FEB(m, c, 0x163E))
        return false;

    /* PUSH [6828h] ; PUSH [6826h] ; MOV AL, 34h ; PUSH AX
     *  PUSH [BP+8] ; MOV AL, 0Ch ; PUSH AX ; MOV AL, 0 ; PUSH AX */
    push_global_pair(m, c);
    push_al(m, c, 0x34);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + PTR_ARG)));
    push_al(m, c, 0x0C);
    push_al(m, c, 0);
    return call_00B0_0052(m, c, 0x1657);
}

static void ovl_0038_15eb(machine *m, cpu *c)
{
    push16(m, c, c->bp);                          /* PUSH BP */
    c->bp = c->sp;                                  /* MOV BP, SP */
    c->sp = sub16(c, c->sp, 0x0E);                  /* SUB SP, 0Eh (sets FLAGS) */

    if (!body(m, c))
        return;                                   /* a callee did not come back */

    c->sp = c->bp;                                  /* MOV SP, BP (1657) */
    c->bp = pop16(m, c);                            /* POP BP */
    retf(m, c, 8);                                  /* RETF 8 */
}

DOS16_HANDLER(pr_ovl_0038_15eb, 0x15EBu, ovl_0038_15eb)
