/* RES_0802_0175, START.EXE segment 802h [0175h,0193h).
 * Written by a model that is not recorded from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0040)

static void res_0802_0175(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Pass bytes from [BP+C], [BP+A], [BP+8], [BP+6] and 0xDB in AL with AH unchanged. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Cu)));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Au)));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x08u)));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x06u)));
    push16(m, c, c->ax);
    set_al(c, 0xDBu);
    push16(m, c, c->ax);
    if (!call_near_0040(m, c, 0x018Fu))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 8u);
}

DOS16_HANDLER(pr_fill_text_prompt_block, 0x0175u, res_0802_0175)
