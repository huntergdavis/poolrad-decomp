/* RES_0464_00CF, START.EXE segment 464h [00CFh,00FFh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0A32, 000B)

static void res_0464_00cf(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    set_al(c, rd8(m, c->ds, 0x4A1D));
    wr8(m, c->ds, 0x4A1C, get_al(c));
    wr8(m, c->ds, 0x4A03, 0);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
    wr8(m, c->ds, 0x4A02, get_al(c));

    /* Push 0x10 (in AL, keeping AH) and far pointer ds:0x4A02 for call_0A32_000B. */
    set_al(c, 0x10);
    push16(m, c, c->ax);
    c->di = 0x4A02;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0A32_000B(m, c, 0x00F3))
        return;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
    wr8(m, c->ds, 0x4A1D, get_al(c));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_set_video_mode, 0x00CFu, res_0464_00cf)
