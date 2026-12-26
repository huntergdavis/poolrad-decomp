/* OVL_0038_2122, GAME.OVR unit 38h [2122h,23A4h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(0058)
DOS16_CALL_FAR(03EE, 0025)
DOS16_CALL_NEAR(2002)
DOS16_CALL_FAR(00AC, 0025)
DOS16_CALL_FAR(00BA, 0BB8)

/* Stack frame offsets (relative to BP). */
enum {
    ARG_B6 = 0x06,
    ARG_P8 = 0x08,
    LOC_M29 = 0x29,
    LOC_M2F = 0x2F,
    LOC_M31 = 0x31,
    LOC_M32 = 0x32,
    LOC_M33 = 0x33,
    LOC_M34 = 0x34,
    LOC_M35 = 0x35,
    LOC_M36 = 0x36,
    LOC_M37 = 0x37,
    LOC_M38 = 0x38,
    LOC_M41 = 0x41,
    LOC_M44 = 0x44,
    LOC_M46 = 0x46,
    LOC_M47 = 0x47,
    LOC_M136 = 0x136,
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_arg_p8(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_P8 + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_P8)));
}

static void load_arg_p8(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_P8));
}

static void push_ss_local(machine *m, cpu *c, uint16_t neg_off)
{
    c->di = (uint16_t)(c->bp - neg_off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static bool body(machine *m, cpu *c)
{
    /* Branch on [bp+6] <= 1 (unsigned). */
    uint8_t arg6 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_B6));
    cmp8(c, arg6, 1);
    if (arg6 > 1) {
        push_ss_local(m, c, LOC_M136);
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_B6)));
        if (!call_00BA_1037(m, c, 0x213E))
            return false;

        push_cs_off(m, c, 0x20DF);
        if (!call_0AF8_0B98(m, c, 0x2148))
            return false;

        push_ss_local(m, c, LOC_M29);
        c->ax = 0x0028;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x2156))
            return false;
    } else {
        push_cs_off(m, c, 0x20E7);
        push_ss_local(m, c, LOC_M29);
        c->ax = 0x0028;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x216B))
            return false;
    }

    /* Pass [bp+8], ss:[bp-0x136], and cs:0x20EF to 0AF8:0B0B, then ss:[bp-0x29] to 0AF8:0B98. */
    push_arg_p8(m, c);
    push_ss_local(m, c, LOC_M136);
    push_cs_off(m, c, 0x20EF);
    if (!call_0AF8_0B0B(m, c, 0x2181))
        return false;

    push_ss_local(m, c, LOC_M29);
    if (!call_0AF8_0B98(m, c, 0x218B))
        return false;

    push_al(m, c, 0x0A);
    push_al(m, c, 0x01);
    if (!call_00BA_16EC(m, c, 0x2196))
        return false;

    /* Check es:[di+0x10C] == 1. */
    load_arg_p8(m, c);
    uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
    cmp8(c, b10c, 1);
    if (b10c == 1) {
        push_arg_p8(m, c);
        push_al(m, c, 8);
        push_ss_local(m, c, LOC_M46);
        push_cs_off(m, c, 0x20FB);
        if (!call_0AF8_0B0B(m, c, 0x21B9))
            return false;
        if (!call_near_0058(m, c, 0x21BD))
            return false;
        load_arg_p8(m, c);
        wr8(m, c->es, (uint16_t)(c->di + 0x32), 0);
        return true;
    }

    /* Outer loop: [bp-0x33] from 1 to [bp-0x37] (copy of [bp+6]). */
    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp + ARG_B6));
    set_al(c, limit);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_M37), limit);
    set_al(c, 1);
    cmp8(c, 1, rd8(m, c->ss, (uint16_t)(c->bp - LOC_M37)));
    if (1 > rd8(m, c->ss, (uint16_t)(c->bp - LOC_M37)))
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_M33), 1);
    for (;;) {
        load_arg_p8(m, c);
        uint8_t state = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, state, 8);
        if (state != 8) {
            load_arg_p8(m, c);
            uint16_t off74 = (uint16_t)(c->di + 0x74);
            wr8(m, c->es, off74, inc8(c, rd8(m, c->es, off74)));

            /* Sum es:[di + i + 0x96] for i = 0..7 into [bp-0x34]. */
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_M34), 0);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_M32), 0);
            for (;;) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_M32)));
                cbw(c);
                load_arg_p8(m, c);
                c->di = add16(c, c->di, c->ax);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x96)));
                uint16_t m34 = (uint16_t)(c->bp - LOC_M34);
                wr8(m, c->ss, m34, add8(c, rd8(m, c->ss, m34), get_al(c)));
                uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_M32));
                cmp8(c, idx, 7);
                if (idx == 7)
                    break;
                uint16_t m32 = (uint16_t)(c->bp - LOC_M32);
                wr8(m, c->ss, m32, inc8(c, rd8(m, c->ss, m32)));
            }

            /* Signed divide es:[di+0x32] by [bp-0x34]; store AL in [bp-0x35]. */
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_M34)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->cx = c->ax;
            load_arg_p8(m, c);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            cwd(c);
            idiv16(c, c->cx);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_M35), get_al(c));

            push_ss_local(m, c, LOC_M44);
            push_cs_off(m, c, 0x210B);
            if (!call_0AF8_0B0B(m, c, 0x223E))
                return false;

            load_arg_p8(m, c);
            push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
            load_arg_p8(m, c);
            push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
            load_arg_p8(m, c);
            push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x75)));
            if (!call_03EE_0025(m, c, 0x225C))
                return false;

            /* Inner loop: [bp-0x36] from 1 to [bp-0x38] (copy of [bp-0x35]). */
            uint8_t inner_lim = rd8(m, c->ss, (uint16_t)(c->bp - LOC_M35));
            set_al(c, inner_lim);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_M38), inner_lim);
            set_al(c, 1);
            cmp8(c, 1, rd8(m, c->ss, (uint16_t)(c->bp - LOC_M38)));
            if (1 <= rd8(m, c->ss, (uint16_t)(c->bp - LOC_M38))) {
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_M36), 1);
                for (;;) {
                    load_arg_p8(m, c);
                    uint8_t v32 = rd8(m, c->es, (uint16_t)(c->di + 0x32));
                    cmp8(c, v32, 0);
                    if (v32 > 0) {
                        load_arg_p8(m, c);
                        uint16_t off = (uint16_t)(c->di + 0x32);
                        wr8(m, c->es, off, dec8(c, rd8(m, c->es, off)));
                    }
                    load_arg_p8(m, c);
                    uint8_t vb1 = rd8(m, c->es, (uint16_t)(c->di + 0xB1));
                    cmp8(c, vb1, 0);
                    if (vb1 > 0) {
                        load_arg_p8(m, c);
                        uint16_t off = (uint16_t)(c->di + 0xB1);
                        wr8(m, c->es, off, dec8(c, rd8(m, c->es, off)));
                    }
                    load_arg_p8(m, c);
                    uint8_t v11b = rd8(m, c->es, (uint16_t)(c->di + 0x11B));
                    cmp8(c, v11b, 0);
                    if (v11b > 0) {
                        load_arg_p8(m, c);
                        uint16_t off = (uint16_t)(c->di + 0x11B);
                        wr8(m, c->es, off, dec8(c, rd8(m, c->es, off)));
                    }
                    load_arg_p8(m, c);
                    uint16_t off75 = (uint16_t)(c->di + 0x75);
                    wr8(m, c->es, off75, inc8(c, rd8(m, c->es, off75)));

                    uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - LOC_M36));
                    set_al(c, cur);
                    uint8_t lim = rd8(m, c->ss, (uint16_t)(c->bp - LOC_M38));
                    cmp8(c, cur, lim);
                    if (cur == lim)
                        break;
                    uint16_t m36 = (uint16_t)(c->bp - LOC_M36);
                    wr8(m, c->ss, m36, inc8(c, rd8(m, c->ss, m36)));
                }
            }

            /* Branch on signed es:[di+0x73] < 2. */
            load_arg_p8(m, c);
            int8_t v73 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x73));
            cmp8(c, (uint8_t)v73, 2);
            if (v73 < 2) {
                push_arg_p8(m, c);
                push_al(m, c, 8);
                push_ss_local(m, c, LOC_M47);
                push_cs_off(m, c, 0x20FB);
                if (!call_0AF8_0B0B(m, c, 0x22D9))
                    return false;
                if (!call_near_0058(m, c, 0x22DD))
                    return false;
                load_arg_p8(m, c);
                wr8(m, c->es, (uint16_t)(c->di + 0x32), 0);

                push16(m, c, c->bp);
                if (!call_near_2002(m, c, 0x22EA))
                    return false;
                cbw(c);
                load_arg_p8(m, c);
                c->di = add16(c, c->di, c->ax);
                int8_t v96 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x96));
                cmp8(c, (uint8_t)v96, 0);
                if (v96 > 0) {
                    uint8_t b6 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_B6));
                    cmp8(c, b6, 2);
                    if (b6 == 2) {
                        push16(m, c, c->bp);
                        if (!call_near_2002(m, c, 0x2303))
                            return false;
                        cbw(c);
                        load_arg_p8(m, c);
                        c->di = add16(c, c->di, c->ax);
                        wr8(m, c->es, (uint16_t)(c->di + 0x96), 0);
                    }
                }
            } else {
                push16(m, c, c->bp);
                if (!call_near_2002(m, c, 0x2316))
                    return false;
                cbw(c);
                load_arg_p8(m, c);
                c->di = add16(c, c->di, c->ax);
                uint16_t off96 = (uint16_t)(c->di + 0x96);
                wr8(m, c->es, off96, dec8(c, rd8(m, c->es, off96)));

                load_arg_p8(m, c);
                uint8_t v11b = rd8(m, c->es, (uint16_t)(c->di + 0x11B));
                cmp8(c, v11b, 0);
                if (v11b == 0) {
                    load_arg_p8(m, c);
                    uint8_t v10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
                    cmp8(c, v10c, 6);
                    if (v10c != 6) {
                        push_arg_p8(m, c);
                        push_al(m, c, 6);
                        push_ss_local(m, c, LOC_M41);
                        push_cs_off(m, c, 0x2118);
                        if (!call_0AF8_0B0B(m, c, 0x234F))
                            return false;
                        if (!call_near_0058(m, c, 0x2353))
                            return false;
                    }
                }

                push_arg_p8(m, c);
                if (!call_00AC_0025(m, c, 0x235E))
                    return false;
            }

            /* Update es:[di+0x73], es:[di+0xAC], es:[di+0xAE] and call 00BA:0BB8. */
            push16(m, c, c->bp);
            if (!call_near_2002(m, c, 0x2363))
                return false;
            cbw(c);
            load_arg_p8(m, c);
            c->di = add16(c, c->di, c->ax);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x96)));
            load_arg_p8(m, c);
            wr8(m, c->es, (uint16_t)(c->di + 0x73), get_al(c));

            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_M31));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_M2F));
            load_arg_p8(m, c);
            wr16(m, c->es, (uint16_t)(c->di + 0xAC), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0xAE), c->dx);

            push_arg_p8(m, c);
            if (!call_00BA_0BB8(m, c, 0x2393))
                return false;
        }

        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - LOC_M33));
        set_al(c, cur);
        uint8_t lim = rd8(m, c->ss, (uint16_t)(c->bp - LOC_M37));
        cmp8(c, cur, lim);
        if (cur == lim)
            break;
        uint16_t m33 = (uint16_t)(c->bp - LOC_M33);
        wr8(m, c->ss, m33, inc8(c, rd8(m, c->ss, m33)));
    }

    return true;
}

static void ovl_0038_2122(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, LOC_M136);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_0038_2122, 0x2122u, ovl_0038_2122)
