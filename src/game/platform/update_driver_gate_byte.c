/* RES_08AE_181A, START.EXE segment 8AEh [181Ah,1830h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

static void res_08ae_181a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    push16(m, c, c->ax);
    push16(m, c, c->ds);

    /* Store the low byte of word [BP+6] into byte [relocated 08AE:020D]. */
    c->ax = rd16(m, c->cs, 0x1820u);
    c->ds = c->ax;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6u));
    wr8(m, c->ds, 0x020Du, get_al(c));

    c->ds = pop16(m, c);
    c->ax = pop16(m, c);
    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_update_driver_gate_byte, 0x181Au, res_08ae_181a)
