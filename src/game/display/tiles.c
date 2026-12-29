#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum {
    HIGH_TILE_BIT = 0x80,
    TILE_INDEX_MASK = 0x7F,
    TILE_BAND_COUNT = 5,
    MAX_VALID_TILE = 286,
    SIGN_BIT_THRESHOLD = 0x8000,
    MIRROR_SELECTOR_MIN = 4
};

/* Load a block of 24x24 picture tiles into the main tile set at the given start index. */
void load_tile_set_block(const char *entry_name, uint8_t start_index)
{
    char name_buf[MAX_TEXT_LEN + 1];
    struct bitmap *temp = NULL;

    copy_bounded_string(name_buf, sizeof(name_buf), entry_name ? entry_name : "");

    if (start_index > TILE_INDEX_MASK) {
        restore_video_mode();
        report_console_line("");
        quit_game();
        return;
    }

    load_bitmap_from_archive(&temp, 0, 1, 0, name_buf);
    if (temp && tile_set_primary) {
        uint16_t src_bytes = (uint16_t)(temp->frame_count * temp->frame_bytes);
        uint16_t dst_offset = (uint16_t)(start_index * temp->frame_bytes);
        memcpy(&tile_set_primary->pixels[dst_offset], temp->pixels, src_bytes);
    }

    release_bitmap(&temp);
    poll_system_events();
}

/* Composite one 24x24 tile from the primary or secondary set (selected by bit 7) into the offscreen buffer. */
void draw_offscreen_tile(uint8_t tile_id, int8_t row_group, int8_t col_inset)
{
    bool use_secondary = (tile_id > TILE_INDEX_MASK);
    uint8_t index = use_secondary ? (uint8_t)(tile_id & TILE_INDEX_MASK) : tile_id;
    const struct bitmap *set = use_secondary ? tile_set_secondary : tile_set_primary;

    compose_bitmap_tile(offscreen_bitmap, set, 0, index, (int16_t)col_inset, (int16_t)row_group);
}

/* Release both bitmaps stored in a picture-pair table slot, if allocated. */
void release_picture_pair(uint8_t slot)
{
    if (picture_pair_table[slot].primary)
        release_bitmap(&picture_pair_table[slot].primary);
    if (picture_pair_table[slot].secondary)
        release_bitmap(&picture_pair_table[slot].secondary);
}

/* Remap both halves of a picture pair slot with the given palette mapping tables. */
static void remap_picture_pair_slot(uint8_t slot, const uint8_t from_map[16], const uint8_t to_map[16])
{
    remap_bitmap_colors(picture_pair_table[slot].primary, from_map, to_map, 0, false);
    remap_bitmap_colors(picture_pair_table[slot].secondary, from_map, to_map, 0, false);
}

/* Load a primary/secondary picture pair into slot, choosing archive naming and color remaps by prefix. */
void load_picture_pair(const char *name, uint8_t slot, uint8_t base_id)
{
    char full_name[MAX_TEXT_LEN + 1];
    char prefix[8];
    char suffix[8];
    char entry[MAX_TEXT_LEN + 16];

    copy_bounded_string(full_name, sizeof(full_name), name ? name : "");
    copy_substring(full_name, 1, 5, prefix, sizeof(prefix));

    bool is_special_pair = strings_equal(prefix, game_text(TEXT_PIC_PREFIX_A)) ||
                           strings_equal(prefix, game_text(TEXT_PIC_PREFIX_B));
    if (is_special_pair) {
        if (full_name[0] != '\0' && uppercase_char(full_name[strlen(full_name) - 1]) == 'T')
            base_id = (uint8_t)(base_id + 64u);
        if (full_name[0] != '\0')
            full_name[strlen(full_name) - 1] = '\0';
        suffix[0] = '\0';

        snprintf(entry, sizeof(entry), "%s%s", full_name, suffix);
        load_bitmap_from_archive(&picture_pair_table[slot].primary, 0, 1, base_id, entry);
        load_bitmap_from_archive(&picture_pair_table[slot].secondary, 0, 1,
                                 (uint8_t)(base_id + HIGH_TILE_BIT), entry);
        poll_system_events();
        return;
    }

    if (strings_equal(full_name, game_text(TEXT_PIC_NAME_C)) || strings_equal(full_name, game_text(TEXT_PIC_NAME_D))) {
        snprintf(entry, sizeof(entry), "%s", full_name);
        load_bitmap_from_archive(&picture_pair_table[slot].primary, 0, 1, base_id, entry);
        load_bitmap_from_archive(&picture_pair_table[slot].secondary, 0, 1,
                                 (uint8_t)(base_id + HIGH_TILE_BIT), entry);
        if (strings_equal(full_name, game_text(TEXT_PIC_NAME_D)))
            remap_picture_pair_slot(slot, area_display_data.picture_remap_from, area_display_data.picture_remap_to_alt);
        poll_system_events();
        return;
    }

    snprintf(suffix, sizeof(suffix), "%u", (unsigned)game_state_ptr->resource_file);
    snprintf(entry, sizeof(entry), "%s%s", full_name, suffix);
    load_bitmap_from_archive(&picture_pair_table[slot].primary, 0, 1, base_id, entry);
    remap_bitmap_colors(picture_pair_table[slot].primary,
                        area_display_data.picture_remap_from, area_display_data.picture_remap_to_std, 0, false);

    load_bitmap_from_archive(&picture_pair_table[slot].secondary, 0, 1,
                             (uint8_t)(base_id + HIGH_TILE_BIT), entry);
    remap_bitmap_colors(picture_pair_table[slot].secondary,
                        area_display_data.picture_remap_from, area_display_data.picture_remap_to_std, 0, false);
    poll_system_events();
}

