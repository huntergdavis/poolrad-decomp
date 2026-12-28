#include "dos16.h" /* OVL_03C6_03A0: Step 4 stable address. */
#include "ds_names.h"
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(0000)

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

static void ovl_03c6_03a0(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    uint16_t local_1 = (uint16_t)(c->bp - 1u);
    uint16_t local_2 = (uint16_t)(c->bp - 2u);
    uint16_t local_3 = (uint16_t)(c->bp - 3u);
    uint16_t local_4 = (uint16_t)(c->bp - 4u);
    uint16_t local_5 = (uint16_t)(c->bp - 5u);

    c->sp = sub16(c, c->sp, 6u);

    /* Push DS:60DB, 0x04E2, and AL=0 for far call 0AF8:16A8. */
    c->di = 0x60DBu;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x04E2u;
    push16(m, c, c->ax);
    set_al(c, 0u);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x03B7u))
        return;

    wr8(m, c->ss, local_5, rd8(m, c->ds, 0x5F2Au));
    set_al(c, 1u);
    const uint8_t compared_42 = rd8(m, c->ss, local_5);
    cmp8(c, get_al(c), compared_42);
    if (get_al(c) <= compared_42) {
        wr8(m, c->ss, local_1, get_al(c));
        for (;;) {
            /* Skip slot when byte at DS:(slot*4 + 0x5F2A) is 0. */
            uint16_t di = slot_stride4(m, c, local_1);
            const uint8_t compared_48 = rd8(m, c->ds, (uint16_t)(di + 0x5F2Au));
            cmp8(c, compared_48, 0u);
            if (compared_48 > 0u) {
                wr8(m, c->ss, local_2, 0u);
                for (;;) {
                    /* Push DS:(slot*4+0x5F2A), [bp-2], SS:(bp-3), SS:(bp-4) for call 0000. */
                    di = slot_stride4(m, c, local_1);
                    set_al(c, rd8(m, c->ds, (uint16_t)(di + 0x5F2Au)));
                    push16(m, c, c->ax);
                    set_al(c, rd8(m, c->ss, local_2));
                    push16(m, c, c->ax);
                    c->di = local_3;
                    push16(m, c, c->ss);
                    push16(m, c, c->di);
                    c->di = local_4;
                    push16(m, c, c->ss);
                    push16(m, c, c->di);
                    if (!call_near_0000(m, c, 0x040Fu))
                        return;

                    set_al(c, or8(c, get_al(c), get_al(c)));
                    if (get_al(c) != 0u) {
                        /* Write [bp-1] to DS:60DB + x + y * 0x32. */
                        set_bl(c, rd8(m, c->ss, local_1));
                        set_al(c, rd8(m, c->ss, local_3));
                        cbw(c);
                        c->dx = c->ax;
                        di = slot_stride4(m, c, local_1);
                        set_al(c, rd8(m, c->ds, (uint16_t)(di + (unsigned)PR_COMBAT_SLOT_X)));
                        cbw(c);
                        c->ax = add16(c, c->ax, c->dx);
                        c->cx = c->ax;
                        set_al(c, rd8(m, c->ss, local_4));
                        cbw(c);
                        c->dx = c->ax;
                        di = slot_stride4(m, c, local_1);
                        set_al(c, rd8(m, c->ds, (uint16_t)(di + (unsigned)PR_COMBAT_SLOT_Y)));
                        cbw(c);
                        c->ax = add16(c, c->ax, c->dx);
                        c->dx = 0x32u;
                        mul16(c, c->dx);
                        c->di = c->ax;
                        c->di = add16(c, c->di, c->cx);
                        wr8(m, c->ds, (uint16_t)(c->di + 0x60DBu), get_bl(c));
                    }

                    const uint8_t compared_93 = rd8(m, c->ss, local_2);
                    cmp8(c, compared_93, 3u);
                    if (compared_93 == 3u)
                        break;
                    wr8(m, c->ss, local_2, inc8(c, rd8(m, c->ss, local_2)));
                }

                /* Store signed differences against *(DS:6716)+2 and +3 into DS:604A/6092. */
                c->di = les(m, c, c->ds, 0x6716u);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2u)));
                cbw(c);
                c->dx = c->ax;
                di = slot_stride4(m, c, local_1);
                set_al(c, rd8(m, c->ds, (uint16_t)(di + (unsigned)PR_COMBAT_SLOT_X)));
                cbw(c);
                c->ax = sub16(c, c->ax, c->dx);
                set_dl(c, get_al(c));
                set_al(c, rd8(m, c->ss, local_1));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                wr8(m, c->ds, (uint16_t)(c->di + 0x604Au), get_dl(c));

                c->di = les(m, c, c->ds, 0x6716u);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3u)));
                cbw(c);
                c->dx = c->ax;
                di = slot_stride4(m, c, local_1);
                set_al(c, rd8(m, c->ds, (uint16_t)(di + (unsigned)PR_COMBAT_SLOT_Y)));
                cbw(c);
                c->ax = sub16(c, c->ax, c->dx);
                set_dl(c, get_al(c));
                set_al(c, rd8(m, c->ss, local_1));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                wr8(m, c->ds, (uint16_t)(c->di + 0x6092u), get_dl(c));
            }

            set_al(c, rd8(m, c->ss, local_1));
            const uint8_t compared_130 = rd8(m, c->ss, local_5);
            cmp8(c, get_al(c), compared_130);
            if (get_al(c) == compared_130)
                break;
            wr8(m, c->ss, local_1, inc8(c, rd8(m, c->ss, local_1)));
        }
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_rebuild_combat_occupancy_and_relative_coordinates, 0x03A0u, ovl_03c6_03a0)
