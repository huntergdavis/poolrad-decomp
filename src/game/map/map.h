#ifndef POOLRAD_MAP_AREA_H
#define POOLRAD_MAP_AREA_H

#include <stddef.h>
#include "poolrad/model/character.h"
#include "poolrad/model/game_state.h"
#include "poolrad/model/grid.h"

/* Complete map, widened signed-byte coordinates, cardinal reader sides.
 * Reuse grid, wall, door, special and open from the shared map operations. */
#include "operations.h"

enum { SPELL_KNOCK = 31, FOOTPRINT_CELLS = 4, TILE_COLUMNS = 44, TILE_ROWS = 36 };

/* Live combat objects, not packed records. Slot n in the source maps to n - 1
 * in all three four-cell arrays. The direction value itself is zero-based. */
struct map_object {
    uint32_t key;
    struct map_object *next;
    uint8_t saved_terrain[FOOTPRINT_CELLS];
    uint8_t cell_used[FOOTPRINT_CELLS];
    int8_t x, y;
    uint8_t type;
};

/* Actor markers are separate from placement slots and the occupancy plane. */
struct footprint_marker {
    const struct character *actor;
    int8_t x, y;
};

/* Battle owner lends a stable, acyclic list and a checked view of markers
 * 1 through marker_count, starting at markers[0]. Only removal unlinks. */
struct battle_objects {
    struct map_object *head;
    uint8_t cell_direction[FOOTPRINT_CELLS];
    const struct footprint_marker *markers;
    size_t marker_capacity;
    uint8_t marker_count;
};

/* The selector and tile views may overlap. Both must reflect live storage.
 * Each span is independently valid for its declared extent; no indexing
 * through the end of a row into a different object. */
struct tile_map_view {
    const uint8_t *column_shifts;
    size_t shift_count;
    const uint8_t (*rows)[TILE_COLUMNS];
    size_t row_count;
};

/* The session owner supplies live fields, not a snapshot or new defaults.
 * The game object stays attached throughout, including during service calls. */
struct map_play {
    struct game_state *game;
    struct tile_map_view tiles;
    uint8_t pick_enabled, knock_enabled;
    uint8_t area_view, previous_view, message_area_cleared;
    uint16_t step_and_turn_command, blocked_command;
    uint8_t head_loaded, body_loaded;
};

/* Supplied by the caller for one activation. The nested reader borrows these
 * live bytes synchronously; decision means done or permission to move. */
struct map_input {
    uint8_t key, decision, extended;
};

struct map_bytes {
    const char *bytes;
    size_t length;
};

void clear_door_state(struct map *map, int x, int y, enum direction side);
bool bash_door(struct game_state *game);
/* pick_enabled is the live writable menu byte. */
bool try_pick_door(struct game_state *game, uint8_t *pick_enabled);
/* A true result permits passage without changing either door. */
bool consume_knock_spell(const struct game_state *game);

/* Below, false means unavailable input/service or terminal stop, not a
 * blocked action. Keep completed effects; do not retry via another route.
 * All object arguments are live and non-null for the duration of a call. */
bool load_3d_map_geometry(struct game_state *game, uint8_t slot);
bool probe_clear_steps(struct game_state *game, int8_t x, int8_t y,
                       uint8_t facing, int *steps);
bool remove_keyed_map_object_and_restamp_remaining_cells(
    struct grid *grid, struct battle_objects *objects, uint8_t type_byte, uint32_t key);

bool prompt_area_transition(struct game_state *game, struct map_bytes area_name,
                            struct map_input *input);
bool step_party_and_refresh_geo_cache(struct game_state *game);
bool preflight_up_grid_boundary(struct game_state *game);
bool commit_wrapped_party_step(struct map_play *play);
bool try_tile_map_step(struct map_play *play);
/* On completion input->key is the result, unchanged for an inactive view. */
bool dispatch_exploration_map_keys(struct map_play *play, struct map_input *input);
bool dispatch_map_move_and_obstacle(struct map_play *play, struct map_input *input);

#endif
