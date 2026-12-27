/* Test bridge: window bytes can overlap the frame, globals, or return.
 * Do not cache a window pointer or combine the four independent tests. */
#include "internal.h"
#include "poolrad/recovered/overlay_u68_up_preflight_068d_cpu.h"
#include "poolrad/recovered/overlay_u3bd_lookup_fullstate.h"
#include <string.h>

static void window_word(pr_bus *bus, machine *m, cpu *c, bool value)
{
    c->di = les(m, c, c->ds, 0x49d6);
    uint16_t at = c->di + PR_U68_UP_FLAG_OFFSET;
    pr_bus_write8(bus, dos16_at(c->es, at), value);
    pr_bus_write8(bus, dos16_at(c->es, (uint16_t)(at + 1)), 0);
}

static pr_u68_068d_status bridge(pr_bus *bus, size_t size, cpu *c)
{
    if (!bus || !bus->ram || !c || size != PR_BUS_RAM_SIZE ||
        c->ip != 0x068d || c->sp < 0x30 || c->sp > 0xfffc) return PR_U68_068D_ARGUMENT;
    machine mem = {bus->ram, NULL, NULL, PR_DOS16_OK}, *m = &mem;
    uint16_t cs = c->cs, ip = rd16(m, c->ss, c->sp), seg = rd16(m, c->ss, c->sp + 2);
    ENTER_FRAME(m, c, 6);
    for (int i = 0; i < 3; ++i) {
        uint8_t value = rd8(m, c->ds, PR_PARTY_MAP_X + i);
        frame_store16(m, c, -2 - 2 * i, i == 2 ? value : (uint16_t)(int8_t)value);
    }
    c->ax = or16(c, 0, 0);
    window_word(bus, m, c, false);
    for (int i = 0; i < 3; ++i)
        push_byte_arg(m, c, frame_byte(m, c, -2 - 2 * i));
    uint16_t slot = rd16(m, cs, 0x06c1), stub = rd16(m, cs, 0x06c3);
    push16(m, c, cs);
    push16(m, c, 0x06c5);
    c->cs = stub;
    c->ip = slot;
    if (rd8(m, stub, slot) != 0xea || rd16(m, stub, slot + 1) != 0x0350)
        return PR_U68_068D_OVERLAY;
    c->ip = 0x0350;
    c->cs = rd16(m, stub, slot + 3);
    pr_u3bd_lookup_cpu leaf;
    memcpy(&leaf, c, sizeof leaf);
    if (pr_u3bd_field_0350_fullstate(m->ram, size, &leaf) == PR_U3BD_LOOKUP_ARGUMENT)
        return PR_U68_068D_CALLEE;
    memcpy(c, &leaf, sizeof leaf);
    if (c->cs != cs || c->ip != 0x06c5) return PR_U68_068D_TRANSFER;
    if (or8(c, get_al(c), 0)) {
        for (int i = 0; i < 2; ++i) {
            c->di = frame_word(m, c, -6);
            uint16_t table = i ? PR_U68_UP_DY_TABLE_DS : PR_U68_UP_DX_TABLE_DS;
            c->ax = (uint16_t)(int8_t)rd8(m, c->ds, c->di + table);
            int local = -2 - 2 * i;
            frame_store16(m, c, local, add16(c, frame_word(m, c, local), c->ax));
        }
        for (int i = 0; i < 4; ++i) {
            int16_t candidate = (int16_t)frame_word(m, c, i < 2 ? -2 : -4);
            bool high = i % 2 == 0;
            cmp16(c, candidate, high ? 15 : 0);
            uint8_t value;
            if (map_up_clamp(candidate, high, &value)) {
                wr8(m, c->ds, i < 2 ? PR_PARTY_MAP_X : PR_PARTY_MAP_Y, value);
                window_word(bus, m, c, true);
            }
        }
    }
    c->sp = c->bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    return c->ip == ip && c->cs == seg ? PR_U68_068D_RETURNED : PR_U68_068D_TRANSFER;
}

pr_u68_068d_status typed_up_cpu(pr_bus *bus, size_t size, pr_u68_068d_cpu *state)
{
    cpu local;
    _Static_assert(sizeof local == sizeof *state, "14-word CPU");
    if (state) memcpy(&local, state, sizeof local);
    pr_u68_068d_status status = bridge(bus, size, state ? &local : NULL);
    if (state) memcpy(state, &local, sizeof local);
    return status;
}
