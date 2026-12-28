#include "dos16.h" /* RES_0709_0DD3: Step 4 stable address. */
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(00B7)

/* Push byte from [BP+off] in AL as a word */
static void push_byte_arg(machine *m, cpu *c, uint16_t off)
{
    set_al(c, rd8(m, c->ss, off));
    push16(m, c, c->ax);
}

/* Mode 0: push plane, row*0x50 + x1*2, span, AX with AL=0 and the plane high byte retained, then call 0AF8:16A8 */
static bool clear_plane_m0(machine *m, cpu *c, uint16_t plane, uint16_t row_off,
                           uint16_t span_off, uint16_t ret_ip)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Cu)));
    cbw(c);
    c->ax = shl16(c, c->ax, 1u);
    c->cx = c->ax;
    c->ax = 0x50u;
    mul16(c, rd16(m, c->ss, row_off));
    c->di = add16(c, c->ax, c->cx);
    c->ax = plane;
    push16(m, c, c->ax);
    push16(m, c, c->di);
    push16(m, c, rd16(m, c->ss, span_off));
    set_al(c, 0u);
    push16(m, c, c->ax);
    return call_0AF8_16A8(m, c, ret_ip);
}

/* Mode 2: push plane, row*0xA0 + [BP-6], span, AX with AL=0 and the plane high byte retained, then call 0AF8:16A8 */
static bool clear_plane_m2(machine *m, cpu *c, uint16_t plane, uint16_t x_off,
                           uint16_t row_off, uint16_t span_off, uint16_t ret_ip)
{
    c->cx = rd16(m, c->ss, x_off);
    c->ax = 0xA0u;
    mul16(c, rd16(m, c->ss, row_off));
    c->di = add16(c, c->ax, c->cx);
    c->ax = plane;
    push16(m, c, c->ax);
    push16(m, c, c->di);
    push16(m, c, rd16(m, c->ss, span_off));
    set_al(c, 0u);
    push16(m, c, c->ax);
    return call_0AF8_16A8(m, c, ret_ip);
}

/* Mode 1: push 4 byte args, selector, 0 and call near 00B7 */
static bool call_m1(machine *m, cpu *c, uint8_t sel, uint16_t ret_ip)
{
    push_byte_arg(m, c, (uint16_t)(c->bp + 0x0Cu));
    push_byte_arg(m, c, (uint16_t)(c->bp + 0x0Au));
    push_byte_arg(m, c, (uint16_t)(c->bp + 8u));
    push_byte_arg(m, c, (uint16_t)(c->bp + 6u));
    set_al(c, sel);
    push16(m, c, c->ax);
    set_al(c, 0u);
    push16(m, c, c->ax);
    return call_near_00B7(m, c, ret_ip);
}

