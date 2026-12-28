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
pr_u68_up_status map_apply_up_boundary(pr_u68_up_state *, pr_u68_up_report *);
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

#include "poolrad/recovered/overlay_u68_coordinate_writer.h"

/* 0068:073B. The first call and the fill can change the inputs to
 * later operations. Acquire each view at the point of use. */
typedef struct {
    void *context;
    bool (*resident)(void *);
    uint8_t *(*axis)(void *, bool y);
    bool (*direction)(void *, bool y, uint8_t *delta);
    bool (*wall)(void *, pr_u3bd_nibble_report *);
    bool (*fill)(void *);
    bool (*cell)(void *, pr_u3bd_cell_report *);
    bool (*window_bit)(void *, unsigned *bit);
    bool (*clock)(void *, uint16_t first, uint16_t second);
} MapCommitOps;

pr_u68_step_status map_commit_sequence(const MapCommitOps *ops, pr_u68_step_report *report);
pr_u68_step_status map_commit_wrapped_party_step(pr_u68_step_state *party, pr_u68_step_report *report);

#include "poolrad/recovered/overlay_u68_tile_step_0818.h"

/* 0068:0818. The three local bytes may alias DS and window memory in
 * a frame adapter. Do not retain the first window pointer for later use. */
typedef struct {
    void *context;
    uint8_t *x, *y, *column;
    uint8_t (*direction)(void *, bool y);
    uint16_t (*window)(void *, uint16_t offset);
    bool (*column_base)(void *, uint8_t *base);
    bool (*tile)(void *, uint16_t address, uint8_t *tile);
    pr_u68_0818_status (*message)(void *, uint8_t color);
    bool (*can_move)(void *);
    void (*store)(void *, uint16_t offset, uint16_t value);
    bool (*clock)(void *, uint8_t n, uint8_t index, bool special);
} MapTileOps;

uint8_t map_blocked_tile_limit(uint8_t tile);
pr_u68_0818_status map_tile_sequence(const MapTileOps *ops, pr_u68_0818_report *report);
pr_u68_0818_status map_try_tile_map_step(pr_u68_0818_state *state, pr_u68_0818_report *report);

#include "poolrad/recovered/overlay_u3bd_wallset.h"

/* 03BD:10C7. A scripted quit may return; a host exit is terminal.
 * Each move can change the next source position and both far pointers. */
typedef struct {
    void *context;
    bool (*request)(void *, uint16_t *size);
    pr_u3bd_wallset_status (*notice)(void *, pr_u3bd_wallset_report *);
    uint16_t (*position)(void *);
    pr_u3bd_wallset_status (*move)(void *, uint16_t source, uint16_t destination, uint16_t count);
    bool (*release)(void *);
    uint8_t (*store_id)(void *);
} MapLoaderOps;

pr_u3bd_wallset_status map_geometry_sequence(const MapLoaderOps *, pr_u3bd_wallset_report *);
pr_u3bd_wallset_status map_load_3d_map_geometry(pr_u3bd_wallset_state *, uint8_t id,
                                              const pr_u3bd_wallset_callouts *, pr_u3bd_wallset_report *);

#include "poolrad/recovered/overlay_u68_roll_gate_0294.h"

/* 0068:0294. Selection precedes the field call. Advance follows the
 * live cursor, not necessarily the selected record, even after a hit. */
typedef enum { BASH_SKIP, BASH_DISABLE, BASH_PASS, BASH_EQUAL, BASH_AT_MOST } MapBashTest;
typedef struct {
    MapBashTest test;
    uint8_t sides, limit;
} MapBashRule;

typedef struct {
    void *context;
    bool (*pending)(void *);
    pr_u68_roll_gate_status (*select)(void *);
    bool (*field)(void *, uint8_t *);
    uint8_t (*member_byte)(void *, uint16_t offset);
    void (*disable)(void *);
    bool (*roll)(void *, MapBashRule, uint8_t *);
    void (*succeed)(void *);
    pr_u68_roll_gate_status (*advance)(void *);
    bool (*found)(void *);
    pr_u68_roll_gate_status (*mark)(void *, bool adjacent);
} MapBashOps;

pr_u68_roll_gate_status map_bash_sequence(const MapBashOps *, pr_u68_roll_gate_report *);
pr_u68_roll_gate_status map_bash_door(pr_u68_roll_gate_state *, uint8_t *, pr_u68_roll_gate_report *);
int map_bash_signed_byte(uint8_t value);

#endif
