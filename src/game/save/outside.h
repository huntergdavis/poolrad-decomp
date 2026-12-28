#ifndef POOLRAD_SAVE_OUTSIDE_H
#define POOLRAD_SAVE_OUTSIDE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "poolrad/model/character.h"
#include "poolrad/model/effect.h"
#include "poolrad/model/game_state.h"
#include "poolrad/model/item.h"

/* Opaque handle for an untyped binary file (Pascal FileRec). */
struct binary_file {
    void *handle;
};

/* Opaque handle for a text file (Pascal TextRec). */
struct text_file {
    void *handle;
};

/* Linked list entry used for the saved-character roster file and UI pickers. */
struct roster_entry {
    char name[41];
    uint8_t flags;
    struct roster_entry *next;
};

/* Structured view of the saved world header metadata stored in window buffers 0 and 1. */
struct saved_world_header {
    uint8_t saved_resource_file;
    uint8_t delay_calibration;
    uint8_t music_enabled;
    uint8_t picture_enabled;
    uint8_t map_id;
    uint16_t anim_trigger;
    int16_t wall_pairs[4][2];
    uint16_t script_pending_word;
};

/* --- Shared data owned outside the save area --- */


extern struct game_state current_game;
extern uint8_t resource_file_number;
extern char save_directory_path[256];
extern char save_drive_letter;
extern char active_drive_letter;
extern const char disk_prompt_table[][30];

extern uint8_t post_load_selector;            /* meaning not known yet */
extern uint8_t delay_calibration;
extern uint8_t music_enabled;
extern uint8_t picture_enabled;
extern uint8_t save_succeeded_flag;
extern uint16_t loaded_wall_pairs[4][2];

extern void *window_buffer_0;
extern void *window_buffer_1;
extern void *window_buffer_2;
extern void *script_buffer;

/* --- Platform file, text, and directory helpers --- */

bool open_data_file(const char *path, const char *prompt, bool suppress_prompt,
                    struct binary_file *file);
bool probe_file_exists(const char *path);
void return_without_key_poll(void);

void file_assign(struct binary_file *file, const char *path);
bool file_reset(struct binary_file *file, uint16_t record_size);
void file_rewrite(struct binary_file *file, uint16_t record_size);
void file_close(struct binary_file *file);
void file_erase(struct binary_file *file);
bool file_eof(struct binary_file *file);
uint16_t file_io_result(void);
void file_block_read(struct binary_file *file, void *buffer, uint16_t count, uint16_t *bytes_read);
void file_block_write(struct binary_file *file, const void *buffer, uint16_t count);

void text_assign(struct text_file *file, const char *path);
void text_reset(struct text_file *file);
void text_rewrite(struct text_file *file);
void text_close(struct text_file *file);
bool text_eof(struct text_file *file);
void text_read_line(struct text_file *file, char *out, size_t out_size);
void text_skip_line(struct text_file *file);
void text_write_line(struct text_file *file, const char *line);

void dos_change_directory(const char *path);
void *runtime_alloc_raw(uint16_t size);

/* --- Structured serialization helpers for world metadata and game objects --- */

void read_saved_world_header(const void *buf0, const void *buf1, struct saved_world_header *out);
void write_saved_world_header(void *buf0, void *buf1, const struct saved_world_header *in);
void file_read_character(struct binary_file *file, struct character *out, uint16_t *bytes_read);
void file_write_character(struct binary_file *file, const struct character *in);
void file_read_item(struct binary_file *file, struct item *out, uint16_t *bytes_read);
void file_write_item(struct binary_file *file, const struct item *in);
void file_read_effect(struct binary_file *file, struct effect *out, uint16_t *bytes_read);
void file_write_effect(struct binary_file *file, const struct effect *in);

/* --- Outside game routines called by save --- */

void clear_status_row_with_spaces(void);
void print_pascal_string_at(uint8_t col, uint8_t row, uint8_t attr, const char *text);
void prompt_on_status_line_for_key(uint8_t attr, const char *prompt);
char run_key_menu_with_wrapping_highlight(const char *options,
                                          uint8_t attr_a, uint8_t attr_b, uint8_t attr_c,
                                          uint8_t flag_a, uint8_t flag_b,
                                          bool *cancelled);
void release_menu_list_nodes_without_clearing_head_cell(struct roster_entry **head);
void remove_matching_text_slices(const char *source, const char *needle, char *out, size_t out_size);
void sanitize_and_uppercase_prefix(const char *source, char *out, size_t out_size);
void append_character_to_party_and_assign_slot(struct character *member);
void build_active_character_picture(bool flag);
void load_3d_map_geometry(uint8_t map_id);
void load_wall_set_into_slots(uint8_t wall_a, uint8_t wall_b);
void load_picture_pair_into_slot(const char *name, uint8_t slot, uint8_t kind);
void render_position_table_bitmap_animation(uint8_t mode);

uint8_t run_prompted_key_menu_with_wrapping_highlight(const char *prompt, const char *options,
    uint8_t attr_a, uint8_t attr_b, uint8_t attr_c, uint8_t flag_a, uint8_t flag_b,
    uint8_t *cancelled);

#endif /* POOLRAD_SAVE_OUTSIDE_H */
