#ifndef POOLRAD_UNIFIED_TYPES_H
#define POOLRAD_UNIFIED_TYPES_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "texts.h"
#include "poolrad/model/character.h"
#include "poolrad/model/combatant.h"
#include "poolrad/model/effect.h"
#include "poolrad/model/encounter.h"
#include "poolrad/model/game_state.h"
#include "poolrad/model/grid.h"
#include "poolrad/model/item.h"
#include "poolrad/model/map.h"
#include "poolrad/model/party.h"
#define COMBAT_CANDIDATE_CAPACITY 73
#define MAP_OBJECT_CELLS 4
#define MAX_COMBAT_CANDIDATES 72
#define OVERLAND_MAP_HEIGHT 36
#define OVERLAND_MAP_WIDTH 44
#define SOUND_CHANNELS_PER_BANK 4
#define SOUND_CHANNEL_EXTRA_WORDS 5
enum dexterity_modifier_kind {
    DEX_MOD_ARMOR,
    DEX_MOD_COMBAT
};
enum strength_modifier_kind {
    STR_MOD_ATTACK,
    STR_MOD_DAMAGE
};
enum combat_slot_field {
    SLOT_FIELD_X,
    SLOT_FIELD_Y,
    SLOT_FIELD_SHAPE
};
struct combat_candidate {
    uint8_t slot;
    uint8_t distance;
    uint8_t direction;
};
struct aim_result {
    struct character *target;
    int8_t x;
    int8_t y;
    uint8_t reserved;
};
struct item_type_entry {
    uint8_t slot_code;
    uint8_t hands_required;
    uint8_t large_damage_dice;
    uint8_t large_damage_sides;
    int8_t large_damage_modifier;
    uint8_t ranged_rate;
    uint8_t armor_info;
    uint8_t unknown_a[2]; /* meaning not known yet */
    uint8_t damage_dice;
    uint8_t damage_sides;
    int8_t damage_modifier;
    uint8_t range;
    uint8_t ready_class_mask;
    uint8_t flags;
    uint8_t unknown_b; /* meaning not known yet */
};
struct tile_info {
    uint8_t movement_cost;
    uint8_t origin_height;
    uint8_t blocking_height;
    uint8_t property;
};
struct shape_offset {
    int8_t dx;
    int8_t dy;
};
struct combat_marker {
    struct character *actor;
    int8_t x;
    int8_t y;
    uint8_t saved_terrain;
};
struct line_state {
    int16_t start_x;
    int16_t start_y;
    int16_t end_x;
    int16_t end_y;
    int16_t unknown_a; /* meaning not known yet */
    int16_t dx;
    int16_t dy;
    int16_t unknown_b[3]; /* meaning not known yet */
    int16_t cur_x;
    int16_t cur_y;
    uint8_t steps;
};
struct temp_combat_node {
    uint8_t data[4]; /* meaning not known yet */
    struct temp_combat_node *next;
};
enum {
    MAX_TEXT_LEN = 255,
    BITMAP_HEADER_BYTES = 17,
    DIRTY_ROW_COUNT = 168,
    PACKED_BYTE_COUNT = 4,
    PALETTE_MAP_SIZE = 16
};
enum display_layout {
    LAYOUT_TWO_BYTE_UNITS = 0,
    LAYOUT_FOUR_BYTE_GROUPS = 1,
    LAYOUT_FOUR_SEPARATE_BYTES = 2
};
enum clear_layer {
    CLEAR_LAYER_FRAME = 0,
    CLEAR_LAYER_WINDOW = 1
};
struct bitmap {
    uint16_t height;
    uint16_t width_units;
    uint8_t frame_count;
    uint16_t frame_bytes;
    int16_t anchor_x;
    int16_t anchor_y;
    uint8_t header[BITMAP_HEADER_BYTES];
    uint8_t *pixels;
    uint8_t *mask;
};
struct picture_set {
    uint8_t count;
    uint8_t frame;
    struct bitmap *slots[8];
    uint32_t delay[8];
};
struct line_record {
    int16_t start_x;
    int16_t start_y;
    int16_t end_x;
    int16_t end_y;
    int16_t current_x;
    int16_t current_y;
    int16_t x_span;
    int16_t y_span;
    int16_t x_step;
    int16_t y_step;
    int16_t straight_inc;
    int16_t diagonal_inc;
    int16_t decision;
    uint8_t direction;
    uint16_t weighted_steps;
};
struct menu_node {
    char text[41];
    uint8_t flags;
    struct menu_node *next;
};
struct picture_pair {
    struct bitmap *primary;
    struct bitmap *secondary;
};
struct palette_command {
    uint8_t mode;
    uint8_t count;
    uint8_t value;
    uint8_t index;
};
struct map_overlay_entry {
    int16_t x;
    int16_t y;
    uint8_t tile_id;
};
enum coin_kind {
    COIN_COPPER = 0,
    COIN_SILVER = 1,
    COIN_ELECTRUM = 2,
    COIN_GOLD = 3,
    COIN_PLATINUM = 4,
    COIN_GEMS = 5,
    COIN_JEWELRY = 6,
    COIN_DENOMINATION_COUNT = 5,
    COIN_KIND_COUNT = 7
};
enum ecl_window_range {
    ECL_AREA_BASE = 18688,
    ECL_AREA_WORDS = 1024,
    ECL_VARS_BASE = 27392,
    ECL_VARS_WORDS = 1024,
    ECL_SCRATCH_BASE = 38656,
    ECL_SCRATCH_WORDS = 512,
    ECL_SCRIPT_BASE = 39168,
    ECL_SCRIPT_SIZE = 7680,
    ECL_HIGH_STORE_BASE = 49000,
    ECL_HIGH_LOAD_BASE = 49227
};
enum ecl_address_class {
    ECL_CLASS_AREA = 0,
    ECL_CLASS_VARS = 1,
    ECL_CLASS_SCRATCH = 2,
    ECL_CLASS_SCRIPT = 3,
    ECL_CLASS_SPECIAL = 4
};
enum ecl_operand_tag {
    ECL_TAG_BYTE = 0,
    ECL_TAG_ADDRESS = 1,
    ECL_TAG_WORD = 2,
    ECL_TAG_INDIRECT = 3,
    ECL_TAG_INLINE_STRING = 128,
    ECL_TAG_STRING_ADDRESS = 129
};
enum ecl_limits {
    ECL_MAX_OPERANDS = 64,
    ECL_MAX_STRING_SLOTS = 16,
    ECL_STRING_CAPACITY = 255,
    ECL_MAX_MONSTERS = 63
};
struct ecl_vm {
    struct game_state *game;

