/* OVL_0038_1699, GAME.OVR unit 38h [1699h,16BBh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(15EB)

/* Stack frame of ovl_0038_1699 (bp points at the saved BP word pushed in the
 * prologue). The far pointer at bp+0xE (segment, higher address) and bp+0xC
 * (offset) is pushed before the first call and taken by the second. */
enum { REC_OFF = 0x0C, REC_SEG = 0x0E };

/* Push the far pointer stored in the frame in the original's order:
 * the segment word first (the push at bp+0xE), then the offset (bp+0xC). */
static void push_frame_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + REC_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + REC_OFF)));
}

static void ovl_0038_1699(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* First call (far, callee removes 4 bytes): words with AL=2 and AL=8.
     * The record far pointer pushed before them stays for the second call. */
    push_frame_pointer(m, c);
    set_al(c, 2);
    push16(m, c, c->ax);
    set_al(c, 8);
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, 0x16AD))
        return;

    /* Second call (PUSH CS, near call, callee removes 8 bytes): the record
     * far pointer, AX after XOR AH,AH (the byte the first call returned in AL),
     * and a word with AL=0. */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    if (!call_near_15EB(m, c, 0x16B7))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_roll_2d8_and_dispatch_paralysis_helper, 0x1699u, ovl_0038_1699)
