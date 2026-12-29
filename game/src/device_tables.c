#include "device.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- Edition-specific tables loaded from the player's START.EXE at startup --- */
enum {
    START_EXE_SIZE = 65231,
    START_MZ_HEADER_SIZE = 0x200,
    START_RESIDENT_SIZE = 0x10BF0,
    START_DS_BASE = 0xC7C0,
    DS_CODEWORD_OFFSET = 0x0000,
    DS_CGA_ATTR_OFFSET = 0x25D5,
    DS_STARTUP_SOUND_CMD_OFFSET = 0x2612,
    DS_DISK_PROMPT_OFFSET = 0x2614,
    CODEWORD_COUNT = 13,
    CODEWORD_STRIDE = 21,
    DISK_PROMPT_COUNT = 4,
    DISK_PROMPT_STRIDE = 30
};

/* Global device state instance. */
struct dev_state g_dev;

/* Storage for platform/outside.h globals. */
struct video_regs bios_video_regs;
uint8_t previous_video_mode = 3;
uint8_t current_video_mode = 13;
uint8_t screen_clear_mode = 1;
uint8_t active_video_page = 0;
uint8_t secondary_video_page = 0;
uint16_t video_page_base = 0xA000u;

uint8_t sound_mode = 2;
uint8_t saved_sound_mode = 2;
uint16_t sound_active_state = 0;
uint16_t startup_sound_command = 255;

uint8_t resource_file_number = 1;
uint8_t saved_resource_file_number = 1;
uint8_t disk_prompt_mode = 0;
char active_drive_letter = 'C';
char archive_base_path[256];
char saved_archive_base_path[41];
char save_directory_path[256];
void *archive_decode_buffer;
uint16_t last_io_error;

uint8_t delay_calibration = 1;
uint8_t debug_hotkey_flag = 0;
uint8_t glyph_delay_enabled = 0;
uint8_t music_enabled = 1;
uint8_t picture_enabled = 1;
uint8_t fast_mode_flag = 1;
uint8_t game_mode_flag = 0;
uint8_t allow_heap_save_flag = 0;
uint8_t save_succeeded_flag = 0;
uint8_t title_gate_enabled = 1;
uint8_t startup_config_choice = 'E';
uint8_t startup_check_status = 0;
uint16_t startup_hardware_error = 0;
uint16_t startup_heap_limit_a = 0;
uint16_t startup_heap_limit_b = 4096;
uint16_t startup_backup_heap_a = 0;
uint16_t startup_backup_heap_b = 0;
uint16_t startup_loop_index = 0;
uint8_t startup_data_loaded = 0;
uint8_t startup_data_header[2064];
uint16_t startup_data_bytes_read = 0;
struct binary_file startup_data_file;
struct binary_file startup_check_file;
struct text_file startup_config_file;
char startup_message_buffer[256];
uint8_t startup_flag_byte = 0;
uint8_t script_box_cleared = 0;
uint8_t has_script_picture_request = 0;
uint8_t message_area_cleared = 0;
uint16_t game_clock_seed = 0;
uint8_t default_party_x = 15;
uint8_t default_party_y = 1;
uint8_t default_party_facing = 6;
uint8_t bash_menu_flags[3];
uint16_t loaded_wall_pairs[4][2];
uint16_t loaded_area_slots[3][2];
void *window_buffer_0;
void *window_buffer_1;
void *window_buffer_2;
void *script_buffer;
void *startup_scratch_0;
void *startup_scratch_1;
void *startup_scratch_2;
struct bitmap_object startup_bitmap_0;
struct bitmap_object startup_bitmap_1;
struct bitmap_object startup_bitmap_2;
struct bitmap_object startup_picture_pair_a;
struct bitmap_object startup_picture_pair_b;
uint8_t startup_table_a[168];
uint8_t startup_table_b[336];
uint8_t startup_table_c[336];
uint8_t startup_table_d[336];
uint16_t cga_row_bases[200];
uint16_t ega_row_offsets[200];
uint16_t tandy_row_bases[200];
uint8_t startup_zero_a[20];
uint8_t startup_zero_b[8];
uint8_t startup_zero_c[208];
uint8_t startup_zero_d[66];
uint8_t startup_zero_e[5];
uint16_t startup_word_a, startup_word_b, startup_word_c, startup_word_d;
uint16_t startup_word_e, startup_word_f, startup_word_g, startup_word_h;
uint16_t startup_word_i, startup_word_j, startup_word_k, startup_word_l;
uint16_t startup_word_m, startup_word_n;
uint8_t startup_byte_a, startup_byte_b, startup_byte_c, startup_byte_d;
uint8_t startup_byte_e, startup_byte_f, startup_byte_g, startup_byte_h;
uint8_t startup_byte_i, startup_byte_j, startup_byte_k, startup_byte_l;
uint8_t startup_byte_m, startup_byte_n, startup_byte_o, startup_byte_p;
void *party_active_member;
void *party_head_member;
int (*installed_heap_error_hook)(uint16_t size);

