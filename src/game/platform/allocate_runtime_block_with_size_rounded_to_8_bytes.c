/* RES_0802_0020, START.EXE segment 802h [0020h,0040h).
 * Written by a model that is not recorded from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 023F)

static void res_0802_0020(machine *m, cpu *c)
{
    enum {
        ARG_SIZE = 6u,
        ARG_PTR = 8u
    };

    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Push the size at [BP+6] rounded up to a multiple of 8 for 0AF8:023F. */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_SIZE));
    c->ax = add16(c, c->ax, 7u);
    c->ax = and16(c, c->ax, 0xFFF8u);
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x0032u))
        return;

    /* Store the returned DX:AX far pointer through [BP+8]. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2u), c->dx);

    c->bp = pop16(m, c);
    retf(m, c, 6u);
}

DOS16_HANDLER(pr_allocate_runtime_block_with_size_rounded_to_8_bytes, 0x0020u, res_0802_0020)
