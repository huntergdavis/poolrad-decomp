/* Test-only ABI bridge. Keep the machine callees for live stack aliases,
 * bus reads, discarded frames and residue. */
#include "internal.h"
#include "poolrad/recovered/overlay_u25_move_19db_cpu.h"
#include "poolrad/recovered/overlay_u3bd_cell_057a_cpu.h"
#include "poolrad/recovered/overlay_u3bd_lookup_fullstate.h"
#include <string.h>

#define AT(site) do { if (!*left) { c->ip = (site); return PR_U25_19DB_LIMIT; } --*left; } while (0)

static pr_u25_19db_status bridge(pr_bus *bus, size_t size, cpu *c, size_t *left)
{
    if (!bus || !bus->ram || !c || !left || size != PR_BUS_RAM_SIZE ||
        c->ip != 0x19db || c->sp < 0x30 || c->sp > 0xfffc) return PR_U25_19DB_ARGUMENT;
    machine mem = {bus->ram, NULL, NULL, PR_DOS16_OK}, *m = &mem;
    uint16_t cs = c->cs, ip = rd16(m, c->ss, c->sp), seg = rd16(m, c->ss, c->sp + 2);
    AT(0x19db); push16(m, c, c->bp);
    AT(0x19dc); c->bp = c->sp;
    AT(0x19de); set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    for (unsigned i = 0; i < 4; ++i) {
        uint16_t site = 0x19e1 + 0x18 * i;
        AT(site); cmp8(c, get_al(c), 2 * i);
        AT(site + 2);
        if (get_al(c) != 2 * i) continue;
        bool forward = i == 1 || i == 2;
        uint16_t axis = (i & 1) ? PR_PARTY_MAP_X : PR_PARTY_MAP_Y;
        AT(site + 4);
        uint8_t old = rd8(m, c->ds, axis);
        cmp8(c, old, forward ? 15 : 0);
        AT(site + 9);
        MapAxisStep next = map_step_axis((int8_t)old, forward);
        AT(site + (next.wrapped ? 17 : 11));
        if (!next.wrapped) {
            if (forward) (void)inc8(c, old);
            else (void)dec8(c, old);
        }
        wr8(m, c->ds, axis, next.value);
        if (!next.wrapped) AT(site + 15);
        if (i != 3) AT(site + 22);
        break;
    }
    for (unsigned wall = 0; wall <= 1; ++wall) {
        uint16_t site = wall ? 0x1a4f : 0x1a3f;
        for (unsigned i = 0; i < 2 + wall; ++i) {
            AT(site); set_al(c, rd8(m, c->ds, PR_PARTY_MAP_X + i));
            AT(site + 3); push16(m, c, c->ax);
            site += 4;
        }
        uint16_t slot = wall ? 0x2a : 0x34, entry = wall ? 0x047b : 0x057a;
        AT(site);
        uint16_t stub = rd16(m, cs, site + 3);
        if (rd16(m, cs, site + 1) != slot || rd8(m, stub, slot) != 0xea ||
            rd16(m, stub, slot + 1) != entry) {
            ++*left;
            c->ip = site;
            return PR_U25_19DB_STUB;
        }
        push16(m, c, cs);
        push16(m, c, site + 5);
        c->cs = rd16(m, stub, slot + 3);
        c->ip = entry;
        if (wall) {
            pr_u3bd_lookup_cpu leaf;
            memcpy(&leaf, c, sizeof leaf);
            pr_u3bd_lookup_status s = pr_u3bd_nibble_047b_fullstate(m->ram, size, &leaf);
            memcpy(c, &leaf, sizeof leaf);
            if (s == PR_U3BD_LOOKUP_ARGUMENT) return PR_U25_19DB_CALLEE;
            if (s != PR_U3BD_LOOKUP_OK) return PR_U25_19DB_TRANSFER;
        } else {
            pr_u3bd_057a_cpu leaf;
            memcpy(&leaf, c, sizeof leaf);
            pr_u3bd_057a_status s = pr_u3bd_cell_057a_cpu(bus, size, &leaf);
            memcpy(c, &leaf, sizeof leaf);
            if (s == PR_U3BD_057A_ARGUMENT) return PR_U25_19DB_CALLEE;
            if (s != PR_U3BD_057A_RETURNED) return PR_U25_19DB_TRANSFER;
        }
        if (c->cs != cs || c->ip != site + 5) return PR_U25_19DB_TRANSFER;
        AT(site + 5); wr8(m, c->ds, wall ? 0x6ab0 : 0x6ab1, get_al(c));
    }
    AT(0x1a63); c->bp = pop16(m, c);
    AT(0x1a64); c->ip = pop16(m, c); c->cs = pop16(m, c);
    return c->ip == ip && c->cs == seg ? PR_U25_19DB_RETURNED : PR_U25_19DB_TRANSFER;
}

pr_u25_19db_status typed_step_cpu(pr_bus *bus, size_t size, pr_u25_19db_cpu *state, size_t *left)
{
    cpu local;
    _Static_assert(sizeof local == sizeof *state, "14-word CPU");
    if (state) memcpy(&local, state, sizeof local);
    pr_u25_19db_status status = bridge(bus, size, state ? &local : NULL, left);
    if (state) memcpy(state, &local, sizeof local);
    return status;
}
