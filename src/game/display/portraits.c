#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum {
    PATCH_WIDTH = 12,
    PATCH_HEIGHT = 24,
    PATCH_CELL_STEP = 3,
    PORTRAIT_SLOT_A_X = 28,
    PORTRAIT_SLOT_Y = 1,
    PORTRAIT_SLOT_W = 38,
    PORTRAIT_SLOT_H = 11,
    ICON_COLOR_COUNT = 6,
    INVALID_CACHE_ID = 0xFF
};

/* Draw the 12x24 character portrait patch and tile overlay pair at (col, row), then flush. */
void draw_portrait_patch(uint8_t col, uint8_t row)
{
    int16_t x = (int16_t)(col * PATCH_CELL_STEP);
    int16_t y = (int16_t)(row * PATCH_HEIGHT);

    if (display_layout_mode == LAYOUT_TWO_BYTE_UNITS) {
        draw_clipped_pattern(offscreen_bitmap, view_band_pattern, 3, PATCH_HEIGHT, PATCH_WIDTH, y, x);
    } else {
        draw_clipped_pattern(offscreen_bitmap, view_band_pattern, 0, PATCH_HEIGHT, PATCH_WIDTH, y, x);
        draw_picture_pair_bitmap(25, 0, 0, (int8_t)col, (int8_t)row);
        draw_picture_pair_bitmap(25, 1, 0, (int8_t)(col + 3), (int8_t)row);
    }

    draw_picture_pair_bitmap(12, 0, 0, (int8_t)col, (int8_t)row);
    draw_picture_pair_bitmap(12, 1, 0, (int8_t)(col + 3), (int8_t)row);
    flush_dirty_spans();
}

/* Fill the identity and active-member icon color remap tables (slots 1..6). */
static void build_member_icon_color_maps(const struct character *member,
                                         uint8_t from_map[PALETTE_MAP_SIZE],
                                         uint8_t to_map[PALETTE_MAP_SIZE])
{
    for (uint8_t i = 0; i < PALETTE_MAP_SIZE; i++) {
        from_map[i] = i;
        to_map[i] = i;
    }

    for (uint8_t i = 1; i <= ICON_COLOR_COUNT; i++) {
        uint8_t packed = member->unknown_h[i];
        uint8_t dst_slot = icon_color_remap_slots[i];
        to_map[dst_slot] = (uint8_t)(packed & 0x0Fu);
        to_map[dst_slot + 8] = (uint8_t)(packed >> 4);
    }
}

/* Copy a picture-pair entry's pixel and mask planes into another slot, optionally recoloring it. */
void copy_picture_pair_planes(uint8_t src_slot, uint8_t dst_slot, bool recolor_from_active)
{
    struct bitmap *src_a = picture_pair_table[src_slot].primary;
    struct bitmap *dst_a = picture_pair_table[dst_slot].primary;
    struct bitmap *src_b = picture_pair_table[src_slot].secondary;
    struct bitmap *dst_b = picture_pair_table[dst_slot].secondary;
    if (!src_a || !dst_a || !src_b || !dst_b)
        return;

    uint16_t mask_bytes = (display_layout_mode == LAYOUT_FOUR_BYTE_GROUPS)
                        ? (uint16_t)(src_a->frame_bytes >> 2)
                        : src_a->frame_bytes;

    memcpy(dst_a->pixels, src_a->pixels, src_a->frame_bytes);
    memcpy(dst_b->pixels, src_b->pixels, src_b->frame_bytes);
    if (src_a->mask && dst_a->mask)
        memcpy(dst_a->mask, src_a->mask, mask_bytes);
    if (src_b->mask && dst_b->mask)
        memcpy(dst_b->mask, src_b->mask, mask_bytes);

    if (!recolor_from_active)
        return;

    uint8_t from_map[PALETTE_MAP_SIZE];
    uint8_t to_map[PALETTE_MAP_SIZE];
    build_member_icon_color_maps(game_state_ptr->party.active, from_map, to_map);
    remap_bitmap_colors(dst_a, from_map, to_map, 0, false);
    remap_bitmap_colors(dst_b, from_map, to_map, 0, false);
}

/* Merge src bitmap pixels (OR) and mask (AND) into dst according to the display layout. */
void merge_picture_bytes(struct bitmap *dst, const struct bitmap *src)
{
    if (!dst || !src)
        return;

    enum display_layout layout = (enum display_layout)display_layout_mode;
    if (layout != LAYOUT_TWO_BYTE_UNITS &&
        layout != LAYOUT_FOUR_BYTE_GROUPS &&
        layout != LAYOUT_FOUR_SEPARATE_BYTES)
        return;

    for (uint16_t i = 0; i < src->frame_bytes; i++) {
        dst->pixels[i] = (uint8_t)(dst->pixels[i] | src->pixels[i]);
        if (layout != LAYOUT_FOUR_BYTE_GROUPS && dst->mask && src->mask)
            dst->mask[i] = (uint8_t)(dst->mask[i] & src->mask[i]);
    }

    if (layout == LAYOUT_FOUR_BYTE_GROUPS && dst->mask && src->mask) {
        uint16_t mask_bytes = (uint16_t)(picture_pair_table[11].primary->frame_bytes >> 2);
        for (uint16_t i = 0; i < mask_bytes; i++)
            dst->mask[i] = (uint8_t)(dst->mask[i] & src->mask[i]);
    }
}

