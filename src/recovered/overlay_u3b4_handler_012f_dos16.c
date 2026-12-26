#include "dos16.h"

static void ovl_03b4_012f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    uint8_t al = rd8(m, c->ss, (uint16_t)(c->bp + 8));
    uint8_t res = 0x06;

    set_al(c, al);
    cmp8(c, al, 0x0b);
    if (flag_z(c)) {
        res = 0x08;
    } else {
        cmp8(c, al, 0x09);
        if (flag_z(c)) {
            res = 0x06;
        } else {
            cmp8(c, al, 0xdb);
            if (flag_z(c)) {
                res = 0x06;
            } else {
                cmp8(c, al, 0x06);
                if (flag_z(c))
                    res = 0x01;
                else
                    res = 0x06;
            }
        }
    }

    wr8(m, c->ss, (uint16_t)(c->bp - 1), res);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_03b4_012f, 0x012Fu, ovl_03b4_012f)
