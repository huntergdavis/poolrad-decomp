/* OVL_0038_2866, GAME.OVR unit 38h [2866h,28A5h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 008E)
DOS16_CALL_NEAR(001F)

/* Stack frame: the record far pointer is stored at bp+0xC (offset) and
 * bp+0xE (segment); a field pointer sits at bp+8. One local byte at bp-1. */
enum { ITEM = 0x08, REC_OFF = 0x0C, REC_SEG = 0x0E };

/* Push the frame's record far pointer: segment word first, then offset. */
static void push_frame_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + REC_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + REC_OFF)));
}

static void ovl_0038_2866(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Reserve the local byte (SUB SP,2 sets FLAGS which reach call 1). */
    c->sp = sub16(c, c->sp, 2);

    /* Call 1 (removes 6 bytes): record, and byte es:[di+0x32] as a word. */
    push_frame_pointer(m, c);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_OFF));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
    push16(m, c, c->ax);
    if (!call_00B0_008E(m, c, 0x287F))
        return;

    /* OR AL,AL; JNE jumps to the epilogue when AL is not zero. */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) {
        /* Call 2 (removes 10 bytes): record, 0x66, byte es:[di+3], word 1. */
        push_frame_pointer(m, c);
        set_al(c, 0x66);
        push16(m, c, c->ax);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
        push16(m, c, c->ax);
        c->ax = 1;
        push16(m, c, c->ax);
        if (!call_near_001F(m, c, 0x289C))
            return;

        /* MOV byte [bp-1], AL (frame slot, via SS). */
        wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    }

    /* MOV SP,BP; POP BP; RETF 0AH. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_2866, 0x2866u, ovl_0038_2866)
