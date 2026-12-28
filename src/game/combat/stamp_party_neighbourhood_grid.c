#include "dos16.h" /* OVL_0033_0810: Step 4 stable address. */
#include "ds_names.h"
DOS16_CALL_NEAR(01AD)
DOS16_CALL_NEAR(02BA)
DOS16_CALL_NEAR(0377)
DOS16_CALL_NEAR(040F)
DOS16_CALL_NEAR(0615)
DOS16_CALL_NEAR(0000)

/*
 * OVL_0033_0810
 *
 * Scans a window around (ds:0x6aad, ds:0x6aae) with y in [-2..2] and
 * x in [-6..6]. For each cell, queries near 0x01AD for selectors 6, 0, and 2,
 * storing the results in [bp-8], [bp-7], [bp-9], then calls near helpers
 * 0x02BA, 0x0377, 0x040F, 0x0615 passing bp. Finishes with near call 0x0000.
 */
static void ovl_0033_0810(machine *m, cpu *c)
{
    uint16_t bp = (uint16_t)(c->sp - 2u);

    push16(m, c, c->bp);
    c->bp = bp;
    c->sp = sub16(c, c->sp, 0xau);

    wr8(m, c->ss, (uint16_t)(bp - 2u), 0xfeu);
    for (;;) {
        wr8(m, c->ss, (uint16_t)(bp - 1u), 0xfau);
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(bp - 1u)));
            cbw(c);
            c->dx = c->ax;
            set_al(c, rd8(m, c->ds, PR_PARTY_MAP_X));
            cbw(c);
            c->ax = add16(c, c->ax, c->dx);
            wr8(m, c->ss, (uint16_t)(bp - 3u), get_al(c));

            set_al(c, rd8(m, c->ss, (uint16_t)(bp - 2u)));
            cbw(c);
            c->dx = c->ax;
            set_al(c, rd8(m, c->ds, PR_PARTY_MAP_Y));
            cbw(c);
            c->ax = add16(c, c->ax, c->dx);
            wr8(m, c->ss, (uint16_t)(bp - 4u), get_al(c));

            static const uint8_t selectors[3] = { 6u, 0u, 2u };
            static const uint16_t dests[3] = { 8u, 7u, 9u };
            static const uint16_t rets[3] = { 0x0855u, 0x0867u, 0x0879u };
            for (int i = 0; i < 3; i++) {
                set_al(c, rd8(m, c->ss, (uint16_t)(bp - 3u)));
                push16(m, c, c->ax);
                set_al(c, rd8(m, c->ss, (uint16_t)(bp - 4u)));
                push16(m, c, c->ax);
                set_al(c, selectors[i]);
                push16(m, c, c->ax);
                if (!call_near_01AD(m, c, rets[i])) {
                    return;
                }
                wr8(m, c->ss, (uint16_t)(bp - dests[i]), get_al(c));
            }

            push16(m, c, c->bp);
            if (!call_near_02BA(m, c, 0x0881u)) {
                return;
            }
            push16(m, c, c->bp);
            if (!call_near_0377(m, c, 0x0886u)) {
                return;
            }
            push16(m, c, c->bp);
            if (!call_near_040F(m, c, 0x088bu)) {
                return;
            }
            push16(m, c, c->bp);
            if (!call_near_0615(m, c, 0x0890u)) {
                return;
            }

            uint8_t inner = rd8(m, c->ss, (uint16_t)(bp - 1u));
            cmp8(c, inner, 6u);
            if (inner == 6u) {
                break;
            }
            wr8(m, c->ss, (uint16_t)(bp - 1u), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 1u))));
        }

        uint8_t outer = rd8(m, c->ss, (uint16_t)(bp - 2u));
        cmp8(c, outer, 2u);
        if (outer == 2u) {
            break;
        }
        wr8(m, c->ss, (uint16_t)(bp - 2u), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 2u))));
    }

    if (!call_near_0000(m, c, 0x08a0u)) {
        return;
    }

    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_stamp_party_neighbourhood_grid, 0x0810u, ovl_0033_0810)
