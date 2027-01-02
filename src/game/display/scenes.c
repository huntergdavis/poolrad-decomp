#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum {
    COLOR_NORMAL = 10,
    COLOR_INFO = 11,
    COLOR_HIGHLIGHT = 14,
    BITMAP_CACHE_SLOTS = 8,
    MAX_SPECIAL_PICTURE_SLOTS = 4,
    MIN_FREE_BYTES_FOR_BITMAP = 0x0F3C,
    FINAL_SCENE_MODE = 7,
    CREDITS_WAIT_SECONDS = 10,
    BITMAP_NIBBLE_TABLE_BYTES = 8
};

/* Draw the title credits boxes and all credit lines, then wait ten seconds or for a key. */
void draw_title_credits(void)
{
    static const struct {
        uint8_t col;
        uint8_t row;
        uint8_t color;
        enum text_id text;
    } items[] = {
        { 5, 1, 10, TEXT_CREDIT_01 }, { 26, 1, 14, TEXT_CREDIT_02 },
        { 15, 2, 10, TEXT_CREDIT_03 }, { 2, 3, 10, TEXT_CREDIT_04 },
        { 1, 5, 10, TEXT_CREDIT_05 }, { 18, 5, 14, TEXT_CREDIT_06 },
        { 14, 6, 11, TEXT_CREDIT_07 }, { 2, 7, 14, TEXT_CREDIT_08 },
        { 20, 7, 14, TEXT_CREDIT_09 }, { 2, 8, 11, TEXT_CREDIT_10 },
        { 20, 8, 14, TEXT_CREDIT_08 }, { 2, 9, 11, TEXT_CREDIT_11 },
        { 20, 9, 11, TEXT_CREDIT_12 }, { 2, 10, 11, TEXT_CREDIT_13 },
        { 20, 10, 11, TEXT_CREDIT_11 }, { 2, 11, 11, TEXT_CREDIT_14 },
        { 2, 13, 14, TEXT_CREDIT_15 }, { 20, 13, 14, TEXT_CREDIT_16 },
        { 2, 14, 11, TEXT_CREDIT_17 }, { 20, 14, 11, TEXT_CREDIT_18 },
        { 2, 15, 11, TEXT_CREDIT_19 }, { 20, 15, 11, TEXT_CREDIT_13 },
        { 2, 16, 11, TEXT_CREDIT_20 }, { 20, 16, 11, TEXT_CREDIT_21 },
        { 2, 17, 11, TEXT_CREDIT_22 }, { 20, 17, 11, TEXT_CREDIT_23 },
        { 2, 19, 14, TEXT_CREDIT_24 }, { 20, 19, 14, TEXT_CREDIT_25 },
        { 2, 20, 11, TEXT_CREDIT_21 }, { 20, 20, 11, TEXT_CREDIT_26 },
        { 2, 22, 14, TEXT_CREDIT_27 }, { 11, 22, 11, TEXT_CREDIT_28 },
        { 2, 23, 11, TEXT_CREDIT_29 }
    };

    draw_frame_with_caption(1, 1, 38, 3, 0, 0, "");
    draw_frame_with_caption(1, 5, 38, 23, 0, 0, "");

    for (size_t i = 0; i < sizeof(items) / sizeof(items[0]); i++)
        print_text_at(items[i].col, items[i].row, items[i].color, game_text(items[i].text));

    wait_for_key_or_timeout(CREDITS_WAIT_SECONDS);
}

/* Sweep a timed picture-frame sequence across loaded frames for the given number of rounds. */
void play_timed_picture_frame_sweep(uint16_t x, uint16_t y, uint8_t frame_id, uint8_t rounds_target)
{
    struct picture_set set;
    uint8_t rounds_done = 0;
    uint8_t current_frame = 1;
    uint32_t last_tick = get_tick_count();

    memset(&set, 0, sizeof(set));
    load_picture_bitmap_set(game_text(TEXT_FINAL_SWEEP_NAME), 2, frame_id, &set);

    composite_sprite(offscreen_bitmap, set.slots[0], 0, 0, (int16_t)(y - 1u), (int16_t)(x - 1u));
    flush_dirty_spans();

    while (rounds_done != rounds_target) {
        draw_bitmap(set.slots[current_frame - 1u], (int16_t)x, (int16_t)y, 1);
        uint32_t now = get_tick_count();
        uint32_t step_delay = (uint32_t)game_speed_setting + 3u;

        if ((int32_t)(now - last_tick) > (int32_t)step_delay) {
            current_frame++;
            if (current_frame > set.count) {
                current_frame = 1;
                rounds_done++;
            }
            last_tick = now;
        }
    }

    release_bitmap_set_and_reset_state(&set);
}

