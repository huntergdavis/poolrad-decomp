/* OVL_03BD_0174, GAME.OVR unit 3BDh [0174h,0211h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0464, 2632)

/* DS addresses referenced by this routine. */
enum {
    DS_260A = 0x260A,
    DS_4A20 = 0x4A20,
    DS_4A22 = 0x4A22
};

/* Push the 9 argument words and call 0464:2632. */
static bool draw_rect(machine *m, cpu *c, uint16_t arg0, uint16_t arg1,
                      uint16_t arg2, uint16_t arg3, uint16_t ds_byte,
                      uint16_t ret_ip)
{
    c->ax = arg0;
    push16(m, c, c->ax);
    c->ax = arg1;
    push16(m, c, c->ax);
    c->ax = arg2;
    push16(m, c, c->ax);
    c->ax = arg3;
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, ds_byte));
    push16(m, c, c->ax);
    c->di = DS_260A;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    push16(m, c, rd16(m, c->ds, DS_4A22));
    push16(m, c, rd16(m, c->ds, DS_4A20));
    return call_0464_2632(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    if (!draw_rect(m, c, 2, 0x10, 0x0B, 0x2B, 0x6A60, 0x019D))
        return false;
    if (!draw_rect(m, c, 2, 0x3B, 0x0B, 0x01, 0x6A61, 0x01C3))
        return false;
    if (!draw_rect(m, c, 2, 0x3C, 0x0B, 0x02, 0x6A62, 0x01E9))
        return false;
    return draw_rect(m, c, 2, 0x3E, 0x0B, 0x2A, 0x6A63, 0x020F);
}

static void ovl_03bd_0174(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_dispatch_four_view_render_bands, 0x0174u, ovl_03bd_0174)
