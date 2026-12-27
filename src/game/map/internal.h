/* Private to the map handlers. Machine state and shared far bindings
 * still belong to the common implementation; near aliases stay local. */
#ifndef POOLRAD_GAME_MAP_INTERNAL_H
#define POOLRAD_GAME_MAP_INTERNAL_H

#include "dos16.h"
#include "ds_names.h"
#include "door_map_names.h"
#include "poolrad/readable/dos_helpers.h"

/* Typed comparisons only; no machine callers are redirected. */
#include "poolrad/game/map.h"
#include <stdbool.h>

/* Ordinary host RAM starting at segment offset zero, not a 1 KiB page
 * snapshot: clearing can address bytes outside the four map pages. */
typedef struct {
    uint8_t *bytes;
    size_t size;
    uint16_t base;
} MapSegment;

typedef struct {
    bool touched;
    uint16_t offset;
    uint8_t before, after;
} MapDoorChange;

static inline bool map_has_field(uint8_t selector)
{
    return selector <= 6 && selector % 2 == 0;
}

/* A change report, if requested, is separate from the segment. */
MapStatus map_clear_door_direction_field(MapSegment map, MapPoint point, uint8_t selector,
                                         MapDoorChange *change);
MapStatus map_set_door_state_to_one(MapSegment map, MapPoint point, uint8_t selector);

bool map_is_in_map_grid(MapPoint point);
bool map_locate(MapPoint point, uint8_t gate, uint8_t *cell);

/* 0025:19DB. Only the selected axis is written, even on a wrap. */
typedef struct {
    uint8_t value;
    bool wrapped;
} MapAxisStep;

MapAxisStep map_step_axis(int8_t coordinate, bool forward);
pr_u25_move_status map_step_party_and_refresh_geo_cache(pr_u25_move_state *party);

/* 0068:068D. High and low tests are separate on a live frame. */
bool map_up_clamp(int candidate, bool high, uint8_t *coordinate);
pr_u68_up_status map_preflight_up_grid_boundary(pr_u68_up_state *state, pr_u68_up_report *report);

#include "poolrad/recovered/overlay_u68_record_clear.h"

typedef struct {
    const pr_u68_mutable_segment_view *segments;
    size_t count;
    pr_u68_segment_view *readers;
    size_t reader_capacity;
    pr_u68_far *visited;
    size_t visit_capacity;
} MapKnockList;

pr_u68_clear_status map_consume_knock_slot_for_door_k_action(MapKnockList list,
                                                            pr_u68_far head, uint16_t *used);

/* 0068:04DF. The live member, success byte and coordinates can change
 * across calls. Operations sample them at use, never as a party snapshot. */
typedef struct {
    void *context;
    bool (*can_try)(void *);
    bool (*roll)(void *, uint8_t dice, uint8_t sides, uint8_t *value);
    uint8_t (*threshold)(void *);
    bool (*busy)(void *);
    void (*succeed)(void *);
    void (*advance)(void *);
    bool (*clear_and_check)(void *);
    bool (*mark)(void *, bool adjacent);
} MapPickOps;

typedef enum { MAP_PICK_DONE, MAP_PICK_INTERRUPTED, MAP_PICK_LIMIT } MapPickStop;

MapPickStop map_try_door_p_action(const MapPickOps *ops, const unsigned *loopback_limit);
int16_t map_adjacent_coordinate(int8_t position, int8_t delta);
uint8_t map_opposite_facing(uint8_t facing);

#endif
