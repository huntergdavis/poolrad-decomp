/* Value-only overrides for individual stored entry fixtures. The composed
 * caller does not link this file. Bind at the seven ordinary typed calls,
 * never at the entry under test. No guest CPU, memory or frame here. */
#include "route.h"

typedef struct {
    MapKeyOps *keys;
    MapMoveOps *movement;
} Ports;

bool __wrap_map_route_up(MapRoute *r)
{
    Ports *p = r->binding.context;
    return p->keys->call(p->keys->ctx, MAP_GRID, KEY_UP, 0, NULL);
}
static bool query(MapRoute *r, MapMoveCall call, uint8_t *result)
{
    Ports *p = r->binding.context;
    return p->movement->call(p->movement->ctx, call, result);
}
bool __wrap_map_route_pick(MapRoute *r, uint8_t *result) { return query(r, MOVE_PICK, result); }
bool __wrap_map_route_bash(MapRoute *r, uint8_t *result) { return query(r, MOVE_BASH, result); }
bool __wrap_map_route_knock(MapRoute *r, uint8_t *result) { return query(r, MOVE_KNOCK, result); }
bool __wrap_map_route_clear(MapRoute *r) { return query(r, MOVE_CLEAR, NULL); }
bool __wrap_map_route_field(MapRoute *r, uint8_t *result) { return query(r, MOVE_FIELD, result); }
bool __wrap_map_route_step(MapBoundary *b) { return query(b->route, MOVE_COMMIT, NULL); }

bool fixture_dispatch(MapKeyOps *keys, MapMoveOps *movement, uint8_t *result)
{
    if (!!keys == !!movement) return false;
    Ports p = {keys, movement};
    MapRoute r = {.binding.context = &p};
    MapBoundary b = {.route = &r};
    if (keys) {
        MapKeyOps ops = *keys;
        ops.ctx = &b;
        return map_dispatch_exploration_keys(&ops, result);
    }
    MapMoveOps ops = *movement;
    ops.ctx = &b;
    return map_dispatch_movement(&ops);
}
