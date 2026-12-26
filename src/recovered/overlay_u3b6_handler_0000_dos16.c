#include "dos16.h"
#define DOS16_SEG_01E4 0x2345u
DOS16_CALL_FAR(03E9, 002A)

static void ovl_03b6_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);

    wr8(m, c->ss, (uint16_t)(c->bp - 2), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 8), 0);

    for (;;) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
        wr8(m, c->ss, (uint16_t)(c->bp - 7), 0);

        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + 8)));
            wr8(m, c->ss, (uint16_t)(c->bp - 4), get_al(c));

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 8)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + 6)));
            wr8(m, c->ss, (uint16_t)(c->bp - 5), get_al(c));

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));
            cbw(c);
            c->cx = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)));
            cbw(c);
            c->dx = 0x2c;
            mul16(c, c->dx);
            c->di = c->ax;
            c->di = add16(c, c->di, c->cx);
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3648)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = dec16(c, c->ax);
            wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));

            wr8(m, c->ss, (uint16_t)(c->bp - 3), 1);
            for (;;) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
                cbw(c);
                c->di = c->ax;
                c->di = shl16(c, c->di, 1);
                c->si = c->di;
                c->di = shl16(c, c->di, 1);
                c->di = add16(c, c->di, c->si);
                c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0xc30));
                c->dx = xor16(c, c->dx, c->dx);
                c->cx = c->ax;
                c->bx = c->dx;
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));
                cbw(c);
                cwd(c);
                cmp16(c, c->dx, c->bx);
                if (flag_z(c)) {
                    cmp16(c, c->ax, c->cx);
                    if (flag_z(c)) {
                        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
                        cbw(c);
                        c->di = c->ax;
                        c->di = shl16(c, c->di, 1);
                        c->si = c->di;
                        c->di = shl16(c, c->di, 1);
                        c->di = add16(c, c->di, c->si);
                        c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0xc32));
                        c->dx = xor16(c, c->dx, c->dx);
                        c->cx = c->ax;
                        c->bx = c->dx;
                        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)));
                        cbw(c);
                        cwd(c);
                        cmp16(c, c->dx, c->bx);
                        if (flag_z(c)) {
                            cmp16(c, c->ax, c->cx);
                            if (flag_z(c)) {
                                uint8_t k = rd8(m, c->ss, (uint16_t)(c->bp - 3));
                                set_al(c, k);
                                bool update = false;
                                cmp8(c, k, 3);
                                if (flag_z(c)) {
                                    c->di = les(m, c, c->ds, 0x49d2);
                                    cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x318)), 0xff);
                                    if (!flag_z(c))
                                        update = true;
                                } else {
                                    cmp8(c, k, 4);
                                    if (flag_z(c)) {
                                        c->di = les(m, c, c->ds, 0x49d2);
                                        cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x3a4)), 0);
                                        if (!flag_z(c)) {
                                            update = true;
                                        } else {
                                            c->di = les(m, c, c->ds, 0x49d2);
                                            c->ax = and16(c, rd16(m, c->es, (uint16_t)(c->di + 0x2f8)), 8);
                                            c->ax = or16(c, c->ax, c->ax);
                                            if (!flag_z(c)) {
                                                update = true;
                                            } else {
                                                c->di = les(m, c, c->ds, 0x49d2);
                                                cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x33e)), 0);
                                                if (!flag_z(c))
                                                    update = false;
                                                else
                                                    update = true;
                                            }
                                        }
                                    } else {
                                        cmp8(c, k, 5);
                                        if (flag_z(c)) {
                                            c->di = les(m, c, c->ds, 0x49d2);
                                            c->ax = and16(c, rd16(m, c->es, (uint16_t)(c->di + 0x340)), 2);
                                            c->ax = or16(c, c->ax, c->ax);
                                            if (!flag_z(c))
                                                update = false;
                                            else
                                                update = true;
                                        } else {
                                            cmp8(c, k, 6);
                                            if (flag_z(c)) {
                                                update = true;
                                            } else {
                                                cmp8(c, k, 7);
                                                if (flag_z(c)) {
                                                    c->di = les(m, c, c->ds, 0x49d2);
                                                    c->ax = and16(c, rd16(m, c->es, (uint16_t)(c->di + 0x340)), 1);
                                                    c->ax = or16(c, c->ax, c->ax);
                                                    if (!flag_z(c))
                                                        update = false;
                                                    else
                                                        update = true;
                                                } else {
                                                    cmp8(c, k, 8);
                                                    bool check_fd = flag_z(c);
                                                    if (!check_fd) {
                                                        cmp8(c, k, 9);
                                                        check_fd = flag_z(c);
                                                    }
                                                    if (check_fd) {
                                                        c->di = les(m, c, c->ds, 0x49d2);
                                                        cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x366)), 0xfd);
                                                        if (!flag_c(c) && !flag_z(c))
                                                            update = true;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                if (update) {
                                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
                                    cbw(c);
                                    c->di = c->ax;
                                    c->di = shl16(c, c->di, 1);
                                    c->si = c->di;
                                    c->di = shl16(c, c->di, 1);
                                    c->di = add16(c, c->di, c->si);
                                    c->ax = dec16(c, rd16(m, c->ds, (uint16_t)(c->di + 0xc34)));
                                    wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));
                                }
                            }
                        }
                    }
                }

                cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)), 9);
                if (flag_z(c))
                    break;
                wr8(m, c->ss, (uint16_t)(c->bp - 3), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 3))));
            }

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            cbw(c);
            c->ax = inc16(c, c->ax);
            c->ax = dec16(c, c->ax);
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
            cbw(c);
            c->ax = inc16(c, c->ax);
            c->ax = dec16(c, c->ax);
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 6)));
            push16(m, c, c->ax);
            set_al(c, 1);
            push16(m, c, c->ax);
            if (!call_03E9_002A(m, c, 0x01e6))
                return;

            wr8(m, c->ss, (uint16_t)(c->bp - 1), add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)), 3));
            cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 7)), 4);
            if (flag_z(c))
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - 7), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 7))));
        }

        wr8(m, c->ss, (uint16_t)(c->bp - 2), add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), 3));
        cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 8)), 4);
        if (flag_z(c))
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - 8), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 8))));
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_03b6_0000, 0x0000u, ovl_03b6_0000)