/* Edition-specific runtime tables filled from the player's START.EXE. */
uint8_t cga_attribute_map[256] = { 0 };
char disk_prompt_table[DISK_PROMPT_COUNT][DISK_PROMPT_STRIDE] = { { 0 } };
struct codeword_entry codeword_table[CODEWORD_COUNT] = { { { 0 }, 0, 0, 0, 0, { 0 } } };

/* Main party menu entries loaded from the player's START.EXE (used by party/roster.c). */
struct main_menu_entry {
    char label[41];
    uint8_t enabled;
};
struct main_menu_entry main_party_menu_entries[11];
char main_party_menu_options[41];
uint8_t free_training_enabled = 0;
uint8_t save_dirty_or_quit_guard = 0;
uint8_t pending_load_flag = 0;

/* Sound driver bytecode and tables loaded directly from START.EXE segment 08AE at runtime. */
uint16_t sound_note_dividers[12] = { 0 };
uint16_t speaker_song_streams[21][4] = { { 0 } };
uint16_t psg_song_streams[21][4] = { { 0 } };
uint8_t sound_stream_data[0x1380] = { 0 };

/* --- Display globals (display/outside.h) --- */
extern struct game_state current_game;
extern struct game_state *game_state_ptr;
#define g_game_state current_game
enum display_layout display_layout_mode = LAYOUT_FOUR_BYTE_GROUPS;

uint8_t active_ega_page = 0;
uint8_t alternate_message_window_flag = 0;
uint8_t auto_view_colors_enabled = 0;
uint8_t battle_fled_flag = 0;
uint8_t battle_special_cleared_flag = 0;
uint8_t battle_special_flag = 0;
uint8_t battle_won_flag = 0;
uint8_t cached_picture_kind = 0xFF;
char cached_picture_name[9];
uint8_t cached_portrait_class_id = 0xFF;
uint8_t cached_portrait_head_id = 0xFF;
uint8_t clipping_enabled = 1;
uint8_t current_frame_index = 0;
uint8_t current_wall_set_slot = 0;
uint8_t debug_prompt_enabled = 0;
uint8_t delay_scale = 1;
uint8_t game_speed_setting = 5;
uint8_t map_fallback_flag = 0;
uint8_t map_marker_phase = 0;
uint8_t menu_animation_frame = 0;
uint8_t menu_animation_max_frame = 0;
uint8_t menu_last_extended = 0;
uint8_t menu_selected_index = 0;
uint8_t menu_timeout_default_key = 0;
int32_t menu_timeout_ticks = 0;
uint8_t sound_cast_id = 0;
uint8_t sound_hit_id = 0;
uint8_t sound_impact_id = 0;
uint8_t sound_missile_id = 0;
uint8_t staged_palette_command_unused = 0;
struct palette_command staged_palette_command;
uint8_t status_coord_mode = 1;
uint8_t text_cursor_x = 0;
uint8_t text_cursor_y = 0;
uint8_t view_param_x = 0;
uint8_t view_param_y = 0;
uint8_t view_source_byte_a = 0;
uint8_t view_source_byte_b = 0;
uint16_t list_view_top_index = 0;
uint16_t rest_time_columns[7];
uint16_t wall_piece_adjust_threshold = 0;

struct bitmap *anim_bitmap_a;
struct bitmap *anim_bitmap_b;
struct bitmap *aux_background_bitmap;
struct bitmap *cached_portrait_class_bmp;
struct bitmap *cached_portrait_head_bmp;
struct bitmap *effect_overlay_bitmap;
struct bitmap *final_scene_bitmap;
struct bitmap *offscreen_bitmap;
struct bitmap *portrait_compose_primary;
struct bitmap *portrait_compose_secondary;
struct picture_pair picture_pair_table[32];
struct character *viewed_character;
struct item *loot_item_list;
static uint8_t g_font_buffer[2048];
static uint8_t g_wall_piece_buffer[8192];
uint8_t *font_bitmap_buffer = NULL;
uint8_t *wall_piece_buffer = g_wall_piece_buffer;

uint8_t dirty_row_flags[168];
int16_t dirty_row_start[168];
int16_t dirty_row_end[168];
int16_t dirty_row_left[168];

uint8_t combat_tile_codes[64];

