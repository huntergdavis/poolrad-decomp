/* Test-only writeback of the three 03BD call frames. The inputs are
 * ordinary non-aliasing views, not live aliases of a changing stack. */
#include "abi.h"

static void grid(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    int8_t x = (int8_t)frame_byte(m, c, 8);
    int8_t y = (int8_t)frame_byte(m, c, 6);
    bool inside = map_in_grid(x, y);
    int8_t last = x < 0 || x > 15 ? x : y;
    cmp8(c, (uint8_t)last, last > 15 ? 15 : 0);
    frame_store8(m, c, -1, inside);
    set_al(c, inside);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(trial_grid, 0x031f, grid)

MapView read_view(machine *m, cpu *c, Pages *pages)
{
    uint16_t off = rd16(m, c->ds, 0x6a5c), seg = rd16(m, c->ds, 0x6a5e);
    for (unsigned i = 0; i < 256; ++i) {
        pages->page0[i] = rd8(m, seg, (uint16_t)(off + i));
        pages->page1[i] = rd8(m, seg, (uint16_t)(off + i + 256));
        pages->page3[i] = rd8(m, seg, (uint16_t)(off + i + 768));
    }
    return (MapView){rd8(m, c->ds, 0x84dc), pages->page0, pages->page1, pages->page3};
}

/* Rebuild the discarded argument and local bytes too. The query's
 * result determines the gate and the actual normalized coordinates. */
static void query_frame(machine *m, cpu *c, PartyPosition p, MapQuery q)
{
    ENTER_FRAME(m, c, 2);
    push_byte_arg(m, c, p.x);
    push_byte_arg(m, c, p.y);
    push16(m, c, c->cs);
    push16(m, c, (uint16_t)(c->ip + 0x12));
    grid(m, c);
    if (q.source == MAP_GATE) {
        uint8_t tag = rd8(m, c->ds, 0x84dc);
        cmp8(c, tag, tag == 0 ? 0 : 10);
    } else {
        frame_store8(m, c, 10, q.used.x);
        frame_store8(m, c, 8, q.used.y);
    }
}

/* The operands of each nonzero shift had their low bits cleared, so
 * CF and OF are zero. Use the project's full-state shift-AF convention. */
static void packed_result(machine *m, cpu *c, PartyPosition p, uint8_t value, unsigned shift)
{
    c->dx = p.x;
    c->es = rd16(m, c->ds, 0x6a5e);
    c->di = (uint16_t)(rd16(m, c->ds, 0x6a5c) + p.x + p.y * 16);
    c->ax = value;
    if (shift) c->cx = (uint16_t)shift;
    else set_cl(c, 4);
    dos16_flags(c, value, 0x80, false, shift != 0, false);
}

/* The nested 047B frame consumes the nibble actually used by 0350;
 * don't perform a second lookup to populate it. */
static void finish_nibble(machine *m, cpu *c, MapQuery q)
{
    if (q.source == MAP_RESIDUE) {
        cmp8(c, q.used.facing, 6);
    } else {
        if (q.source != MAP_GATE)
            packed_result(m, c, q.used, q.nibble, q.used.facing & 2 ? 0 : 4);
        frame_store8(m, c, -1, q.nibble);
    }
    set_al(c, q.nibble);
    LEAVE_FRAME(m, c, 6);
}

MapQuery enter_field(machine *m, cpu *c, const MapView *view, PartyPosition p, uint8_t residue)
{
    MapQuery q = map_field(view, p, residue);
    uint16_t entry = c->ip;
    query_frame(m, c, p, q);
    if (q.source != MAP_GATE) {
        frame_store8(m, c, -2, 1);
        push_byte_arg(m, c, q.used.x);
        push_byte_arg(m, c, q.used.y);
        push_byte_arg(m, c, q.used.facing);
        push16(m, c, c->cs);
        push16(m, c, (uint16_t)(entry + 0x67));
        c->ip = (uint16_t)(entry + 0x12b);
        query_frame(m, c, q.used, q);
        finish_nibble(m, c, q);

        if (!q.nibble) (void)or8(c, 0, 0);
        else if (q.source == MAP_RESIDUE) cmp8(c, p.facing, 0);
        else packed_result(m, c, q.used, q.value, p.facing);
        frame_store8(m, c, -2, q.value);
    }
    frame_store8(m, c, -1, q.value);
    set_al(c, q.value);
    LEAVE_FRAME(m, c, 6);
    return q;
}

static void query(machine *m, cpu *c)
{
    Pages pages;
    MapView view = read_view(m, c, &pages);
    PartyPosition p = {(int8_t)rd8(m, c->ss, c->sp + 8),
                       (int8_t)rd8(m, c->ss, c->sp + 6),
                       rd8(m, c->ss, c->sp + 4)};
    if (c->ip == 0x0350) {
        enter_field(m, c, &view, p, rd8(m, c->ss, c->sp - 17));
    } else {
        MapQuery q = map_nibble(&view, p, rd8(m, c->ss, c->sp - 3));
        query_frame(m, c, p, q);
        finish_nibble(m, c, q);
    }
}

DOS16_HANDLER(trial_field, 0x0350, query)
DOS16_HANDLER(trial_nibble, 0x047b, query)
