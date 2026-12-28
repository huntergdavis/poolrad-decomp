/* RES_0464_1E5C, START.EXE segment 464h [1E5Ch,248Eh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_FAR(0AF8, 0A5B)
DOS16_CALL_NEAR(248E)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_NEAR(007B)
DOS16_CALL_FAR(0AF8, 11C0)
DOS16_CALL_NEAR(2595)

/* Frame offsets relative to BP. */
static const uint16_t ARG_OBJ      = 0x06;
static const uint16_t ARG_FLAG     = 0x0A;
static const uint16_t ARG_FRAME    = 0x0C;
static const uint16_t ARG_MAP_B    = 0x0E;
static const uint16_t ARG_MAP_A    = 0x12;

static uint16_t foff(cpu *c, int16_t disp)
{
    return (uint16_t)(c->bp + disp);
}

/* DS addresses used in this routine. */
static const uint16_t DS_MODE      = 0x4A1E;
static const uint16_t DS_CUR_FRAME = 0x70C7;
static const uint16_t DS_TBL_25E5  = 0x25E5;
static const uint16_t DS_TBL_25F6  = 0x25F6;
static const uint16_t DS_TBL_25FA  = 0x25FA;

static void copy_map(machine *m, cpu *c, uint16_t arg_off, int16_t dst_disp, uint16_t ret_ip, bool *ok)
{
    c->di = les(m, c, c->ss, foff(c, (int16_t)arg_off));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = foff(c, dst_disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0010;
    push16(m, c, c->ax);
    *ok = call_0AF8_0A3F(m, c, ret_ip);
}

/* Load [bp+6] into [bp-0x3e], clamp [bp+0xc] if negative, and compute [bp-0x22] via 0AF8:0A5B. */
static bool setup_offsets(machine *m, cpu *c, uint16_t ret_ip)
{
    c->di = les(m, c, c->ss, foff(c, (int16_t)ARG_OBJ));
    wr16(m, c->ss, foff(c, -0x3E), c->di);
    wr16(m, c->ss, foff(c, -0x3C), c->es);

    uint16_t frame = rd16(m, c->ss, foff(c, (int16_t)ARG_FRAME));
    cmp16(c, frame, 0);
    if ((int16_t)frame < 0) {
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, foff(c, (int16_t)ARG_FRAME), c->ax);
        c->di = les(m, c, c->ss, foff(c, -0x3E));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 8)));
        wr8(m, c->ss, foff(c, -0x25), get_al(c));
    } else {
        wr8(m, c->ss, foff(c, -0x25), 1);
    }

    c->di = les(m, c, c->ss, foff(c, -0x3E));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x11));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = rd16(m, c->ss, foff(c, (int16_t)ARG_FRAME));
    cwd(c);
    if (!call_0AF8_0A5B(m, c, ret_ip))
        return false;

    wr16(m, c->ss, foff(c, -0x22), c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, foff(c, -0x24), c->ax);
    return true;
}

