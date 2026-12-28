#ifndef POOLRAD_MAP_SERVICES_H
#define POOLRAD_MAP_SERVICES_H

#include "map.h"

/* Required bindings, not replacement implementations. Services borrow spans
 * only during the call. False stops immediately, preserving prior effects.
 * Providers never replace a missing binding with a completed action. */

/* Must be the shared game's actual persistent seed, not a map-local copy.
 * No definition or initialization in this area. */
extern uint32_t game_random_seed;

/* The archive owner retains cleanup responsibility on interrupted paths.
 * A successful read lends a disjoint, stable block until release. Reported
 * size is the file result, not evidence of the readable allocation extent.
 * Supply all fields on success. Preserve the two independent 20-byte name
 * assignments and the platform context; no implicit filename separator. */
struct geometry_block {
    const uint8_t *data;
    size_t readable;
    uint16_t reported_size;
};
bool map_read_geometry(struct map_bytes base, struct map_bytes extension, uint8_t slot,
                       struct geometry_block *block);
bool map_release_geometry(struct geometry_block *block);
bool map_restore_video(void);
/* Both calls target the game's standard text output, in order. */
bool map_write_output(struct map_bytes message, uint8_t width);
bool map_finish_output_line(void);
/* Full game hotkeys and pending-key drain; discard only the returned key. */
bool map_read_and_discard_game_key(void);
void map_restore_and_quit(void);

/* Destroy exactly the detached native node, not its successor or the list. */
bool map_destroy_object(struct map_object *object);
bool map_clear_text(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom);
bool map_draw_text(uint8_t column, uint8_t row, uint8_t attribute, struct map_bytes text);
bool map_wait_for_message(void);
/* Use the timed-message clear, draw at column 0 row 24, wait, clear.
 * Its clear differs from the removal notice rectangle. */
bool map_timed_message(struct map_bytes text, uint8_t attribute);

bool map_probe_file(struct map_bytes path, bool *exists);
bool map_restore_resource_file(struct game_state *game);
bool map_save_selected_game(struct game_state *game);

/* Full wrapping-highlight reader, not raw input. Assign prompt and choices
 * independently to 40-byte payloads. Honor choice controls, highlight, hotkeys, extended
 * reads and the normal-key remapping enabled by the fourth control.
 * The reader may update parent bytes even on refusal. Only on success
 * does the caller replace parent_key with the returned key. No decision
 * byte is lent for an area transition. */
bool map_read_menu(struct map_bytes prompt, struct map_bytes choices,
                   uint8_t first, uint8_t second, uint8_t third,
                   uint8_t extended_and_mapping, uint8_t animation,
                   uint8_t *extended, uint8_t *parent_key, uint8_t *parent_decision,
                   uint8_t *returned_key);
bool map_dispatch_device(uint16_t command);
bool map_display_status(void);
bool map_draw_view(int8_t x, int8_t y, uint8_t facing);
bool map_cast_memorized_spell(struct game_state *game);
bool map_view_character(struct game_state *game);
bool map_select_member(struct game_state *game, uint8_t key);
bool map_draw_party(const struct character *active);
/* Request order here is base, slot. The display owner takes slot, base. */
bool map_load_picture_pair(struct map_bytes name, uint8_t base_id, uint8_t slot);
bool map_redraw_tiles_and_party(struct game_state *game);
/* Bind to the party calendar (party, column, count), preserving interruption. */
bool map_advance_calendar(struct party *party, uint8_t column, uint8_t count);
bool map_finish_bitmap_set(void);
bool map_release_head_portrait(void);
bool map_release_body_portrait(void);

#endif