/* Display algorithmic lookup tables (matches START.EXE data segment layout). */
const uint8_t plane_bit_masks[4] = { 1, 2, 4, 8 };
const uint16_t two_bit_group_masks[8] = {
    0xC000u, 0x3000u, 0x0C00u, 0x0300u,
    0x00C0u, 0x0030u, 0x000Cu, 0x0003u
};
const uint16_t glyph_mode_zero_color_words[4] = { 0x0000u, 0x5555u, 0xAAAAu, 0xFFFFu };
const uint8_t glyph_mode_zero_color_remap[16] = {
    0, 0, 0, 1, 2, 2, 2, 3, 3, 1, 1, 1, 2, 2, 3, 3
};
const uint8_t table_mode_nibble_bits[16] = {
    0, 0, 0, 0, 64, 16, 4, 1, 128, 32, 8, 2, 192, 48, 12, 3
};
uint16_t symbol_band_bases[5] = { 1, 46, 116, 186, 256 };
uint8_t mode_zero_fill_colors[4] = { 0x00, 0x55, 0xAA, 0xFF };
uint8_t mode_two_fill_colors[16] = {
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
    0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF
};
const uint8_t picture_remap_from[16] = { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };
const uint8_t picture_remap_to_std[16] = { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };
const uint8_t picture_remap_to_alt[16] = { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };
const uint8_t picture_remap_src[16] = { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };
const uint8_t picture_remap_dst[16] = { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };

/* Remaining display lookup tables (default identity/empty until mapped from DS). */
/* Character, item, and spell string tables loaded directly from START.EXE DS at runtime. */
char alignment_names[9][17] = { { 0 } };
char class_names[18][27] = { { 0 } };
char condition_names[9][13] = { { 0 } };
char denomination_names[7][11] = { { 0 } };
const char *const facing_abbrev_table[8] = { "N","NE","E","SE","S","SW","W","NW" };
char gender_names[2][7] = { { 0 } };
char item_name_part_table[160][21] = { { 0 } };
char race_names[8][10] = { { 0 } };
char spell_names[60][41] = { { 0 } };
const char strip_filter_chars[16] = { 0 };
const uint8_t extended_hotkey_map[16] = { 0 };
const uint8_t spell_effect_key_table[16] = { 0 };
const uint8_t anim_table_a[16] = { 0 };
const uint8_t anim_table_b[24] = { 0 };
const uint8_t anim_map_a[16] = { 0 };
const uint8_t anim_map_b[16] = { 0 };
const uint8_t anim_source_color_map[16] = { 0 };
const uint16_t anim_frame_x[16] = { 0 };
const uint16_t anim_frame_y[16] = { 0 };
uint8_t area_x_offset_by_mode[8] = { 0 };
uint8_t class_portrait_cache_id_map[16] = { 0 };
uint8_t portrait_cache_id_map[16] = { 0 };
int8_t direction_step_x[9] = { 0, 1, 1, 1, 0, -1, -1, -1, 0 };
int8_t direction_step_y[9] = { -1, -1, 0, 1, 1, 1, 0, -1, 0 };
int8_t step_delta_x[9] = { 0, 1, 1, 1, 0, -1, -1, -1, 0 };
int8_t step_delta_y[9] = { -1, -1, 0, 1, 1, 1, 0, -1, 0 };
int8_t direction_dx[9] = { 0, 1, 1, 1, 0, -1, -1, -1, 0 };
int8_t direction_dy[9] = { -1, -1, 0, 1, 1, 1, 0, -1, 0 };
uint8_t exploration_map_tiles[1584] = { 0 };
uint8_t class_stat_min[18][6] = { { 0 } };
uint8_t race_gender_str_min[8][16] = { { 0 } };
uint8_t race_gender_str_max[8][16] = { { 0 } };
uint8_t race_gender_exc_max[8][16] = { { 0 } };
uint8_t race_stat_min[8][16] = { { 0 } };
uint8_t race_stat_max[8][16] = { { 0 } };
uint8_t icon_charset_table[16];
uint8_t icon_color_remap_slots[16] = { 0 };
const struct map_overlay_entry map_overlay_entries[1] = { { 0, 0, 0 } };
uint8_t step_direction_table[9] = { 0 };
struct bitmap *symbol_blit_scratch = NULL;
struct bitmap *symbol_tile_sets[5] = { NULL, NULL, NULL, NULL, NULL };
struct bitmap *tile_set_primary = NULL;
struct bitmap *tile_set_secondary = NULL;
/* Viewport geometry and backdrop tables loaded from START.EXE DS at runtime. */
uint8_t view_backdrop_colors[16] = { 0 };
uint8_t view_band_colors[8] = { 0 };
uint8_t view_band_pattern[8] = { 0 };
int8_t view_corner_x = 0;
uint8_t view_corner_y = 0;
int8_t view_far_left_x = 0;
uint8_t view_far_left_y = 0;
int8_t view_far_right_x = 0;
uint8_t view_far_right_y = 0;
int8_t view_far_wall_x = 0;
uint8_t view_far_wall_y = 0;
int8_t view_mid_front_x = 0;
uint8_t view_mid_front_y = 0;
int8_t view_mid_left_x = 0;
uint8_t view_mid_left_y = 0;
int8_t view_mid_right_x = 0;
uint8_t view_mid_right_y = 0;
int8_t view_near_front_x = 0;
uint8_t view_near_front_y = 0;
int8_t view_near_left_x = 0;
uint8_t view_near_left_y = 0;
int8_t view_near_right_x = 0;
uint8_t view_near_right_y = 0;
uint8_t view_piece_cols[10] = { 0 };
uint8_t view_piece_rows[10] = { 0 };
uint16_t view_piece_starts[10] = { 0 };
uint16_t wall_slot_block_ids[8] = { 0 };
uint16_t wall_slot_numbers[8] = { 0 };