static bool mode0_loop(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, foff(c, -0x3E));
    c->ax = shl16(c, rd16(m, c->es, (uint16_t)(c->di + 2)), 1);
    wr16(m, c->ss, foff(c, -0x33), c->ax);

    set_al(c, rd8(m, c->ss, foff(c, -0x25)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, rd16(m, c->ss, foff(c, (int16_t)ARG_FRAME)));
    c->ax = dec16(c, c->ax);
    wr8(m, c->ss, foff(c, -0x3F), get_al(c));

    set_al(c, rd8(m, c->ss, foff(c, (int16_t)ARG_FRAME)));
    cmp8(c, get_al(c), rd8(m, c->ss, foff(c, -0x3F)));
    if ((int8_t)get_al(c) > (int8_t)rd8(m, c->ss, foff(c, -0x3F)))
        return true;

    wr8(m, c->ds, DS_CUR_FRAME, get_al(c));
    for (;;) {
        c->di = les(m, c, c->ss, foff(c, -0x3E));
        c->ax = rd16(m, c->es, c->di);
        wr16(m, c->ss, foff(c, -0x41), c->ax);
        c->ax = 1;
        cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x41)));
        if (c->ax <= rd16(m, c->ss, foff(c, -0x41))) {
            wr16(m, c->ss, foff(c, -0x29), c->ax);
            for (;;) {
                c->ax = rd16(m, c->ss, foff(c, -0x33));
                wr16(m, c->ss, foff(c, -0x43), c->ax);
                c->ax = 1;
                cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x43)));
                if (c->ax <= rd16(m, c->ss, foff(c, -0x43))) {
                    wr16(m, c->ss, foff(c, -0x27), c->ax);
                    for (;;) {
                        wr8(m, c->ss, foff(c, -0x31), 0);
                        for (;;) {
                            set_al(c, rd8(m, c->ss, foff(c, -0x31)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            push16(m, c, c->ax);

                            set_al(c, rd8(m, c->ss, foff(c, -0x36)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->di = c->ax;
                            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x10)));
                            push16(m, c, c->ax);

                            c->di = les(m, c, c->ss, foff(c, -0x3E));
                            c->di = add16(c, c->di, 9);
                            push16(m, c, c->es);
                            push16(m, c, c->di);
                            if (!call_near_007B(m, c, 0x2040))
                                return false;

                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->di = c->ax;
                            c->di = shl16(c, c->di, 1);
                            c->di = shl16(c, c->di, 1);
                            c->ax = pop16(m, c);
                            c->di = add16(c, c->di, c->ax);
                            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_25FA)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->cx = c->ax;

                            set_al(c, rd8(m, c->ss, foff(c, -0x31)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->ax = add16(c, c->ax, 4);
                            c->di = c->ax;
                            c->di = shl16(c, c->di, 1);
                            c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_TBL_25E5));

                            c->ax = rd16(m, c->ss, foff(c, -0x22));
                            c->di = les(m, c, c->ss, foff(c, (int16_t)ARG_OBJ));
                            c->di = add16(c, c->di, c->ax);
                            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->ax = and16(c, c->ax, c->dx);
                            cmp16(c, c->ax, c->cx);
                            if (c->ax == c->cx) {
                                bool do_write = false;
                                uint8_t f = rd8(m, c->ss, foff(c, (int16_t)ARG_FLAG));
                                cmp8(c, f, 0);
                                if (f == 0) {
                                    do_write = true;
                                } else {
                                    cmp8(c, f, 0);
                                    if (f != 0) {
                                        c->ax = 4;
                                        push16(m, c, c->ax);
                                        if (!call_0AF8_11C0(m, c, 0x208F))
                                            return false;
                                        c->ax = or16(c, c->ax, c->ax);
                                        if (c->ax == 0)
                                            do_write = true;
                                    }
                                }
                                if (do_write) {
                                    set_al(c, rd8(m, c->ss, foff(c, -0x31)));
                                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                    push16(m, c, c->ax);

                                    set_al(c, rd8(m, c->ss, foff(c, -0x36)));
                                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                    c->di = c->ax;
                                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x20)));
                                    push16(m, c, c->ax);

                                    c->di = les(m, c, c->ss, foff(c, -0x3E));
                                    c->di = add16(c, c->di, 9);
                                    push16(m, c, c->es);
                                    push16(m, c, c->di);
                                    if (!call_near_007B(m, c, 0x20B1))
                                        return false;

                                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                    c->di = c->ax;
                                    c->di = shl16(c, c->di, 1);
                                    c->di = shl16(c, c->di, 1);
                                    c->ax = pop16(m, c);
                                    c->di = add16(c, c->di, c->ax);
                                    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_25FA)));
                                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                    c->cx = c->ax;

                                    set_al(c, rd8(m, c->ss, foff(c, -0x31)));
                                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                    c->ax = add16(c, c->ax, 4);
                                    c->di = c->ax;
                                    c->di = shl16(c, c->di, 1);
                                    c->ax = (uint16_t)~rd16(m, c->ds, (uint16_t)(c->di + DS_TBL_25E5));
                                    c->dx = c->ax;

                                    c->ax = rd16(m, c->ss, foff(c, -0x24));
                                    c->di = les(m, c, c->ss, foff(c, -0x3E));
                                    c->di = add16(c, c->di, c->ax);
                                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
                                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                    c->ax = and16(c, c->ax, c->dx);
                                    c->ax = or16(c, c->ax, c->cx);
                                    set_dl(c, get_al(c));

                                    c->ax = rd16(m, c->ss, foff(c, -0x24));
                                    c->di = les(m, c, c->ss, foff(c, -0x3E));
                                    c->di = add16(c, c->di, c->ax);
                                    wr8(m, c->es, (uint16_t)(c->di + 0x17), get_dl(c));
                                }
                            }

                            uint8_t pix = rd8(m, c->ss, foff(c, -0x31));
                            cmp8(c, pix, 3);
                            if (pix == 3)
                                break;
                            wr8(m, c->ss, foff(c, -0x31), inc8(c, pix));
                        }

                        wr16(m, c->ss, foff(c, -0x22), inc16(c, rd16(m, c->ss, foff(c, -0x22))));
                        wr16(m, c->ss, foff(c, -0x24), inc16(c, rd16(m, c->ss, foff(c, -0x24))));

                        c->ax = rd16(m, c->ss, foff(c, -0x27));
                        cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x43)));
                        if (c->ax == rd16(m, c->ss, foff(c, -0x43)))
                            break;
                        wr16(m, c->ss, foff(c, -0x27), inc16(c, c->ax));
                    }
                }

                c->ax = rd16(m, c->ss, foff(c, -0x29));
                cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x41)));
                if (c->ax == rd16(m, c->ss, foff(c, -0x41)))
                    break;
                wr16(m, c->ss, foff(c, -0x29), inc16(c, c->ax));
            }
        }

        set_al(c, rd8(m, c->ds, DS_CUR_FRAME));
        cmp8(c, get_al(c), rd8(m, c->ss, foff(c, -0x3F)));
        if (get_al(c) == rd8(m, c->ss, foff(c, -0x3F)))
            break;
        wr8(m, c->ds, DS_CUR_FRAME, inc8(c, get_al(c)));
    }
    return true;
}

