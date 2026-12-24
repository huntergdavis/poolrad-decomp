/* RES_0464_1596, START.EXE segment 464h [1596h,15C7h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"


/* Frame slots of this routine: the argument byte at bp+6, the two bytes it
   writes at bp-2 and bp-1. */
static const int ARG = 6;
static const int SUM = -2;
static const int COPY = -1;

static uint16_t frame(cpu *c, int delta)
{
    return (uint16_t)(c->bp + delta);
}

/* MOV AL, byte [bp+6]; XOR AH,AH; MOV CX,4; SHL AX,CL: AL lands in the low
   four bits of AX, which is then shifted up by CL. */
static void shift_left_four(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame(c, ARG)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = 4;
    c->ax = shl16(c, c->ax, get_cl(c));
}

/* MOV AL, byte [bp+6]; AND AL,0F0h; XOR AH,AH; MOV CX,4; SHR AX,CL. */
static void mask_high_and_shift_right(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame(c, ARG)));
    set_al(c, and8(c, get_al(c), 0xF0));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = 4;
    c->ax = shr16(c, c->ax, get_cl(c));
}

static void res_0464_1596(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);       /* SUB SP,2 sets FLAGS that live to the return */

    shift_left_four(m, c);
    wr8(m, c->ss, frame(c, SUM), get_al(c));

    mask_high_and_shift_right(m, c);
    /* ADD byte [bp-2], AL: bp-2 is read again, added to, written back. */
    wr8(m, c->ss, frame(c, SUM),
        add8(c, rd8(m, c->ss, frame(c, SUM)), get_al(c)));

    /* bp-2 is copied to bp-1 and read back into AL. */
    set_al(c, rd8(m, c->ss, frame(c, SUM)));
    wr8(m, c->ss, frame(c, COPY), get_al(c));
    set_al(c, rd8(m, c->ss, frame(c, COPY)));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_res_0464_1596, 0x1596u, res_0464_1596)
