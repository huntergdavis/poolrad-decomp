/* OVL_0077_1734, GAME.OVR unit 77h [1734h,17DCh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 2C48)
DOS16_CALL_NEAR(275B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(00BA, 15F7)
DOS16_CALL_FAR(00BA, 1509)
DOS16_CALL_FAR(00BA, 0BB8)

/* OVL_0077_1734 - Turbo Pascal routine, 2 argument words (far pointer at
 * bp+6h), 16h bytes of locals. Keeps the far pointer from globals 471Ah/471Ch
 * in locals bp-4h/bp-2h and walks it through 00BA/0AF8 library calls. */

/* PUSH the word stored at a frame slot. */
static void push_frame_word(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* LEA DI,[bp-N]; PUSH SS; PUSH DI - far pointer of a local slot. */
static void push_local_pointer(machine *m, cpu *c, int16_t frame_offset)
{
    c->di = (uint16_t)(c->bp + frame_offset);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV AL,value; PUSH AX (AX is pushed whole). */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* PUSH the local pair bp-2h (the segment word) then bp-4h. */
static void push_local_pair(machine *m, cpu *c)
{
    push_frame_word(m, c, -2);
    push_frame_word(m, c, -4);
}

/* PUSH the caller's far pointer: word bp+8h first, then bp+6h. */
static void push_caller_pointer(machine *m, cpu *c)
{
    push_frame_word(m, c, 8);
    push_frame_word(m, c, 6);
}

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* seed locals bp-4h/bp-2h from globals 471Ah/471Ch; 00BA:27D9h, no args */
    c->ax = rd16(m, c->ds, 0x471A);
    c->dx = rd16(m, c->ds, 0x471C);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);
    if (!call_00BA_27D9(m, c, 0x174C))
        return false;

    /* 0AF8:0B0B on CS:1718h of the local at bp-15h */
    push_local_pointer(m, c, -0x15);
    c->di = 0x1718;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x175B))
        return false;

    /* 00BA:2C48 with 1 and the local at bp-4h (and the pair still stacked) */
    push_al(m, c, 1);
    push_local_pointer(m, c, -4);
    if (!call_00BA_2C48(m, c, 0x1768))
        return false;

    /* OR the pair; JE ends the routine when zero */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    if (c->ax == 0)
        return true;

    /* 1770h: copy the pair back into 471Ah/471Ch; then near 275Bh with the pair and the pointer */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 2));
    wr16(m, c->ds, 0x471A, c->ax);
    wr16(m, c->ds, 0x471C, c->dx);
    push_local_pair(m, c);
    push_caller_pointer(m, c);
    if (!call_near_275B(m, c, 0x178D))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        /* 1791h: 0AF8:0B0B on CS:1729h of bp-0Fh, then 00BA:1693h, then done */
        push_local_pointer(m, c, -0x0F);
        c->di = 0x1729;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x17A0))
            return false;
        if (!call_00BA_1693(m, c, 0x17A5))
            return false;
        return true;                    /* JMP to 17D6h */
    }

    /* 17A7h: 00BA:15F7h with the two pointers */
    push_local_pair(m, c);
    push_caller_pointer(m, c);
    if (!call_00BA_15F7(m, c, 0x17B8))
        return false;

    /* 00BA:1509h with the global 5D92h pointer and the caller pointer */
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    push_caller_pointer(m, c);
    if (!call_00BA_1509(m, c, 0x17CB))
        return false;

    /* 00BA:0BB8h with the local pair */
    push_local_pair(m, c);
    if (!call_00BA_0BB8(m, c, 0x17D6))
        return false;
    return true;
}

static void ovl_0077_1734(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x16);   /* SUB SP,16h: FLAGS survive to call 1 */
    if (!body(m, c))
        return;                        /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);                       /* two argument words */
}

DOS16_HANDLER(pr_trade_character_item, 0x1734u, ovl_0077_1734)