static bool mode1_loop(machine *m, cpu *c)
{
    /* Build 4-byte plane mask in [bp-0x2e] from map_a[idx]. */
    wr8(m, c->ss, foff(c, -0x2F), 0);
    for (;;) {
        set_al(c, rd8(m, c->ss, foff(c, -0x2F)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_25F6)));

        set_al(c, rd8(m, c->ss, foff(c, -0x36)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x10)));
        set_al(c, and8(c, get_al(c), get_dl(c)));
        set_al(c, or8(c, get_al(c), get_al(c)));
        bool nz = (get_al(c) > 0);

        set_al(c, rd8(m, c->ss, foff(c, -0x2F)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        wr8(m, c->ss, (uint16_t)(c->bp + c->di - 0x2E), nz ? 0x00 : 0xFF);

        uint8_t p = rd8(m, c->ss, foff(c, -0x2F));
        cmp8(c, p, 3);
        if (p == 3)
            break;
        wr8(m, c->ss, foff(c, -0x2F), inc8(c, p));
    }

    set_al(c, rd8(m, c->ss, foff(c, -0x25)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, rd16(m, c->ss, foff(c, (int16_t)ARG_FRAME)));
    c->ax = dec16(c, c->ax);
    wr8(m, c->ss, foff(c, -0x3F), get_al(c));

    set_al(c, rd8(m, c->ss, foff(c, (int16_t)ARG_FRAME)));
    cmp8(c, get_al(c), rd8(m, c->ss, foff(c, -0x3F)));
    if ((int8_t)get_al(c) > (int8_t)rd8(m, c->ss, foff(c, -0x3F)))
        return true;

    wr8(m, c->ds, DS_CUR_FRAME, get_al(c));
    for (;;) {
        c->di = les(m, c, c->ss, foff(c, -0x3E));
        c->ax = rd16(m, c->es, c->di);
        wr16(m, c->ss, foff(c, -0x41), c->ax);
        c->ax = 1;
        cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x41)));
        if (c->ax <= rd16(m, c->ss, foff(c, -0x41))) {
            wr16(m, c->ss, foff(c, -0x29), c->ax);
            for (;;) {
                c->di = les(m, c, c->ss, foff(c, -0x3E));
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 2));
                wr16(m, c->ss, foff(c, -0x43), c->ax);
                c->ax = 1;
                cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x43)));
                if (c->ax <= rd16(m, c->ss, foff(c, -0x43))) {
                    wr16(m, c->ss, foff(c, -0x27), c->ax);
                    for (;;) {
                        uint8_t f = rd8(m, c->ss, foff(c, (int16_t)ARG_FLAG));
                        cmp8(c, f, 0);
                        if (f != 0) {
                            c->ax = 0x0100;
                            push16(m, c, c->ax);
                            if (!call_0AF8_11C0(m, c, 0x21DC))
                                return false;
                            push16(m, c, c->ax);
                            c->ax = 0x0100;
                            push16(m, c, c->ax);
                            if (!call_0AF8_11C0(m, c, 0x21E6))
                                return false;
                            c->dx = pop16(m, c);
                            c->ax = and16(c, c->ax, c->dx);
                            wr8(m, c->ss, foff(c, -0x2A), get_al(c));
                        } else {
                            wr8(m, c->ss, foff(c, -0x2A), 0xFF);
                        }

                        wr8(m, c->ss, foff(c, -0x2F), 0);
                        for (;;) {
                            set_al(c, rd8(m, c->ss, foff(c, -0x2F)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->di = c->ax;
                            set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x2E)));

                            set_al(c, rd8(m, c->ss, foff(c, -0x2F)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->ax = add16(c, c->ax, rd16(m, c->ss, foff(c, -0x22)));
                            c->di = les(m, c, c->ss, foff(c, (int16_t)ARG_OBJ));
                            c->di = add16(c, c->di, c->ax);
                            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
                            set_al(c, xor8(c, get_al(c), get_dl(c)));
                            set_al(c, and8(c, get_al(c), rd8(m, c->ss, foff(c, -0x2A))));
                            wr8(m, c->ss, foff(c, -0x2A), get_al(c));

                            uint8_t p = rd8(m, c->ss, foff(c, -0x2F));
                            cmp8(c, p, 3);
                            if (p == 3)
                                break;
                            wr8(m, c->ss, foff(c, -0x2F), inc8(c, p));
                        }

                        wr8(m, c->ss, foff(c, -0x2F), 0);
                        for (;;) {
                            set_al(c, rd8(m, c->ss, foff(c, -0x2F)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->di = c->ax;
                            set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_25F6)));

                            set_al(c, rd8(m, c->ss, foff(c, -0x36)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->di = c->ax;
                            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x20)));
                            set_al(c, and8(c, get_al(c), get_dl(c)));
                            set_al(c, or8(c, get_al(c), get_al(c)));
                            if (get_al(c) > 0) {
                                set_al(c, rd8(m, c->ss, foff(c, -0x2F)));
                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                c->ax = add16(c, c->ax, rd16(m, c->ss, foff(c, -0x24)));
                                c->di = les(m, c, c->ss, foff(c, -0x3E));
                                c->di = add16(c, c->di, c->ax);
                                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
                                set_al(c, or8(c, get_al(c), rd8(m, c->ss, foff(c, -0x2A))));
                                set_dl(c, get_al(c));

                                set_al(c, rd8(m, c->ss, foff(c, -0x2F)));
                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                c->ax = add16(c, c->ax, rd16(m, c->ss, foff(c, -0x24)));
                                c->di = les(m, c, c->ss, foff(c, -0x3E));
                                c->di = add16(c, c->di, c->ax);
                                wr8(m, c->es, (uint16_t)(c->di + 0x17), get_dl(c));
                            } else {
                                set_al(c, (uint8_t)~rd8(m, c->ss, foff(c, -0x2A)));
                                set_dl(c, get_al(c));

                                set_al(c, rd8(m, c->ss, foff(c, -0x2F)));
                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                c->ax = add16(c, c->ax, rd16(m, c->ss, foff(c, -0x24)));
                                c->di = les(m, c, c->ss, foff(c, -0x3E));
                                c->di = add16(c, c->di, c->ax);
                                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
                                set_al(c, and8(c, get_al(c), get_dl(c)));
                                set_dl(c, get_al(c));

                                set_al(c, rd8(m, c->ss, foff(c, -0x2F)));
                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                c->ax = add16(c, c->ax, rd16(m, c->ss, foff(c, -0x24)));
                                c->di = les(m, c, c->ss, foff(c, -0x3E));
                                c->di = add16(c, c->di, c->ax);
                                wr8(m, c->es, (uint16_t)(c->di + 0x17), get_dl(c));
                            }

                            uint8_t p = rd8(m, c->ss, foff(c, -0x2F));
                            cmp8(c, p, 3);
                            if (p == 3)
                                break;
                            wr8(m, c->ss, foff(c, -0x2F), inc8(c, p));
                        }

                        wr16(m, c->ss, foff(c, -0x22), add16(c, rd16(m, c->ss, foff(c, -0x22)), 4));
                        wr16(m, c->ss, foff(c, -0x24), add16(c, rd16(m, c->ss, foff(c, -0x24)), 4));

                        c->ax = rd16(m, c->ss, foff(c, -0x27));
                        cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x43)));
                        if (c->ax == rd16(m, c->ss, foff(c, -0x43)))
                            break;
                        wr16(m, c->ss, foff(c, -0x27), inc16(c, c->ax));
                    }
                }

                c->ax = rd16(m, c->ss, foff(c, -0x29));
                cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x41)));
                if (c->ax == rd16(m, c->ss, foff(c, -0x41)))
                    break;
                wr16(m, c->ss, foff(c, -0x29), inc16(c, c->ax));
            }
        }

        set_al(c, rd8(m, c->ds, DS_CUR_FRAME));
        cmp8(c, get_al(c), rd8(m, c->ss, foff(c, -0x3F)));
        if (get_al(c) == rd8(m, c->ss, foff(c, -0x3F)))
            break;
        wr8(m, c->ds, DS_CUR_FRAME, inc8(c, get_al(c)));
    }
    return true;
}

