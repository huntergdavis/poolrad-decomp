#include "dos16.h"
DOS16_CALL_NEAR(0159)
DOS16_CALL_NEAR(019C)

static void ovl_006a_0214(machine *m, cpu *c) {
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = (uint16_t)(c->sp - 4u);
    uint16_t bp = c->bp;

    uint16_t cur_off = rd16(m, c->ds, 0x5d96);
    uint16_t cur_seg = rd16(m, c->ds, 0x5d98);
    wr16(m, c->ss, (uint16_t)(bp - 4), cur_off);
    wr16(m, c->ss, (uint16_t)(bp - 2), cur_seg);

    while ((c->ax = or16(c, cur_off, cur_seg)) != 0) {
        c->dx = cur_seg;
        push16(m, c, cur_seg);
        push16(m, c, cur_off);
        if (!call_near_0159(m, c, 0x0239)) {
            return;
        }

        cur_off = rd16(m, c->ss, (uint16_t)(bp - 4));
        cur_seg = rd16(m, c->ss, (uint16_t)(bp - 2));
        push16(m, c, cur_seg);
        push16(m, c, cur_off);
        if (!call_near_019C(m, c, 0x0243)) {
            return;
        }

        cur_off = rd16(m, c->ss, (uint16_t)(bp - 4));
        cur_seg = rd16(m, c->ss, (uint16_t)(bp - 2));
        uint16_t next_off = rd16(m, cur_seg, (uint16_t)(cur_off + 0x104));
        uint16_t next_seg = rd16(m, cur_seg, (uint16_t)(cur_off + 0x106));
        c->es = cur_seg;
        c->di = cur_off;
        cur_off = next_off;
        cur_seg = next_seg;
        wr16(m, c->ss, (uint16_t)(bp - 4), cur_off);
        wr16(m, c->ss, (uint16_t)(bp - 2), cur_seg);
    }

    c->ax = 0;
    c->dx = cur_seg;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
}

DOS16_HANDLER(pr_ovl_006a_0214, 0x0214u, ovl_006a_0214)
