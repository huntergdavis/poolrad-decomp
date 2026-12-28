/* RES_0464_1484, START.EXE segment 464h [1484h,1509h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

/* Reverse the bit order of an 8-bit argument and return it in AL. */
static void res_0464_1484(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = (uint16_t)(c->sp - 2u);

    uint8_t src = rd8(m, c->ss, (uint16_t)(c->bp + 6u));
    uint8_t rev = 0;

    for (unsigned bit = 0; bit < 8u; bit++) {
        uint8_t mask = (uint8_t)(1u << bit);
        uint16_t ax = (uint16_t)(src & mask);
        if (bit < 4u) {
            uint8_t shift = (uint8_t)(7u - 2u * bit);
            ax = shl16(c, ax, shift);
            c->cx = shift;
        } else {
            uint8_t shift = (uint8_t)(2u * bit - 7u);
            ax = shr16(c, ax, shift);
            c->cx = shift;
        }
        rev = add8(c, rev, (uint8_t)ax);
        wr8(m, c->ss, (uint16_t)(c->bp - 2u), rev);
    }

    wr8(m, c->ss, (uint16_t)(c->bp - 1u), rev);
    c->ax = rev;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + 2u);
}

DOS16_HANDLER(pr_reverse_bits_in_unsigned_byte, 0x1484u, res_0464_1484)
