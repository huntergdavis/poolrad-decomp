/* RES_00BA_10AD, START.EXE segment BAh [10ADh,10E6h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B25)

static void res_00ba_10ad(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0100);

    /* Push far pointer from [bp+6], 0, local buffer ss:bp-0x100, and 0xFF for call_0AF8_1366. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 8)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 6)));
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x0100);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x10CC))
        return;

    /* Push local buffer ss:bp-0x100, far pointer from [bp+0xA], and 0xFF for call_0AF8_0B25. */
    c->di = (uint16_t)(c->bp - 0x0100);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x10E0))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_format_longint_as_decimal_string, 0x10ADu, res_00ba_10ad)
