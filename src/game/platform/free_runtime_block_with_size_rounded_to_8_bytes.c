/* RES_0802_0000, START.EXE segment 802h [0000h,0020h).
 * Written by a model that is not recorded from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0254)

static void res_0802_0000(machine *m, cpu *c)
{
    enum {
        ARG_SIZE = 6u,
        ARG_PTR = 8u
    };

    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Push the far pointer stored at [BP+8], then the size at [BP+6] rounded up to a multiple of 8. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 2u)));
    push16(m, c, rd16(m, c->es, c->di));
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_SIZE));
    c->ax = add16(c, c->ax, 7u);
    c->ax = and16(c, c->ax, 0xFFF8u);
    push16(m, c, c->ax);
    if (!call_0AF8_0254(m, c, 0x001Cu))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 6u);
}

DOS16_HANDLER(pr_free_runtime_block_with_size_rounded_to_8_bytes, 0x0000u, res_0802_0000)
