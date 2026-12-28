#include "dos16.h"
DOS16_CALL_FAR(0078, 002A)
DOS16_CALL_FAR(0AF8, 0254)

/*
 * OVL_0020_11AC
 *
 * Walks the linked list starting at ds:0x5d96 (next pointer at +0x104).
 * For each node whose +0x108 target has byte +0x13 == 1, or whose byte
 * +0x10e == 1: increments word [ds:0x49d6]+0x590 if byte +0x10d != 1,
 * publishes the node to ds:0x5d92, and invokes 0078:002A.
 * Otherwise, if the +0x108 pointer is non-null, passes the pointer and
 * 16h (22 decimal) to 0AF8:0254, then clears +0x108.
 * On exit, restores ds:0x5d92 from ds:0x5d96.
 */
static void ovl_0020_11ac(machine *m, cpu *c)
{
    uint16_t bp = (uint16_t)(c->sp - 2u);

    push16(m, c, c->bp);
    c->bp = bp;
    c->sp = sub16(c, c->sp, 8u);

    c->di = les(m, c, c->ds, 0x49d6u);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x590u), c->ax);

    c->ax = rd16(m, c->ds, 0x5d96u);
    c->dx = rd16(m, c->ds, 0x5d98u);
    wr16(m, c->ss, (uint16_t)(bp - 4u), c->ax);
    wr16(m, c->ss, (uint16_t)(bp - 2u), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(bp - 4u));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(bp - 2u)));
        if (c->ax == 0u) {
            break;
        }

        c->di = les(m, c, c->ss, (uint16_t)(bp - 4u));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
        uint8_t target_byte = rd8(m, c->es, (uint16_t)(c->di + 0x13u));
        cmp8(c, target_byte, 1u);
        bool keep = target_byte == 1u;
        if (!keep) {
            c->di = les(m, c, c->ss, (uint16_t)(bp - 4u));
            uint8_t node_byte = rd8(m, c->es, (uint16_t)(c->di + 0x10eu));
            cmp8(c, node_byte, 1u);
            keep = node_byte == 1u;
        }

        if (keep) {
            c->di = les(m, c, c->ss, (uint16_t)(bp - 4u));
            uint8_t byte_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10du));
            cmp8(c, byte_10d, 1u);
            if (byte_10d != 1u) {
                c->di = les(m, c, c->ds, 0x49d6u);
                uint16_t cnt = rd16(m, c->es, (uint16_t)(c->di + 0x590u));
                wr16(m, c->es, (uint16_t)(c->di + 0x590u), inc16(c, cnt));
            }

            c->di = les(m, c, c->ss, (uint16_t)(bp - 4u));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
            wr16(m, c->ss, (uint16_t)(bp - 8u), c->ax);
            wr16(m, c->ss, (uint16_t)(bp - 6u), c->dx);

            c->ax = rd16(m, c->ss, (uint16_t)(bp - 4u));
            c->dx = rd16(m, c->ss, (uint16_t)(bp - 2u));
            wr16(m, c->ds, 0x5d92u, c->ax);
            wr16(m, c->ds, 0x5d94u, c->dx);

            c->di = les(m, c, c->ss, (uint16_t)(bp - 4u));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
            target_byte = rd8(m, c->es, (uint16_t)(c->di + 0x13u));
            cmp8(c, target_byte, 1u);
            set_al(c, 0u);
            if (target_byte == 1u) {
                c->ax = inc16(c, c->ax);
            }
            push16(m, c, c->ax);
            set_al(c, 1u);
            push16(m, c, c->ax);
            if (!call_0078_002A(m, c, 0x123eu)) {
                return;
            }

            c->ax = rd16(m, c->ss, (uint16_t)(bp - 8u));
            c->dx = rd16(m, c->ss, (uint16_t)(bp - 6u));
            wr16(m, c->ss, (uint16_t)(bp - 4u), c->ax);
            wr16(m, c->ss, (uint16_t)(bp - 2u), c->dx);
        } else {
            c->di = les(m, c, c->ss, (uint16_t)(bp - 4u));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x108u));
            c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x10au)));
            if (c->ax != 0u) {
                c->di = les(m, c, c->ss, (uint16_t)(bp - 4u));
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x10au)));
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x108u)));
                c->ax = 0x0016u;
                push16(m, c, c->ax);
                if (!call_0AF8_0254(m, c, 0x1271u)) {
                    return;
                }
                c->di = les(m, c, c->ss, (uint16_t)(bp - 4u));
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x108u), c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x10au), c->ax);
            }
            c->di = les(m, c, c->ss, (uint16_t)(bp - 4u));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
            wr16(m, c->ss, (uint16_t)(bp - 4u), c->ax);
            wr16(m, c->ss, (uint16_t)(bp - 2u), c->dx);
        }
    }

    c->ax = rd16(m, c->ds, 0x5d96u);
    c->dx = rd16(m, c->ds, 0x5d98u);
    wr16(m, c->ds, 0x5d92u, c->ax);
    wr16(m, c->ds, 0x5d94u, c->dx);

    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_count_combat_records_and_dispatch_removal_or_sidecar_release, 0x11ACu, ovl_0020_11ac)
