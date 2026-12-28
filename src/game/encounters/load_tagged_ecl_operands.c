#include "dos16.h" /* OVL_0025_0000: Step 4 stable address. */
DOS16_CALL_NEAR(1153)
DOS16_CALL_NEAR(06AF)
DOS16_CALL_NEAR(12FB)

static void load_index(machine *m, cpu *c, uint16_t bp)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 1u)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
}

static void ovl_0025_0000(machine *m, cpu *c)
{
    uint16_t bp, di, pos;
    uint8_t count, i, kind;

    /* Prologue: save BP and reserve 8 bytes of local frame. */
    push16(m, c, c->bp);
    bp = c->sp;
    c->bp = bp;
    c->sp = sub16(c, c->sp, 8u);

    wr8(m, c->ss, (uint16_t)(bp - 2u), 0u);
    count = rd8(m, c->ss, (uint16_t)(bp + 6u));
    wr8(m, c->ss, (uint16_t)(bp - 7u), count);

    set_al(c, 1u);
    count = rd8(m, c->ss, (uint16_t)(bp - 7u));
    cmp8(c, 1u, count);
    if (1u <= count) {
        const uint16_t index = (uint16_t)(bp - 1u);
        wr8(m, c->ss, index, 1u);
        for (;;) {

            /* Read the first byte through the far pointer stored at DS:49DE plus 6700h + [DS:49EDh] + 1. */
            pos = inc16(c, rd16(m, c->ds, 0x49EDu));
            di = les(m, c, c->ds, 0x49DEu);
            di = add16(c, di, pos);
            set_dl(c, rd8(m, c->es, (uint16_t)(di + 0x6700u)));
            load_index(m, c, bp);
            wr8(m, c->ds, (uint16_t)(c->di + 0x7005u), get_dl(c));

            /* Read the second byte through the far pointer stored at DS:49DE plus 6700h + [DS:49EDh] + 2. */
            pos = inc16(c, inc16(c, rd16(m, c->ds, 0x49EDu)));
            di = les(m, c, c->ds, 0x49DEu);
            di = add16(c, di, pos);
            set_dl(c, rd8(m, c->es, (uint16_t)(di + 0x6700u)));
            load_index(m, c, bp);
            wr8(m, c->ds, (uint16_t)(c->di + 0x7085u), get_dl(c));

            /* Advance stream offset by 2. */
            pos = inc16(c, inc16(c, rd16(m, c->ds, 0x49EDu)));
            wr16(m, c->ds, 0x49EDu, pos);

            load_index(m, c, bp);
            kind = rd8(m, c->ds, (uint16_t)(c->di + 0x7005u));
            set_al(c, kind);
            if (kind == 1u || kind == 2u || kind == 3u) {
                pos = inc16(c, rd16(m, c->ds, 0x49EDu));
                wr16(m, c->ds, 0x49EDu, pos);
                pos = rd16(m, c->ds, 0x49EDu);
                di = les(m, c, c->ds, 0x49DEu);
                di = add16(c, di, pos);
                set_dl(c, rd8(m, c->es, (uint16_t)(di + 0x6700u)));
                load_index(m, c, bp);
                wr8(m, c->ds, (uint16_t)(c->di + 0x7045u), get_dl(c));
            } else if (kind == 0x80u) {
                uint8_t slot = inc8(c, rd8(m, c->ss, (uint16_t)(bp - 2u)));
                uint16_t val;
                wr8(m, c->ss, (uint16_t)(bp - 2u), slot);
                load_index(m, c, bp);
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x7085u)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                val = c->ax;
                wr16(m, c->ss, (uint16_t)(bp - 6u), val);
                val = rd16(m, c->ss, (uint16_t)(bp - 6u));
                cmp16(c, val, 0u);
                if (val > 0u) {
                    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 6u)));
                    push16(m, c, c->ax);
                    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 2u)));
                    push16(m, c, c->ax);
                    if (!call_near_1153(m, c, 0x00BFu)) {
                        return;
                    }
                } else {
                    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 2u)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    set_cl(c, 8u);
                    di = shl16(c, c->ax, 8u);
                    wr8(m, c->ds, (uint16_t)(di + 0x6FC8u), 0u);
                    c->di = di;
                }
            } else if (kind == 0x81u) {
                uint8_t slot = inc8(c, rd8(m, c->ss, (uint16_t)(bp - 2u)));
                wr8(m, c->ss, (uint16_t)(bp - 2u), slot);
                pos = inc16(c, rd16(m, c->ds, 0x49EDu));
                wr16(m, c->ds, 0x49EDu, pos);
                pos = rd16(m, c->ds, 0x49EDu);
                di = les(m, c, c->ds, 0x49DEu);
                di = add16(c, di, pos);
                set_dl(c, rd8(m, c->es, (uint16_t)(di + 0x6700u)));
                load_index(m, c, bp);
                wr8(m, c->ds, (uint16_t)(c->di + 0x7045u), get_dl(c));

                load_index(m, c, bp);
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x7085u)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                push16(m, c, c->ax);
                load_index(m, c, bp);
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x7045u)));
                push16(m, c, c->ax);
                if (!call_near_06AF(m, c, 0x0113u)) {
                    return;
                }
                wr16(m, c->ss, (uint16_t)(bp - 4u), c->ax);

                set_al(c, rd8(m, c->ss, (uint16_t)(bp - 2u)));
                push16(m, c, c->ax);
                push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 4u)));
                if (!call_near_12FB(m, c, 0x0121u)) {
                    return;
                }
            }

            i = rd8(m, c->ss, (uint16_t)(bp - 1u));
            set_al(c, i);
            uint8_t last_index = rd8(m, c->ss, (uint16_t)(bp - 7u));
            cmp8(c, i, last_index);
            if (i == last_index) {
                break;
            }
            wr8(m, c->ss, index, inc8(c, rd8(m, c->ss, index)));
        }
    }

    wr16(m, c->ds, 0x49EDu, inc16(c, rd16(m, c->ds, 0x49EDu)));
    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_load_tagged_ecl_operands, 0x0000u, ovl_0025_0000)
