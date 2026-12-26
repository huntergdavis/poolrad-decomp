#include "dos16.h"
DOS16_CALL_NEAR(06FB)
DOS16_CALL_NEAR(0A74)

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

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    cmp8(c, get_al(c), 0);
    if (flag_z(c)) {
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 6));
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        c->ax = shl16(c, c->ax, 1);
        c->di = les(m, c, c->ds, 0x49d2);
        c->di = add16(c, c->di, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x6e00), c->dx);
        cmp16(c, rd16(m, c->ss, (uint16_t)(c->bp + 8)), 0x49fd);
        if (flag_z(c)) {
            wr8(m, c->ds, 0x84e8, 1);
        } else {
            cmp16(c, rd16(m, c->ss, (uint16_t)(c->bp + 8)), 0x49fe);
            if (flag_z(c)) {
                wr8(m, c->ds, 0x84e8, 1);
            }
        }
        goto epilogue;
    }

    cmp8(c, get_al(c), 1);
    if (flag_z(c)) {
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
        goto epilogue;
    }

    cmp8(c, get_al(c), 2);
    if (flag_z(c)) {
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 6));
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        c->ax = shl16(c, c->ax, 1);
        c->di = les(m, c, c->ds, 0x49da);
        c->di = add16(c, c->di, c->ax);
        wr16(m, c->es, (uint16_t)(c->di - 0x2e00), c->dx);
        goto epilogue;
    }

    cmp8(c, get_al(c), 3);
    if (flag_z(c)) {
        set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        c->di = les(m, c, c->ds, 0x49de);
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + 0x6700), get_dl(c));
        goto epilogue;
    }

    cmp8(c, get_al(c), 4);
    if (!flag_z(c)) {
        goto epilogue;
    }

    cmp16(c, rd16(m, c->ss, (uint16_t)(c->bp + 8)), 0xbf68);
    if (flag_c(c)) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        cmp16(c, c->ax, 0xfb);
        if (flag_z(c)) {
            goto epilogue;
        }
        cmp16(c, c->ax, 0xfc);
        if (flag_z(c)) {
            goto epilogue;
        }
        cmp16(c, c->ax, 0xb1);
        if (flag_z(c)) {
            goto epilogue;
        }
        cmp16(c, c->ax, 0x3de);
        if (flag_z(c)) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6));
            wr16(m, c->ds, 0x84cc, c->ax);
            goto epilogue;
        }
        cmp16(c, c->ax, 0xb8);
        if (flag_z(c)) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6));
            wr16(m, c->ds, 0x84ce, c->ax);
            goto epilogue;
        }
        cmp16(c, c->ax, 0xb9);
        if (flag_z(c)) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6));
            wr16(m, c->ds, 0x84d0, c->ax);
            goto epilogue;
        }
        goto epilogue;
    }

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));
    c->ax = sub16(c, c->ax, 0xbf68);
    wr16(m, c->ss, (uint16_t)(c->bp + 8), c->ax);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 8));

    cmp16(c, c->ax, 0xe3);
    if (flag_z(c)) {
        wr8(m, c->ds, 0x84e6, 1);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
        wr8(m, c->ds, 0x6aad, get_al(c));
        goto epilogue;
    }

    cmp16(c, c->ax, 0xe4);
    if (flag_z(c)) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
        wr8(m, c->ds, 0x6aae, get_al(c));
        wr8(m, c->ds, 0x84e6, 1);
        goto epilogue;
    }

    cmp16(c, c->ax, 0xe5);
    if (flag_z(c)) {
        do {
            wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6));
            cmp16(c, c->ax, 0);
            if (flag_z(c)) {
                wr8(m, c->ds, 0x6aaf, 0);
            } else {
                cmp16(c, c->ax, 1);
                if (flag_z(c)) {
                    wr8(m, c->ds, 0x6aaf, 2);
                } else {
                    cmp16(c, c->ax, 2);
                    if (flag_z(c)) {
                        wr8(m, c->ds, 0x6aaf, 4);
                    } else {
                        cmp16(c, c->ax, 3);
                        if (flag_z(c)) {
                            wr8(m, c->ds, 0x6aaf, 6);
                        } else {
                            wr8(m, c->ss, (uint16_t)(c->bp - 2), 0);
                            wr16(m, c->ss, (uint16_t)(c->bp + 6), sub16(c, rd16(m, c->ss, (uint16_t)(c->bp + 6)), 4));
                        }
                    }
                }
            }
            cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), 1);
        } while (!flag_z(c));
        wr8(m, c->ds, 0x84e6, 1);
        goto epilogue;
    }

    cmp16(c, c->ax, 0xf1);
    if (flag_z(c)) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
        wr8(m, c->ds, 0x6f68, get_al(c));
        wr8(m, c->ds, 0x84e5, 1);
        goto epilogue;
    }

    cmp16(c, c->ax, 0xf7);
    if (flag_z(c)) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
        wr8(m, c->ds, 0x6f69, get_al(c));
        wr8(m, c->ds, 0x84e5, 1);
        goto epilogue;
    }

    cmp16(c, c->ax, 0x10ba);
    if (flag_z(c)) {
        goto epilogue;
    }

epilogue:
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_0025_0c77, 0x0C77u, ovl_0025_0c77)