/* Load a named final-scene bitmap into the temporary slot and composite it at (x, y). */
static void load_and_show_final_bitmap(const char *suffix, uint8_t id, uint16_t x, uint16_t y)
{
    char name[MAX_TEXT_LEN + 1];
    copy_bounded_string(name, sizeof(name), game_text(TEXT_FINAL_PIC_PREFIX));
    append_bounded_string(name, sizeof(name), suffix);

    load_bitmap_from_archive(&final_scene_bitmap, 0, 0, id, name);
    composite_sprite(offscreen_bitmap, final_scene_bitmap, 0, 0, (int16_t)y, (int16_t)x);
}

/* Run the game-speed-scaled frame sweep pause helper. */
static void pause_final_scene(uint16_t x, uint16_t y, uint8_t frame_id)
{
    uint16_t base = (uint16_t)(10u - game_speed_setting);
    uint8_t rounds = (uint8_t)((base * 5u) / 2u);
    play_timed_picture_frame_sweep(x, y, frame_id, rounds);
}

/* Run the final ending sequence of text panels, bitmaps, and timed sweeps. */
void run_final_scene_sequence(void)
{
    char suffix[16];
    uint8_t saved_mode = game_state_ptr->mode;

    format_decimal(game_state_ptr->resource_file, false, suffix, sizeof(suffix));
    game_state_ptr->mode = FINAL_SCENE_MODE;
    final_scene_bitmap = NULL;

    clear_display_rectangle(1, 17, 38, 22, CLEAR_LAYER_WINDOW);
    print_text_at(1, 17, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_1A));
    print_text_at(1, 18, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_1B));
    print_text_at(1, 19, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_1C));
    redraw_screen_for_game_mode();

    load_and_show_final_bitmap(suffix, 1, 0, 0);
    pause_final_scene(3, 5, 2);
    load_and_show_final_bitmap(suffix, 3, 0, 0);

    uint16_t stage = game_state_ptr->encounter.variables.unknown_e[0];
    if (stage > 1)
        load_and_show_final_bitmap(suffix, 4, 0, 11);
    if (stage > 2)
        load_and_show_final_bitmap(suffix, 5, 13, 9);
    if (stage > 3)
        load_and_show_final_bitmap(suffix, 6, 0, 9);

    clear_display_rectangle(1, 17, 38, 22, CLEAR_LAYER_WINDOW);
    print_text_at(1, 17, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_2A));
    print_text_at(1, 18, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_2B));
    print_text_at(1, 19, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_2C));
    print_text_at(1, 20, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_2D));
    print_text_at(1, 21, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_2E));
    print_text_at(1, 22, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_2F));
    pause_final_scene(3, 1, 7);

    clear_display_rectangle(1, 17, 38, 22, CLEAR_LAYER_WINDOW);
    print_text_at(1, 17, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_3A));
    print_text_at(1, 18, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_3B));
    print_text_at(1, 19, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_3C));
    print_text_at(1, 20, COLOR_NORMAL, game_text(TEXT_FINAL_TEXT_3D));

    play_timed_picture_frame_sweep(3, 1, 8, 1);
    display_pause();
    display_pause();
    display_pause();

    game_state_ptr->mode = saved_mode;
    redraw_screen_for_game_mode();
}

/* Remap one position-table bitmap entry using the high bit to select the alternate bitmap. */
static void remap_position_entry(uint8_t entry, const uint8_t *target_map, uint8_t flag)
{
    bool high = entry > 0x7F;
    uint8_t index = high ? (uint8_t)(entry & 0x7Fu) : entry;
    struct bitmap *target = high ? tile_set_secondary : tile_set_primary;

    remap_bitmap_colors(target, area_display_data.anim_source_color_map, target_map, index, flag != 0);
}

/* Animate the position-table bitmap color-remap sequence, optionally flushing each step. */
void render_position_table_animation(uint8_t animate)
{
    if (animate) {
        draw_five_by_five_map_window(17, 15);
        flush_dirty_spans();

        for (uint8_t step = 0; step <= 8; step++) {
            for (uint8_t i = 0; i <= 10; i++)
                remap_position_entry(area_display_data.anim_table_a[i], area_display_data.anim_map_a, 1);
            for (uint8_t i = 0; i <= 17; i++)
                remap_position_entry(area_display_data.anim_table_b[i], area_display_data.anim_map_b, 1);

            draw_five_by_five_map_window(area_display_data.anim_frame_x[step], area_display_data.anim_frame_y[step]);
            flush_dirty_spans();
        }
    }

    for (uint8_t i = 0; i <= 10; i++)
        remap_position_entry(area_display_data.anim_table_a[i], area_display_data.anim_map_a, 0);
    for (uint8_t i = 0; i <= 17; i++)
        remap_position_entry(area_display_data.anim_table_b[i], area_display_data.anim_map_b, 0);

    if (animate) {
        draw_five_by_five_map_window(23, 25);
        flush_dirty_spans();
        display_pause();
        display_pause();
    }
}

/* Release every loaded bitmap in a picture set and reset the picture-set cache state. */
void release_bitmap_set_and_reset_state(struct picture_set *set)
{
    uint8_t count = set->count;

    for (uint8_t i = 0; i < count; i++)
        release_bitmap(&set->slots[i]);

    memset(set, 0, sizeof(*set));
    cached_picture_name[0] = '\0';
    cached_picture_kind = 0xFF;
}

