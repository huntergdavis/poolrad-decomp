#include "dos16.h" /* OVL_006C_3291: Step 4 stable address. */
DOS16_CALL_FAR(03E9, 002F)
DOS16_CALL_NEAR(0000)

/* Removes the node at DS:5D92 from the linked list headed at DS:5D96 and conditionally invokes the external calls (effects UNKNOWN here). */
static void ovl_006c_3291(machine *m, cpu *c)
{
    uint16_t bp, cur_off, cur_seg, arg_notify, arg_keep_count;

    push16(m, c, c->bp);
    c->bp = c->sp;
    bp = c->bp;
    c->sp = (uint16_t)(c->sp - 4u);
    cur_off = (uint16_t)(bp - 4u);
    cur_seg = (uint16_t)(bp - 2u);
    arg_notify = (uint16_t)(bp + 6u);
    arg_keep_count = (uint16_t)(bp + 8u);

    c->ax = rd16(m, c->ds, 0x5D96u);
    c->ax = or16(c, c->ax, rd16(m, c->ds, 0x5D98u));
    if (c->ax != 0u) {
        c->ax = rd16(m, c->ds, 0x5D96u);
        c->dx = rd16(m, c->ds, 0x5D98u);
        wr16(m, c->ss, cur_off, c->ax);
        wr16(m, c->ss, cur_seg, c->dx);

        c->ax = rd16(m, c->ss, cur_off);
        c->dx = rd16(m, c->ss, cur_seg);
        uint16_t target_seg = rd16(m, c->ds, 0x5D94u);
        cmp16(c, c->dx, target_seg);
        bool at_head = c->dx == target_seg;
        if (at_head) {
            uint16_t target_off = rd16(m, c->ds, 0x5D92u);
            cmp16(c, c->ax, target_off);
            at_head = c->ax == target_off;
        }

        if (at_head) {
            /* Head of list matches target node. */
            uint8_t notify = rd8(m, c->ss, arg_notify);
            cmp8(c, notify, 0u);
            if (notify != 0u) {
                c->di = les(m, c, c->ds, 0x5D92u);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xBFu)));
                push16(m, c, c->ax);
                if (!call_03E9_002F(m, c, 0x3380u))
                    return;
            }
            c->di = les(m, c, c->ds, 0x5D92u);
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
            wr16(m, c->ds, 0x5D96u, c->ax);
            wr16(m, c->ds, 0x5D98u, c->dx);

            c->di = les(m, c, c->ds, 0x5D92u);
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
            wr16(m, c->ss, cur_off, c->ax);
            wr16(m, c->ss, cur_seg, c->dx);

            push16(m, c, rd16(m, c->ds, 0x5D94u));
            push16(m, c, rd16(m, c->ds, 0x5D92u));
            if (!call_near_0000(m, c, 0x33B5u))
                return;

            c->ax = rd16(m, c->ss, cur_off);
            c->dx = rd16(m, c->ss, cur_seg);
            wr16(m, c->ds, 0x5D92u, c->ax);
            wr16(m, c->ds, 0x5D94u, c->dx);

            uint8_t keep_count = rd8(m, c->ss, arg_keep_count);
            cmp8(c, keep_count, 0u);
            if (keep_count == 0u) {
                c->di = les(m, c, c->ds, 0x49D6u);
                wr16(m, c->es, (uint16_t)(c->di + 0x67Cu), dec16(c, rd16(m, c->es, (uint16_t)(c->di + 0x67Cu))));
            }
        } else {
            /* Walk until cur->next matches DS:5D92 or reaches null. */
            for (;;) {
                c->di = les(m, c, c->ss, cur_off);
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
                c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
                target_seg = rd16(m, c->ds, 0x5D94u);
                cmp16(c, c->dx, target_seg);
                if (c->dx == target_seg) {
                    uint16_t target_off = rd16(m, c->ds, 0x5D92u);
                    cmp16(c, c->ax, target_off);
                    if (c->ax == target_off)
                        break;
                }
                c->di = les(m, c, c->ss, cur_off);
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
                c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x106u)));
                if (c->ax == 0u)
                    break;
                c->di = les(m, c, c->ss, cur_off);
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
                c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
                wr16(m, c->ss, cur_off, c->ax);
                wr16(m, c->ss, cur_seg, c->dx);
            }

            c->di = les(m, c, c->ss, cur_off);
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
            c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x106u)));
            if (c->ax != 0u) {
                uint8_t notify = rd8(m, c->ss, arg_notify);
                cmp8(c, notify, 0u);
                if (notify != 0u) {
                    c->di = les(m, c, c->ds, 0x5D92u);
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xBFu)));
                    push16(m, c, c->ax);
                    if (!call_03E9_002F(m, c, 0x3326u))
                        return;
                }
                c->di = les(m, c, c->ds, 0x5D92u);
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
                c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
                c->di = les(m, c, c->ss, cur_off);
                wr16(m, c->es, (uint16_t)(c->di + 0x104u), c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x106u), c->dx);

                push16(m, c, rd16(m, c->ds, 0x5D94u));
                push16(m, c, rd16(m, c->ds, 0x5D92u));
                if (!call_near_0000(m, c, 0x334Du))
                    return;

                c->ax = rd16(m, c->ss, cur_off);
                c->dx = rd16(m, c->ss, cur_seg);
                wr16(m, c->ds, 0x5D92u, c->ax);
                wr16(m, c->ds, 0x5D94u, c->dx);

                uint8_t keep_count = rd8(m, c->ss, arg_keep_count);
                cmp8(c, keep_count, 0u);
                if (keep_count == 0u) {
                    c->di = les(m, c, c->ds, 0x49D6u);
                    wr16(m, c->es, (uint16_t)(c->di + 0x67Cu), dec16(c, rd16(m, c->es, (uint16_t)(c->di + 0x67Cu))));
                }
            }
        }
    }

    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 4u);
}

DOS16_HANDLER(pr_unlink_and_release_active_party_record, 0x3291u, ovl_006c_3291)
