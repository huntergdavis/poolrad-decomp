/* OVL_0038_18B5, GAME.OVR unit 38h [18B5h,1928h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03E0, 006B)
DOS16_CALL_FAR(00B0, 0052)
DOS16_CALL_FAR(00B0, 0025)

/* OVL_0038_18B5 - Turbo Pascal routine, 5 argument words, no locals.
 * Follows a chain of far pointers (bp+0Ch, then field 108h) and copies
 * fields 0Ah/0Ch of the reached record into globals 6826h/6828h. */

/* PUSH the word stored at a frame slot. */
static void push_frame_word(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* PUSH the global far pointer 6826h/6828h: segment word 6828h first. */
static void push_global_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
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
    /* dereference the pointer at bp+0Ch, then the one in field 108h */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ds, 0x6826, c->ax);
    wr16(m, c->ds, 0x6828, c->dx);

    /* 03E0:006B takes the global pointer; the frame words, 4Bh and CFh stay for 00B0:0052 */
    push_frame_word(m, c, 0x0E);
    push_frame_word(m, c, 0x0C);
    push_al(m, c, 0x4B);
    c->ax = 0x00CF;
    push16(m, c, c->ax);
    push_global_pointer(m, c);
    if (!call_03E0_006B(m, c, 0x18E9))
        return false;

    /* 00B0:0052: callee's AX, 1, and the words still stacked from above */
    push16(m, c, c->ax);
    push_al(m, c, 1);
    if (!call_00B0_0052(m, c, 0x18F2))
        return false;

    /* 00B0:0052 again: pointer, 3Ah, 0 (XOR), FFh, 0 */
    push_global_pointer(m, c);
    push_al(m, c, 0x3A);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_al(m, c, 0xFF);
    push_al(m, c, 0);
    if (!call_00B0_0052(m, c, 0x190B))
        return false;

    /* 00B0:0025: 3Ah, pointer, zeroed DX and AX, 0 */
    push_al(m, c, 0x3A);
    push_global_pointer(m, c);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    push_al(m, c, 0);
    if (!call_00B0_0025(m, c, 0x1924))
        return false;
    return true;
}

static void ovl_0038_18b5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;                       /* a callee did not come back */
    c->bp = pop16(m, c);
    retf(m, c, 10);                   /* five argument words */
}

DOS16_HANDLER(pr_linked_pair_attach_and_dispatch_stage, 0x18B5u, ovl_0038_18b5)
