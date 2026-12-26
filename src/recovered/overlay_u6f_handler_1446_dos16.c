#include "dos16.h"
#define DOS16_SEG_14CD 0x2345u
#define DOS16_SEG_14F5 0x2345u
#define DOS16_SEG_1577 0x369Cu
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(00AC, 0025)

static void ovl_006f_1446(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x10u);
    const uint16_t bp = c->bp;
    const uint16_t argument = (uint16_t)(bp + 6u);
    const uint16_t cursor = (uint16_t)(bp - 4u);
    const uint16_t selection = (uint16_t)(bp - 0x10u);

    c->di = les(m, c, c->ss, argument);
    wr8(m, c->es, (uint16_t)(c->di + 0xbfu), 0xffu);
    c->ax = rd16(m, c->ds, 0x5d96u);
    c->ax = or16(c, c->ax, rd16(m, c->ds, 0x5d98u));
    if (c->ax == 0u) {
        c->ax = rd16(m, c->ss, argument);
        c->dx = rd16(m, c->ss, (uint16_t)(argument + 2u));
        wr16(m, c->ds, 0x5d96u, c->ax);
        wr16(m, c->ds, 0x5d98u, c->dx);
        c->ax = rd16(m, c->ss, argument);
        c->dx = rd16(m, c->ss, (uint16_t)(argument + 2u));
        wr16(m, c->ds, 0x5d92u, c->ax);
        wr16(m, c->ds, 0x5d94u, c->dx);
    } else {
        c->ax = rd16(m, c->ds, 0x5d96u);
        c->dx = rd16(m, c->ds, 0x5d98u);
        wr16(m, c->ss, cursor, c->ax);
        wr16(m, c->ss, (uint16_t)(cursor + 2u), c->dx);
        for (;;) {
            c->di = les(m, c, c->ss, cursor);
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
            c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x106u)));
            if (c->ax == 0u) break;
            c->di = les(m, c, c->ss, cursor);
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
            wr16(m, c->ss, cursor, c->ax);
            wr16(m, c->ss, (uint16_t)(cursor + 2u), c->dx);
        }
        c->ax = rd16(m, c->ss, argument);
        c->dx = rd16(m, c->ss, (uint16_t)(argument + 2u));
        c->di = les(m, c, c->ss, cursor); /* ES remains the tail segment at +14CA. */
        wr16(m, c->es, (uint16_t)(c->di + 0x104u), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x106u), c->dx);
    }

    c->di = (uint16_t)(bp - 0x0cu);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 8u;
    push16(m, c, c->ax);
    set_al(c, 0u);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x14cfu)) return;

    c->ax = rd16(m, c->ds, 0x5d96u);
    c->dx = rd16(m, c->ds, 0x5d98u);
    wr16(m, c->ss, cursor, c->ax);
    wr16(m, c->ss, (uint16_t)(cursor + 2u), c->dx);
    for (;;) {
        c->ax = rd16(m, c->ss, cursor);
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(cursor + 2u)));
        if (c->ax == 0u) break;
        c->di = les(m, c, c->ss, cursor);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xbfu)));
        push16(m, c, c->ax);
        c->di = 0x1426u;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0DC0(m, c, 0x14f7u)) return;
        if (/* FLAGS: +14F7 uses the zero flag returned by 0AF8:0DC0. */ (c->flags & 0x40u) == 0u) {
            c->di = les(m, c, c->ss, cursor);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xbfu)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(bp + c->di - 0x0cu), 1u);
        }
        c->di = les(m, c, c->ss, cursor);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
        wr16(m, c->ss, cursor, c->ax);
        wr16(m, c->ss, (uint16_t)(cursor + 2u), c->dx);
    }

    c->ax = rd16(m, c->ss, argument);
    c->dx = rd16(m, c->ss, (uint16_t)(argument + 2u));
    wr16(m, c->ds, 0x5d92u, c->ax);
    wr16(m, c->ds, 0x5d94u, c->dx);
    c->di = les(m, c, c->ds, 0x5d92u);
    wr16(m, c->ss, selection, c->di);
    wr16(m, c->ss, (uint16_t)(selection + 2u), c->es);
    c->di = les(m, c, c->ss, selection);
    wr8(m, c->es, (uint16_t)(c->di + 0xbfu), 0u);

    for (;;) {
        c->di = les(m, c, c->ss, selection);
        const uint8_t index = rd8(m, c->es, (uint16_t)(c->di + 0xbfu));
        cmp8(c, index, 8u);
        if (index >= 8u) break;
        c->di = les(m, c, c->ss, selection);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xbfu)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        const uint8_t used = rd8(m, c->ss, (uint16_t)(bp + c->di - 0x0cu));
        cmp8(c, used, 0u);
        if (used == 0u) break;
        c->di = les(m, c, c->ss, selection);
        const uint16_t at = (uint16_t)(c->di + 0xbfu);
        wr8(m, c->es, at, inc8(c, rd8(m, c->es, at)));
    }

    c->di = les(m, c, c->ds, 0x49d6u);
    const uint16_t at = (uint16_t)(c->di + 0x67cu);
    wr16(m, c->es, at, inc16(c, rd16(m, c->es, at)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(argument + 2u)));
    push16(m, c, rd16(m, c->ss, argument));
    if (!call_00AC_0025(m, c, 0x1579u)) return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4u);
}

DOS16_HANDLER(pr_ovl_006f_1446, 0x1446u, ovl_006f_1446)
