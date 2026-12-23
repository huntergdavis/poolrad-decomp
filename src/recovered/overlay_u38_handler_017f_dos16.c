/* OVL_0038_017F, GAME.OVR unit 38h [017Fh,01C3h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00B0, 0052)

/* ovl_0038_017f has 5 argument words and one 0x10h-byte local block at
 * bp-0x10. It calls the runtime helper with the block's address and the
 * code address 16Fh, then two more far calls. */
static void ovl_0038_017f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Reserve the local block (SUB SP,0x10 sets FLAGS which reach call 1). */
    c->sp = sub16(c, c->sp, 0x10);

    /* Call 1 (removes 4 bytes): record far pointer, the address of the
     * local block (LEA, pushed as SS then DI), and the code address 16Fh
     * pushed as CS then DI. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    c->di = (uint16_t)(c->bp - 0x10);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x016F;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x019A))
        return;

    /* Call 2 (removes 12 bytes): the leftover address words plus words
     * pushed with AL=0Ah and AL=1. */
    set_al(c, 0x0A);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_00BA_16EC(m, c, 0x01A5))
        return;

    /* Call 3 (removes 12 bytes): record, 7, AX=0A8C0h, then words with
     * AL=0FFh and AL=1. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    set_al(c, 7);
    push16(m, c, c->ax);
    c->ax = 0xA8C0;
    push16(m, c, c->ax);
    set_al(c, 0xFF);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_00B0_0052(m, c, 0x01BD))
        return;

    /* MOV SP,BP; POP BP; RETF 0AH. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_017f, 0x017Fu, ovl_0038_017f)