/* --- Unpack START.EXE backward B0/B2 RLE image to load DS tables at runtime --- */
static int unpack_start_exe(const uint8_t *file, uint8_t *image)
{
    memcpy(image, file + START_MZ_HEADER_SIZE, START_EXE_SIZE - START_MZ_HEADER_SIZE);
    int src = 0xF71E;
    int dest = START_RESIDENT_SIZE - 1;
    for (;;) {
        if (src < 2)
            return 0;
        unsigned control = image[src];
        int count = image[src - 2] | (image[src - 1] << 8);
        src -= 3;
        if (count == 0 || count > dest + 1)
            return 0;
        if ((control & 0xFEu) == 0xB0u) {
            if (src < 0)
                return 0;
            memset(image + dest - count + 1, image[src--], (size_t)count);
            dest -= count;
        } else if ((control & 0xFEu) == 0xB2u) {
            if (count > src + 1)
                return 0;
            while (count--)
                image[dest--] = image[src--];
        } else {
            return 0;
        }
        if (control & 1u)
            return src == 0x150 && dest == 0x150;
    }
}

/* Load runtime edition tables from the player's START.EXE without embedding game data. */
int dev_load_tables_from_start_exe(const char *start_exe_path)
{
    FILE *fp = fopen(start_exe_path, "rb");
    if (!fp)
        return -1;
    uint8_t *exe = malloc(START_EXE_SIZE);
    uint8_t *img = calloc(START_RESIDENT_SIZE, 1);
    int ok = exe && img && fread(exe, 1, START_EXE_SIZE, fp) == START_EXE_SIZE;
    fclose(fp);
    if (ok)
        ok = unpack_start_exe(exe, img);
    if (ok) {
        const uint8_t *ds = img + START_DS_BASE;
        memcpy(cga_attribute_map, ds + DS_CGA_ATTR_OFFSET, 16);

        startup_sound_command = (uint16_t)(ds[DS_STARTUP_SOUND_CMD_OFFSET] |
                                           ((uint16_t)ds[DS_STARTUP_SOUND_CMD_OFFSET + 1] << 8));

        for (int i = 0; i < DISK_PROMPT_COUNT; i++) {
            const uint8_t *p = ds + DS_DISK_PROMPT_OFFSET + i * DISK_PROMPT_STRIDE;
            uint8_t n = p[0] < DISK_PROMPT_STRIDE ? p[0] : (DISK_PROMPT_STRIDE - 1);
            memcpy(disk_prompt_table[i], p + 1, n);
            disk_prompt_table[i][n] = '\0';
        }

        for (int i = 0; i < CODEWORD_COUNT; i++) {
            const uint8_t *row = ds + DS_CODEWORD_OFFSET + i * CODEWORD_STRIDE;
            uint8_t an = row[2] < 16 ? row[2] : 15;
            memcpy(codeword_table[i].answer, row + 3, an);
            codeword_table[i].answer[an] = '\0';
            codeword_table[i].page_digit_1 = row[9];
            codeword_table[i].page_digit_2 = row[10];
            codeword_table[i].line_digit_1 = row[11];
            codeword_table[i].line_digit_2 = row[12];
            uint8_t wn = row[13] < 16 ? row[13] : 15;
            memcpy(codeword_table[i].word_label, row + 14, wn);
            codeword_table[i].word_label[wn] = '\0';
        }

        /* Main party menu options and 11 entries live inside START.EXE data segment. */
        uint8_t opt_len = ds[0x5F0];
        if (opt_len > 40)
            opt_len = 40;
        memcpy(main_party_menu_options, ds + 0x5F1, opt_len);
        main_party_menu_options[opt_len] = '\0';

        for (int i = 0; i < 11; i++) {
            const uint8_t *entry = ds + 0x619 + i * 42;
            uint8_t ln = entry[0] < 40 ? entry[0] : 40;
            memcpy(main_party_menu_entries[i].label, entry + 1, ln);
            main_party_menu_entries[i].label[ln] = '\0';
            main_party_menu_entries[i].enabled = entry[41];
        }
        /* Load icon_charset_table (S, T, ...) directly from START.EXE DS+0x08C5. */
        extern uint8_t icon_charset_table[16];
        memcpy(icon_charset_table, ds + 0x08C5, 16);

        /* Load 3D viewport geometry, wall adjustment threshold, direction, and map tables from DS. */
        memcpy(view_band_pattern, ds + 0x260A, 8);
        for (int i = 0; i < 10; i++) {
            view_piece_starts[i] = ds[0x0C8C + i];
            view_piece_cols[i] = ds[0x0C96 + i];
            view_piece_rows[i] = ds[0x0CA0 + i];
        }
        view_far_wall_x = (int8_t)(ds[0x0CAA] | (ds[0x0CAB] << 8));
        view_far_left_x = (int8_t)(ds[0x0CAC] | (ds[0x0CAD] << 8));
        view_far_right_x = (int8_t)(ds[0x0CAE] | (ds[0x0CAF] << 8));
        view_mid_front_x = (int8_t)(ds[0x0CB0] | (ds[0x0CB1] << 8));
        view_mid_left_x = (int8_t)(ds[0x0CB2] | (ds[0x0CB3] << 8));
        view_mid_right_x = (int8_t)(ds[0x0CB4] | (ds[0x0CB5] << 8));
        view_near_front_x = (int8_t)(ds[0x0CB6] | (ds[0x0CB7] << 8));
        view_near_left_x = (int8_t)(ds[0x0CB8] | (ds[0x0CB9] << 8));
        view_near_right_x = (int8_t)(ds[0x0CBA] | (ds[0x0CBB] << 8));
        view_corner_x = (int8_t)(ds[0x0CBC] | (ds[0x0CBD] << 8));
        view_far_wall_y = ds[0x0CBE];
        view_far_left_y = ds[0x0CC0];
        view_far_right_y = ds[0x0CC2];
        view_mid_front_y = ds[0x0CC4];
        view_mid_left_y = ds[0x0CC6];
        view_mid_right_y = ds[0x0CC8];
        view_near_front_y = ds[0x0CCA];
        view_near_left_y = ds[0x0CCC];
        view_near_right_y = ds[0x0CCE];
        view_corner_y = ds[0x0CD0];

        memcpy(view_backdrop_colors, ds + 0x0C26, 16);
        for (int i = 0; i < 5; i++)
            symbol_band_bases[i] = (uint16_t)(ds[0x2722 + 2 * i] | ((uint16_t)ds[0x2723 + 2 * i] << 8));
        wall_piece_adjust_threshold = (uint16_t)(ds[0x272C] | ((uint16_t)ds[0x272D] << 8));
        memcpy(direction_step_x, ds + 0x2736, 9);
        memcpy(direction_step_y, ds + 0x273F, 9);
        memcpy(step_delta_x, ds + 0x2736, 9);
        memcpy(step_delta_y, ds + 0x273F, 9);
        memcpy(direction_dx, ds + 0x2736, 9);
        memcpy(direction_dy, ds + 0x273F, 9);
        memcpy(step_direction_table, ds + 0x25C0, 9);
        memcpy(area_x_offset_by_mode, ds + 0x3C76, 5);
        memcpy(exploration_map_tiles, ds + 0x3648, 1584);
        memcpy(mode_zero_fill_colors, ds + 0x0D02, 4);
        memcpy(mode_two_fill_colors, ds + 0x0D06, 16);
        memcpy(class_stat_min, ds + 0x3F81, sizeof(class_stat_min));
        /* Load AD&D race/gender ability bounds directly from START.EXE DS+0x3DA3 (stride 16). */
        memcpy(race_gender_str_min, ds + 0x3DA3, sizeof(race_gender_str_min));
        memcpy(race_gender_str_max, ds + 0x3DA5, sizeof(race_gender_str_max));
        memcpy(race_gender_exc_max, ds + 0x3DA7, sizeof(race_gender_exc_max));
        memcpy(race_stat_min, ds + 0x3DA7, sizeof(race_stat_min));
        memcpy(race_stat_max, ds + 0x3DA8, sizeof(race_stat_max));
        /* Load portrait cache ID maps (HEAD3 / BODY3 selectors) from START.EXE DS. */
        memcpy(portrait_cache_id_map, ds + 0x286F, 14);
        memcpy(class_portrait_cache_id_map, ds + 0x287D, 14);
        /* Populate icon_color_remap_slots[1..6] so transparent color 0 is not remapped to gray. */
        memcpy(icon_color_remap_slots + 1, ds + 0x3CF6, 6);

        /* Load character, item, and spell name tables directly from START.EXE DS. */
        for (int i = 0; i < 18; i++) {
            uint8_t n = ds[0x0D38 + i * 27];
            if (n > 26) n = 26;
            memcpy(class_names[i], ds + 0x0D38 + i * 27 + 1, n);
            class_names[i][n] = '\0';
        }
        /* race_names is indexed 1..7 (DS+0x0F03 + 10 * race: 0=Monster, 1=Dwarf, ..., 7=Human). */
        for (int i = 0; i < 8; i++) {
            uint8_t n = ds[0x0F03 + i * 10];
            if (n > 9) n = 9;
            memcpy(race_names[i], ds + 0x0F03 + i * 10 + 1, n);
            race_names[i][n] = '\0';
        }
        for (int i = 0; i < 9; i++) {
            uint8_t n = ds[0x0F53 + i * 17];
            if (n > 16) n = 16;
            memcpy(alignment_names[i], ds + 0x0F53 + i * 17 + 1, n);
            alignment_names[i][n] = '\0';
        }
        for (int i = 0; i < 2; i++) {
            uint8_t n = ds[0x0FEC + i * 7];
            if (n > 6) n = 6;
            memcpy(gender_names[i], ds + 0x0FEC + i * 7 + 1, n);
            gender_names[i][n] = '\0';
        }
        for (int i = 0; i < 7; i++) {
            uint8_t n = ds[0x0FFA + i * 11];
            if (n > 10) n = 10;
            memcpy(denomination_names[i], ds + 0x0FFA + i * 11 + 1, n);
            denomination_names[i][n] = '\0';
        }
        for (int i = 0; i < 9; i++) {
            uint8_t n = ds[0x1047 + i * 13];
            if (n > 12) n = 12;
            memcpy(condition_names[i], ds + 0x1047 + i * 13 + 1, n);
            condition_names[i][n] = '\0';
        }
        for (int i = 1; i < 160; i++) {
            uint8_t n = ds[0x10A7 + i * 21];
            if (n > 20) n = 20;
            memcpy(item_name_part_table[i], ds + 0x10A7 + i * 21 + 1, n);
            item_name_part_table[i][n] = '\0';
        }
        for (int i = 1; i < 60; i++) {
            uint8_t n = ds[0x28E9 + i * 41];
            if (n > 40) n = 40;
            memcpy(spell_names[i], ds + 0x28E9 + i * 41 + 1, n);
            spell_names[i][n] = '\0';
        }

        /* Load real sound driver bytecode segment 08AE (streams, envelopes, note dividers). */
        const uint8_t *snd = img + 0x08AE0;
        memcpy(sound_stream_data, snd, sizeof(sound_stream_data));
        for (int i = 0; i < 12; i++)
            sound_note_dividers[i] = (uint16_t)(snd[0x03AD + i * 2] |
                                                ((uint16_t)snd[0x03AD + i * 2 + 1] << 8));
        for (int s = 0; s < 21; s++) {
            for (int c = 0; c < 4; c++) {
                size_t spk_off = 0x055F + (size_t)(s * 4 + c) * 2u;
                size_t psg_off = 0x0607 + (size_t)(s * 4 + c) * 2u;
                speaker_song_streams[s][c] = (uint16_t)(snd[spk_off] |
                                                        ((uint16_t)snd[spk_off + 1] << 8));
                psg_song_streams[s][c] = (uint16_t)(snd[psg_off] |
                                                    ((uint16_t)snd[psg_off + 1] << 8));
            }
        }
        extern bool poolrad_load_area_data(const uint8_t *ds, size_t available);
        extern bool poolrad_load_item_types(const uint8_t *bytes, size_t length);
        if (!poolrad_load_area_data(ds, (size_t)(START_RESIDENT_SIZE - START_DS_BASE))) {
            ok = 0;
        }
        /* Load owner ITEMS file (2-byte header + 128 * 16 = 2048 payload bytes). */
        char items_path[DEV_PATH_MAX];
        if (dev_resolve_case_insensitive_path(g_dev.opts.game_dir, "ITEMS",
                                              items_path, sizeof(items_path))) {
            FILE *itf = fopen(items_path, "rb");
            if (itf) {
                uint8_t item_buf[2050];
                size_t got = fread(item_buf, 1, sizeof(item_buf), itf);
                fclose(itf);
                if (got >= 2050 && poolrad_load_item_types(item_buf + 2, 2048)) {
                    /* loaded OK */
                } else {
                    dev_log(2, "poolrad_load_item_types failed on owner ITEMS file");
                    ok = 0;
                }
            } else {
                ok = 0;
            }
        } else {
            dev_log(2, "owner ITEMS file not found in game directory");
            ok = 0;
        }
        g_dev.tables_loaded = (ok != 0);
    }
    free(img);
    free(exe);
    return ok ? 0 : -1;
}

