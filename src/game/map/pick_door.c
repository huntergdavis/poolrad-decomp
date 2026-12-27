#include "internal.h"

int16_t map_adjacent_coordinate(int8_t position, int8_t delta)
{
    return position + delta;
}

uint8_t map_opposite_facing(uint8_t facing)
{
    return (facing + 4) % 8;
}

/* 0068:04DF. A roll is consumed even for a busy member. The caller
 * supplies all operations; a null limit models the uncapped callback
 * path, which need not terminate for a cyclic list. */
MapPickStop map_try_door_p_action(const MapPickOps *ops, const unsigned *loopback_limit)
{
    void *ctx = ops->context;
    unsigned left = loopback_limit ? *loopback_limit : 0;
    while (ops->can_try(ctx)) {
        uint8_t roll;
        if (!ops->roll(ctx, 1, 100, &roll)) return MAP_PICK_INTERRUPTED;
        if (roll <= ops->threshold(ctx) && !ops->busy(ctx)) ops->succeed(ctx);
        ops->advance(ctx); /* also on success, before the loop-back stop */
        if (loopback_limit) {
            if (!left) return MAP_PICK_LIMIT;
            --left;
        }
    }
    if (ops->clear_and_check(ctx)) {
        if (!ops->mark(ctx, false)) return MAP_PICK_INTERRUPTED;
        if (!ops->mark(ctx, true)) return MAP_PICK_INTERRUPTED;
    }
    return MAP_PICK_DONE;
}
