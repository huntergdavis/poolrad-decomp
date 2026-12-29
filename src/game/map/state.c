#include "../common/runtime.h"
#include <string.h>

/* 0068:073B and startup 0353 set all three door options at once. */
uint8_t pick_menu_enabled, knock_menu_enabled;
uint16_t step_sound_command, blocked_sound_command, sound_command_b;
uint8_t overland_tile_map[OVERLAND_MAP_HEIGHT][OVERLAND_MAP_WIDTH];
uint8_t tile_column_offset[5];
uint8_t cell_delta_index[4];
struct map_overlay_entry area_overlay_entries[10];

void reset_exploration_defaults(struct game_state *game, struct ecl_vm *vm)
{
    game->bash_menu_enabled = pick_menu_enabled = knock_menu_enabled = 1;
    vm->preserve_vars_on_init = 0;
    vm->prev_exploration_mode = game->unknown_a = 1;
    game->encounter.interrupted = 0;
}

static uint16_t ds_word(const uint8_t *p)
{
    return (uint16_t)(p[0] | (uint16_t)p[1] << 8);
}

/* START.EXE resident DS. No game resources embedded or fallback tables.
 * 0068:0818 indexes 36 rows of 44 and uses the mode byte as index 2..4.
 * 0068:0989, 0068:073B, 001C:32F8 and ECL selector 8 share DS:2628. */
struct area_display_tables area_display_data;

static void load_display_tables(const uint8_t *ds)
{
#define COPY(field, offset) memcpy(area_display_data.field, ds+(offset), sizeof area_display_data.field)
    COPY(anim_table_a,0x900); COPY(anim_table_b,0x90b);
    COPY(anim_source_color_map,0x91d); COPY(anim_map_a,0x92d); COPY(anim_map_b,0x93d);
    COPY(picture_remap_src,0xc6c); COPY(picture_remap_dst,0xc7c);
    COPY(picture_remap_from,0xcd2); COPY(picture_remap_to_std,0xce2); COPY(picture_remap_to_alt,0xcf2);
    COPY(strip_filter_chars,0xd1a); COPY(extended_hotkey_map,0x288c);
#undef COPY
    for (int i=0;i<9;i++){
        area_display_data.anim_frame_x[i]=ds[0x94d+2*i]|((uint16_t)ds[0x94e +2*i]<<8);
        area_display_data.anim_frame_y[i]=ds[0x95f+2*i]|((uint16_t)ds[0x960+2*i]<<8);
    }
}

bool poolrad_load_area_data(const uint8_t *ds, size_t available)
{
    if (!ds || available < 0x4273)
        return false;
    /* 0038:0CC3 iterates original offsets 1..4, native cells 0..3. */
    memcpy(cell_delta_index, ds + 0x290d + 1, sizeof cell_delta_index);
    /* 03B6:0000: nine one-based records, five bytes each. */
    for (unsigned i = 1; i <= 9; ++i) {
        const uint8_t *p = ds + 0xc30 + 5*i;
        area_overlay_entries[i].x = (int16_t)ds_word(p);
        area_overlay_entries[i].y = (int16_t)ds_word(p+2);
        area_overlay_entries[i].tile_id = p[4];
    }
    memcpy(overland_tile_map, ds + 0x3648, sizeof overland_tile_map);
    memcpy(tile_column_offset, ds + 0x3c76, sizeof tile_column_offset);
    blocked_sound_command = ds_word(ds + 0x2622);
    step_sound_command = ds_word(ds + 0x2628);
    sound_command_b = ds_word(ds + 0x262a);
    load_display_tables(ds);
    load_combat_tables(ds);
    load_creation_tables(ds);
    load_spell_tables(ds);
    reset_exploration_defaults(&current_game, &current_vm);
    return true;
}
