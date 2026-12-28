/* RES_08AE_17AE, START.EXE segment 8AEh [17AEh,181Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

/* DS offsets in the relocated 08AEh segment used by this routine. */
enum {
    DS_BUSY = 0x01D8u,
    DS_COUNT = 0x01D9u,
    DS_PARAM = 0x01FFu,
    DS_SLOTS = 0x0209u,
    DS_REC_BASE = 0x03C7u,
    DS_SRC_BASE = 0x0607u
};

static void res_08ae_17ae(machine *m, cpu *c)
{
    uint16_t val;
    uint8_t count;

    push16(m, c, c->bp);
    c->bp = c->sp;
    push16(m, c, c->ax);
    push16(m, c, c->bx);
    push16(m, c, c->di);
    push16(m, c, c->si);
    push16(m, c, c->ds);

    c->si = rd16(m, c->cs, 0x17B7u);
    c->ds = c->si;
    c->si = rd16(m, c->ss, (uint16_t)(c->bp + 6u));
    wr16(m, c->ds, DS_PARAM, c->si);
    c->si = add16(c, c->si, c->si);
    c->si = add16(c, c->si, c->si);
    c->si = add16(c, c->si, c->si);

    wr8(m, c->ds, DS_BUSY, 1u);
    wr8(m, c->ds, DS_COUNT, 4u);
    c->di = DS_REC_BASE;

    /* Walk 4 records starting at DS:03C7 (stride 30h), pairing words from DS:si+0607. */
    do {
        c->ax = rd16(m, c->ds, (uint16_t)(c->si + DS_SRC_BASE));
        val = c->ax;
        cmp16(c, val, 0u);
        if (val != 0u) {
            /* Zero the 30h-byte record backwards from offset 2Eh to 00h. */
            c->bx = 0x002Eu;
            do {
                wr16(m, c->ds, (uint16_t)(c->bx + c->di), 0u);
                c->bx = sub16(c, c->bx, 2u);
            } while ((int16_t)c->bx >= 0);

            wr16(m, c->ds, (uint16_t)(c->di + 2u), c->ax);
            set_bl(c, 4u);
            set_bl(c, sub8(c, get_bl(c), rd8(m, c->ds, DS_COUNT)));
            (void)sub8(c, (uint8_t)(c->bx >> 8), (uint8_t)(c->bx >> 8));
            c->bx &= 0x00FFu;
            c->ax = rd16(m, c->ds, DS_PARAM);
            wr8(m, c->ds, (uint16_t)(c->bx + DS_SLOTS), get_al(c));
            wr16(m, c->ds, c->di, 1u);
        }

        c->di = add16(c, c->di, 0x0030u);
        c->si = add16(c, c->si, 2u);
        count = dec8(c, rd8(m, c->ds, DS_COUNT));
        wr8(m, c->ds, DS_COUNT, count);
    } while (count != 0u);

    wr8(m, c->ds, DS_BUSY, 0u);
    c->ds = pop16(m, c);
    c->si = pop16(m, c);
    c->di = pop16(m, c);
    c->bx = pop16(m, c);
    c->ax = pop16(m, c);
    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_load_driver_stream_records_from_table_0607, 0x17AEu, res_08ae_17ae)
