/* Test-only query frame reconstruction, adapted from the earlier map
 * trial. Capture ordinary RAM after the grid call, not on raw entry.
 * No recovered C entry or original bytes are linked into this library. */
#include "internal.h"
#include "dos16.h"

int typed_grid_direct(uint8_t *ram, size_t size, cpu *c);

enum { POINTER = 0x6a5c, GATE = 0x84dc, WALL = 0x047b, FIELD = 0x0350, CELL = 0x057a };

/* The packed checker includes odd SP and far returns straddling FFFF.
 * Successive bytes of one operand advance physically, not by offset. */
static uint16_t word(machine *m, size_t at)
{
    return m->ram[at & 0xfffff] | (uint16_t)m->ram[(at + 1) & 0xfffff] << 8;
}

static void enter(machine *m, cpu *c)
{
    c->sp -= 2;
    size_t at = dos16_at(c->ss, c->sp);
    m->ram[at] = (uint8_t)c->bp;
    m->ram[(at + 1) & 0xfffff] = (uint8_t)(c->bp >> 8);
    c->bp = c->sp;
    c->sp -= 2;
}

static void leave(machine *m, cpu *c, uint8_t value, unsigned args)
{
    set_al(c, value);
    c->sp = c->bp + 2;
    c->bp = word(m, dos16_at(c->ss, c->bp));
    size_t at = dos16_at(c->ss, c->sp);
    c->ip = word(m, at);
    c->cs = word(m, at + 2);
    c->sp += 4 + args;
}

static void argument(machine *m, cpu *c, uint8_t b)
{
    set_al(c, b);
    push16(m, c, c->ax);
}

static bool grid_frame(machine *m, cpu *c, MapPoint p)
{
    uint16_t back = c->ip + 0x12, cs = c->cs;
    enter(m, c);
    argument(m, c, p.x);
    argument(m, c, p.y);
    push16(m, c, cs);
    push16(m, c, back);
    c->ip = 0x031f;
    return !typed_grid_direct(m->ram, PR_DOS16_RAM_SIZE, c) && c->cs == cs && c->ip == back;
}

/* Each selected byte is read after the writes that precede it, using
 * the then-current pointer. Do not prefetch unused pages on a gate or
 * unrecognized selector. Ordinary memory only, never a device bus. */
static void sample(machine *m, cpu *c, uint8_t *pages, unsigned offset)
{
    uint16_t base = rd16(m, c->ds, POINTER), segment = rd16(m, c->ds, POINTER + 2);
    pages[offset] = rd8(m, segment, (uint16_t)(base + offset));
}

static void address(machine *m, cpu *c, uint8_t cell)
{
    c->dx = cell % 16;
    c->ax = cell & 0xf0;
    set_cl(c, 4);
    c->di = les(m, c, c->ds, POINTER);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->dx);
}

static void packed(machine *m, cpu *c, MapSample q, unsigned shift, bool pinned)
{
    address(m, c, q.cell);
    c->ax = q.value;
    if (shift) c->cx = (uint16_t)shift;
    /* Only the undefined AF of a nonzero shift differs: DOSBox-X sets
     * it, the Unicorn used by this audit clears it. Test both directly. */
    dos16_flags(c, q.value, 0x80, false, pinned && shift, false);
}

static void finish_wall(machine *m, cpu *c, MapSample wall, uint8_t selector, bool pinned)
{
    if (wall.source == MAP_RESIDUE) {
        cmp8(c, selector, 6); /* result slot deliberately left unwritten */
    } else {
        packed(m, c, wall, selector & 2 ? 0 : 4, pinned);
        wr8(m, c->ss, c->bp - 1, wall.value);
    }
    leave(m, c, wall.value, 6);
}

