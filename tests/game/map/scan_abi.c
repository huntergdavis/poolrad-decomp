/* Test-only ABI for 0068:0294. The instrumented build of scan.c names
 * boundary_field at the direct call site so we can either inject the
 * existing 03D5:002F stub or call through to the real typed query. */
#include "abi.h"
#include <assert.h>

DOS16_CALL_FAR(03D5, 002F)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0109)

typedef struct {
    MapScan scan;
    machine *m;
    cpu *c;
    Pages pages;
    uint8_t indexed[256 + 9];
    bool joined, three, second;
    MapFields fields;
} Bridge;

static MapLink link_at(machine *m, uint16_t seg, uint16_t off)
{
    return rd16(m, seg, off) | (uint32_t)rd16(m, seg, off + 2) << 16;
}

static void save_link(Bridge *b, int slot, MapLink link)
{
    frame_store16(b->m, b->c, slot, (uint16_t)link);
    frame_store16(b->m, b->c, slot + 2, (uint16_t)(link >> 16));
}

static void select_link(cpu *c, MapLink link)
{
    c->di = (uint16_t)link;
    c->es = (uint16_t)(link >> 16);
}

/* The two indexed windows overlap and can cross the A20 boundary.
 * The raw party coordinates are signed; no normalization at this edge. */
static void refresh(Bridge *b)
{
    machine *m = b->m;
    cpu *c = b->c;
    MapScan *s = &b->scan;
    s->party = (PartyPosition){(int8_t)rd8(m, c->ds, 0x6aad),
                               (int8_t)rd8(m, c->ds, 0x6aae),
                               rd8(m, c->ds, 0x6aaf)};
    for (unsigned i = 0; i < sizeof b->indexed; ++i)
        b->indexed[i] = rd8(m, c->ds, 0x2736 + i);
    s->indexed_2736 = b->indexed;
    s->indexed_273f = b->indexed + 9;
    s->byte_6dde = m->ram + dos16_at(c->ds, 0x6dde);
    s->selected = link_at(m, c->ss, c->bp - 10);
    s->current = link_at(m, c->ss, c->bp - 5);
    s->found = frame_byte(m, c, -6);
}

static void cursor(Bridge *b, MapLink link)
{
    machine *m = b->m;
    cpu *c = b->c;
    save_link(b, -5, link);
    c->dx = (uint16_t)(link >> 16);
    c->ax = (uint16_t)link | c->dx;
    cmp8(c, b->scan.found, 0);
    if (link && !b->scan.found) {
        select_link(c, link);
        save_link(b, -10, link);
        if (b->joined) {
            b->scan.view = read_view(m, c, &b->pages);
            /* 3 argument words, far return, then field entry SP - 17. */
            b->scan.residue = rd8(m, c->ss, c->sp - 27);
        }
    }
}

MapQuery boundary_field(const MapView *view, PartyPosition p, uint8_t residue)
{
    /* view and scan are both first members of their enclosing structs. */
    Bridge *b = (Bridge *)(void *)view;
    machine *m = b->m;
    cpu *c = b->c;
    push_byte_arg(m, c, p.x);
    push_byte_arg(m, c, p.y);
    push_byte_arg(m, c, p.facing);
    MapQuery q;
    if (b->joined) {
        push16(m, c, c->cs);
        push16(m, c, 0x02d9);
        c->cs = rd16(m, c->cs, 0x02d7);
        c->ip = 0x0350;
        q = enter_field(m, c, view, p, residue);
    } else {
        if (!call_03D5_002F(m, c, 0x02d9))
            return (MapQuery){.source = MAP_MISSING}; /* stop, keep m->status */
        q = (MapQuery){.source = MAP_READ, .value = get_al(c)};
    }
    b->three = q.value == 3;
    refresh(b); /* the outside stub may have replaced either live link */
    return q;
}

