#include "dos16.h" /* OVL_006A_0214: Step 4 stable address. */
DOS16_CALL_NEAR(0159)
DOS16_CALL_NEAR(019C)

static void ovl_006a_0214(machine *m, cpu *c) {
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = (uint16_t)(c->sp - 4u);
    uint16_t bp = c->bp;

    const uint16_t link_off = (uint16_t)(bp - 4);
    const uint16_t link_seg = (uint16_t)(bp - 2);
    c->ax = rd16(m, c->ds, 0x5d96);
    c->dx = rd16(m, c->ds, 0x5d98);
    wr16(m, c->ss, link_off, c->ax);
    wr16(m, c->ss, link_seg, c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, link_off);
        c->ax = or16(c, c->ax, rd16(m, c->ss, link_seg));
        if (c->ax == 0) break;
        push16(m, c, rd16(m, c->ss, link_seg));
        push16(m, c, rd16(m, c->ss, link_off));
        if (!call_near_0159(m, c, 0x0239)) {
            return;
        }

        push16(m, c, rd16(m, c->ss, link_seg));
        push16(m, c, rd16(m, c->ss, link_off));
        if (!call_near_019C(m, c, 0x0243)) {
            return;
        }

        c->di = les(m, c, c->ss, link_off);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
        wr16(m, c->ss, link_off, c->ax);
        wr16(m, c->ss, link_seg, c->dx);
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
}

DOS16_HANDLER(pr_clear_tagged_entry_state_for_party, 0x0214u, ovl_006a_0214)
