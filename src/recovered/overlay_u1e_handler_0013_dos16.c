/* OVL_001E_0013, GAME.OVR unit 1Eh [0013h,0076h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(00BA, 17E3)

/* OVL_001E_0013 - Turbo Pascal routine with a 114h-byte local buffer
 * directly below the frame. Arguments: 2 words, one of them a far pointer
 * (the string) at bp+6. */

/* PUSH the AL byte; PUSH AX pushes AX whole, so AL must really change. */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* LEA DI,[bp-N]; PUSH SS; PUSH DI - the far pointer of a local buffer. */
static void push_local_pointer(machine *m, cpu *c, int16_t frame_offset)
{
    c->di = (uint16_t)(c->bp + frame_offset);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* Call 0AF8:0B25 (init/convert?) with the string pointer at bp+6,
     * the local buffer at bp-101h and 0FFh; it removes 10 argument bytes.
     * FLAGS from SUB SP still reach this call. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_local_pointer(m, c, -0x101);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x002E))
        return false;

    /* 00BA:16EC gets the far pointer stored at 5D92h (segment word first),
     * the buffer again, and two zero bytes; it removes 12 bytes. */
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    push_local_pointer(m, c, -0x101);
    push_al(m, c, 0);
    push_al(m, c, 0);
    if (!call_00BA_16EC(m, c, 0x0047))
        return false;

    /* 0AF8:0B0B initialises the buffer at bp-114h; only its own pointer
     * CS:0 is removed, so the buffer pointer stays on the stack. */
    push_local_pointer(m, c, -0x114);
    push16(m, c, c->cs);
    c->di = 0;
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0057))
        return false;

    /* 03C5:0039 takes the buffer (still pushed) plus 0Dh, 0Ah, 0Fh. */
    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    if (!call_03C5_0039(m, c, 0x0065))
        return false;

    /* keep its return byte in the local at bp-1, call 00BA:17E3, re-read */
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    if (!call_00BA_17E3(m, c, 0x006D))
        return false;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_001e_0013(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x114);   /* SUB SP,114h sets FLAGS that survive to call 1 */
    if (!body(m, c))
        return;                            /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);                           /* two argument words */
}

DOS16_HANDLER(pr_ovl_001e_0013, 0x0013u, ovl_001e_0013)
