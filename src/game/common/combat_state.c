#include "runtime.h"
#include <string.h>

/* RES:00BA:2208 and identical sets at 005E:02CF, 005E:1BD8 and 009E:131A. */
const uint8_t active_combat_conditions[32]={3};
const uint8_t death_slain_conditions[32]={0xc0,1};
int8_t turn_undead_table[256][11];
uint8_t helpless_blocked_codes[5], effect_removal_keys_sixteen[16], effect_removal_keys_two[2];
int8_t aim_target_x, aim_target_y; /* DS:6DB9/A */
uint8_t target_vetoed; /* DS:681E */
uint8_t last_step_direction, stuck_step_count, unknown_action_byte; /* DS:443C..E */
bool last_attack_hit; /* DS:6E31 */
uint8_t movement_direction_delta[7][6];
struct bitmap *combat_bitmap_handle; /* DS:6E36 */
uint8_t side_active_character_count[2], saving_throw_category, last_dice_count;
uint8_t half_attack_round_flag, attack_count_input, attack_count_effect_flag;
uint8_t attack_hit_counts[3], attack_swing_counts[3];
bool combat_toggle_flag, skip_combat_continue_prompt, party_fled_flag;
uint8_t terrain_class_byte, party_hp_ratio_percent;
bool ally_attacked_flag, post_combat_awards_due; /* 6DE2,84DA */
uint8_t post_combat_inactive_count; /* 84D5 */
uint32_t battle_outcome_param; /* 84D6 */
struct item *loot_stop_marker; /* 5D9A */
struct character *trade_target_character; /* 471A */
bool pool_has_currency_flag, loot_found_flag; /* 6DC0,443A */
struct character *current_attacker, *effect_target_character;
struct item *last_dropped_ammo;
uint16_t combat_clear_command, sound_miss_id;

/* DS:4440..4658. The placement pass repopulates all rows for both sides. */
uint8_t placement_availability[2][4][6][11];
int8_t placement_map_origin_x[2], placement_map_origin_y[2];
uint8_t placement_facing_rows[2], placement_step_limits[2], placement_active_side;
uint8_t placement_quadrant_facings[4], placement_pass_directions[5][4], placement_probe_facings[5][4];
int8_t placement_base_x[2][4], placement_base_y[2][4], placement_x_bounds[5][6][2];
struct tile_info tile_info_table[256];
struct shape_offset shape_offsets[256][4];

/* Called after poolrad_load_area_data validates the resident DS extent. */
void load_combat_tables(const uint8_t *ds)
{
    memcpy(helpless_blocked_codes,ds+0x286b,5);
    memcpy(effect_removal_keys_sixteen,ds+0xc14,16);
    memcpy(effect_removal_keys_two,ds+0xc24,2);
    for (unsigned i=0;i<256;i++)
        memcpy(turn_undead_table[i],ds+0x447+10*i,11);
    for (unsigned i=0;i<7;i++)
        memcpy(movement_direction_delta[i], ds+0x2ae + 5*i, 6);
    memcpy(placement_quadrant_facings, ds+0x2f2, sizeof placement_quadrant_facings);
    memcpy(placement_base_x, ds+0x2f6, sizeof placement_base_x);
    memcpy(placement_base_y, ds+0x2fe, sizeof placement_base_y);
    memcpy(placement_x_bounds, ds+0x306, sizeof placement_x_bounds);
    memcpy(placement_pass_directions, ds+0x2e2, sizeof placement_pass_directions);
    memcpy(placement_probe_facings, ds+0x2d2, sizeof placement_probe_facings);
    /* 2744..2843 = 64 terrain rows. 2844..286B = five shape rows. */
    for (unsigned i=0; i<64; ++i) {
        const uint8_t *tile=ds+0x2744+4*i;
        tile_info_table[i]=(struct tile_info){tile[0],tile[1],tile[2],tile[3]};
    }
    for (unsigned i=0; i<5; ++i) {
        for (unsigned j=0; j<4; ++j) {
            const uint8_t *p=ds+0x2844+8*i+2*j;
            shape_offsets[i][j]=(struct shape_offset){(int8_t)p[0],(int8_t)p[1]};
        }
    }
    combat_clear_command = ds[0x261e] | (uint16_t)ds[0x261f]<<8;
    sound_miss_id = ds[0x2626] | (uint16_t)ds[0x2627]<<8;
}

/* 03C6: placement clears the shape byte for every nonzero byte index,
 * even when the live scan limit is smaller. Never size from party count. */
struct combat_slot combat_slots[256];
int8_t combat_slot_rel_x[256], combat_slot_rel_y[256];
uint8_t combat_candidate_count;
struct combat_candidate combat_candidates[COMBAT_CANDIDATE_CAPACITY];
uint8_t filtered_slot_ids[256];

/* 66DD..6714 first eight markers, 6715 live count, 70C7 scratch index.
 * Slot zero is reserved; clear the first eight records at battle setup. */
struct combat_marker combat_markers[256];
uint8_t combat_marker_count, active_marker_index;
struct map_object *map_object_list; /* 6DBB: cleared before battle; links are native */
uint8_t modified_check_roll, saving_throw_roll; /* written by d20 checks before effect dispatch */