static bool mode2_loop(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, foff(c, -0x3E));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 2));
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    wr16(m, c->ss, foff(c, -0x33), c->ax);

    set_al(c, rd8(m, c->ss, foff(c, -0x36)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x10)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = 4;
    c->ax = shl16(c, c->ax, get_cl(c));
    wr8(m, c->ss, foff(c, -0x34), get_al(c));

    set_al(c, rd8(m, c->ss, foff(c, -0x36)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x20)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = 4;
    c->ax = shl16(c, c->ax, get_cl(c));
    wr8(m, c->ss, foff(c, -0x35), get_al(c));

    set_al(c, rd8(m, c->ss, foff(c, -0x25)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, rd16(m, c->ss, foff(c, (int16_t)ARG_FRAME)));
    c->ax = dec16(c, c->ax);
    wr8(m, c->ss, foff(c, -0x3F), get_al(c));

    set_al(c, rd8(m, c->ss, foff(c, (int16_t)ARG_FRAME)));
    cmp8(c, get_al(c), rd8(m, c->ss, foff(c, -0x3F)));
    if ((int8_t)get_al(c) > (int8_t)rd8(m, c->ss, foff(c, -0x3F)))
        return true;

    wr8(m, c->ds, DS_CUR_FRAME, get_al(c));
    for (;;) {
        c->di = les(m, c, c->ss, foff(c, -0x3E));
        c->ax = rd16(m, c->es, c->di);
        wr16(m, c->ss, foff(c, -0x41), c->ax);
        c->ax = 1;
        cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x41)));
        if (c->ax <= rd16(m, c->ss, foff(c, -0x41))) {
            wr16(m, c->ss, foff(c, -0x29), c->ax);
            for (;;) {
                c->ax = rd16(m, c->ss, foff(c, -0x33));
                wr16(m, c->ss, foff(c, -0x43), c->ax);
                c->ax = 1;
                cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x43)));
                if (c->ax <= rd16(m, c->ss, foff(c, -0x43))) {
                    wr16(m, c->ss, foff(c, -0x27), c->ax);
                    for (;;) {
                        /* High nibble check/replace. */
                        c->ax = rd16(m, c->ss, foff(c, -0x22));
                        c->di = les(m, c, c->ss, foff(c, (int16_t)ARG_OBJ));
                        c->di = add16(c, c->di, c->ax);
                        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
                        set_al(c, and8(c, get_al(c), 0xF0));
                        cmp8(c, get_al(c), rd8(m, c->ss, foff(c, -0x34)));
                        if (get_al(c) == rd8(m, c->ss, foff(c, -0x34))) {
                            bool do_write = false;
                            uint8_t f = rd8(m, c->ss, foff(c, (int16_t)ARG_FLAG));
                            cmp8(c, f, 0);
                            if (f == 0) {
                                do_write = true;
                            } else {
                                cmp8(c, f, 0);
                                if (f != 0) {
                                    c->ax = 4;
                                    push16(m, c, c->ax);
                                    if (!call_0AF8_11C0(m, c, 0x238A))
                                        return false;
                                    c->ax = or16(c, c->ax, c->ax);
                                    if (c->ax == 0)
                                        do_write = true;
                                }
                            }
                            if (do_write) {
                                c->ax = rd16(m, c->ss, foff(c, -0x24));
                                c->di = les(m, c, c->ss, foff(c, -0x3E));
                                c->di = add16(c, c->di, c->ax);
                                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
                                set_al(c, and8(c, get_al(c), 0x0F));
                                set_al(c, or8(c, get_al(c), rd8(m, c->ss, foff(c, -0x35))));
                                set_dl(c, get_al(c));

                                c->ax = rd16(m, c->ss, foff(c, -0x24));
                                c->di = les(m, c, c->ss, foff(c, -0x3E));
                                c->di = add16(c, c->di, c->ax);
                                wr8(m, c->es, (uint16_t)(c->di + 0x17), get_dl(c));
                            }
                        }

                        /* Low nibble check/replace. */
                        set_al(c, rd8(m, c->ss, foff(c, -0x36)));
                        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                        c->di = c->ax;
                        set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x10)));

                        c->ax = rd16(m, c->ss, foff(c, -0x22));
                        c->di = les(m, c, c->ss, foff(c, (int16_t)ARG_OBJ));
                        c->di = add16(c, c->di, c->ax);
                        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
                        set_al(c, and8(c, get_al(c), 0x0F));
                        cmp8(c, get_al(c), get_dl(c));
                        if (get_al(c) == get_dl(c)) {
                            bool do_write = false;
                            uint8_t f = rd8(m, c->ss, foff(c, (int16_t)ARG_FLAG));
                            cmp8(c, f, 0);
                            if (f == 0) {
                                do_write = true;
                            } else {
                                cmp8(c, f, 0);
                                if (f != 0) {
                                    c->ax = 4;
                                    push16(m, c, c->ax);
                                    if (!call_0AF8_11C0(m, c, 0x23DE))
                                        return false;
                                    c->ax = or16(c, c->ax, c->ax);
                                    if (c->ax == 0)
                                        do_write = true;
                                }
                            }
                            if (do_write) {
                                set_al(c, rd8(m, c->ss, foff(c, -0x36)));
                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                c->di = c->ax;
                                set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x20)));

                                c->ax = rd16(m, c->ss, foff(c, -0x24));
                                c->di = les(m, c, c->ss, foff(c, -0x3E));
                                c->di = add16(c, c->di, c->ax);
                                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
                                set_al(c, and8(c, get_al(c), 0xF0));
                                set_al(c, or8(c, get_al(c), get_dl(c)));
                                set_dl(c, get_al(c));

                                c->ax = rd16(m, c->ss, foff(c, -0x24));
                                c->di = les(m, c, c->ss, foff(c, -0x3E));
                                c->di = add16(c, c->di, c->ax);
                                wr8(m, c->es, (uint16_t)(c->di + 0x17), get_dl(c));
                            }
                        }

                        wr16(m, c->ss, foff(c, -0x22), inc16(c, rd16(m, c->ss, foff(c, -0x22))));
                        wr16(m, c->ss, foff(c, -0x24), inc16(c, rd16(m, c->ss, foff(c, -0x24))));

                        c->ax = rd16(m, c->ss, foff(c, -0x27));
                        cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x43)));
                        if (c->ax == rd16(m, c->ss, foff(c, -0x43)))
                            break;
                        wr16(m, c->ss, foff(c, -0x27), inc16(c, c->ax));
                    }
                }

                c->ax = rd16(m, c->ss, foff(c, -0x29));
                cmp16(c, c->ax, rd16(m, c->ss, foff(c, -0x41)));
                if (c->ax == rd16(m, c->ss, foff(c, -0x41)))
                    break;
                wr16(m, c->ss, foff(c, -0x29), inc16(c, c->ax));
            }
        }

        set_al(c, rd8(m, c->ds, DS_CUR_FRAME));
        cmp8(c, get_al(c), rd8(m, c->ss, foff(c, -0x3F)));
        if (get_al(c) == rd8(m, c->ss, foff(c, -0x3F)))
            break;
        wr8(m, c->ds, DS_CUR_FRAME, inc8(c, get_al(c)));
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    bool ok = false;
    copy_map(m, c, ARG_MAP_A, -0x10, 0x1E75, &ok);
    if (!ok)
        return false;
    copy_map(m, c, ARG_MAP_B, -0x20, 0x1E88, &ok);
    if (!ok)
        return false;

    /* Early return if the [bp+6] far pointer is null. */
    c->ax = rd16(m, c->ss, foff(c, (int16_t)ARG_OBJ));
    c->ax = or16(c, c->ax, rd16(m, c->ss, foff(c, (int16_t)(ARG_OBJ + 2))));
    if (c->ax == 0)
        return true;

    if (!setup_offsets(m, c, 0x1ECD))
        return false;

    /* Allocate temporary buffer via call_near_248E. */
    c->di = les(m, c, c->ss, foff(c, (int16_t)ARG_OBJ));
    push16(m, c, rd16(m, c->es, c->di));
    c->di = les(m, c, c->ss, foff(c, (int16_t)ARG_OBJ));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 2)));
    set_al(c, rd8(m, c->ss, foff(c, -0x25)));
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    c->di = foff(c, -0x3A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_248E(m, c, 0x1EF2))
        return false;

    /* Copy 8 bytes at offset +9 from [bp+6] to [bp-0x3a]. */
    c->di = les(m, c, c->ss, foff(c, (int16_t)ARG_OBJ));
    c->di = add16(c, c->di, 9);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, foff(c, -0x3A));
    c->di = add16(c, c->di, 9);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 8;
    push16(m, c, c->ax);
    if (!call_0AF8_0A3F(m, c, 0x1F0D))
        return false;

    /* Copy pixel data from [bp+6]+src_off+0x17 to [bp-0x3a]+dst_off+0x17. */
    c->ax = rd16(m, c->ss, foff(c, -0x22));
    c->di = les(m, c, c->ss, foff(c, (int16_t)ARG_OBJ));
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, 0x17);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = rd16(m, c->ss, foff(c, -0x24));
    c->di = les(m, c, c->ss, foff(c, -0x3A));
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, 0x17);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, foff(c, -0x3A));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 8)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, foff(c, -0x3A));
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + 0x11)));
    push16(m, c, c->ax);
    if (!call_0AF8_1685(m, c, 0x1F3F))
        return false;

    /* Outer loop: idx = 0..15. */
    wr8(m, c->ss, foff(c, -0x36), 0);
    for (;;) {
        if (!setup_offsets(m, c, 0x1F82))
            return false;

        set_al(c, rd8(m, c->ss, foff(c, -0x36)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x20)));

        set_al(c, rd8(m, c->ss, foff(c, -0x36)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x10)));

        cmp8(c, get_al(c), get_dl(c));
        if (get_al(c) != get_dl(c)) {
            c->di = les(m, c, c->ss, foff(c, -0x3A));
            wr16(m, c->ss, foff(c, -0x3E), c->di);
            wr16(m, c->ss, foff(c, -0x3C), c->es);

            set_al(c, rd8(m, c->ds, DS_MODE));
            cmp8(c, get_al(c), 0);
            if (get_al(c) == 0) {
                if (!mode0_loop(m, c))
                    return false;
            } else {
                cmp8(c, get_al(c), 1);
                if (get_al(c) == 1) {
                    if (!mode1_loop(m, c))
                        return false;
                } else {
                    cmp8(c, get_al(c), 2);
                    if (get_al(c) == 2) {
                        if (!mode2_loop(m, c))
                            return false;
                    }
                }
            }
        }

        uint8_t idx = rd8(m, c->ss, foff(c, -0x36));
        cmp8(c, idx, 0x0F);
        if (idx == 0x0F)
            break;
        wr8(m, c->ss, foff(c, -0x36), inc8(c, idx));
    }

    /* Copy modified buffer back into [bp+6] and release [bp-0x3a]. */
    c->di = les(m, c, c->ss, foff(c, (int16_t)ARG_OBJ));
    wr16(m, c->ss, foff(c, -0x3E), c->di);
    wr16(m, c->ss, foff(c, -0x3C), c->es);

    c->di = les(m, c, c->ss, foff(c, -0x3A));
    c->di = add16(c, c->di, 0x17);
    push16(m, c, c->es);
    push16(m, c, c->di);

    c->di = les(m, c, c->ss, foff(c, -0x3E));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x11));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = rd16(m, c->ss, foff(c, (int16_t)ARG_FRAME));
    cwd(c);
    if (!call_0AF8_0A5B(m, c, 0x2462))
        return false;

    c->di = les(m, c, c->ss, foff(c, -0x3E));
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, 0x17);
    push16(m, c, c->es);
    push16(m, c, c->di);

    set_al(c, rd8(m, c->ss, foff(c, -0x25)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, foff(c, -0x3E));
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + 0x11)));
    push16(m, c, c->ax);
    if (!call_0AF8_1685(m, c, 0x247F))
        return false;

    c->di = foff(c, -0x3A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_near_2595(m, c, 0x2488);
}

static void res_0464_1e5c(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x44);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x10);
}

DOS16_HANDLER(pr_remap_bitmap_colors_by_display_mode, 0x1E5Cu, res_0464_1e5c)