/* --- Device initialization and shutdown --- */

/* Initialize the device layer on top of a caller-supplied pr_plat table. */
bool dev_init(const pr_plat *plat, const struct dev_options *opts)
{
    memset(&g_dev, 0, sizeof(g_dev));
    g_dev.plat = plat;
    if (opts)
        g_dev.opts = *opts;

    if (plat && plat->time && plat->time->ticks_ms)
        g_dev.start_ms = plat->time->ticks_ms(plat->time->user);
    g_dev.last_pump_ms = g_dev.start_ms;
    g_dev.heap_size_bytes = 163840u;
    g_dev.rng_state = 0x12345678u;

    g_game_state.resource_file = 1;
    game_state_ptr = &g_game_state;
    font_bitmap_buffer = NULL;

    extern int r1_load_extra_tables(const char *game_dir);
    if (r1_load_extra_tables(g_dev.opts.game_dir) != 0)
        return false;
    extern struct game_state current_game;
    current_game.resource_file = 1;
    game_state_ptr = &current_game;
    font_bitmap_buffer = g_font_buffer;
    wall_piece_buffer = g_wall_piece_buffer;
    memset(g_font_buffer, 0, sizeof(g_font_buffer));
    memset(dirty_row_flags, 0, sizeof(dirty_row_flags));
    memset(dirty_row_start, 0xFF, sizeof(dirty_row_start));
    memset(dirty_row_end, 0, sizeof(dirty_row_end));
    memset(dirty_row_left, 0, sizeof(dirty_row_left));
    create_bitmap(&symbol_blit_scratch, 8, 1, 1, 0);
    create_bitmap(&offscreen_bitmap, 168, 21, 1, 0);
    create_bitmap(&aux_background_bitmap, 24, 3, 1, 0);
    create_bitmap(&portrait_compose_primary, 24, 3, 1, 1);
    create_bitmap(&portrait_compose_secondary, 24, 3, 1, 1);
    dev_video_reset();
    dev_audio_reset();
    runtime_randomize();

    char start_path[DEV_PATH_MAX];
    return dev_resolve_case_insensitive_path(g_dev.opts.game_dir, "START.EXE",
                                             start_path, sizeof(start_path)) &&
           dev_load_tables_from_start_exe(start_path) == 0;
}

