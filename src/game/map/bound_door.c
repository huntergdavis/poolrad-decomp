/* Only used by the checked one-member grid binding. No nested DOS calls,
 * hidden frame writes or register observations in the map decisions. */
#include "route.h"

static MapPoint point(const MapRoute *r)
{
    return (MapPoint){(int8_t)r->ds[PR_PARTY_MAP_X], (int8_t)r->ds[PR_PARTY_MAP_Y]};
}
static MapData pages(const MapRoute *r)
{
    return (MapData){r->geo, 1024, r->ds[0x84dc]};
}

bool map_route_field(MapRoute *r, uint8_t *value)
{
    MapDoor d = map_effective_door_state(pages(r), point(r), r->ds[PR_PARTY_FACING], 0);
    if (d.state.source == MAP_MISSING) return false;
    *value = d.state.value;
    return true;
}

bool map_route_up(MapRoute *r)
{
    MapPoint pos = point(r);
    pr_u68_up_state step = {.party_x = (uint8_t)pos.x, .party_y = (uint8_t)pos.y,
        .facing = r->ds[PR_PARTY_FACING], .window1 = r->w1, .window1_size = 2048,
        .direction_table = r->ds + 0x2736, .direction_table_size = 265};
    pr_u68_up_report report = {.x_in = pos.x, .y_in = pos.y, .facing = step.facing};
    r->w1[PR_U68_UP_FLAG_OFFSET] = r->w1[PR_U68_UP_FLAG_OFFSET+1] = 0;
    if (!map_route_field(r, &report.lookup) ||
        map_apply_up_boundary(&step, &report) != PR_U68_UP_OK) return false;
    r->ds[PR_PARTY_MAP_X] = step.party_x;
    r->ds[PR_PARTY_MAP_Y] = step.party_y;
    return true;
}

typedef struct { MapRoute *r; bool hit, exhausted; } Attempt;
static bool pending(void *p) { return !((Attempt *)p)->exhausted; }
static bool roll(void *p, uint8_t n, uint8_t sides, uint8_t *value)
{
    return map_roll(((Attempt *)p)->r, n, sides, value);
}
static uint8_t skill(void *p) { return ((Attempt *)p)->r->member[0x78]; }
static bool busy(void *p) { return ((Attempt *)p)->r->member[0x10c] != 0; }
static void hit(void *p) { ((Attempt *)p)->hit = true; }
static void advance(void *p)
{
    Attempt *a = p;
    const uint8_t *link = a->r->member + 0x104;
    a->exhausted = !(link[0] | link[1] | link[2] | link[3]);
}
static bool clear_gate(void *p)
{
    Attempt *a = p;
    a->r->ds[PR_IS_LOCK_PICKING_AVAILABLE] = 0;
    return a->hit;
}
static bool mark(void *p, bool adjacent)
{
    MapRoute *r = ((Attempt *)p)->r;
    MapPoint at = point(r);
    uint8_t f = r->ds[PR_PARTY_FACING];
    if (adjacent) {
        at.x = (int8_t)map_adjacent_coordinate(at.x, (int8_t)r->ds[0x2736 + f]);
        at.y = (int8_t)map_adjacent_coordinate(at.y, (int8_t)r->ds[0x273f + f]);
        f = map_opposite_facing(f);
    }
    return map_set_door_state_to_one(r->segment, at, f) == MAP_OK;
}

bool map_route_pick(MapRoute *r, uint8_t *value)
{
    Attempt a = {.r = r};
    MapPickOps ops = {&a, pending, roll, skill, busy, hit, advance, clear_gate, mark};
    const unsigned budget = 1;
    if (map_try_door_p_action(&ops, &budget) != MAP_PICK_DONE || !a.exhausted) return false;
    *value = a.hit;
    return true;
}

bool map_route_clear(MapRoute *r)
{
    MapPoint at = point(r);
    if (!map_is_in_map_grid(at)) return false;
    return map_clear_door_direction_field(r->segment, at, r->ds[PR_PARTY_FACING], NULL) == MAP_OK;
}

bool map_route_knock(MapRoute *r, uint8_t *value)
{
    pr_u68_mutable_segment_view member;
    pr_u68_far seen, head = map_member_view(r, &member);
    pr_u68_segment_view reader;
    MapKnockList list = {&member, 1, &reader, 1, &seen, 1};
    uint16_t used;
    if (map_consume_knock_slot_for_door_k_action(list, head, &used) != PR_U68_CLEAR_OK)
        return false;
    *value = (uint8_t)used;
    return true;
}

