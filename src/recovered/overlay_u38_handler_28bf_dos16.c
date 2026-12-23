/* OVL_0038_28BF, GAME.OVR unit 38h [28BFh,2901h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03E0, 007F)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00B0, 0057)

/* ovl_0038_28bf has 5 argument words. It clears byte +4 behind the
 * pointer at bp+8, then makes three far calls. The words pushed for the
 * third are the record far pointer, a word with AL=3 and the address of
 * the local block at bp-0x1A. CS:28A5h is the address of a text. */
static void ovl_0038_28bf(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Reserve the locals (SUB SP,0x1A sets FLAGS which reach call 1). */
    c->sp = sub16(c, c->sp, 0x1A);

    /* Clear byte +4 behind the pointer at bp+8. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x08));
    wr8(m, c->es, (uint16_t)(c->di + 4), 0);

    /* Call 1 (removes 8 bytes): record, then words with AL=3 and AL=0. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    set_al(c, 3);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    if (!call_03E0_007F(m, c, 0x28DE))
        return;

    /* The record again, a word with AL=3 and the address of the local block
     * (LEA, no read; SS then DI) stay on the stack for call 3. Call 2
     * (removes 4 bytes) takes the text address, CS then DI=28A5h. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    set_al(c, 3);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x1A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x28A5;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x28F6))
        return;

    /* Call 3 (removes 10 bytes): the record, AL=3 and the address of the local block. */
    if (!call_00B0_0057(m, c, 0x28FB))
        return;

    /* MOV SP,BP; POP BP; RETF 0AH. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_28bf, 0x28BFu, ovl_0038_28bf)
