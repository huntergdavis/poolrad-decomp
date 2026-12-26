#include "dos16.h"
DOS16_CALL_FAR(0AF8, 0DC0)

static void res_00ba_2228(machine *m, cpu *c)
{
    uint16_t bp;
    uint8_t cur, target;

    push16(m, c, c->bp);
    bp = c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2u);

    wr8(m, c->ss, (uint16_t)(bp - 1u), 0u);
    wr8(m, c->ss, (uint16_t)(bp - 2u), 0u);

    c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
    cur = rd8(m, c->es, (uint16_t)(c->di + 0x11Bu));
    target = rd8(m, c->ss, (uint16_t)(bp + 6u));
    set_al(c, cur);
    cmp8(c, cur, target);
    if ((c->flags & 0x01u) == 0u) {
        c->dx = rd8(m, c->ss, (uint16_t)(bp + 6u));
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        c->ax = rd8(m, c->es, (uint16_t)(c->di + 0x11Bu));
        c->ax = sub16(c, c->ax, c->dx);
        wr8(m, c->ss, (uint16_t)(bp - 2u), get_al(c));
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        c->dx = rd8(m, c->es, (uint16_t)(c->di + 0x11Bu));
        c->ax = rd8(m, c->ss, (uint16_t)(bp + 6u));
        c->ax = sub16(c, c->ax, c->dx);
        wr8(m, c->ss, (uint16_t)(bp - 1u), get_al(c));
    }

    if (cmp8(c, rd8(m, c->ss, (uint16_t)(bp - 1u)), 9u),
        (c->flags & 0x41u) == 0u) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x10Cu), 6u);
    } else if (cmp8(c, rd8(m, c->ss, (uint16_t)(bp - 2u)), 0u),
               (c->flags & 0x40u) != 0u &&
               (c->di = les(m, c, c->ss, (uint16_t)(bp + 8u)),
                cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x10Cu)), 1u),
                (c->flags & 0x40u) != 0u)) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x10Cu), 6u);
    } else if (cmp8(c, rd8(m, c->ss, (uint16_t)(bp - 1u)), 0u),
               (c->flags & 0x41u) == 0u) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x10Cu), 5u);
        if (cmp8(c, rd8(m, c->ds, 0x49F3u), 5u), (c->flags & 0x40u) != 0u) {
            set_al(c, rd8(m, c->ss, (uint16_t)(bp - 1u)));
            c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
            wr8(m, c->es, (uint16_t)(c->di + 0x0Eu), get_al(c));
        }
    } else if (cmp8(c, rd8(m, c->ss, (uint16_t)(bp - 2u)), 0u),
               (c->flags & 0x40u) != 0u) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x10Cu), 4u);
    }

    c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10Cu)));
    push16(m, c, c->ax);
    c->di = 0x2208u;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0DC0(m, c, 0x22DCu))
        return;

    if ((c->flags & 0x40u) != 0u) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x10Du), 0u);
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x11Bu), 0u);
        if (cmp8(c, rd8(m, c->ds, 0x49F3u), 5u), (c->flags & 0x40u) != 0u) {
            c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10Eu)));
            cbw(c);
            c->di = c->ax;
            wr8(m, c->ds, (uint16_t)(c->di + 0x6814u),
                dec8(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6814u))));
            c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
            wr8(m, c->es, (uint16_t)(c->di + 3u), 0u);
        }
    } else {
        set_al(c, rd8(m, c->ss, (uint16_t)(bp - 2u)));
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x11Bu), get_al(c));
    }

    c->sp = bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + 6u);
}

DOS16_HANDLER(pr_res_00ba_2228, 0x2228u, res_00ba_2228)
