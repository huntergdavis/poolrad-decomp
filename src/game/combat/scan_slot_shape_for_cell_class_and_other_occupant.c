#include "dos16.h" /* OVL_03C6_0CB9: Step 4 stable address. */
#include "ds_names.h"
DOS16_CALL_NEAR(0C5F)
DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(04BE)

/* Load byte at slot_addr, zero-extend to AX, and shift left by 2 into DI. */
static uint16_t slot_stride4(machine *m, cpu *c, uint16_t slot_addr)
{
    set_al(c, rd8(m, c->ss, slot_addr));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1u);
    c->di = shl16(c, c->di, 1u);
    return c->di;
}

static void ovl_03c6_0cb9(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    uint16_t arg_12 = (uint16_t)(c->bp + 0x12u);
    uint16_t arg_10 = (uint16_t)(c->bp + 0x10u);
    uint16_t arg_e = (uint16_t)(c->bp + 0xEu);
    uint16_t arg_a = (uint16_t)(c->bp + 0xAu);
    uint16_t arg_6 = (uint16_t)(c->bp + 6u);
    uint16_t local_1 = (uint16_t)(c->bp - 1u);
    uint16_t local_2 = (uint16_t)(c->bp - 2u);
    uint16_t local_3 = (uint16_t)(c->bp - 3u);
    uint16_t local_4 = (uint16_t)(c->bp - 4u);
    uint16_t local_5 = (uint16_t)(c->bp - 5u);
    uint16_t local_6 = (uint16_t)(c->bp - 6u);
    uint16_t local_7 = (uint16_t)(c->bp - 7u);
    uint16_t local_8 = (uint16_t)(c->bp - 8u);
    uint16_t local_9 = (uint16_t)(c->bp - 9u);
    uint16_t local_a = (uint16_t)(c->bp - 0xAu);
    uint16_t local_b = (uint16_t)(c->bp - 0xBu);

    c->sp = sub16(c, c->sp, 0xCu);

    /* Initialize output bytes through far pointers at [bp+0xA] and [bp+6]. */
    c->di = les(m, c, c->ss, arg_a);
    wr8(m, c->es, c->di, 0u);
    c->di = les(m, c, c->ss, arg_6);
    wr8(m, c->es, c->di, 0x17u);
    wr8(m, c->ss, local_5, 1u);

    /* Push words [bp+0x12] and [bp+0x10] for near call 0C5F. */
    push16(m, c, rd16(m, c->ss, arg_12));
    push16(m, c, rd16(m, c->ss, arg_10));
    if (!call_near_0C5F(m, c, 0x0CDBu))
        return;

    wr8(m, c->ss, local_2, get_al(c));
    uint16_t di = slot_stride4(m, c, local_2);
    wr8(m, c->ss, local_8, rd8(m, c->ds, (uint16_t)(di + (unsigned)PR_COMBAT_SLOT_X)));
    di = slot_stride4(m, c, local_2);
    wr8(m, c->ss, local_9, rd8(m, c->ds, (uint16_t)(di + (unsigned)PR_COMBAT_SLOT_Y)));

    wr8(m, c->ss, local_1, 0u);
    for (;;) {
        /* Push DS:([bp-2]*4+0x5F2A), [bp-1], SS:(bp-0xA), SS:(bp-0xB) for call 0000. */
        di = slot_stride4(m, c, local_2);
        set_al(c, rd8(m, c->ds, (uint16_t)(di + 0x5F2Au)));
        push16(m, c, c->ax);
        set_al(c, rd8(m, c->ss, local_1));
        push16(m, c, c->ax);
        c->di = local_a;
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = local_b;
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_near_0000(m, c, 0x0D2Du))
            return;

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0u) {
            /* Store the signed table sums from DS:2736/273F at [bp-6]/[bp-7]; their meanings are UNKNOWN here. */
            set_al(c, rd8(m, c->ss, arg_e));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x2736u)));
            cbw(c);
            c->cx = c->ax;
            set_al(c, rd8(m, c->ss, local_a));
            cbw(c);
            c->dx = c->ax;
            set_al(c, rd8(m, c->ss, local_8));
            cbw(c);
            c->ax = add16(c, c->ax, c->dx);
            c->ax = add16(c, c->ax, c->cx);
            wr8(m, c->ss, local_6, get_al(c));

            set_al(c, rd8(m, c->ss, arg_e));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x273Fu)));
            cbw(c);
            c->cx = c->ax;
            set_al(c, rd8(m, c->ss, local_b));
            cbw(c);
            c->dx = c->ax;
            set_al(c, rd8(m, c->ss, local_9));
            cbw(c);
            c->ax = add16(c, c->ax, c->dx);
            c->ax = add16(c, c->ax, c->cx);
            wr8(m, c->ss, local_7, get_al(c));

            /* Push [bp-6], [bp-7], SS:(bp-3), SS:(bp-4) for near call 04BE. */
            set_al(c, rd8(m, c->ss, local_6));
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, local_7));
            push16(m, c, c->ax);
            c->di = local_3;
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = local_4;
            push16(m, c, c->ss);
            push16(m, c, c->di);
            if (!call_near_04BE(m, c, 0x0D88u))
                return;

            /* Clear [bp-3] if it equals [bp-2]; store nonzero result through [bp+0xA]. */
            set_al(c, rd8(m, c->ss, local_3));
            const uint8_t compared_126 = rd8(m, c->ss, local_2);
            cmp8(c, get_al(c), compared_126);
            if (get_al(c) == compared_126)
                wr8(m, c->ss, local_3, 0u);
            const uint8_t compared_129 = rd8(m, c->ss, local_3);
            cmp8(c, compared_129, 0u);
            if (compared_129 > 0u) {
                set_al(c, rd8(m, c->ss, local_3));
                c->di = les(m, c, c->ss, arg_a);
                wr8(m, c->es, c->di, get_al(c));
            }

            /* Update output byte through [bp+6] and [bp-5] from [bp-4]. */
            bool hit_zero = false;
            const uint8_t compared_138 = rd8(m, c->ss, local_4);
            cmp8(c, compared_138, 0u);
            if (compared_138 == 0u) {
                hit_zero = true;
            } else {
                c->di = les(m, c, c->ss, arg_6);
                const uint8_t compared_143 = rd8(m, c->es, c->di);
                cmp8(c, compared_143, 0u);
                if (compared_143 == 0u)
                    hit_zero = true;
            }
            if (hit_zero) {
                c->di = les(m, c, c->ss, arg_6);
                wr8(m, c->es, c->di, 0u);
            } else {
                bool hit_1e = false;
                const uint8_t compared_152 = rd8(m, c->ss, local_4);
                cmp8(c, compared_152, 0x1Eu);
                if (compared_152 == 0x1Eu) {
                    hit_1e = true;
                } else {
                    c->di = les(m, c, c->ss, arg_6);
                    const uint8_t compared_157 = rd8(m, c->es, c->di);
                    cmp8(c, compared_157, 0x1Eu);
                    if (compared_157 == 0x1Eu)
                        hit_1e = true;
                }
                if (hit_1e) {
                    c->di = les(m, c, c->ss, arg_6);
                    wr8(m, c->es, c->di, 0x1Eu);
                } else {
                    di = slot_stride4(m, c, local_4);
                    set_al(c, rd8(m, c->ds, (uint16_t)(di + 0x2744u)));
                    const uint8_t compared_167 = rd8(m, c->ss, local_5);
                    cmp8(c, get_al(c), compared_167);
                    if (get_al(c) >= compared_167) {
                        di = slot_stride4(m, c, local_4);
                        set_al(c, rd8(m, c->ds, (uint16_t)(di + 0x2744u)));
                        wr8(m, c->ss, local_5, get_al(c));
                        set_al(c, rd8(m, c->ss, local_4));
                        c->di = les(m, c, c->ss, arg_6);
                        wr8(m, c->es, c->di, get_al(c));
                    }
                }
            }
        }

        const uint8_t compared_180 = rd8(m, c->ss, local_1);
        cmp8(c, compared_180, 3u);
        if (compared_180 == 3u)
            break;
        wr8(m, c->ss, local_1, inc8(c, rd8(m, c->ss, local_1)));
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0xEu);
}

DOS16_HANDLER(pr_scan_slot_shape_for_cell_class_and_other_occupant, 0x0CB9u, ovl_03c6_0cb9)
