/* A bounded entry for a loaded exploration caller. No global dispatch
 * installation: ordinary raw DOS16 clients still provide their own calls. */
#include "route.h"
#include "poolrad/recovered/overlay_u68_map_update.h"
#include "poolrad/recovered/overlay_u68_field_clear_0000.h"
#include "poolrad/recovered/overlay_u68_party_byte_0236.h"
#include "poolrad/recovered/overlay_u9e_entry8_roll.h"

static uint16_t word(const uint8_t *p) { return p[0] | (uint16_t)p[1] << 8; }

static bool intersects(pr_map_span a, pr_map_span b)
{
    return a.start < b.start + b.length && b.start < a.start + a.length;
}

static pr_map_result validate(const MapRoute *route, const cpu *c, const uint8_t *ram)
{
    const pr_map_binding *b = &route->binding;
    size_t base = 16u * b->load;
    const pr_map_span stack = {base + 0x14f20, 0x4000};
    const pr_map_span bounds[] = {b->geo, b->window[0], b->window[1], b->member};
    const size_t needed[] = {1024, 2048, 2048, 285};
    const unsigned root[] = {0x6a5c, 0x49d2, 0x49d6, 0x5d96};
    if (c->ss != route->ss || c->sp < 0x200 || c->sp > 0x4000 || (c->sp & 1))
        return PR_MAP_STACK;
    if (c->ds != b->load + 0xc7c) return PR_MAP_POINTER;
    for (unsigned i = 0; i < 4; ++i) {
        pr_map_span v = bounds[i];
        if (v.start >= 0xa0000 || v.length < needed[i] || v.length > 0xa0000 - v.start)
            return PR_MAP_INVALID;
        if (intersects(stack, v)) return PR_MAP_STACK;
        for (unsigned j = 0; j < i; ++j)
            if (intersects(bounds[j], v)) return PR_MAP_POINTER;
        const uint8_t *p = route->ds + root[i];
        unsigned off = word(p);
        if (v.start < base + 0x1d590 || (off != 0 && off != 8) ||
            16u * word(p + 2) + off != v.start) return PR_MAP_POINTER;
    }
    /* Only these installed Pascal objects are borrowed on this route.
     * Protect the full declared slots, not just the current payload.
     * Resolve physical ranges before reading even the length prefix. */
    const size_t area = 16u * b->area_cs;
    const pr_map_span literals = {area + 0x97a, 0xd6d - 0x97a};
    if (area + 0xd6d > 0xa0000) return PR_MAP_INVALID;
    if (intersects(stack, literals)) return PR_MAP_STACK;
    if (intersects((pr_map_span){base, 0x1d590}, literals)) return PR_MAP_POINTER;
    for (unsigned i = 0; i < 4; ++i)
        if (intersects(bounds[i], literals)) return PR_MAP_POINTER;
    const uint8_t *code = ram + area;
    static const unsigned limits[] = {0xd4c, 0xd51, 0xd57, 0xd5e, 0xd64, 0xd6d};
    if (code[0x97a] || route->ds[0x4b6] >= 0x4d8 - 0x4b6) return PR_MAP_INVALID;
    for (unsigned i = 0; i + 1 < sizeof limits / sizeof limits[0]; ++i)
        if (code[limits[i]] >= limits[i+1] - limits[i]) return PR_MAP_INVALID;
    if (word(route->ds + 0x5d92) != word(route->ds + 0x5d96) ||
        word(route->ds + 0x5d94) != word(route->ds + 0x5d98) ||
        word(route->member + 0x104) || word(route->member + 0x106))
        return PR_MAP_POINTER;
    if (route->ds[0x49fa] != 1 || !map_has_field(route->ds[PR_PARTY_FACING]))
        return PR_MAP_UNBOUND;
    return PR_MAP_RETURNED;
}

/* The existing scan APIs require segment-backed views. validate() proves
 * offset 0/8, exactly one reachable node, its 011D-byte extent, and a
 * null link. Only the scan slots, attributes and link within it are used.
 * No outside service runs while a view is borrowed. */
pr_u68_far map_member_view(MapRoute *r, pr_u68_mutable_segment_view *view)
{
    pr_u68_far head = {word(r->ds + 0x5d96), word(r->ds + 0x5d98)};
    *view = (pr_u68_mutable_segment_view){head.segment, r->member - head.offset, 65536};
    return head;
}

bool map_find_knock(MapRoute *r, pr_u68_far *node)
{
    pr_u68_mutable_segment_view member;
    pr_u68_far seen, head = map_member_view(r, &member);
    pr_u68_segment_view view = {member.selector, member.bytes, member.size};
    return pr_find_first_linked_record_with_matching_byte(head, &view, 1, 0x1f, node, &seen, 1) == PR_U68_LIST_OK;
}