static MapFields fields(void *ctx, MapLink link)
{
    Bridge *b = ctx;
    cpu *c = b->c;
    select_link(c, link);
    b->fields = (MapFields){rd8(b->m, c->es, c->di + 0x10),
                            rd8(b->m, c->es, c->di + 0x16)};
    return b->fields;
}

static MapLink next(void *ctx, MapLink link)
{
    Bridge *b = ctx;
    cpu *c = b->c;
    frame_store8(b->m, c, -6, b->scan.found);
    select_link(c, link);
    MapLink following = link_at(b->m, c->es, c->di + 0x104);
    cursor(b, following);
    return following;
}

/* Identify the return address and final CMP operands at a requested
 * call. No outcome or threshold decision is made by this table. */
static uint16_t call_site(Bridge *b)
{
    uint8_t t = b->fields.byte_10, u = b->fields.byte_16;
    cpu *c = b->c;
    if (b->three) {
        if (t == 0x12) {
            cmp8(c, u, u == 0x64 ? 0x64 : 0x63);
            return u == 0x64 ? 0x031e : 0x0305;
        }
        static const uint16_t sites[] = {0x0342, 0x0342, 0x035f, 0x035f, 0x0378, 0x0391};
        assert(t >= 0x13 && t <= 0x18);
        cmp8(c, t, t);
        return sites[t - 0x13];
    }
    if (t == 0x12) {
        cmp8(c, u, u <= 0x32 ? 0x32 : u <= 0x63 ? 0x63 : 0x64);
        return u <= 0x32 ? 0x042a : u <= 0x63 ? 0x0447 : 0x0460;
    }
    cmp8(c, t, t <= 7 ? 7 : t <= 15 ? 15 : 17);
    return t <= 7 ? 0x03c7 : t <= 15 ? 0x03e5 : 0x0402;
}

static bool call_pair(void *ctx, uint8_t a, uint8_t bound, uint8_t *value)
{
    Bridge *b = ctx;
    uint16_t site = call_site(b);
    push_byte_arg(b->m, b->c, a);
    push_byte_arg(b->m, b->c, bound);
    if (!call_00B0_0048(b->m, b->c, site)) return false;
    *value = get_al(b->c);
    refresh(b);
    return true;
}

static bool call_position(void *ctx, int16_t x, int16_t y, uint8_t facing)
{
    Bridge *b = ctx;
    machine *m = b->m;
    cpu *c = b->c;
    if (!b->second) {
        push_byte_arg(m, c, (uint8_t)x);
        push_byte_arg(m, c, (uint8_t)y);
        push_byte_arg(m, c, facing);
        if (!call_near_0109(m, c, 0x0494)) return false;
        b->second = true;
    } else {
        push16(m, c, (uint16_t)x);
        push16(m, c, (uint16_t)y);
        push16(m, c, facing);
        c->di = b->scan.party.facing;
        c->dx = add16(c, c->di, 4) / 8;
        c->cx = 8;
        c->ax = facing;
        if (!call_near_0109(m, c, 0x04d2)) return false;
    }
    refresh(b);
    return true;
}

static void run_scan(machine *m, cpu *c, bool joined)
{
    Bridge b = {.m = m, .c = c, .joined = joined};
    MapAccess access = {&b, fields, next, call_pair, call_position};
    ENTER_FRAME(m, c, 10);
    frame_store8(m, c, -6, 0);
    cursor(&b, link_at(m, c->ds, 0x5d96));
    refresh(&b);
    if (map_scan(&b.scan, &access) != SCAN_COMPLETE) {
        assert(m->status != PR_DOS16_OK);
        return;
    }
    frame_store8(m, c, -1, b.scan.found);
    set_al(c, b.scan.found);
    LEAVE_FRAME(m, c, 0);
}

static void injected(machine *m, cpu *c) { run_scan(m, c, false); }
static void joined_scan(machine *m, cpu *c) { run_scan(m, c, true); }

DOS16_HANDLER(trial_injected, 0x0294, injected)
DOS16_HANDLER(trial_joined, 0x0294, joined_scan)
