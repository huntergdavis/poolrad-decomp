/* RES_0709_00A0 selects a video page from the low byte of the argument word.
 * AX and the page segment at DS:4A18 receive A000h + (page << 9), modulo 65536. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    PAGE_NUMBER = 6,
    PAGE_SEGMENT = 0x4A18,
};

static void res_0709_00a0(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, PAGE_NUMBER));
    c->cx = 9;
    c->ax = shl16(c, c->ax, get_cl(c));
    c->ax = add16(c, c->ax, 0xA000);
    wr16(m, c->ds, PAGE_SEGMENT, c->ax);

    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_set_ega_draw_page_segment_from_byte, 0x00A0u, res_0709_00a0)
