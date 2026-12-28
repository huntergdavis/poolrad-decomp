/* Private policy comparison for 0068:0989. No CPU or address translation. */
#include "dispatch.h"
#ifdef POOLRAD_TYPED_MAPS
#include "route.h"
#endif

static bool request(const MapKeyOps *ops, MapKeySet set, MapKeyCall call, uint8_t arg)
{
    return ops->call(ops->ctx, set, call, arg, NULL);
}

static bool matches(const MapKeyOps *ops, uint8_t a, uint8_t b)
{
    return map_order(ops->ctx, ops->compare, a, b) == 0;
}

static bool character(const MapKeyOps *ops, MapKeySet set, uint8_t key)
{
    void *ctx = ops->ctx;
    if (set == MAP_GRID && matches(ops, key, 'A')) {
        if (!ops->view_allowed(ctx))
            return request(ops, set, KEY_NOTICE_TEXT, 0) && request(ops, set, KEY_NOTICE, 0);
        bool enable = matches(ops, ops->read(ctx, KEY_VIEW), 0);
        ops->write(ctx, KEY_VIEW, enable);
        return request(ops, set, KEY_DRAW, 0);
    }
    if (matches(ops, key, 'C')) {
        if (set == MAP_GRID && !matches(ops, ops->read(ctx, KEY_BUSY), 0)) return true;
        return request(ops, set, KEY_CAST, 0);
    }
    if (matches(ops, key, 'V')) return request(ops, set, KEY_VIEW_PARTY, 0);
    if (matches(ops, key, 'E')) {
        ops->write(ctx, KEY_DONE, 1);
    } else if (matches(ops, key, 'S')) {
        ops->store_search(ctx, ops->search(ctx) ^ 1u);
    } else if (matches(ops, key, 'L')) {
        ops->store_search(ctx, ops->search(ctx) | 2u);
        if (!request(ops, set, KEY_CLOCK, 0)) return false;
        ops->sync_clock(ctx);
        ops->write(ctx, KEY_DONE, 1);
    }
    return true;
}

static bool rotate(const MapKeyOps *ops, uint8_t delta)
{
    uint8_t facing = ops->read(ops->ctx, KEY_FACING);
    ops->turn(ops->ctx, facing, delta, (uint8_t)((facing + delta) % 8));
    if (delta != 4 && !request(ops, MAP_GRID, KEY_TURN_SOUND, delta)) return false;
    uint8_t wall;
    if (!ops->call(ops->ctx, MAP_GRID, KEY_LOOKUP_WALL, delta, &wall)) return false;
    ops->write(ops->ctx, KEY_WALL, wall);
    return request(ops, MAP_GRID, KEY_DRAW, delta);
}

static bool extended(const MapKeyOps *ops, MapKeySet set)
{
    void *ctx = ops->ctx;
    if (set == MAP_TILE) ops->write(ctx, KEY_DONE, 1);
    uint8_t key = ops->read(ctx, KEY_SAVED);
    if (set == MAP_GRID) {
        if (matches(ops, key, 'H')) {
#ifdef POOLRAD_TYPED_MAPS
            if (!map_route_up(((MapBoundary *)ctx)->route)) return false;
#else
            if (!request(ops, set, KEY_UP, 0)) return false;
#endif
            ops->write(ctx, KEY_DONE, 1);
            return true;
        }
        if (matches(ops, key, 'P')) return rotate(ops, 4);
        if (matches(ops, key, 'K')) return rotate(ops, 6);
        if (matches(ops, key, 'M')) return rotate(ops, 2);
    } else {
        static const uint8_t arrows[] = {'H', 'M', 'P', 'K'};
        for (unsigned i = 0; i < 4; ++i) {
            if (matches(ops, key, arrows[i])) {
                ops->write(ctx, KEY_FACING, (uint8_t)(2 * i));
                return true;
            }
        }
    }
    if (!request(ops, set, KEY_OTHER, ops->read(ctx, KEY_SAVED)) ||
        !request(ops, set, KEY_REFRESH_MEMBER, 0)) return false;
    if (set == MAP_TILE) ops->write(ctx, KEY_DONE, 0);
    return true;
}

static bool read_commands(const MapKeyOps *ops, MapKeySet set)
{
    void *ctx = ops->ctx;
    if (set == MAP_TILE && map_order(ctx, ops->compare, ops->read(ctx, KEY_PREVIOUS_MODE), 2) < 0) {
        for (uint8_t i = 0; i < 3; ++i)
            if (!request(ops, set, KEY_BANNER, i)) return false;
        if (!request(ops, set, KEY_BANNERS_READY, 0)) return false;
    }
    ops->write(ctx, KEY_DONE, 0);
    do {
        uint8_t key;
        if (!request(ops, set, KEY_PROMPT, 0) ||
            !ops->call(ctx, set, KEY_INPUT, 0, &key)) return false;
        ops->write(ctx, KEY_SAVED, key);
        if (matches(ops, ops->read(ctx, KEY_EXTENDED), 0)) {
            if (!character(ops, set, ops->read(ctx, KEY_SAVED))) return false;
        } else if (!extended(ops, set)) return false;
        if (!request(ops, set, KEY_DISPLAY, 0)) return false;
    } while (matches(ops, ops->read(ctx, KEY_DONE), 0));
    return true;
}

bool map_dispatch_exploration_keys(const MapKeyOps *ops, uint8_t *result)
{
    void *ctx = ops->ctx;
    ops->clear_counter(ctx);
    MapKeySet set = map_key_set(ctx, ops->compare, ops->read(ctx, KEY_MODE));
    if (set != MAP_INACTIVE && !read_commands(ops, set)) return false;
    ops->write(ctx, KEY_PREVIOUS_MODE, ops->read(ctx, KEY_MODE));
    if (matches(ops, ops->read(ctx, KEY_MESSAGE_CLEAR), 0)) {
        if (!request(ops, set, KEY_CLEAR_MESSAGE, 0)) return false;
        ops->write(ctx, KEY_MESSAGE_CLEAR, 1);
    }
    /* No prompt for inactive modes. Return the live, caller-supplied byte,
     * not a synthetic key or a snapshot taken before the last call. */
    *result = ops->read(ctx, KEY_SAVED);
    return true;
}