/* Shut down device resources. */
void dev_shutdown(void)
{
    if (symbol_blit_scratch)
        release_bitmap(&symbol_blit_scratch);
    if (aux_background_bitmap)
        release_bitmap(&aux_background_bitmap);
}

/* Emit a diagnostic line through pr_plat->log or stderr. */
void dev_log(unsigned level, const char *message)
{
    if (g_dev.plat && g_dev.plat->log)
        g_dev.plat->log(g_dev.plat->log_user, level, message);
    else if (message)
        fprintf(stderr, "%s\n", message);
}

/* Connect platform drawing calls to the display implementation. */

/* Fill an inclusive character-cell rectangle on the requested EGA page. */
void fill_ega_rectangle_on_page(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom,
                                uint8_t page, uint8_t color)
{
    fill_ega_cell_rect((int8_t)left, (int8_t)top, (int8_t)right, (int8_t)bottom, page, color);
}

/* Select the active EGA draw page base. */
void set_ega_draw_page_base(uint8_t page)
{
    set_ega_draw_page(page);
}

/* Allocate the font buffer and load 8x8D1.DAX block 201 (font) and 203 (border symbols). */
void load_ega_font_block(void)
{
    font_bitmap_buffer = g_font_buffer;
    memset(g_font_buffer, 0, sizeof(g_font_buffer));
    load_font();
    create_bitmap(&symbol_blit_scratch, 8, 1, 1, 0);
    /* Preload the UI border symbol set (tiles 256..286) from disk 1 before resource_file changes. */
    load_symbol_set(4, 202);
    /* Allocate shared 3D viewport offscreen buffer and portrait composition buffers. */
    wall_piece_buffer = g_wall_piece_buffer;
    create_bitmap(&offscreen_bitmap, 168, 21, 1, 0);
    create_bitmap(&aux_background_bitmap, 24, 3, 1, 0);
    create_bitmap(&portrait_compose_primary, 24, 3, 1, 1);
    create_bitmap(&portrait_compose_secondary, 24, 3, 1, 1);
}

