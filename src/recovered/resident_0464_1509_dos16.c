/* RES_0464_1509, START.EXE segment 464h [1509h,1596h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"


/* Frame slots: the argument word at bp+6, the word accumulated at bp-4, the
   copy of it at bp-2. */
static const int ARG = 6;
static const int SUM = -4;
static const int COPY = -2;

/* The eight DS words AX is ANDed with, 25F3h down to 25E5h, two bytes apart. */
enum { BLOCKS = 8 };
enum { MASK_BASE = 0x25F3 };

/* CL for each block: SHL for the first four, SHR for the last four. */
static const uint16_t SHIFTS[BLOCKS] = { 0xE, 0xA, 0x6, 0x2, 0x2, 0x6, 0xA, 0xE };

static uint16_t frame(cpu *c, int delta)
{
    return (uint16_t)(c->bp + delta);
}

static void res_0464_1509(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);       /* SUB SP,4 sets FLAGS that live to the return */

    for (unsigned i = 0; i < BLOCKS; ++i) {
        c->ax = rd16(m, c->ss, frame(c, ARG));
        c->ax = and16(c, c->ax, rd16(m, c->ds, (uint16_t)(MASK_BASE - 2 * i)));
        c->cx = SHIFTS[i];
        if (i < BLOCKS / 2)
            c->ax = shl16(c, c->ax, get_cl(c));
        else
            c->ax = shr16(c, c->ax, get_cl(c));

        if (i == 0) {
            wr16(m, c->ss, frame(c, SUM), c->ax);
        } else {
            /* ADD word [bp-4], AX: bp-4 is read, added to, and written back. */
            wr16(m, c->ss, frame(c, SUM),
                add16(c, rd16(m, c->ss, frame(c, SUM)), c->ax));
        }
    }

    /* bp-4 is copied to bp-2 and read back into AX. */
    c->ax = rd16(m, c->ss, frame(c, SUM));
    wr16(m, c->ss, frame(c, COPY), c->ax);
    c->ax = rd16(m, c->ss, frame(c, COPY));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_res_0464_1509, 0x1509u, res_0464_1509)