bool map_eligible(MapRoute *route, uint8_t k, uint8_t *result)
{
    pr_u68_0236_node head = {route->member, 285, 0, NULL};
    return pr_test_for_positive_signed_indexed_party_byte(&head, k, result, NULL) == PR_U68_0236_OK;
}

bool map_roll(MapRoute *route, uint8_t n, uint8_t sides, uint8_t *result)
{
    uint8_t *p = route->ds + 0x4428;
    uint32_t seed = word(p) | (uint32_t)word(p + 2) << 16;
    if (pr_roll_dice(n, sides, &seed, result, NULL) != PR_U9E_ENTRY8_OK)
        return false;
    for (unsigned i = 0; i != 4; ++i) p[i] = (uint8_t)(seed >> (8 * i));
    return true;
}

static int service(MapRoute *r, uint16_t seg, uint16_t off, uint8_t *ram, cpu *c)
{
    int accepted = r->binding.outside(r->binding.context, seg, off, ram, c);
    r->status = validate(r, c, ram);
    if (r->status != PR_MAP_RETURNED) return 0;
    if (!accepted) r->status = PR_MAP_REFUSED;
    return accepted;
}

static int enter(MapRoute *r, uint8_t *ram, cpu *c, uint16_t ip, pr_dos16_handler *fn)
{
    c->cs = r->binding.area_cs;
    c->ip = ip;
    pr_dos16_status s = fn(ram, PR_DOS16_RAM_SIZE, c, map_area_call, r);
    if (s == PR_DOS16_OK) return 1;
    if (r->status == PR_MAP_RETURNED)
        r->status = s == PR_DOS16_TRANSFER ? PR_MAP_TRANSFER : PR_MAP_UNBOUND;
    return 0;
}

#ifdef POOLRAD_TYPED_MAPS
bool map_completed(MapBoundary *b, bool complete)
{
    MapRoute *r = b->route;
    r->status = validate(r, b->edge, b->machine->ram);
    if (r->status == PR_MAP_RETURNED && !complete) r->status = PR_MAP_REFUSED;
    return r->status == PR_MAP_RETURNED;
}
#else
/* OFF: bind the retained host exports at their existing callback edges.
 * Result and Pascal argument cleanup belong to the callback ABI. */
static int host_call(MapRoute *r, uint16_t seg, uint16_t off, uint8_t *ram, cpu *c)
{
    machine m = {ram, NULL, NULL, PR_DOS16_OK};
    uint8_t *v = r->ds;
    uint8_t arg = rd8(&m, c->ss, c->sp + 4);
    uint8_t y = rd8(&m, c->ss, c->sp + 6);
    uint8_t x = rd8(&m, c->ss, c->sp + 8);
    uint8_t result;
    pr_u3bd_field_state field = {v[0x84dc], r->geo, 0};
    uint16_t cleanup;
    if (!seg && off == 0x68d) {
        pr_u68_up_state state = {v[PR_PARTY_MAP_X], v[PR_PARTY_MAP_Y], v[PR_PARTY_FACING],
            r->w1, 2048, v + 0x2736, 265, field};
        if (pr_u68_up_preflight(&state, NULL) != PR_U68_UP_OK) return 0;
        v[PR_PARTY_MAP_X] = state.party_x;
        v[PR_PARTY_MAP_Y] = state.party_y;
        retf(&m, c, 0);
        return 1;
    } else if (!seg && off == 0) {
        /* This binding never grants the unbounded signed 0000 address. */
        if (x >= 16 || y >= 16) return 0;
        pr_u68_0000_state view = {r->segment.bytes, r->segment.size, r->segment.base};
        if (pr_u68_0000(&view, x, y, arg, NULL) != PR_U68_0000_OK) return 0;
        retf(&m, c, 6);
        return 1;
    } else if (!seg && off == 0x5ee) {
        pr_u68_far node;
        if (arg != 0x1f || !map_find_knock(r, &node)) return 0;
        c->ax = node.offset;
        c->dx = node.segment;
        retf(&m, c, 2);
        return 1;
    } else if (!seg && off == 0x648) {
        pr_u68_mutable_segment_view member;
        pr_u68_segment_view reader;
        pr_u68_far seen, head = map_member_view(r, &member);
        uint16_t used;
        if (pr_u68_record_clear(head, &member, 1, &reader, 1, &seen, 1, &used) != PR_U68_CLEAR_OK)
            return 0;
        c->ax = used;
        retf(&m, c, 0);
        return 1;
    } else if (!seg && off == 0x236) {
        if (!map_eligible(r, arg, &result)) return 0;
        cleanup = 2;
    } else if (seg == 0x3d5 && off == 0x2f) {
        if (pr_u3bd_entry3(&field, x, y, arg, &result, NULL) != PR_U3BD_FIELD_OK) return 0;
        cleanup = 6;
    } else if (seg == 0x3d5 && off == 0x2a) {
        pr_u3bd_nibble_state wall = {field.map_id, r->geo, 0};
        if (pr_u3bd_entry2(&wall, x, y, arg, &result, NULL) == PR_U3BD_NIBBLE_ARGUMENT) return 0;
        cleanup = 6;
    } else if (seg == 0x3d5 && off == 0x34) {
        pr_u3bd_cell_state cell = {field.map_id, r->geo};
        if (pr_u3bd_entry4(&cell, y, arg, &result, NULL) != PR_U3BD_CELL_OK) return 0;
        cleanup = 4;
    } else if (seg == 0xb0 && off == 0x48) {
        if (!map_roll(r, y, arg, &result)) return 0;
        cleanup = 4;
    } else if (!seg && off == 0x109) {
        if (pr_u68_map_update(x, y, arg, r->segment.base, r->segment.bytes, r->segment.size) != PR_U68_MAP_UPDATE_OK)
            return 0;
        retf(&m, c, 6);
        return 1;
    } else return 0;
    set_al(c, result);
    retf(&m, c, cleanup);
    return 1;
}
#endif