/* Clear status row 24 via display/messages.c. */
void clear_status_row_with_spaces(void)
{
    clear_status_row();
}

/* Print text at (col, row) via display/text.c. */
void print_pascal_string_at(uint8_t col, uint8_t row, uint8_t attr, const char *text)
{
    print_text_at(col, row, attr, text);
}

/* Show a status prompt, wait for a key, and clear via display/prompts.c. */
void show_status_prompt_wait_and_clear(uint8_t attr, const char *message)
{
    show_status_prompt_and_clear(attr, message);
}

/* Show a prompt on the bottom status line via display/prompts.c. */
void prompt_on_status_line_for_key(uint8_t attr, const char *prompt)
{
    prompt_on_status_line(attr, prompt);
}

/* Draw a bordered box with optional centered caption via display/frames.c. */
void draw_frame_with_optional_centered_caption(uint8_t left, uint8_t top, uint8_t right,
                                               uint8_t bottom, uint8_t bg_attr,
                                               uint8_t fg_attr, const char *caption)
{
    draw_frame_with_caption(left, top, right, bottom, bg_attr, fg_attr, caption);
}

/* Construct a bitmap object wrapping display/bitmap.c:create_bitmap. */
void construct_bitmap_object(uint16_t height, uint16_t width, uint8_t a, uint8_t b,
                             struct bitmap_object *out)
{
    if (!out)
        return;
    struct bitmap *bmp = NULL;
    create_bitmap(&bmp, height, width, a, b);
    out->data = bmp;
    out->width = width;
    out->height = height;
    out->flags = b;
    out->mode = a;
}

