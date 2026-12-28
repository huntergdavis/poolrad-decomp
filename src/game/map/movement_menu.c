/* Private policy comparison for 0068:0D6D. Menu services may mutate
 * the next option's gate or the eventual movement result. */
#include "dispatch.h"
#ifdef POOLRAD_TYPED_MAPS
#include "route.h"
#endif

static bool equal(const MapMoveOps *ops, uint8_t a, uint8_t b)
{
    return map_order(ops->ctx, ops->compare, a, b) == 0;
}

static bool enabled(const MapMoveOps *ops, MapMoveByte flag)
{
    return !equal(ops, ops->read(ops->ctx, flag), 0);
}

static bool perform(const MapMoveOps *ops, MapMoveCall call)
{
    return ops->call(ops->ctx, call, NULL);
}

static bool optional_part(const MapMoveOps *ops, MapMoveByte gate,
                          MapMoveCall check, MapMenuPart part)
{
    if (!enabled(ops, gate)) return true;
    uint8_t available;
    if (!ops->call(ops->ctx, check, &available)) return false;
    return !available || ops->offer(ops->ctx, part);
}

static bool menu(const MapMoveOps *ops, MapDoorMenu field)
{
    void *ctx = ops->ctx;
    ops->begin_menu(ctx, field);
    if (enabled(ops, MOVE_BASH_ENABLED) && !ops->offer(ctx, OFFER_BASH)) return false;
    if (!optional_part(ops, MOVE_PICK_ENABLED, MOVE_CHECK_PICK, OFFER_PICK)) return false;
    MapMoveCall check = field == MENU_FIELD_TWO ? MOVE_FIND_KNOCK : MOVE_CHECK_KNOCK;
    if (!optional_part(ops, MOVE_KNOCK_ENABLED, check, OFFER_KNOCK)) return false;
    if (!ops->offer(ctx, OFFER_END)) return false;

    /* The comparison reply is authoritative, not a count of offers. */
    bool alone;
    if (!ops->only_end(ctx, &alone)) return false;
    if (alone) {
#ifdef POOLRAD_TYPED_MAPS
        return map_route_clear(((MapBoundary *)ctx)->route);
#else
        return perform(ops, MOVE_CLEAR);
#endif
    }

    uint8_t key, result;
    if (!ops->call(ctx, MOVE_PROMPT, &key)) return false;
    MapMoveCall action;
    if (equal(ops, key, 'B')) action = MOVE_BASH;
    else if (equal(ops, key, 'P')) {
        if (field == MENU_FIELD_THREE) {
            ops->write(ctx, MOVE_PICK_ENABLED, 0);
            return true;
        }
        action = MOVE_PICK;
    } else if (equal(ops, key, 'K')) action = MOVE_KNOCK;
    else return true;
#ifdef POOLRAD_TYPED_MAPS
    MapRoute *route = ((MapBoundary *)ctx)->route;
    switch (action) {
    case MOVE_BASH:  if (!map_route_bash(route, &result)) return false; break;
    case MOVE_PICK:  if (!map_route_pick(route, &result)) return false; break;
    case MOVE_KNOCK: if (!map_route_knock(route, &result)) return false; break;
    default: return false;
    }
#else
    if (!ops->call(ctx, action, &result)) return false;
#endif
    ops->write(ctx, MOVE_RESULT, result);
    return true;
}

static bool grid(const MapMoveOps *ops)
{
    uint8_t field;
#ifdef POOLRAD_TYPED_MAPS
    if (!map_route_field(((MapBoundary *)ops->ctx)->route, &field)) return false;
#else
    if (!ops->call(ops->ctx, MOVE_FIELD, &field)) return false;
#endif
    if (equal(ops, field, 1)) ops->write(ops->ctx, MOVE_RESULT, 1);
    else if (equal(ops, field, 2)) {
        if (!menu(ops, MENU_FIELD_TWO)) return false;
    } else if (equal(ops, field, 3)) {
        if (!menu(ops, MENU_FIELD_THREE)) return false;
    }
    MapMoveCall next = enabled(ops, MOVE_RESULT) ? MOVE_COMMIT : MOVE_BLOCKED;
#ifdef POOLRAD_TYPED_MAPS
    if (next == MOVE_COMMIT) return map_route_step(ops->ctx) && perform(ops, MOVE_GRID_DISPLAY);
#endif
    return perform(ops, next) && perform(ops, MOVE_GRID_DISPLAY);
}

bool map_dispatch_movement(const MapMoveOps *ops)
{
    void *ctx = ops->ctx;
    ops->write(ctx, MOVE_RESULT, 0);
    MapKeySet set = map_key_set(ctx, ops->compare, ops->read(ctx, MOVE_MODE));
    if (set != MAP_INACTIVE) {
        if (ops->counter(ctx) >= 0xff) ops->clear_counter(ctx);
        else if (set == MAP_GRID) {
            if (!grid(ops)) return false;
        } else if (!perform(ops, MOVE_TILE_STEP) || !perform(ops, MOVE_TILE_DISPLAY)) return false;
    }
    if (!perform(ops, MOVE_FINISH_BUFFER) || !perform(ops, MOVE_RELEASE_FIRST) ||
        !perform(ops, MOVE_RELEASE_SECOND)) return false;
    ops->write(ctx, MOVE_FIRST_MARKER, 0xff);
    ops->write(ctx, MOVE_SECOND_MARKER, 0xff);
    return true;
}