    /* Decoded operands (1-based slots 1..count). */
    uint8_t operand_tags[ECL_MAX_OPERANDS];
    uint8_t operand_low[ECL_MAX_OPERANDS];
    uint8_t operand_high[ECL_MAX_OPERANDS];
    char strings[ECL_MAX_STRING_SLOTS][ECL_STRING_CAPACITY + 1];

    /* Display, picture, and box state flags. */
    uint8_t approach_pic_a;          /* meaning not known yet */
    uint8_t approach_pic_b;          /* meaning not known yet */
    uint8_t pic_state[2];            /* meaning not known yet */
    uint8_t picture_loaded;          /* meaning not known yet */
    uint8_t picture_request_active;
    uint8_t picture_drawn;           /* meaning not known yet */
    uint8_t sprite_dirty;
    uint8_t pic_cache_dirty;         /* meaning not known yet */
    uint8_t pic_cache_slot;          /* meaning not known yet */
    uint8_t pic_pending_clear;       /* meaning not known yet */
    uint8_t exit_box_redraw_pending;
    uint8_t script_box_cleared;
    uint8_t glyph_box_active;        /* meaning not known yet */
    uint8_t message_area_cleared;
    uint8_t glyph_delay_enabled;
    uint8_t in_encounter_menu;       /* meaning not known yet */
    uint8_t text_cursor_x;
    uint8_t text_cursor_y;

    /* Monster roster and party refresh state. */
    uint8_t monster_load_since_reset;
    uint8_t loaded_monster_count;
    uint8_t monster_picture_slot;
    uint8_t force_combat_flag;       /* meaning not known yet */
    uint8_t refresh_pending;
    uint8_t refresh_char_zero;
    uint8_t refresh_party_zero;
    struct character *saved_refresh_char;