/* Load a bitmap object from a DAX archive via display/bitmap.c:load_bitmap_from_archive. */
void load_bitmap_object_from_archive(const char *name, uint8_t slot, uint8_t a, uint8_t b,
                                     struct bitmap_object *out)
{
    if (!out)
        return;
    struct bitmap *bmp = (struct bitmap *)out->data;
    load_bitmap_from_archive(&bmp, a, b, slot, name);
    out->data = bmp;
    if (bmp) {
        out->width = bmp->width_units;
        out->height = bmp->height;
        out->flags = b;
        out->mode = a;
    }
    if (out == &startup_picture_pair_a)
        tile_set_primary = bmp;
    else if (out == &startup_picture_pair_b)
        tile_set_secondary = bmp;
}

/* Release a bitmap object via display/bitmap.c:release_bitmap. */
void release_bitmap_object(struct bitmap_object *obj)
{
    if (!obj || !obj->data)
        return;
    struct bitmap *bmp = (struct bitmap *)obj->data;
    release_bitmap(&bmp);
    obj->data = NULL;
}

/* Blit a bitmap object to video memory via display/blit.c and present milestone frames. */
void blit_bitmap_to_video(uint16_t x, uint16_t y, struct bitmap_object *obj)
{
    if (!obj || !obj->data)
        return;
    blit_bitmap_to_screen((const struct bitmap *)obj->data, (int16_t)x, (int16_t)y);
    dev_video_present();
    if (((const struct bitmap *)obj->data)->height == DEV_SCREEN_HEIGHT) {
        if (!g_dev.dumped_title) {
            g_dev.dumped_title = true;
            dev_on_milestone("title");
        } else {
            dev_on_milestone("title_art");
        }
    }
}

/* Update one palette register via display/video.c. */
void stage_and_dispatch_palette_register(uint8_t index, uint8_t color)
{
    update_palette_register(index, color);
}

/* Load an 8x8 symbol set via display/tiles.c. */
void load_8x8_symbol_set(uint8_t slot, uint8_t index)
{
    load_symbol_set(slot, index);
}

/* Load a picture pair slot via display/tiles.c. */
void load_picture_pair_into_slot(const char *name, uint8_t slot, uint8_t kind)
{
    load_picture_pair(name, slot, kind);
}

/* Store four exploration view parameters via display/map.c. */
void store_four_view_parameters(uint8_t a, uint8_t b, uint8_t c, uint8_t d)
{
    fprintf(stderr, "entering store_four_view_parameters(%u,%u,%u,%u) -> run_gameplay_loop (map=%u x=%d y=%d facing=%u)\n",
            a, b, c, d,
            (unsigned)game_state_ptr->encounter.area.map_number,
            (int)game_state_ptr->party.x,
            (int)game_state_ptr->party.y,
            (unsigned)game_state_ptr->party.facing);
    store_view_parameters(a, b, c, d);
}

/* Display-layer menu adapter: invokes display/menus.c:run_key_menu for party/roster.c. */
char party_run_key_menu_bridge(const char *prompt, uint8_t other_color, uint8_t selected_color,
                               uint8_t prompt_color, bool allow_enter, bool anim_flag,
                               bool *out_extended)
{
    if (!g_dev.dumped_menu) {
        g_dev.dumped_menu = true;
        dev_on_milestone("menu");
    }
    return (char)run_key_menu(prompt, main_party_menu_options, other_color,
                              selected_color, prompt_color, allow_enter ? 1 : 0,
                              0, anim_flag ? 1 : 0, out_extended);
}

/* Platform edit_bottom_row_text (3-arg) adapter calling display/prompts.c (5-arg). */
void platform_edit_bottom_row_text_bridge(char *out, uint8_t max_len, uint8_t attr)
{
    edit_bottom_row_text(out, (size_t)max_len + 1u, "", attr, max_len);
}

/* Dispatch the main party menu in party/roster.c using the active game state. */
void dispatch_main_party_menu_adapter(void)
{
    fprintf(stderr, "entering dispatch_main_party_menu (ticks=%u)\n", (unsigned)g_dev.virtual_ticks);
    clear_video_screen();
    /* Ensure the menu prompt frame is captured after refresh_main_party_screen draws it. */
    dispatch_main_party_menu(game_state_ptr);
}


/* Wire platform startup hooks directly to spells/casting.c and spells/dispatch.c. */
void install_spell_procedure_pointers(void)
{
    install_spell_handlers();
}

void install_effect_dispatch_pointers(void)
{
    install_effect_handlers();
}

/* Title animation step (presents title screen before waiting for key). */
void draw_title_animation_step(uint8_t step)
{
    (void)step;
    dev_video_present();
}
