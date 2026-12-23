/* OVL_001C_0951, GAME.OVR unit 1Ch [0951h,0992h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(0709, 0B66)
DOS16_CALL_FAR(002B, 0052)

/* ovl_001c_0951 takes no arguments and reserves three word locals at
 * bp-6 (result of call 3), bp-4 (result of call 3 / pushed later) and a
 * byte at bp-2. Locals live in the stack segment. */
static void ovl_001c_0951(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Reserve the locals (SUB SP,6 sets FLAGS which reach call 1). */
    c->sp = sub16(c, c->sp, 6);

    /* Call 1 (removes 2 bytes): one word pushed with AL=2. */
    set_al(c, 2);
    push16(m, c, c->ax);
    if (!call_002B_002A(m, c, 0x095F))
        return;

    /* Clear the bp-2 byte, then call 2 (removes 4 bytes) with the bytes at
     * ds:7087 and ds:7047 pushed as words. */
    wr8(m, c->ss, (uint16_t)(c->bp - 2), 0);
    set_al(c, rd8(m, c->ds, 0x7087));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, 0x7047));
    push16(m, c, c->ax);
    if (!call_002B_004D(m, c, 0x0970))
        return;

    /* Store AX into the bp-6 local; LEA DI,[bp-2] makes DI its address.
     * Call 3 (removes 6 bytes): SS, DI and a word with AL=0Ah. */
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->ax);
    c->di = (uint16_t)(c->bp - 2);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    set_al(c, 0x0A);
    push16(m, c, c->ax);
    if (!call_0709_0B66(m, c, 0x0980))
        return;

    /* Store AX into the bp-4 local, then call 4 (removes 4 bytes) with
     * both locals read back from the stack. */
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    if (!call_002B_0052(m, c, 0x098E))
        return;

    /* MOV SP,BP; POP BP; RETF. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_0951, 0x0951u, ovl_001c_0951)