/* Load a named picture bitmap set from the archive, optionally XOR-decoding subsequent frames. */
void load_picture_bitmap_set(const char *name, uint8_t kind, uint8_t flags,
                             struct picture_set *set)
{
    char short_name[9];
    uint8_t *raw_data = NULL;
    uint16_t raw_size = 0;
    uint8_t *xor_ref = NULL;
    uint16_t xor_size = 0;

    copy_bounded_string(short_name, sizeof(short_name), name ? name : "");
    if (strings_equal(short_name, cached_picture_name) && kind == cached_picture_kind)
        return;

    release_bitmap_set_and_reset_state(set);
    copy_bounded_string(cached_picture_name, sizeof(cached_picture_name), short_name);
    cached_picture_kind = kind;

    bool xor_frames = strings_equal(short_name, game_text(TEXT_PIC_XOR_NAME_A)) ||
                      strings_equal(short_name, game_text(TEXT_PIC_XOR_NAME_B));

    char stem[sizeof short_name + 3], disk[4];
    copy_bounded_string(stem, sizeof stem, short_name);
    format_decimal(game_state_ptr->resource_file, false, disk, sizeof disk);
    append_bounded_string(stem, sizeof stem, disk);
    if (!load_archive_entry(stem, game_text(TEXT_BITMAP_ARCHIVE_SUFFIX), kind,
                            &raw_data, &raw_size) || raw_size == 0)
        return;

    uint16_t pos = 0;
    uint8_t count = raw_data[pos++];
    if (strings_equal(short_name, game_text(TEXT_PIC_XOR_NAME_A)) && kind == 1 &&
        count > MAX_SPECIAL_PICTURE_SLOTS) {
        count = MAX_SPECIAL_PICTURE_SLOTS;
    }

    if (count > sizeof set->slots / sizeof set->slots[0]) {
        free_bytes(raw_data,raw_size);
        return;
    }
    set->frame = count ? 1 : 0;
    uint8_t loaded = 0;

    for (uint8_t i = 0; i < count; i++) {
        uint16_t height = 0;
        uint16_t width = 0;

        if ((size_t)pos + 21 > raw_size) break;
        set->delay[i]=(uint32_t)raw_data[pos] | (uint32_t)raw_data[pos+1]<<8 |
                      (uint32_t)raw_data[pos+2]<<16 | (uint32_t)raw_data[pos+3]<<24;
        pos = (uint16_t)(pos + 4u);
        memcpy(&height, raw_data + pos, sizeof(height));
        pos = (uint16_t)(pos + 2u);
        memcpy(&width, raw_data + pos, sizeof(width));
        pos = (uint16_t)(pos + 2u);

        if (available_heap_bytes() < MIN_FREE_BYTES_FOR_BITMAP)
            break;
        create_bitmap(&set->slots[i], height, width, 1, flags);
        struct bitmap *bmp = set->slots[i];
        if (!bmp) break;

        memcpy(&bmp->anchor_x, raw_data + pos, sizeof(bmp->anchor_x));
        pos = (uint16_t)(pos + 2u);
        memcpy(&bmp->anchor_y, raw_data + pos, sizeof(bmp->anchor_y));
        pos = (uint16_t)(pos + 3u);
        memcpy(bmp->header, raw_data + pos, BITMAP_NIBBLE_TABLE_BYTES);
        pos = (uint16_t)(pos + BITMAP_NIBBLE_TABLE_BYTES);

        uint16_t data_len = (display_layout_mode == LAYOUT_TWO_BYTE_UNITS)
                            ? (uint16_t)(bmp->frame_bytes * 2u)
                            : bmp->frame_bytes;

        if ((size_t)pos + data_len > raw_size || (xor_frames && i && data_len > xor_size)) {
            release_bitmap(&set->slots[i]);
            break;
        }
        loaded++;
        if (xor_frames) {
            if (i == 0) {
                xor_size = data_len;
                xor_ref = allocate_bytes(xor_size);
                if (!xor_ref) { release_bitmap(&set->slots[i]); loaded--; break; }
                memcpy(xor_ref, raw_data + pos, xor_size);
            } else {
                for (uint16_t k = 0; k < data_len; k++)
                    raw_data[pos + k] ^= xor_ref[k];
            }
        }

        decode_bitmap_data(bmp, 0, raw_data, pos);

        if ((flags & 1u) != 0 && display_layout_mode != LAYOUT_TWO_BYTE_UNITS)
            remap_bitmap_colors(bmp, area_display_data.picture_remap_src, area_display_data.picture_remap_dst, 0, false);

        pos = (uint16_t)(pos + data_len);
    }

    set->count = loaded;
    if (!loaded) set->frame=0;
    if (xor_frames && xor_ref != NULL)
        free_bytes(xor_ref, xor_size);
    free_bytes(raw_data, raw_size);
    finalize_picture_load();
}
