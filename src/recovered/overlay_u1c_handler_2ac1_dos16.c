/* OVL_001C_2AC1, GAME.OVR unit 1Ch [2AC1h,2AEBh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(008C, 0025)

/* ovl_001c_2ac1 takes no arguments. It reserves a 1-byte local at bp-1
 * (sub sp,2), then makes three far calls, with one, one and two words, and
 * reads the local from memory each time, as the original does.
 * Frame slots live in the stack segment, so [bp-1] is read and written via SS. */
static void ovl_001c_2ac1(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Reserve the local byte (SUB SP,2 sets FLAGS which survive to call 1). */
    c->sp = sub16(c, c->sp, 2);

    /* Call 1: push the word AX (AL=1, AH from the entry state). */
    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_002B_002A(m, c, 0x2ACF))
        return;

    /* Call 2: MOV AL, byte [bp-1]; PUSH AX (AH stays whatever it is). */
    uint8_t local = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    set_al(c, local);
    push16(m, c, c->ax);
    if (!call_002B_0025(m, c, 0x2AD8))
        return;

    /* MOV byte [bp-1], AL then read the local again (a callee may have
     * written it, so read memory, not the register). */
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    local = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    set_al(c, local);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_008C_0025(m, c, 0x2AE7))
        return;

    /* MOV SP,BP; POP BP; RETF (no arguments removed). */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_2ac1, 0x2AC1u, ovl_001c_2ac1)
