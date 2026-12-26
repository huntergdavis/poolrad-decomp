#include "dos16.h"

static void res_0802_094a(machine *m, cpu *c)
{
    enum {
        ARG_VAL = 6,
        DS_CUR = 0x5376,
        DS_PREV = 0x5377
    };

    push16(m, c, c->bp);
    c->bp = c->sp;

    set_al(c, rd8(m, c->ds, DS_CUR));
    wr8(m, c->ds, DS_PREV, get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_VAL)));
    wr8(m, c->ds, DS_CUR, get_al(c));

    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_res_0802_094a, 0x094Au, res_0802_094a)