static int query(machine *m, cpu *c, bool pinned)
{
    const uint16_t entry = c->ip;
    unsigned args = entry == CELL ? 4 : 6;
    MapPoint p = {(int8_t)rd8(m, c->ss, c->sp + args + 2),
                  (int8_t)rd8(m, c->ss, c->sp + args)};
    uint8_t selector = rd8(m, c->ss, c->sp + 4);
    if (!grid_frame(m, c, p)) return 2;
    uint8_t gate = get_al(c) ? 0 : rd8(m, c->ds, GATE);
    uint8_t cell, pages[1024] = {0};
    MapData data = {pages, sizeof pages, gate};
    if (!map_locate(p, gate, &cell)) {
        MapData empty = {NULL, 0, gate};
        MapSample q;
        if (entry == CELL) q = map_lookup_geo_quarter2_cell_byte(empty, p);
        else if (entry == WALL) q = map_wall_nibble(empty, p, selector, 0);
        else q = map_effective_door_state(empty, p, selector, 0).state;
        if (q.source != MAP_GATED) return 1;
        cmp8(c, gate, gate ? 10 : 0);
        wr8(m, c->ss, c->bp - 1, q.value);
        leave(m, c, q.value, args);
        return 0;
    }
    wr8(m, c->ss, c->bp + args + 4, cell % 16);
    wr8(m, c->ss, c->bp + args + 2, cell / 16);
    if (entry == CELL) {
        sample(m, c, pages, 0x200 + cell);
        MapSample q = map_lookup_geo_quarter2_cell_byte(data, p);
        if (q.source != MAP_FETCHED) return 1;
        address(m, c, q.cell);
        wr8(m, c->ss, c->bp - 1, q.value);
        leave(m, c, q.value, 4);
    } else if (entry == WALL) {
        uint8_t residue = 0;
        if (map_has_field(selector)) sample(m, c, pages, 256 * (selector / 4) + cell);
        else residue = rd8(m, c->ss, c->bp - 1);
        MapSample q = map_wall_nibble(data, p, selector, residue);
        finish_wall(m, c, q, selector, pinned);
    } else {
        /* 0350 calls 047B on normalized inputs. The inner result store
         * can change the outer field byte or its pointer. */
        wr8(m, c->ss, c->bp - 2, 1);
        argument(m, c, cell % 16);
        argument(m, c, cell / 16);
        argument(m, c, selector);
        uint16_t cs = c->cs;
        push16(m, c, cs);
        push16(m, c, 0x03b7);
        c->ip = WALL;
        if (!grid_frame(m, c, (MapPoint){cell % 16, cell / 16})) return 2;
        uint8_t residue = 0;
        if (map_has_field(selector)) sample(m, c, pages, 256 * (selector / 4) + cell);
        else residue = rd8(m, c->ss, c->bp - 1);
        MapSample wall = map_wall_nibble(data, (MapPoint){cell % 16, cell / 16}, selector, residue);
        finish_wall(m, c, wall, selector, pinned);
        if (c->ip != 0x03b7 || c->cs != cs) return 2;
        if (wall.source == MAP_FETCHED && wall.value)
            sample(m, c, pages, 0x300 + cell);
        /* The typed field call reuses the staged wall byte; it must not
         * reread the wall from live RAM after the inner frame returns. */
        MapDoor q = map_effective_door_state(data, p, selector, residue);
        if (q.wall.value != wall.value || q.wall.source != wall.source) return 1;
        if (!q.wall.value) (void)or8(c, 0, 0);
        else if (q.wall.source == MAP_RESIDUE) cmp8(c, selector, 0);
        else packed(m, c, q.state, selector, pinned);
        wr8(m, c->ss, c->bp - 2, q.state.value);
        wr8(m, c->ss, c->bp - 1, q.state.value);
        leave(m, c, q.state.value, 6);
    }
    return 0;
}

int typed_query(uint8_t *ram, size_t size, cpu *c, bool pinned)
{
    if (!ram || !c || size != PR_DOS16_RAM_SIZE ||
        (c->ip != WALL && c->ip != FIELD && c->ip != CELL)) return 1;
    machine m = {ram, NULL, NULL, PR_DOS16_OK};
    return query(&m, c, pinned);
}
