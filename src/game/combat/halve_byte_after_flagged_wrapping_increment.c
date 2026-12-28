#include "dos16.h"

static void ovl_005e_0e52(machine *m, cpu *c)
{
    uint16_t arg_byte, tmp_byte, out_byte;
    uint8_t ds_6de3, value, result;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2u);

    arg_byte = (uint16_t)(c->bp + 6u);
    tmp_byte = (uint16_t)(c->bp - 2u);
    out_byte = (uint16_t)(c->bp - 1u);

    value = rd8(m, c->ss, arg_byte);
    set_al(c, value);
    wr8(m, c->ss, tmp_byte, value);

    /* Increment local byte when bit 0 of DS:6DE3h is set. */
    ds_6de3 = rd8(m, c->ds, 0x6DE3u);
    set_al(c, shr8(c, ds_6de3, 1u));
    if ((ds_6de3 & 1u) != 0u)
        wr8(m, c->ss, tmp_byte, inc8(c, rd8(m, c->ss, tmp_byte)));

    set_al(c, rd8(m, c->ss, tmp_byte));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1u);
    result = get_al(c);
    wr8(m, c->ss, out_byte, result);
    set_al(c, rd8(m, c->ss, out_byte));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_halve_byte_after_flagged_wrapping_increment, 0x0E52u, ovl_005e_0e52)