/* 0294 supplies (sides, count) and two already computed mark positions.
 * Both targets are synchronous typed calls. A failed hook is not a miss. */
typedef struct { MapRoute *route; bool valid; } Bash;

static uint8_t bash_roll(void *p, uint8_t sides, uint8_t count)
{
    Bash *a = p;
    uint8_t value = 0;
    if (!map_roll(a->route, count, sides, &value)) a->valid = false;
    return value;
}

static void bash_mark(void *p, uint8_t x, uint8_t y, uint8_t facing)
{
    Bash *a = p;
    MapPoint at = {(int8_t)x, (int8_t)y};
    if (a->valid && map_set_door_state_to_one(a->route->segment, at, facing) != MAP_OK)
        a->valid = false;
}

bool map_route_bash(MapRoute *r, uint8_t *value)
{
    pr_u68_mutable_segment_view member;
    pr_u68_far seen, head = map_member_view(r, &member);
    pr_u68_segment_view view = {member.selector, member.bytes, member.size};
    Bash action = {r, true};
    pr_u68_roll_gate_state scan = {
        .head = head, .views = &view, .view_count = 1, .visited = &seen, .visited_capacity = 1,
        .party_x = r->ds[PR_PARTY_MAP_X], .party_y = r->ds[PR_PARTY_MAP_Y],
        .facing = r->ds[PR_PARTY_FACING], .ds_6dde = r->ds[PR_IS_BASH_MENU_OPTION_ENABLED],
        .direction_table = r->ds + 0x2736, .direction_table_size = 265,
        .field = {r->ds[0x84dc], r->geo, 0}, .hooks = {bash_roll, bash_mark, &action}
    };
    pr_u68_roll_gate_status status = map_bash_door(&scan, value, NULL);
    r->ds[PR_IS_BASH_MENU_OPTION_ENABLED] = scan.ds_6dde;
    return status == PR_U68_ROLL_OK && action.valid;
}

/* Marshal the three outside services at their own boundary. The movement
 * sequence never dispatches a wall or cell query through the callback. */
static bool resident(void *ctx)
{
    MapBoundary *b = ctx;
    const pr_map_binding *host = &b->route->binding;
    const uint8_t *p = b->route->ds + 0x2628;
    uint16_t command = p[0] | (uint16_t)p[1] << 8;
    return map_completed(b, host->services->resident(host->context, command));
}
static uint8_t *axis(void *ctx, bool y)
{
    return ((MapBoundary *)ctx)->route->ds + (y ? PR_PARTY_MAP_Y : PR_PARTY_MAP_X);
}
static bool direction(void *ctx, bool y, uint8_t *out)
{
    MapRoute *r = ((MapBoundary *)ctx)->route;
    *out = r->ds[(y ? 0x273f : 0x2736) + r->ds[PR_PARTY_FACING]];
    return true;
}
static bool wall(void *ctx, pr_u3bd_nibble_report *unused)
{
    MapRoute *r = ((MapBoundary *)ctx)->route;
    (void)unused;
    MapSample q = map_wall_nibble(pages(r), point(r), r->ds[PR_PARTY_FACING], 0);
    if (q.source != MAP_FETCHED) return false;
    r->ds[PR_FACING_MAP_NIBBLE] = q.value;
    return true;
}
static bool fill(void *ctx)
{
    MapBoundary *b = ctx;
    const pr_map_binding *host = &b->route->binding;
    return map_completed(b, host->services->fill(host->context,
                         b->route->ds + PR_IS_BASH_MENU_OPTION_ENABLED, 3, 1));
}
static bool cell(void *ctx, pr_u3bd_cell_report *unused)
{
    MapRoute *r = ((MapBoundary *)ctx)->route;
    (void)unused;
    MapSample q = map_lookup_geo_quarter2_cell_byte(pages(r), point(r));
    if (q.source != MAP_FETCHED) return false;
    r->ds[PR_PARTY_MAP_CELL_BYTE] = q.value;
    return true;
}
static bool window_bit(void *ctx, unsigned *out)
{
    *out = ((MapBoundary *)ctx)->route->w1[0x594] & 1;
    return true;
}
static bool tick(void *ctx, uint16_t first, uint16_t second)
{
    MapBoundary *b = ctx;
    const pr_map_binding *host = &b->route->binding;
    return map_completed(b, host->services->clock(host->context, (uint8_t)first, (uint8_t)second));
}
bool map_route_step(MapBoundary *b)
{
    MapCommitOps ops = {b, resident, axis, direction, wall, fill, cell, window_bit, tick};
    return map_commit_sequence(&ops, NULL) == PR_U68_STEP_OK;
}
