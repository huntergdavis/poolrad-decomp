/* Test adapters only. No recovered entry is called. The typed leaves supply
 * the result or the store; reconstruct the remaining ABI for comparison. */
#include "internal.h"
#include "dos16.h"

static void grid(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp -= 2;
    MapPoint p = {(int8_t)rd8(m, c->ss, c->bp + 8), (int8_t)rd8(m, c->ss, c->bp + 6)};
    uint8_t result = map_is_in_map_grid(p);
    /* X failure skips Y. CMP signed >15 precedes CMP signed >=0. */
    int8_t last = (uint8_t)p.x < 16 ? p.y : p.x;
    cmp8(c, (uint8_t)last, last > 15 ? 15 : 0);
    wr8(m, c->ss, c->bp - 1, result);
    set_al(c, result);
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(typed_grid, 0x031f, grid)

/* The standalone checker's three-argument interface. */
int typed_grid_direct(uint8_t *ram, size_t size, cpu *c)
{
    if (!ram || !c || size != PR_DOS16_RAM_SIZE || c->ip != 0x031f)
        return PR_DOS16_ARGUMENT;
    machine m = {ram, NULL, NULL, PR_DOS16_OK};
    grid(&m, c);
    return m.status;
}

static void door(machine *m, cpu *c, bool clear)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    MapPoint p = {(int8_t)rd8(m, c->ss, c->bp + 10), (int8_t)rd8(m, c->ss, c->bp + 8)};
    uint8_t s = rd8(m, c->ss, c->bp + 6);
    /* These fixtures have ordinary RAM and a complete consecutive segment.
     * Reading pointer words early is not an access-order guarantee. */
    uint16_t segment = rd16(m, c->ds, 0x6a5e);
    size_t start = dos16_at(segment, 0);
    if (start > PR_DOS16_RAM_SIZE - 65536u) {
        m->status = PR_DOS16_ARGUMENT;
        return;
    }
    MapSegment view = {m->ram + start, 65536, rd16(m, c->ds, 0x6a5c)};
    MapStatus status = clear ? map_clear_door_direction_field(view, p, s, NULL)
                             : map_set_door_state_to_one(view, p, s);
    if (status != MAP_OK) {
        m->status = PR_DOS16_ARGUMENT;
        return;
    }
    if (!clear && !map_is_in_map_grid(p)) {
        int8_t failed = (uint8_t)p.x >= 16 ? p.x : p.y;
        cmp8(c, (uint8_t)failed, failed < 0 ? 0 : 15);
    } else if (!map_has_field(s)) {
        set_al(c, s);
        cmp8(c, s, 0);
    } else {
        c->dx = (uint16_t)p.x;
        c->ax = (uint16_t)(16 * p.y);
        set_cl(c, 4);
        c->es = segment;
        c->di = add16(c, view.base, c->ax);
        c->di = add16(c, c->di, c->dx);
        set_bl(c, view.bytes[(uint16_t)(c->di + 0x300)]);
    }
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

static void clear_field(machine *m, cpu *c)
{
    door(m, c, true);
}

DOS16_HANDLER(typed_clear, 0, clear_field)

int typed_set(uint8_t *ram, size_t size, cpu *c)
{
    if (!ram || !c || size != PR_DOS16_RAM_SIZE || c->ip != 0x0109)
        return PR_DOS16_ARGUMENT;
    machine m = {ram, NULL, NULL, PR_DOS16_OK};
    door(&m, c, false);
    return m.status;
}