    /* Script lifecycle and area-transition flags. */
    uint8_t script_loaded;
    uint8_t reload_script;
    uint8_t files_loaded;
    uint8_t wall_loaded;
    uint8_t preserve_vars_on_init;
    uint8_t pending_map_id;
    uint8_t exploration_mode;        /* 1 = normal, 2..4 = alternate map modes */
    uint8_t prev_exploration_mode;
    uint8_t dirty_position;
    uint8_t dirty_portrait;
    uint8_t dirty_tint;              /* meaning not known yet */
    uint8_t wall_tint_a;             /* meaning not known yet */
    uint8_t wall_tint_b;             /* meaning not known yet */

    /* Auxiliary ECL pseudo-variable words. */
    uint16_t special_word_a;         /* meaning not known yet */
    uint16_t special_word_b;         /* meaning not known yet */
    uint16_t special_word_c;         /* meaning not known yet */
    uint16_t read_only_word_b1;      /* meaning not known yet */
    uint16_t read_only_word_fb;      /* meaning not known yet */
    uint16_t read_only_word_fc;      /* meaning not known yet */

    /* Script-populated treasure totals and loot item list. */
    int32_t treasure_totals[7];
    struct item *treasure_items;
};
enum {
    DOOR_STATE_MASK = 3,
    SPELL_KNOCK = 31
};
struct map_object {
    const struct character *key;
    struct map_object *next;
    uint8_t saved_terrain[MAP_OBJECT_CELLS];
    uint8_t cell_used[MAP_OBJECT_CELLS];
    int8_t x;
    int8_t y;
    uint8_t type;
};
struct spell_descriptor {
    uint8_t school;          /* 0 = cleric */
    uint8_t level;
};
struct main_menu_entry {
    char label[41];
    uint8_t enabled;
};
struct age_range {
    uint16_t base;
    uint8_t dice_count;
    uint8_t die_sides;
};
struct binary_file {
    void *handle;
};
struct text_file {
    void *handle;
};
struct bitmap_object {
    void *data;
    uint16_t width;
    uint16_t height;
    uint8_t flags;
    uint8_t mode;
};
struct video_regs {
    uint8_t al;
    uint8_t ah;
    uint8_t bl;
    uint8_t bh;
    uint16_t cx;
    uint8_t dl;
    uint8_t dh;
};
typedef void (*interrupt_handler)(void);
struct codeword_entry {
    char answer[16];
    uint8_t page_digit_1;
    uint8_t page_digit_2;
    uint8_t line_digit_1;
    uint8_t line_digit_2;   /* 255 means only a single line digit is shown. */
    char word_label[16];
};
struct sound_channel {
    uint16_t ticks;
    uint16_t stream_pos;
    uint16_t pitch_base;
    uint16_t pitch_step;
    uint16_t output_pitch;
    uint16_t volume;
    uint16_t volume_step;
    uint16_t tick_multiplier;
    uint16_t unknown_10;            /* meaning not known yet */
    uint16_t index_bias;
    uint16_t second_ticks;
    uint16_t envelope_table;
    uint16_t envelope_pos;
    uint16_t envelope_countdown;
    uint16_t mod_table;
    uint16_t mod_pos;
    uint16_t mod_step;
    uint16_t mod_depth;
    uint16_t mod_limit;
    uint16_t extra[SOUND_CHANNEL_EXTRA_WORDS]; /* meaning not known yet */
};
struct sound_driver_state {
    uint8_t chain_divider;
    bool busy;
    uint8_t channels_left;
    uint16_t watchdog_countdown;
    uint16_t active_song;
    uint8_t channel_enabled[SOUND_CHANNELS_PER_BANK];
    uint8_t gate_enabled;
    uint16_t return_stream_pos;
    uint16_t speaker_selected_index;
    struct sound_channel speaker_channels[SOUND_CHANNELS_PER_BANK];
    struct sound_channel psg_channels[SOUND_CHANNELS_PER_BANK];
    interrupt_handler saved_timer_vector;
};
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
struct saving_throw_state {
    uint8_t saving_throw_roll;
    int8_t modified_check_roll;
};
struct spell_row {
    uint8_t school;                   /* 0 = cleric, 1 = magic-user, 2 = fixed level 12 */
    uint8_t group;                    /* Heading group index in spell choice lists */
    uint8_t base_range_tiles;
    uint8_t range_per_level_tiles;
    uint8_t duration_base;
    uint8_t duration_per_level;
    uint8_t target_mode;
    uint8_t camp_target_mode;
    uint8_t save_flag;
    uint8_t save_category;
    uint8_t effect_id;
    uint8_t usable_in_combat;
    uint8_t casting_time;
    uint8_t target_level_limit, target_filter, target_radius;
    uint8_t level;                    /* 1-based spell level for capacity checks */
};
struct line_trace {
    int16_t start_x;
    int16_t start_y;
    int16_t end_x;
    int16_t end_y;
    int8_t cur_x;
    int8_t cur_y;
    uint8_t steps_taken;
    uint8_t distance;
    uint8_t scratch[16];              /* meaning not known yet */
};
struct cloud_node {
    struct character *owner;
    struct cloud_node *next;
    uint8_t saved_tile[4];
    uint8_t active[4];
    uint8_t origin_x;
    uint8_t origin_y;
    uint8_t owner_index;
};
struct terrain_overlay {
    uint8_t x;
    uint8_t y;
    uint8_t saved_tile;
};
struct spell_info {
    uint8_t school;          /* 0 = cleric, 1 = magic-user */
    uint8_t level;           /* 1..3 for memorizable spells */
    uint8_t base_range;
    uint8_t range_per_level;
    uint8_t target_mode;
    uint8_t ends_turn;       /* nonzero triggers target reset after casting in combat */
};
typedef void (*effect_handler_fn)(uint8_t mode, struct effect *node,
                                  struct character *target, uint8_t effect_id);
