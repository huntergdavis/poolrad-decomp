/* OVL_001C_2B33, GAME.OVR unit 1Ch [2B33h,2B7Eh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(0709, 0DD3)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 2C48)

/* ovl_001c_2b33 takes no arguments and reserves a 0x100-byte local buffer
 * at bp-0x100 (LEA DI,[bp-0x100] passes its address as SS,DI pairs). */
static void ovl_001c_2b33(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Reserve the buffer (SUB SP,0x100 sets FLAGS which reach call 1). */
    c->sp = sub16(c, c->sp, 0x100);

    /* Call 1 (removes 2 bytes): one word pushed with AL=1. */
    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_002B_002A(m, c, 0x2B42))
        return;

    /* Call 2 (removes 8 bytes): words pushed with AL = 1, 0x11, 0x26, 0x16. */
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0x11);
    push16(m, c, c->ax);
    set_al(c, 0x26);
    push16(m, c, c->ax);
    set_al(c, 0x16);
    push16(m, c, c->ax);
    if (!call_0709_0DD3(m, c, 0x2B53))
        return;

    /* Call 3 (removes 10 bytes): DS,DI for ds:70C8; SS,DI for the buffer;
     * and the word AX=0xFF. */
    c->di = 0x70C8;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x100);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x2B67))
        return;

    /* Call 4 (removes 10 bytes): SS,DI for the buffer again; a word with AL=0;
     * then DS,DI for ds:5D92. */
    c->di = (uint16_t)(c->bp - 0x100);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    set_al(c, 0);
    push16(m, c, c->ax);
    c->di = 0x5D92;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_00BA_2C48(m, c, 0x2B7A))
        return;

    /* MOV SP,BP; POP BP; RETF. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_run_ecl_who_party_selection, 0x2B33u, ovl_001c_2b33)
