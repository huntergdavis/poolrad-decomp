#include "dos16.h" /* OVL_03B4_012F: Step 4 stable address. */

static void ovl_03b4_012f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    uint8_t al = rd8(m, c->ss, (uint16_t)(c->bp + 8));
    uint8_t res = 0x06;

    set_al(c, al);
    cmp8(c, al, 0x0b);
    if (al == 0x0b) {
        res = 0x08;
    } else {
        cmp8(c, al, 0x09);
        if (al != 0x09) {
            cmp8(c, al, 0xdb);
            if (al != 0xdb) {
                cmp8(c, al, 0x06);
                if (al == 0x06)
                    res = 0x01;
            }
        }
    }

    wr8(m, c->ss, (uint16_t)(c->bp - 1), res);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_map_byte_for_view_parameter_6a63, 0x012Fu, ovl_03b4_012f)
