/* OVL_0038_16E6, GAME.OVR unit 38h [16E6h,170Bh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(15EB)

/* Stack frame of ovl_0038_16e6: bp points at the saved BP word. The far
 * pointer at bp+0xE (segment) and bp+0xC (offset) is pushed before the first
 * call and taken by the second. */
enum { REC_OFF = 0x0C, REC_SEG = 0x0E };

/* Push the far pointer stored in the frame in the original's order:
 * segment word (bp+0xE) first, then the offset (bp+0xC). */
static void push_frame_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + REC_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + REC_OFF)));
}

static void ovl_0038_16e6(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* First call (far, callee removes 4 bytes): words with AL=1 and AL=9.
     * The record far pointer pushed before them stays for the second call. */
    push_frame_pointer(m, c);
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 9);
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, 0x16FA))
        return;

    /* Second call: the record far pointer from call 1 is still on the stack.
     * XOR AH,AH zeroes AH (FLAGS set), ADD AX,0AH adds a word to AX,
     * then AL is set to 0FEh; AX is pushed whole both times. */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0x000A);
    push16(m, c, c->ax);
    set_al(c, 0xFE);
    push16(m, c, c->ax);
    if (!call_near_15EB(m, c, 0x1707))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_dice_fed_paralysis_wrapper_1d9_plus_ten, 0x16E6u, ovl_0038_16e6)
