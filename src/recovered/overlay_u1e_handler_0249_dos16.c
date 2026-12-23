/* OVL_001E_0249, GAME.OVR unit 1Eh [0249h,02CFh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0013)
DOS16_CALL_NEAR(00BF)
DOS16_CALL_FAR(00B0, 002A)

/* OVL_001E_0249 - Turbo Pascal routine, 0 arguments, 114h bytes of locals.
 * Locals at bp-104h/105h hold a byte and an answer that starts as 59h; each
 * further step runs only while the answer is 59h. Nothing is repeated. */

/* PUSH the word stored at global 5D92h/5D94h: segment word first. */
static void push_global_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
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

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 0x104), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x105), 0x59);

    /* 00BA:2199 with the global pointer, 21h and the slot at bp-4 */
    push_global_pointer(m, c);
    push_al(m, c, 0x21);
    push_local_pointer(m, c, -4);
    if (!call_00BA_2199(m, c, 0x026F))
        return false;

    /* OR AL,AL; JNE - the retry block runs only when the result is zero */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) {
        /* 0AF8:0B0B on CS:022Ch; then the local routine 0013h (push cs included) */
        push_local_pointer(m, c, -0x113);
        c->di = 0x022C;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0283))
            return false;
        if (!call_near_0013(m, c, 0x0287))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x105), get_al(c));
    }

    /* CMP byte[bp-105h],59h; JNE skips to the end - the block runs when still 59h */
    uint8_t sentinel = rd8(m, c->ss, (uint16_t)(c->bp - 0x105));
    cmp8(c, sentinel, 0x59);
    if (sentinel == 0x59) {
        /* 0AF8:0B0B on CS:023Ah, then near 00BFh with AX=3E8h */
        push_local_pointer(m, c, -0x114);
        c->di = 0x023A;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x02A2))
            return false;
        c->ax = 0x03E8;
        push16(m, c, c->ax);
        if (!call_near_00BF(m, c, 0x02AA))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x105), get_al(c));

        /* CMP again; JNE - 00B0:002A only when the answer is still 59h */
        sentinel = rd8(m, c->ss, (uint16_t)(c->bp - 0x105));
        cmp8(c, sentinel, 0x59);
        if (sentinel == 0x59) {
            push_global_pointer(m, c);
            push_al(m, c, 0x21);
            c->ax = xor16(c, c->ax, c->ax);   /* XOR AX,AX */
            c->dx = xor16(c, c->dx, c->dx);   /* XOR DX,DX */
            push16(m, c, c->dx);
            push16(m, c, c->ax);
            if (!call_00B0_002A(m, c, 0x02CB))
                return false;
        }
    }
    return true;
}

static void ovl_001e_0249(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x114);   /* SUB SP,114h: FLAGS survive to call 1 */
    if (!body(m, c))
        return;                        /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001e_0249, 0x0249u, ovl_001e_0249)
