/* RES_03F1_0000, START.EXE segment 3F1h [0000h,0137h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0428, 002A)

/* Push x, y, [bp-3]+kind, 0, 0 and call 0428:002A. */
static bool draw_cell(machine *m, cpu *c, uint16_t x_off, uint16_t y_off, unsigned kind, uint16_t ret_ip)
{
    set_al(c, rd8(m, c->ss, x_off));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, y_off));
    push16(m, c, c->ax);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 3));
    if (kind == 0) {
        c->ax = add16(c, c->ax, 0);
    } else if (kind == 1) {
        c->ax = inc16(c, c->ax);
    } else {
        c->ax = inc16(c, c->ax);
        c->ax = inc16(c, c->ax);
    }
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    return call_0428_002A(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    uint16_t bp_m1 = (uint16_t)(c->bp - 1);
    uint16_t bp_m3 = (uint16_t)(c->bp - 3);
    uint16_t bp_m4 = (uint16_t)(c->bp - 4);
    uint16_t bp_p8 = (uint16_t)(c->bp + 8);
    uint16_t bp_pA = (uint16_t)(c->bp + 0x0A);
    uint16_t bp_pC = (uint16_t)(c->bp + 0x0C);
    uint16_t bp_pE = (uint16_t)(c->bp + 0x0E);

    wr8(m, c->ss, bp_pE, dec8(c, rd8(m, c->ss, bp_pE)));
    wr8(m, c->ss, bp_pC, dec8(c, rd8(m, c->ss, bp_pC)));
    wr8(m, c->ss, bp_pA, inc8(c, rd8(m, c->ss, bp_pA)));
    wr8(m, c->ss, bp_p8, inc8(c, rd8(m, c->ss, bp_p8)));

    /* [bp-3] = ([bp+6] * 3) + 0x114. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    c->ax = add16(c, c->ax, 0x114);
    wr16(m, c->ss, bp_m3, c->ax);

    /* Four corners using base + 0. */
    if (!draw_cell(m, c, bp_pE, bp_pC, 0, 0x003D)) return false;
    if (!draw_cell(m, c, bp_pA, bp_pC, 0, 0x0057)) return false;
    if (!draw_cell(m, c, bp_pE, bp_p8, 0, 0x0071)) return false;
    if (!draw_cell(m, c, bp_pA, bp_p8, 0, 0x008B)) return false;

    /* Loop x from [bp+0xe]+1 to [bp+0xa]-1 using base + 2. */
    set_al(c, rd8(m, c->ss, bp_pA));
    cbw(c);
    c->ax = dec16(c, c->ax);
    wr8(m, c->ss, bp_m4, get_al(c));

    set_al(c, rd8(m, c->ss, bp_pE));
    cbw(c);
    c->ax = inc16(c, c->ax);
    cmp8(c, get_al(c), rd8(m, c->ss, bp_m4));
    if ((int8_t)get_al(c) <= (int8_t)rd8(m, c->ss, bp_m4)) {
        wr8(m, c->ss, bp_m1, get_al(c));
        for (;;) {
            if (!draw_cell(m, c, bp_m1, bp_pC, 2, 0x00BE)) return false;
            if (!draw_cell(m, c, bp_m1, bp_p8, 2, 0x00D7)) return false;
            set_al(c, rd8(m, c->ss, bp_m1));
            cmp8(c, get_al(c), rd8(m, c->ss, bp_m4));
            if (get_al(c) == rd8(m, c->ss, bp_m4))
                break;
            wr8(m, c->ss, bp_m1, inc8(c, get_al(c)));
        }
    }

    /* Loop y from [bp+0xc]+1 to [bp+8]-1 using base + 1. */
    set_al(c, rd8(m, c->ss, bp_p8));
    cbw(c);
    c->ax = dec16(c, c->ax);
    wr8(m, c->ss, bp_m4, get_al(c));

    set_al(c, rd8(m, c->ss, bp_pC));
    cbw(c);
    c->ax = inc16(c, c->ax);
    cmp8(c, get_al(c), rd8(m, c->ss, bp_m4));
    if ((int8_t)get_al(c) <= (int8_t)rd8(m, c->ss, bp_m4)) {
        wr8(m, c->ss, bp_m1, get_al(c));
        for (;;) {
            if (!draw_cell(m, c, bp_pE, bp_m1, 1, 0x0111)) return false;
            if (!draw_cell(m, c, bp_pA, bp_m1, 1, 0x0129)) return false;
            set_al(c, rd8(m, c->ss, bp_m1));
            cmp8(c, get_al(c), rd8(m, c->ss, bp_m4));
            if (get_al(c) == rd8(m, c->ss, bp_m4))
                break;
            wr8(m, c->ss, bp_m1, inc8(c, get_al(c)));
        }
    }

    return true;
}

static void res_03f1_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_draw_tile_border_with_selected_corner_and_edges, 0x0000u, res_03f1_0000)
