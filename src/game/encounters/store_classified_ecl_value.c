#include "dos16.h" /* OVL_0025_0C77: Step 4 stable address. */
#include "ds_names.h"
DOS16_CALL_NEAR(06FB)
DOS16_CALL_NEAR(0A74)

static void write_mode_4(machine *m, cpu *c)
{
    uint16_t index = rd16(m, c->ss, (uint16_t)(c->bp + 8));
    cmp16(c, index, 0xbf68);
    if (index < 0xbf68) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        cmp16(c, c->ax, 0xfb);
        if (c->ax == 0xfb) {
            return;
        }
        cmp16(c, c->ax, 0xfc);
        if (c->ax == 0xfc) {
            return;
        }
        cmp16(c, c->ax, 0xb1);
        if (c->ax == 0xb1) {
            return;
        }
        cmp16(c, c->ax, 0x3de);
        if (c->ax == 0x3de) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6));
            wr16(m, c->ds, 0x84cc, c->ax);
            return;
        }
        cmp16(c, c->ax, 0xb8);
        if (c->ax == 0xb8) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6));
            wr16(m, c->ds, 0x84ce, c->ax);
            return;
        }
        cmp16(c, c->ax, 0xb9);
        if (c->ax == 0xb9) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6));
            wr16(m, c->ds, 0x84d0, c->ax);
        }
        return;
    }

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
    c->ax = sub16(c, c->ax, 0xbf68);
    wr16(m, c->ss, (uint16_t)(c->bp + 8), c->ax);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));

    cmp16(c, c->ax, 0xe3);
    if (c->ax == 0xe3) {
        wr8(m, c->ds, 0x84e6, 1);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
        wr8(m, c->ds, PR_PARTY_MAP_X, get_al(c));
        return;
    }

    cmp16(c, c->ax, 0xe4);
    if (c->ax == 0xe4) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
        wr8(m, c->ds, PR_PARTY_MAP_Y, get_al(c));
        wr8(m, c->ds, 0x84e6, 1);
        return;
    }

    cmp16(c, c->ax, 0xe5);
    if (c->ax == 0xe5) {
        uint8_t done;
        do {
            wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6));
            cmp16(c, c->ax, 0);
            if (c->ax == 0) {
                wr8(m, c->ds, PR_PARTY_FACING, 0);
            } else if ((cmp16(c, c->ax, 1), c->ax == 1)) {
                wr8(m, c->ds, PR_PARTY_FACING, 2);
            } else if ((cmp16(c, c->ax, 2), c->ax == 2)) {
                wr8(m, c->ds, PR_PARTY_FACING, 4);
            } else if ((cmp16(c, c->ax, 3), c->ax == 3)) {
                wr8(m, c->ds, PR_PARTY_FACING, 6);
            } else {
                wr8(m, c->ss, (uint16_t)(c->bp - 2), 0);
                wr16(m, c->ss, (uint16_t)(c->bp + 6), sub16(c, rd16(m, c->ss, (uint16_t)(c->bp + 6)), 4));
            }
            done = rd8(m, c->ss, (uint16_t)(c->bp - 2));
            cmp8(c, done, 1);
        } while (done != 1);
        wr8(m, c->ds, 0x84e6, 1);
        return;
    }

    cmp16(c, c->ax, 0xf1);
    if (c->ax == 0xf1) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
        wr8(m, c->ds, 0x6f68, get_al(c));
        wr8(m, c->ds, 0x84e5, 1);
        return;
    }

    cmp16(c, c->ax, 0xf7);
    if (c->ax == 0xf7) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
        wr8(m, c->ds, 0x6f69, get_al(c));
        wr8(m, c->ds, 0x84e5, 1);
        return;
    }

    cmp16(c, c->ax, 0x10ba);
}

static void ovl_0025_0c77(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 8)));
    if (!call_near_06FB(m, c, 0x0c84)) {
        return;
    }
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    set_al(c, mode);
    cmp8(c, mode, 0);
    if (mode == 0) {
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 6));
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        c->ax = shl16(c, c->ax, 1);
        c->di = les(m, c, c->ds, 0x49d2);
        c->di = add16(c, c->di, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x6e00), c->dx);
        uint16_t index = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        cmp16(c, index, 0x49fd);
        if (index == 0x49fd) {
            wr8(m, c->ds, 0x84e8, 1);
        } else {
            index = rd16(m, c->ss, (uint16_t)(c->bp + 8));
            cmp16(c, index, 0x49fe);
            if (index == 0x49fe) {
                wr8(m, c->ds, 0x84e8, 1);
            }
        }
    } else if ((cmp8(c, mode, 1), mode == 1)) {
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 6));
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        c->ax = shl16(c, c->ax, 1);
        c->di = les(m, c, c->ds, 0x49d6);
        c->di = add16(c, c->di, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x2a00), c->dx);
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 8)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 6)));
        if (!call_near_0A74(m, c, 0x0cd8)) {
            return;
        }
    } else if ((cmp8(c, mode, 2), mode == 2)) {
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 6));
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        c->ax = shl16(c, c->ax, 1);
        c->di = les(m, c, c->ds, 0x49da);
        c->di = add16(c, c->di, c->ax);
        wr16(m, c->es, (uint16_t)(c->di - 0x2e00), c->dx);
    } else if ((cmp8(c, mode, 3), mode == 3)) {
        set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        c->di = les(m, c, c->ds, 0x49de);
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + 0x6700), get_dl(c));
    } else if ((cmp8(c, mode, 4), mode == 4)) {
        write_mode_4(m, c);
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_store_classified_ecl_value, 0x0C77u, ovl_0025_0c77)