/* Draw one bitmap from a picture-pair entry, mirroring it horizontally when facing selector > 3. */
void draw_picture_pair_bitmap(uint8_t slot, uint8_t half, uint8_t facing_selector,
                              int8_t row_unit, int8_t col_unit)
{
    struct bitmap *src = (half == 0) ? picture_pair_table[slot].primary
                                     : picture_pair_table[slot].secondary;
    if (!src)
        return;

    struct bitmap *temp = NULL;
    create_bitmap(&temp, src->height, src->width_units, 1, 1);
    if (!temp)
        return;

    if (facing_selector > 3) {
        mirror_bitmap(src, temp);
    } else {
        memcpy(temp->pixels, src->pixels, src->frame_bytes);
        if (src->mask && temp->mask) {
            uint16_t mask_bytes = (display_layout_mode == LAYOUT_FOUR_BYTE_GROUPS)
                                ? (uint16_t)(src->frame_bytes >> 2)
                                : src->frame_bytes;
            memcpy(temp->mask, src->mask, mask_bytes);
        }
    }

    composite_sprite(offscreen_bitmap, temp, 1, 0, (int16_t)col_unit * 3, (int16_t)row_unit * 3);
    release_bitmap(&temp);
}

/* Load an 8x8 symbol tile set archive block into the specified slot (0..4). */
void load_symbol_set(uint8_t slot, uint8_t disk_id)
{
    if (slot >= TILE_BAND_COUNT)
        return;

    char name[MAX_TEXT_LEN + 1];
    snprintf(name, sizeof(name), "%s%u", game_text(TEXT_SYMBOL_SET_PREFIX), (unsigned)game_state_ptr->resource_file);
    load_bitmap_from_archive(&symbol_tile_sets[slot], 13, 1, disk_id, name);

    if (!symbol_tile_sets[slot]) {
        char error[MAX_TEXT_LEN + 1];
        restore_video_mode();
        snprintf(error, sizeof(error), "%s%u%s%u",
                 game_text(TEXT_SYMBOL_LOAD_ERROR), (unsigned)game_state_ptr->resource_file,
                 game_text(TEXT_SYMBOL_DISK_PREFIX), (unsigned)disk_id);
        report_console_line(error);
        (void)read_key();
        restore_video_mode();
        quit_game();
        return;
    }

    poll_system_events();
}

/* Select which symbol tile set owns tile_id, reporting an error for invalid ids. */
static bool select_symbol_band(uint16_t tile_id, uint8_t *band)
{
    if (tile_id >= 1 && tile_id <= 45)
        *band = 0;
    else if (tile_id >= 46 && tile_id <= 115)
        *band = 1;
    else if (tile_id >= 116 && tile_id <= 185)
        *band = 2;
    else if (tile_id >= 186 && tile_id <= 255)
        *band = 3;
    else if (tile_id >= 256 && tile_id <= MAX_VALID_TILE)
        *band = 4;
    else if (tile_id == 0 || tile_id < SIGN_BIT_THRESHOLD) {
        restore_video_mode();
        report_console_line(game_text(TEXT_INVALID_TILE_ERROR));
        (void)read_key();
        quit_game();
        return false;
    }
    return true;
}

/* Draw one symbol tile directly onto the offscreen buffer or via the temporary blit bitmap. */
void draw_symbol_tile(uint8_t col, uint8_t row, uint16_t tile_id,
                      uint8_t direct, uint8_t mask_flags)
{
    uint8_t band = 0;
    if (!select_symbol_band(tile_id, &band))
        return;

    struct bitmap *set = symbol_tile_sets[band];
    if (!set)
        return;

    uint16_t item = (uint16_t)(tile_id - symbol_band_bases[band]);

    if (direct) {
        compose_bitmap_tile(offscreen_bitmap, set, mask_flags, (uint8_t)item,
                            (int8_t)row, (int8_t)col);
        return;
    }

    uint16_t src_off = (uint16_t)(item * set->frame_bytes);
    memcpy(symbol_blit_scratch->pixels, &set->pixels[src_off], set->frame_bytes);
    blit_bitmap_to_screen(symbol_blit_scratch, (int8_t)col, (int8_t)row);
}
