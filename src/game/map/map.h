#ifndef POOLRAD_UNIFIED_MAP_H
#define POOLRAD_UNIFIED_MAP_H
#include "../common/types.h"
void clear_door_state(struct map *map, int x, int y, enum direction side);
void open_door(struct map *map, int x, int y, enum direction side);
bool bash_door(struct game_state *game);
bool try_pick_door(struct game_state *game, uint8_t *pick_enabled);
struct character *find_member_with_memorized_spell(struct character *members, uint8_t spell_id);
bool consume_knock_spell(struct character *members);
bool is_in_map_grid(int x, int y);
int map_wall(const struct map *map, int x, int y, enum direction side);
enum door_state map_door_state(const struct map *map, int x, int y, enum direction side);
int map_special(const struct map *map, int x, int y);
void load_3d_map_geometry(struct game_state *game, uint8_t slot);
int probe_clear_steps(struct game_state *game, int8_t x, int8_t y, uint8_t facing);
void remove_keyed_map_object_and_restamp_remaining_cells(struct grid *grid, uint8_t object_type_byte, const struct character *key);
void prompt_area_transition(struct game_state *game, const char *area_name);
void step_party_and_refresh_geo_cache(struct game_state *game);
void preflight_up_grid_boundary(struct game_state *game);
void commit_wrapped_party_step(struct game_state *game);
void try_tile_map_step(struct game_state *game);
uint8_t dispatch_exploration_map_keys(struct game_state *game);
void dispatch_map_move_and_obstacle(struct game_state *game);
bool poolrad_load_area_data(const uint8_t *ds, size_t available);
#endif