int map_area_call(void *opaque, uint16_t seg, uint16_t off, uint8_t *ram, cpu *c)
{
    MapRoute *r = opaque;
    r->status = validate(r, c, ram);
    if (r->status != PR_MAP_RETURNED) return 0;
    if (seg == 0 || seg == 0x3d5 || (seg == 0xb0 && off == 0x48)) {
#ifndef POOLRAD_TYPED_MAPS
        if (!seg && off == 0x294) return enter(r, ram, c, off, pr_ovl_0068_0294);
        if (!seg && off == 0x4df) return enter(r, ram, c, off, pr_ovl_0068_04df);
        if (!seg && off == 0x73b) return enter(r, ram, c, off, pr_ovl_0068_073b);
        if (host_call(r, seg, off, ram, c)) return 1;
#endif
        r->status = PR_MAP_UNBOUND;
        return 0;
    }
    return service(r, seg, off, ram, c);
}

static int caller_call(void *opaque, uint16_t seg, uint16_t off, uint8_t *ram, cpu *c)
{
    MapRoute *r = opaque;
    r->status = validate(r, c, ram);
    if (r->status != PR_MAP_RETURNED) return 0;
    if (seg == 0x72) {
        if (off == 0x2a) return enter(r, ram, c, 0x989, pr_ovl_0068_0989);
        if (off == 0x25) return enter(r, ram, c, 0xd6d, pr_ovl_0068_0d6d);
        r->status = PR_MAP_UNBOUND;
        return 0;
    }
    return service(r, seg, off, ram, c);
}

pr_map_result pr_map_explore(const pr_map_binding *b, uint8_t *ram, size_t size, cpu *c)
{
    if (!b || !b->outside || !ram || size != PR_DOS16_RAM_SIZE || !c ||
        c->ip != 0x32f8 || !c->cs || !b->area_cs || b->area_cs == c->cs ||
        b->load > 0x8000 || c->sp < 0x600 || c->sp > 0x3ffc)
        return PR_MAP_INVALID;
#ifdef POOLRAD_TYPED_MAPS
    const pr_map_services *s = b->services;
    if (!s || !s->load || !s->append || !s->assign || !s->compare ||
        !s->input || !s->display || !s->clear || !s->resident || !s->fill || !s->clock ||
        !s->finish || !s->release)
        return PR_MAP_INVALID;
#endif
    MapRoute r = {.binding = *b, .ss = b->load + 0x14f2,
                  .ds = ram + (b->load + 0xc7c) * 16u};
    if (b->member.start > size - 285) return PR_MAP_INVALID;
    r.member = ram + b->member.start;
    r.status = validate(&r, c, ram);
    if (r.status != PR_MAP_RETURNED) return r.status;
    r.geo = ram + b->geo.start;
    uint16_t off = word(r.ds + 0x6a5c);
    r.segment = (MapSegment){r.geo - off, 65536, off};
    r.w0 = ram + b->window[0].start;
    r.w1 = ram + b->window[1].start;
    pr_dos16_status status = pr_run_gameplay_loop(ram, size, c, caller_call, &r);
    if (status == PR_DOS16_TRANSFER) return PR_MAP_TRANSFER;
    if (status != PR_DOS16_OK && r.status == PR_MAP_RETURNED) return PR_MAP_INVALID;
    return r.status;
}