static void res_0709_0dd3(machine *m, cpu *c)
{
    uint16_t start_off, end_off, x_off, span_off, row_off, limit_off;
    uint8_t mode;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0Cu);

    start_off = (uint16_t)(c->bp - 2u);
    end_off = (uint16_t)(c->bp - 4u);
    x_off = (uint16_t)(c->bp - 6u);
    span_off = (uint16_t)(c->bp - 8u);
    row_off = (uint16_t)(c->bp - 0x0Au);
    limit_off = (uint16_t)(c->bp - 0x0Cu);

    mode = rd8(m, c->ds, 0x4A1Eu);
    set_al(c, mode);
    cmp8(c, mode, 0u);
    if (mode == 0u) {
        /* Mode 0: compute row range [BP-2]..[BP-4] and byte span [BP-8] */
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Au)));
        cbw(c);
        c->ax = shl16(c, c->ax, 1u);
        c->ax = shl16(c, c->ax, 1u);
        wr16(m, c->ss, start_off, c->ax);

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6u)));
        cbw(c);
        c->ax = shl16(c, c->ax, 1u);
        c->ax = shl16(c, c->ax, 1u);
        c->ax = add16(c, c->ax, 3u);
        wr16(m, c->ss, end_off, c->ax);

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Cu)));
        cbw(c);
        c->dx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 8u)));
        cbw(c);
        c->ax = sub16(c, c->ax, c->dx);
        c->ax = inc16(c, c->ax);
        c->ax = shl16(c, c->ax, 1u);
        wr16(m, c->ss, span_off, c->ax);

        wr16(m, c->ss, limit_off, rd16(m, c->ss, end_off));
        c->ax = rd16(m, c->ss, start_off);
        const uint16_t compared_109 = rd16(m, c->ss, limit_off);
        cmp16(c, c->ax, compared_109);
        if (c->ax <= compared_109) {
            wr16(m, c->ss, row_off, c->ax);
            for (;;) {
                if (!clear_plane_m0(m, c, 0xB800u, row_off, span_off, 0x0E46u))
                    return;
                if (!clear_plane_m0(m, c, 0xBA00u, row_off, span_off, 0x0E68u))
                    return;
                c->ax = rd16(m, c->ss, row_off);
                const uint16_t compared_118 = rd16(m, c->ss, limit_off);
                cmp16(c, c->ax, compared_118);
                if (c->ax == compared_118)
                    break;
                wr16(m, c->ss, row_off, inc16(c, rd16(m, c->ss, row_off)));
            }
        }
    } else {
        cmp8(c, mode, 1u);
        if (mode == 1u) {
            /* Mode 1: two calls to near 00B7 with selector 0 then 1 */
            if (!call_m1(m, c, 0u, 0x0E91u))
                return;
            if (!call_m1(m, c, 1u, 0x0EABu))
                return;
        } else {
            cmp8(c, mode, 2u);
            if (mode == 2u) {
                /* Mode 2: compute row range, x offset [BP-6], and byte span [BP-8] */
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Au)));
                cbw(c);
                c->ax = shl16(c, c->ax, 1u);
                wr16(m, c->ss, start_off, c->ax);

                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6u)));
                cbw(c);
                c->ax = shl16(c, c->ax, 1u);
                c->ax = inc16(c, c->ax);
                wr16(m, c->ss, end_off, c->ax);

                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Cu)));
                cbw(c);
                c->ax = shl16(c, c->ax, 1u);
                c->ax = shl16(c, c->ax, 1u);
                wr16(m, c->ss, x_off, c->ax);

                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Cu)));
                cbw(c);
                c->dx = c->ax;
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 8u)));
                cbw(c);
                c->ax = sub16(c, c->ax, c->dx);
                c->ax = inc16(c, c->ax);
                c->ax = shl16(c, c->ax, 1u);
                c->ax = shl16(c, c->ax, 1u);
                wr16(m, c->ss, span_off, c->ax);

                wr16(m, c->ss, limit_off, rd16(m, c->ss, end_off));
                c->ax = rd16(m, c->ss, start_off);
                const uint16_t compared_166 = rd16(m, c->ss, limit_off);
                cmp16(c, c->ax, compared_166);
                if (c->ax <= compared_166) {
                    wr16(m, c->ss, row_off, c->ax);
                    for (;;) {
                        if (!clear_plane_m2(m, c, 0xB800u, x_off, row_off, span_off, 0x0F1Du))
                            return;
                        if (!clear_plane_m2(m, c, 0xBA00u, x_off, row_off, span_off, 0x0F3Au))
                            return;
                        if (!clear_plane_m2(m, c, 0xBC00u, x_off, row_off, span_off, 0x0F57u))
                            return;
                        if (!clear_plane_m2(m, c, 0xBE00u, x_off, row_off, span_off, 0x0F74u))
                            return;
                        c->ax = rd16(m, c->ss, row_off);
                        const uint16_t compared_179 = rd16(m, c->ss, limit_off);
                        cmp16(c, c->ax, compared_179);
                        if (c->ax == compared_179)
                            break;
                        wr16(m, c->ss, row_off, inc16(c, rd16(m, c->ss, row_off)));
                    }
                }
            }
        }
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8u);
}

DOS16_HANDLER(pr_clear_display_rectangle_0709, 0x0DD3u, res_0709_0dd3)
