/* RES_00BA_1073, START.EXE segment 0BAh [1073h,10ADh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B25)

/* Format a 16-bit unsigned value into a local buffer and copy it out. */
static void res_00ba_1073(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x100u);

    uint16_t buf = (uint16_t)(c->bp - 0x100u);
    uint16_t value = rd16(m, c->ss, (uint16_t)(c->bp + 6u));
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, value);
    c->ax = xor16(c, value, value);
    push16(m, c, c->ax);
    push16(m, c, c->ss);
    push16(m, c, buf);
    c->ax = 0x00FFu;
    push16(m, c, c->ax);
    c->di = buf;
    if (!call_0AF8_1366(m, c, 0x1093u)) {
        return;
    }

    push16(m, c, c->ss);
    push16(m, c, buf);
    uint16_t dst_off = les(m, c, c->ss, (uint16_t)(c->bp + 8u));
    c->di = dst_off;
    push16(m, c, c->es);
    push16(m, c, dst_off);
    c->ax = 0x00FFu;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x10A7u)) {
        return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + 2u);
}

DOS16_HANDLER(pr_format_unsigned_word_as_decimal_string, 0x1073u, res_00ba_1073)
