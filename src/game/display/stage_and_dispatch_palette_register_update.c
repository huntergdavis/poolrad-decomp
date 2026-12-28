/* RES_0464_2A0D, START.EXE segment 464h [2A0Dh,2A4Ah).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0A32, 000B)

/* The two argument words of this routine, and the DS bytes it fills in. */
static const int ARG_P6 = 6;
static const int ARG_P8 = 8;
enum { DS_4A02 = 0x4A02, DS_4A03 = 0x4A03, DS_4A04 = 0x4A04, DS_4A05 = 0x4A05 };

static uint16_t frame(cpu *c, int delta)
{
    return (uint16_t)(c->bp + delta);
}

static void res_0464_2a0d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    wr8(m, c->ds, DS_4A03, 0x10);
    wr8(m, c->ds, DS_4A02, 0);

    /* CMP byte [bp+6], 8; JAE jumps when CF is clear, i.e. byte >= 8. */
    uint8_t arg = rd8(m, c->ss, frame(c, ARG_P6));
    cmp8(c, arg, 8);
    if (arg >= 8) {
        set_al(c, rd8(m, c->ss, frame(c, ARG_P6)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 8);
        wr8(m, c->ds, DS_4A05, get_al(c));
    } else {
        set_al(c, rd8(m, c->ss, frame(c, ARG_P6)));
        wr8(m, c->ds, DS_4A05, get_al(c));
    }

    /* The byte at bp+8 is copied to 4A04h; AL then holds 10h for the push. */
    set_al(c, rd8(m, c->ss, frame(c, ARG_P8)));
    wr8(m, c->ds, DS_4A04, get_al(c));
    set_al(c, 0x10);
    push16(m, c, c->ax);

    c->di = DS_4A02;
    push16(m, c, c->ds);            /* the far pointer DS:DI, segment first */
    push16(m, c, c->di);
    if (!call_0A32_000B(m, c, 0x2A46))
        return;                     /* a callee did not come back: change nothing more */

    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_stage_and_dispatch_palette_register_update, 0x2A0Du, res_0464_2a0d)
