/* OVL_0038_070F, GAME.OVR unit 38h [070Fh,0764h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)

/*
 * ovl_0038_070f -- Turbo Pascal routine with five argument words.
 * The first argument pair is a far pointer (offset at BP+0x0C, segment at
 * BP+0x0E) that is dereferenced twice through offset +0x108 to reach a record
 * whose flag bytes live at +1 and +2.
 */

enum { OFF_ARG = 0x0C, SEG_ARG = 0x0E };

/* PUSH word [BP+0E] ; PUSH word [BP+0C] -- far pointer, segment word first. */
static void push_frame_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + SEG_ARG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + OFF_ARG)));
}

/* MOV AL,value ; PUSH AX -- AX is pushed whole, so AH is left alone. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/*
 * 0744: walk to the record again (the callees may have moved data, so the
 * pointer is re-read from the frame both times) and clear its flag bytes.
 */
static void clear_record_flags(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + OFF_ARG));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 2), 0);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + OFF_ARG));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 1), 0);
}

/* 0715 .. 073F: the guard and the two calls.  False = a callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* LES DI, PTR [BP+0C] ; LES DI, PTR ES:[DI+0x108] ; CMP BYTE ES:[DI+2], 0 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + OFF_ARG));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t value = rd8(m, c->es, (uint16_t)(c->di + 2));
    cmp8(c, value, 0);
    if (value == 0)          /* JE 0744: flag already clear */
        return true;

    /* PUSH [BP+0E] ; PUSH [BP+0C] ; LEA DI, [BP-0C] ; PUSH SS ; PUSH DI
     * ; MOV DI, 703h ; PUSH CS ; PUSH DI */
    push_frame_pointer(m, c);
    c->di = (uint16_t)(c->bp - 0x0C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x0703;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0739))
        return false;

    /* MOV AL, 0Ah ; PUSH AX ; MOV AL, 1 ; PUSH AX */
    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    return call_00BA_16EC(m, c, 0x0744);
}

static void ovl_0038_070f(machine *m, cpu *c)
{
    push16(m, c, c->bp);                      /* PUSH BP */
    c->bp = c->sp;                              /* MOV BP, SP */
    c->sp = sub16(c, c->sp, 0x0C);              /* SUB SP, 0Ch (sets FLAGS) */

    if (!body(m, c))
        return;                                 /* a callee did not come back */

    clear_record_flags(m, c);                   /* 0744 .. 0759 */
    c->sp = c->bp;                              /* MOV SP, BP */
    c->bp = pop16(m, c);                        /* POP BP */
    retf(m, c, 0x0A);                           /* RETF 0Ah */
}

DOS16_HANDLER(pr_ovl_0038_070f, 0x070Fu, ovl_0038_070f)
