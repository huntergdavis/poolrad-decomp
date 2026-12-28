#include "dos16.h" /* OVL_0038_001F: Step 4 stable address. */
DOS16_CALL_FAR(00B0, 0052)

static void ovl_0038_001f(machine *m, cpu *c) {
    push16(m, c, c->bp);
    uint16_t bp = c->sp;
    c->bp = bp;
    c->sp = sub16(c, c->sp, 2);

    uint8_t blocked = rd8(m, c->ds, 0x681f);
    cmp8(c, blocked, 0);
    if (blocked != 0) {
        wr8(m, c->ss, (uint16_t)(bp - 1), 0);
    } else {
        wr8(m, c->ss, (uint16_t)(bp - 1), 1);
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp + 0x0e)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp + 0x0c)));
        set_al(c, rd8(m, c->ss, (uint16_t)(bp + 0x0a)));
        push16(m, c, c->ax);
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp + 0x06)));
        set_al(c, rd8(m, c->ss, (uint16_t)(bp + 0x08)));
        push16(m, c, c->ax);
        set_al(c, 1);
        push16(m, c, c->ax);
        if (!call_00B0_0052(m, c, 0x004f)) {
            return;
        }
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 1)));
    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0a);
}

DOS16_HANDLER(pr_append_effect_payload_if_681fh_clear, 0x001Fu, ovl_0038_001f)
