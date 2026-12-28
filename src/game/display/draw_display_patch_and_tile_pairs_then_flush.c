/* OVL_006C_34DF, GAME.OVR unit 6Ch [34DFh,35BEh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0464, 2632)
DOS16_CALL_FAR(03E9, 0039)
DOS16_CALL_FAR(0464, 1B52)

/* Stack frame offsets relative to BP. */
enum {
    ARG_ROW = 0x08,
    ARG_COL = 0x0A
};

static bool call_draw(machine *m, cpu *c, uint8_t mode, uint16_t ret_ip)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_COL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    push16(m, c, c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_ROW)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 0x0018;
    mul16(c, c->dx);
    push16(m, c, c->ax);

    c->ax = 0x000C;
    push16(m, c, c->ax);
    c->ax = 0x0018;
    push16(m, c, c->ax);
    push_byte_arg(m, c, mode);
    c->di = 0x260A;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    push16(m, c, rd16(m, c->ds, 0x4A22));
    push16(m, c, rd16(m, c->ds, 0x4A20));
    return call_0464_2632(m, c, ret_ip);
}

static bool call_pair(machine *m, cpu *c, uint8_t value,
                      uint16_t ret_a, uint16_t ret_b)
{
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_COL)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_ROW)));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, value);
    if (!call_03E9_0039(m, c, ret_a))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_COL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_ROW)));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, value);
    return call_03E9_0039(m, c, ret_b);
}

static bool body(machine *m, cpu *c)
{
    /* 34E2..34E7 */
    uint8_t value = rd8(m, c->ds, 0x4A1E);
    cmp8(c, value, 0);
    if (value == 0) { /* 34E7 JNE 351F */
        if (!call_draw(m, c, 3, 0x351D)) /* 3518 LCALL 0464:2632 */
            return false;
    } else {
        if (!call_draw(m, c, 0, 0x3553)) /* 354E LCALL 0464:2632 */
            return false;
        if (!call_pair(m, c, 0x19, 0x3569, 0x3584)) /* 3564/357F LCALL 03E9:0039 */
            return false;
    }

    if (!call_pair(m, c, 0x0C, 0x359A, 0x35B5)) /* 3595/35B0 LCALL 03E9:0039 */
        return false;
    return call_0464_1B52(m, c, 0x35BA); /* 35B5 LCALL 0464:1B52 */
}

static void ovl_006c_34df(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_draw_display_patch_and_tile_pairs_then_flush, 0x34DFu, ovl_006c_34df)
