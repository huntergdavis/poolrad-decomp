/* OVL_0038_0FAC, GAME.OVR unit 38h [0FACh,101Dh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 255B)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)

/*
 * ovl_0038_0fac -- Turbo Pascal routine with three argument words.
 *
 * The record under discussion is reached through the global far pointer at
 * DS:5D92h (offset there, segment at 5D94h); the routine's own arguments
 * are a second far pointer at BP+8 / BP+0A.
 */

enum { OFF_ARG = 0x08, SEG_ARG = 0x0A, GUARD_ARG = 0x06 };

/* PUSH word [5D94h] ; PUSH word [5D92h] -- the global far pointer, segment first. */
static void push_global_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
}

/* PUSH word [BP+0A] ; PUSH word [BP+08] -- the pointer passed in the frame. */
static void push_frame_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + SEG_ARG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + OFF_ARG)));
}

/* MOV AL,value ; PUSH AX -- AX is pushed whole, AH is left untouched. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* 0FB2 .. 1013.  False = a callee never came back, so nothing more may change. */
static bool body(machine *m, cpu *c)
{
    /* LES DI, PTR [5D92h] ; MOV AX, ES:[DI+0CC] ; OR AX, ES:[DI+0CE] */
    c->di = les(m, c, c->ds, 0x5D92);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
    if (flag_z(c))                  /* JE 1017: nothing to do */
        return true;

    /* PUSH [5D94h] ; PUSH [5D92h] ; PUSH [BP+0A] ; PUSH [BP+08] */
    push_global_pointer(m, c);
    push_frame_pointer(m, c);
    if (!call_00BA_255B(m, c, 0x0FD5))
        return false;

    cmp8(c, get_al(c), 1);          /* CMP AL, 1 ; JBE 1017 */
    if (get_al(c) <= 1)
        return true;

    /* 0FD9: MOV AL, 1 ; PUSH AX ; 0FDC: MOV AL, 64h ; PUSH AX */
    push_al(m, c, 1);
    push_al(m, c, 0x64);
    if (!call_00B0_0048(m, c, 0x0FE4))
        return false;

    /* CMP AL, BYTE [BP+6] ; JA 1017 -- the byte is read fresh after the call. */
    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp + GUARD_ARG));
    cmp8(c, get_al(c), limit);
    if (get_al(c) > limit)
        return true;

    /* PUSH [BP+0A] ; PUSH [BP+08] ; LEA DI, [BP-0A] ; PUSH SS ; PUSH DI
     *  ; MOV DI, 0FA2h ; PUSH CS ; PUSH DI */
    push_frame_pointer(m, c);
    c->di = (uint16_t)(c->bp - 0x0A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x0FA2;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0FFE))
        return false;

    /* 0FFE: MOV AL, 0Ah ; PUSH AX ; 1001: MOV AL, 1 ; PUSH AX */
    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x1009))
        return false;

    /* 1009 .. 1013: the three global flag bytes.  DEC BYTE needs dec8. */
    wr8(m, c->ds, 0x6818, 0);
    wr8(m, c->ds, 0x6822, 0xFF);
    wr8(m, c->ds, 0x6823, dec8(c, rd8(m, c->ds, 0x6823)));
    return true;
}

static void ovl_0038_0fac(machine *m, cpu *c)
{
    push16(m, c, c->bp);                      /* PUSH BP */
    c->bp = c->sp;                              /* MOV BP, SP */
    c->sp = sub16(c, c->sp, 0x0A);              /* SUB SP, 0Ah (sets FLAGS) */

    if (!body(m, c))
        return;                                 /* a callee did not come back */

    c->sp = c->bp;                              /* MOV SP, BP (1017) */
    c->bp = pop16(m, c);                        /* POP BP */
    retf(m, c, 6);                              /* RETF 6 */
}

DOS16_HANDLER(pr_ovl_0038_0fac, 0x0FACu, ovl_0038_0fac)
