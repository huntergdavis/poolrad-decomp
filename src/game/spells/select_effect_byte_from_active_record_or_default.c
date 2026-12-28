#include "dos16.h"

static void res_00ba_26c2(machine *m, cpu *c) {
    push16(m, c, c->bp);
    uint16_t bp = c->sp;
    c->bp = bp;
    c->sp = sub16(c, c->sp, 2);

    uint8_t idx = rd8(m, c->ss, (uint16_t)(bp + 6));
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));

    uint8_t kind = rd8(m, c->ds, (uint16_t)(c->di + 0x31fa));
    set_al(c, kind);
    cmp8(c, kind, 0);
    if (kind == 0) {
        c->di = les(m, c, c->ds, 0x5d92);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x96)));
        wr8(m, c->ss, (uint16_t)(bp - 1), get_al(c));
    } else {
        cmp8(c, kind, 1);
        if (kind == 1) {
            c->di = les(m, c, c->ds, 0x5d92);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x9b)));
            wr8(m, c->ss, (uint16_t)(bp - 1), get_al(c));
        } else {
            cmp8(c, kind, 2);
            if (kind == 2) {
                wr8(m, c->ss, (uint16_t)(bp - 1), 0x0c);
            }
        }
    }

    uint8_t flag = rd8(m, c->ds, 0x6dbf);
    cmp8(c, flag, 0);
    if (flag != 0) {
        uint8_t idx2 = rd8(m, c->ss, (uint16_t)(bp + 6));
        set_al(c, idx2);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_cl(c, 4);
        c->di = shl16(c, c->di, get_cl(c));
        uint8_t kind2 = rd8(m, c->ds, (uint16_t)(c->di + 0x31fa));
        cmp8(c, kind2, 2);
        if (kind2 != 2) {
            wr8(m, c->ss, (uint16_t)(bp - 1), 6);
        }
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 1)));
    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_select_effect_byte_from_active_record_or_default, 0x26C2u, res_00ba_26c2)
