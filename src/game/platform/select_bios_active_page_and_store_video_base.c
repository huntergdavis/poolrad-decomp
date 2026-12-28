/* RES_0709_0071, START.EXE segment 709h [0071h,00A0h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0A32, 000B)

/* The argument byte of this routine, and the DS bytes and word it writes. */
static const int ARG_P6 = 6;
enum { DS_4A02 = 0x4A02, DS_4A03 = 0x4A03, DS_4A16 = 0x4A16 };

static uint16_t frame(cpu *c, int delta)
{
    return (uint16_t)(c->bp + delta);
}

static void res_0709_0071(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    wr8(m, c->ds, DS_4A03, 5);

    /* The byte at bp+6 is copied to 4A02h, then DS:4A02 is pushed as a far
       pointer after the word 10h. */
    set_al(c, rd8(m, c->ss, frame(c, ARG_P6)));
    wr8(m, c->ds, DS_4A02, get_al(c));
    set_al(c, 0x10);
    push16(m, c, c->ax);
    c->di = DS_4A02;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0A32_000B(m, c, 0x008C))
        return;                     /* a callee did not come back: change nothing more */

    /* bp+6 is read again here: AH is cleared, AX shifts up by 9, then 0A000h is
       added and AX is stored at 4A16h. */
    set_al(c, rd8(m, c->ss, frame(c, ARG_P6)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = 9;
    c->ax = shl16(c, c->ax, get_cl(c));
    c->ax = add16(c, c->ax, 0xA000);
    wr16(m, c->ds, DS_4A16, c->ax);

    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_select_bios_active_page_and_store_video_base, 0x0071u, res_0709_0071)
