/* RES_00BA_0767, START.EXE segment BAh [0767h,08EDh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_NEAR(1816)
DOS16_CALL_NEAR(08EF)
DOS16_CALL_NEAR(0973)

/* DS addresses and frame offsets. */
enum {
    DS_5D96 = 0x5D96,
    DS_5D98 = 0x5D98,
    ARG_PTR = 0x06
};

#define LOC_PTR(bp) ((uint16_t)((bp) - 0x04))
#define LOC_PTR_HI(bp) ((uint16_t)((bp) - 0x02))
#define LOC_B5(bp) ((uint16_t)((bp) - 0x05))
#define LOC_B6(bp) ((uint16_t)((bp) - 0x06))
#define LOC_B7(bp) ((uint16_t)((bp) - 0x07))
#define LOC_0C(bp) ((uint16_t)((bp) - 0x0C))
#define LOC_0E(bp) ((uint16_t)((bp) - 0x0E))

static void push_loc_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, LOC_PTR_HI(c->bp)));
    push16(m, c, rd16(m, c->ss, LOC_PTR(c->bp)));
}

static bool call_03f1_0137_pair(machine *m, cpu *c, uint16_t ret_ip)
{
    push_byte_arg(m, c, rd8(m, c->ss, LOC_B5(c->bp)));
    push_byte_arg(m, c, rd8(m, c->ss, LOC_B6(c->bp)));
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, rd8(m, c->ss, LOC_B6(c->bp)));
    return call_03F1_0137(m, c, ret_ip);
}

static bool call_b0b_and_626(machine *m, cpu *c, uint16_t loc_off, uint16_t cs_off,
                             uint16_t ret_b0b, uint16_t ret_626)
{
    c->di = loc_off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_b0b))
        return false;
    return call_0709_0626(m, c, ret_626);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, 0x0E);

    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 0);
    wr8(m, c->ss, LOC_B5(c->bp), (mode == 0) ? 0x01 : 0x11);
    wr8(m, c->ss, LOC_B6(c->bp), 0x02);

    /* First call pair: [bp-5], [bp-6], 0x0F, ss:[bp-0x0C], cs:0x075B. */
    push_byte_arg(m, c, rd8(m, c->ss, LOC_B5(c->bp)));
    push_byte_arg(m, c, rd8(m, c->ss, LOC_B6(c->bp)));
    push_byte_arg(m, c, 0x0F);
    if (!call_b0b_and_626(m, c, LOC_0C(c->bp), 0x075B, 0x079C, 0x07A1))
        return false;

    /* Second call pair: 0x21, [bp-6], 0x0F, ss:[bp-0x0E], cs:0x0760. */
    push_byte_arg(m, c, 0x21);
    push_byte_arg(m, c, rd8(m, c->ss, LOC_B6(c->bp)));
    push_byte_arg(m, c, 0x0F);
    if (!call_b0b_and_626(m, c, LOC_0E(c->bp), 0x0760, 0x07BA, 0x07BF))
        return false;

    wr8(m, c->ss, LOC_B6(c->bp), add8(c, rd8(m, c->ss, LOC_B6(c->bp)), 2));

    c->ax = rd16(m, c->ds, DS_5D96);
    c->dx = rd16(m, c->ds, DS_5D98);
    wr16(m, c->ss, LOC_PTR(c->bp), c->ax);
    wr16(m, c->ss, LOC_PTR_HI(c->bp), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, LOC_PTR(c->bp));
        c->ax = or16(c, c->ax, rd16(m, c->ss, LOC_PTR_HI(c->bp)));
        if (c->ax == 0)
            break;

        if (!call_03f1_0137_pair(m, c, 0x07EF))
            return false;

        c->ax = rd16(m, c->ss, LOC_PTR(c->bp));
        c->dx = rd16(m, c->ss, LOC_PTR_HI(c->bp));
        bool eq = false;
        uint16_t arg_hi = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR + 2));
        cmp16(c, c->dx, arg_hi);
        if (c->dx == arg_hi) {
            uint16_t arg_lo = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR));
            cmp16(c, c->ax, arg_lo);
            eq = (c->ax == arg_lo);
        }

        if (eq) {
            push_byte_arg(m, c, rd8(m, c->ss, LOC_B5(c->bp)));
            push_byte_arg(m, c, rd8(m, c->ss, LOC_B6(c->bp)));
            push_byte_arg(m, c, 0x0F);
            c->di = les(m, c, c->ss, LOC_PTR(c->bp));
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_0709_0626(m, c, 0x0814))
                return false;
        } else {
            push_loc_ptr(m, c);
            push_byte_arg(m, c, rd8(m, c->ss, LOC_B5(c->bp)));
            push_byte_arg(m, c, rd8(m, c->ss, LOC_B6(c->bp)));
            push_byte_arg(m, c, 0);
            if (!call_near_1816(m, c, 0x082B))
                return false;
        }

        c->di = les(m, c, c->ss, LOC_PTR(c->bp));
        uint8_t v1 = rd8(m, c->es, (uint16_t)(c->di + 0x111));
        set_al(c, v1);
        uint8_t b7 = 0;
        cmp8(c, v1, 0);
        if (v1 <= 0x32) {
            cmp8(c, v1, 0x32);
            b7 = 1;
        } else {
            cmp8(c, v1, 0x32);
            cmp8(c, v1, 0x33);
            if (v1 <= 0x3C) {
                cmp8(c, v1, 0x3C);
                b7 = 2;
            } else {
                cmp8(c, v1, 0x3C);
                cmp8(c, v1, 0x3D);
                cmp8(c, v1, 0x45);
                if (v1 <= 0x45)
                    b7 = 1;
            }
        }
        wr8(m, c->ss, LOC_B7(c->bp), b7);

        push_loc_ptr(m, c);
        set_al(c, rd8(m, c->ss, LOC_B7(c->bp)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 0x20);
        push16(m, c, c->ax);
        push_byte_arg(m, c, rd8(m, c->ss, LOC_B6(c->bp)));
        if (!call_near_08EF(m, c, 0x0878))
            return false;

        c->di = les(m, c, c->ss, LOC_PTR(c->bp));
        uint8_t v2 = rd8(m, c->es, (uint16_t)(c->di + 0x11B));
        set_al(c, v2);
        b7 = 0;
        cmp8(c, v2, 0);
        cmp8(c, v2, 0x09);
        if (v2 <= 0x09) {
            b7 = 2;
        } else {
            cmp8(c, v2, 0x0A);
            cmp8(c, v2, 0x63);
            if (v2 <= 0x63)
                b7 = 1;
        }
        wr8(m, c->ss, LOC_B7(c->bp), b7);

        push_loc_ptr(m, c);
        set_al(c, rd8(m, c->ss, LOC_B7(c->bp)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 0x24);
        push16(m, c, c->ax);
        push_byte_arg(m, c, rd8(m, c->ss, LOC_B6(c->bp)));
        push_byte_arg(m, c, 0);
        if (!call_near_0973(m, c, 0x08BA))
            return false;

        wr8(m, c->ss, LOC_B6(c->bp), inc8(c, rd8(m, c->ss, LOC_B6(c->bp))));
        c->di = les(m, c, c->ss, LOC_PTR(c->bp));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, LOC_PTR(c->bp), c->ax);
        wr16(m, c->ss, LOC_PTR_HI(c->bp), c->dx);
    }

    return call_03f1_0137_pair(m, c, 0x08E7);
}

static void res_00ba_0767(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_draw_party_status_list, 0x0767u, res_00ba_0767)
