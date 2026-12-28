/* OVL_0031_0203, GAME.OVR unit 31h [0203h,0255h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0068, 0052)
DOS16_CALL_FAR(0068, 004D)

/*
 * ovl_0031_0203 -- Turbo Pascal routine taking two argument words.
 *
 * Frame slots: the two arguments are a far pointer (offset at BP+6, segment
 * at BP+8).  BP-1 is a one-byte flag local; BP-5 is the address handed to
 * the first helper (the classic Turbo Pascal "lea di, [bp-N]; push ss;
 * push di" idiom for passing a record address).
 */

enum { OFF_ARG = 0x06, SEG_ARG = 0x08 };  /* argument slots: offset then segment */

/* Byte of the flag local, and the address passed to the first helper. */
static uint16_t flag_slot(const cpu *c)  { return (uint16_t)(c->bp - 1); }
static uint16_t addr_slot(const cpu *c)  { return (uint16_t)(c->bp - 5); }

/* MOV BYTE [BP-1], 0 ; MOV AL, BYTE [BP-1] -- the "did nothing" epilogue. */
static void clear_flag_and_read(machine *m, cpu *c)
{
    wr8(m, c->ss, flag_slot(c), 0);
    set_al(c, rd8(m, c->ss, flag_slot(c)));
}

/* MOV AL, BYTE [BP-1] -- reached without clearing, after the second helper. */
static void read_flag(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, flag_slot(c)));
}

/* PUSH word [BP+8] ; PUSH word [BP+6] -- far pointer, segment word first. */
static void push_frame_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + SEG_ARG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + OFF_ARG)));
}

/* Everything between the prologue and the epilogue.  False = a callee never
 * came back, so the caller must stop and change nothing more. */
static bool body(machine *m, cpu *c)
{
    /* LES DI, PTR [BP+6] ; LES DI, PTR ES:[DI+0x108] ; CMP BYTE ES:[DI+0x11], 0 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + OFF_ARG));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t guard = rd8(m, c->es, (uint16_t)(c->di + 0x11));
    cmp8(c, guard, 0);
    if (guard != 0)                /* JNE: the first guard byte is not zero */
    {
        clear_flag_and_read(m, c);
        return true;
    }

    /* LES DI, PTR [BP+6] ; CMP BYTE ES:[DI+0x96], 0 -- read the pointer again. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + OFF_ARG));
    uint8_t value = rd8(m, c->es, (uint16_t)(c->di + 0x96));
    cmp8(c, value, 0);
    if ((int8_t)value <= 0)   /* JLE: byte <= 0 signed */
    {
        clear_flag_and_read(m, c);
        return true;
    }

    /* PUSH [BP+8] ; PUSH [BP+6] ; LEA DI, [BP-5] ; PUSH SS ; PUSH DI */
    push_frame_pointer(m, c);
    c->di = addr_slot(c);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0068_0052(m, c, 0x0233))
        return false;

    /* OR AL, AL ; JE */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
    {
        clear_flag_and_read(m, c);
        return true;
    }

    /* MOV BYTE [BP-1], 1 ; PUSH [BP+8] ; PUSH [BP+6] */
    wr8(m, c->ss, flag_slot(c), 1);
    push_frame_pointer(m, c);
    if (!call_0068_004D(m, c, 0x0246))
        return false;

    /* JMP 024C: the flag byte keeps the 1 that was just stored. */
    read_flag(m, c);
    return true;
}

static void ovl_0031_0203(machine *m, cpu *c)
{
    push16(m, c, c->bp);                  /* PUSH BP */
    c->bp = c->sp;                          /* MOV BP, SP */
    c->sp = sub16(c, c->sp, 6);             /* SUB SP, 6 (sets FLAGS) */

    if (!body(m, c))
        return;                             /* callee never returned */

    c->sp = c->bp;                          /* MOV SP, BP */
    c->bp = pop16(m, c);                    /* POP BP */
    retf(m, c, 4);                          /* RETF 4 */
}

DOS16_HANDLER(pr_gate_record_update_on_candidate_presence, 0x0203u, ovl_0031_0203)