/* Compose the active character's head/body combat icon picture and optionally apply custom colors. */
void build_active_character_picture(bool apply_colors)
{
    char entry_name[MAX_TEXT_LEN + 1];
    struct character *member = game_state_ptr->party.active;

    save_and_set_resource_file(3);

    snprintf(entry_name, sizeof(entry_name), "%s%c",
             game_text(TEXT_ICON_HEAD_PREFIX), icon_charset_table[member->unknown_h[0]]);
    load_picture_pair(entry_name, 11, member->unknown_g[0]);

    snprintf(entry_name, sizeof(entry_name), "%s%c",
             game_text(TEXT_ICON_BODY_PREFIX), icon_charset_table[member->unknown_h[0]]);
    load_picture_pair(entry_name, member->party_slot, member->unknown_g[1]);

    merge_picture_bytes(picture_pair_table[member->party_slot].primary, picture_pair_table[11].primary);
    merge_picture_bytes(picture_pair_table[member->party_slot].secondary, picture_pair_table[11].secondary);

    if (apply_colors) {
        uint8_t from_map[PALETTE_MAP_SIZE];
        uint8_t to_map[PALETTE_MAP_SIZE];
        build_member_icon_color_maps(member, from_map, to_map);
        remap_bitmap_colors(picture_pair_table[member->party_slot].primary, from_map, to_map, 0, false);
        remap_bitmap_colors(picture_pair_table[member->party_slot].secondary, from_map, to_map, 0, false);
    }

    release_picture_pair(11);
    restore_resource_file();
    return_without_key_poll();
}

/* Prepare the active character's portrait cache entries, frame the box, and draw the portrait pair. */
void prepare_member_bitmaps_and_draw(void)
{
    const struct character *member = game_state_ptr->party.active;
    if (!member || member->portrait == 0 || member->class_portrait == 0)
        return;

    draw_frame_with_caption(PORTRAIT_SLOT_A_X, PORTRAIT_SLOT_Y,
                            PORTRAIT_SLOT_W, PORTRAIT_SLOT_H, 0, 0, "");

    uint8_t head_id = portrait_cache_id_map[member->portrait];
    uint8_t body_id = class_portrait_cache_id_map[member->class_portrait];

    refresh_portrait_cache_slots(head_id, body_id);
    draw_portrait_pair(PORTRAIT_SLOT_A_X, PORTRAIT_SLOT_Y, true);
}

/* Reload one portrait cache slot from the archive if its requested id changed and is not 0xFF. */
static void update_portrait_cache_slot(uint8_t requested_id, uint8_t *cached_id,
                                       struct bitmap **bitmap_slot, const char *prefix,
                                       uint8_t resource_num)
{
    if (requested_id == INVALID_CACHE_ID)
        return;
    if (*cached_id != INVALID_CACHE_ID && *cached_id == requested_id)
        return;

    char entry[MAX_TEXT_LEN + 1];
    snprintf(entry, sizeof(entry), "%s%u", prefix, (unsigned)resource_num);
    load_bitmap_from_archive(bitmap_slot, 0, 0, requested_id, entry);
    *cached_id = requested_id;
}

/* Refresh both cached portrait bitmaps when either requested selector changes. */
void refresh_portrait_cache_slots(uint8_t head_id, uint8_t class_id)
{
    uint8_t res = game_state_ptr->resource_file;

    update_portrait_cache_slot(head_id, &cached_portrait_head_id,
                               &cached_portrait_head_bmp, game_text(TEXT_PORTRAIT_HEAD_PREFIX), res);
    update_portrait_cache_slot(class_id, &cached_portrait_class_id,
                               &cached_portrait_class_bmp, game_text(TEXT_PORTRAIT_CLASS_PREFIX), res);
    poll_system_events();
}

/* Draw either the primary cached portrait alone or both primary and class portraits side by side. */
void draw_portrait_pair(uint8_t col, uint8_t row, bool draw_both)
{
    if (draw_both) {
        draw_bitmap_at(cached_portrait_head_bmp, col, row, false);
        draw_bitmap_at(cached_portrait_class_bmp, col, row, true);
    } else {
        draw_bitmap(cached_portrait_head_bmp, col, row, 0);
    }
}