enum effect_removal_set {
    EFFECT_REMOVE_SET_SIXTEEN = 0,
    EFFECT_REMOVE_SET_TWO = 1
};
enum name_match_table {
    NAME_TABLE_FOUR = 0,
    NAME_TABLE_EIGHT = 1
};
enum linked_dice_damage {
    LINKED_DAMAGE_FLAG_09 = 0,
    LINKED_DAMAGE_FLAG_10 = 1
};
enum notice_spell_kind {
    NOTICE_DETECTION = 0,
    NOTICE_PROTECTION,
    NOTICE_RESIST_COLD,
    NOTICE_SHIELD,
    NOTICE_RESIST_FIRE,
    NOTICE_SILENCE,
    NOTICE_INVISIBILITY,
    NOTICE_KNOCK,
    NOTICE_RAY_OF_ENFEEBLEMENT,
    NOTICE_CAUSE_BLINDNESS,
    NOTICE_BESTOW_CURSE,
    NOTICE_BLINK,
    NOTICE_PARALYSIS,
    NOTICE_INVISIBILITY_ALT,
    NOTICE_READING
};
enum paralysis_roll_kind {
    PARALYSIS_ROLL_2D8 = 0,
    PARALYSIS_ROLL_1D9_PLUS_10
};
enum resistance_threshold_kind {
    RESISTANCE_THRESHOLD_50 = 0,
    RESISTANCE_THRESHOLD_15
};
enum resistance_percent_kind {
    RESISTANCE_PERCENT_90 = 0,
    RESISTANCE_PERCENT_30
};
enum resistance_clear_keys_kind {
    RESISTANCE_CLEAR_0B_35 = 0,
    RESISTANCE_CLEAR_34
};
enum resistance_flag_bit_kind {
    RESISTANCE_FLAG_BIT_1 = 0,
    RESISTANCE_FLAG_BIT_0
};
enum resistance_save_keys_kind {
    RESISTANCE_SAVE_KEYS_TWO = 0,
    RESISTANCE_SAVE_KEYS_FOUR
};
enum fixed_effect_kind {
    FIXED_EFFECT_KEY_19 = 0,
    FIXED_EFFECT_KEY_62
};
#endif
