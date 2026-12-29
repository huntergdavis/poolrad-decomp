#include <stdlib.h>
#include "../common/runtime.h"
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>






enum {
    EFFECT_HANDLER_COUNT = 140,
    EFFECT_SKIPPED_SLOT = 88,
    EFFECT_MODE_QUERY = 0,
    EFFECT_ID_WIDE_AURA = 0x31,
    EFFECT_WIDE_AURA_RANGE = 6,
    EFFECT_DEFAULT_RANGE = 1,
    COMBAT_GAME_MODE = 5
};

/* Registered handlers indexed by effect ID, excluding the slot handled elsewhere. */
static effect_handler_fn effect_handlers[EFFECT_HANDLER_COUNT];

/* Leave the target unchanged for effects that require no action. */
void effect_handler_noop(uint8_t mode, struct effect *node, struct character *target,
                         uint8_t effect_id)
{
    (void)mode;
    (void)node;
    (void)target;
    (void)effect_id;
}

/* Public entries take a character, payload, and mode. 0086:3413
   owns slot 88. Slots 128..139 take item payloads, not effect nodes. */
static void call_effect(uint8_t mode, struct effect *node, struct character *target, uint8_t id)
{
    switch (id) {
    case 1: bless_morale_check_modifier(); break; /* OVL_0038_010D */
    case 2: curse_morale_check_modifier(); break; /* OVL_0038_011D */
    case 3: linked_category_check_plus_two(target); break; /* OVL_0038_013B */
    case 4: show_notice_and_request_constitution_boost(target); break; /* OVL_0038_017F */
    case 5: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_319B */
    case 6: linked_category_check_scaling(target); break; /* OVL_0038_01C3 */
    case 7: constitution_boost_effect_stage(target); break; /* OVL_0038_0233 */
    case 8: { struct saving_throw_state pair={saving_throw_roll,(int8_t)modified_check_roll};
        apply_protection_saving_modifier(&pair, target, true);
        saving_throw_roll=pair.saving_throw_roll;
        modified_check_roll=(uint8_t)pair.modified_check_roll; } break; /* OVL_0038_0377 */
    case 9: { struct saving_throw_state pair={saving_throw_roll,(int8_t)modified_check_roll};
        apply_protection_saving_modifier(&pair, target, false);
        saving_throw_roll=pair.saving_throw_roll;
        modified_check_roll=(uint8_t)pair.modified_check_roll; } break; /* OVL_0038_03AC */
    case 10: { struct saving_throw_state pair={saving_throw_roll,(int8_t)modified_check_roll};
        apply_resist_cold_damage_modifier(&current_game, &pair);
        saving_throw_roll=pair.saving_throw_roll;
        modified_check_roll=(uint8_t)pair.modified_check_roll; } break; /* OVL_0038_03E1 */
    case 11: charm_person_side_state_callback(mode, node, target, id); break; /* OVL_0038_0400 */
    case 12: exchange_strength_pair_from_effect(target, node); break; /* OVL_0038_04BA */
    case 13: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_319B */
    case 14: friends_charisma_payload_copy(target, node); break; /* OVL_0038_05D6 */
    case 15: apply_periodic_effect_damage(target, node); break; /* OVL_0038_05EB */
    case 16: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_0647 */
    case 17: apply_shield_ward(&current_game, target); break; /* OVL_0038_064E */
    case 18: increment_check_for_name_matches(target, NAME_TABLE_FOUR); break; /* OVL_0038_0679 */
    case 19: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_319B */
    case 20: apply_resist_fire_ward(&current_game); break; /* OVL_0038_06E4 */
    case 21: silence_target_state_callback(mode, node, target, id); break; /* OVL_0038_070F */
    case 22: slow_poison_gated_cleanup(&current_game, target); break; /* OVL_0038_0775 */
    case 23: handle_spiritual_hammer_item(target, mode); break; /* OVL_0038_07E0 */
    case 24: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_319B */
    case 25: set_veto_on_missing_effect_18(); break; /* OVL_0038_0918 */
    case 26: increment_check_for_name_matches(target, NAME_TABLE_EIGHT); break; /* OVL_0038_0947 */
    case 27: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_319B */
    case 28: mirror_image_counter_callback(target, node); break; /* OVL_0038_09C0 */
    case 29: ray_of_enfeeblement_damage_modifier(); break; /* OVL_0038_0A3D */
    case 30: stinking_cloud_target_state_callback(mode, node, target, id); break; /* OVL_0038_0A65 */
    case 31: reset_character_combat_target(target); break; /* OVL_0038_133F */
    case 32: animate_dead_state_callback(mode, node, target, id); break; /* OVL_0038_0B1B */
    case 33: apply_blindness_roll_and_armor_penalty(target); break; /* OVL_0038_0BAC */
    case 34: cause_disease_two_stage_callback(target, node, mode); break; /* OVL_0038_0BCF */
    case 35: { struct saving_throw_state pair={saving_throw_roll,(int8_t)modified_check_roll};
        adjust_saving_and_check_rolls(&pair, +1);
        saving_throw_roll=pair.saving_throw_roll;
        modified_check_roll=(uint8_t)pair.modified_check_roll; } break; /* OVL_0038_0C06 */
    case 36: { struct saving_throw_state pair={saving_throw_roll,(int8_t)modified_check_roll};
        adjust_saving_and_check_rolls(&pair, -4);
        saving_throw_roll=pair.saving_throw_roll;
        modified_check_roll=(uint8_t)pair.modified_check_roll; } break; /* OVL_0038_0C15 */
    case 37: blink_target_veto_callback(target); break; /* OVL_0038_0C26 */
    case 38: exchange_strength_pair_from_effect(target, node); break; /* OVL_0038_04BA */
    case 39: apply_haste_age_and_double_rate(target, node); break; /* OVL_0038_0C4B */
    case 40: remove_keyed_map_object_and_restamp_remaining_cells(current_game.battlefield, node->parameter, target); break; /* OVL_0038_0CC3 */
    case 41: gate_avoidance_100_by_selected_item(target); break; /* OVL_0038_1086 */
    case 42: halve_effect_rate(); break; /* OVL_0038_10C1 */
    case 43: disease_strength_loss_stage(target, node); break; /* OVL_0038_10DE */
    case 44: disease_damage_refresh_stage(target, node); break; /* OVL_0038_1168 */
    case 45: { struct saving_throw_state pair={saving_throw_roll,(int8_t)modified_check_roll};
        apply_protection_saving_modifier(&pair, target, true);
        saving_throw_roll=pair.saving_throw_roll;
        modified_check_roll=(uint8_t)pair.modified_check_roll; } break; /* OVL_0038_0377 */
    case 46: { struct saving_throw_state pair={saving_throw_roll,(int8_t)modified_check_roll};
        apply_protection_saving_modifier(&pair, target, false);
        saving_throw_roll=pair.saving_throw_roll;
        modified_check_roll=(uint8_t)pair.modified_check_roll; } break; /* OVL_0038_03AC */
    case 47: subtract_four_per_name_match(target); break; /* OVL_0038_11F9 */
    case 48: subtract_four_for_either_named_opponent(); break; /* OVL_0038_1276 */
    case 49: update_effect_counters_by_side_match(target, node, mode); break; /* OVL_0038_12B2 */
    case 50: apply_heal_tick(&current_game, target, node, false); break; /* OVL_0038_12FB */
    case 51: reset_character_combat_target(target); break; /* OVL_0038_133F */
    case 52: reset_character_combat_target(target); break; /* OVL_0038_133F */
    case 53: reset_character_combat_target(target); break; /* OVL_0038_133F */
    case 54: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_1355 */
    case 55: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_135C */
    case 56: append_fixed_effect(target, FIXED_EFFECT_KEY_19); break; /* OVL_0038_1363 */
    case 57: rot_charisma_adjustment_and_restaging(target, node); break; /* OVL_0038_1399 */
    case 58: clear_movement_and_maybe_zero_rate(target); break; /* OVL_0038_1452 */
    case 59: append_fixed_effect(target, FIXED_EFFECT_KEY_62); break; /* OVL_0038_1472 */
    case 60: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_319B */
    case 61: apply_wrapped_damage_reduction_ward(&current_game); break; /* OVL_0038_1490 */
    case 62: apply_heal_tick(&current_game, target, node, true); break; /* OVL_0038_14EB */
    case 63: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_319B */
    case 64: apply_poison_with_modifier(&current_game, target, 0); break; /* OVL_0038_165D */
    case 65: apply_poison_with_modifier(&current_game, target, 4); break; /* OVL_0038_1671 */
    case 66: apply_poison_with_modifier(&current_game, target, 2); break; /* OVL_0038_1685 */
    case 67: apply_rolled_paralysis(target, PARALYSIS_ROLL_2D8); break; /* OVL_0038_1699 */
    case 68: apply_race_gated_paralysis(target); break; /* OVL_0038_16BB */
    case 69: apply_rolled_paralysis(target, PARALYSIS_ROLL_1D9_PLUS_10); break; /* OVL_0038_16E6 */
    case 70: apply_poison_with_modifier(&current_game, target, 0xFE); break; /* OVL_0038_170B */
    case 71: target_veto_and_check_penalty(); break; /* OVL_0038_171F */
    case 72: append_effect_19_on_roll(target); break; /* OVL_0038_1730 */
    case 73: set_veto_on_missing_effect_18(); break; /* OVL_0038_0918 */
    case 74: increment_check_for_name_matches(target, NAME_TABLE_EIGHT); break; /* OVL_0038_0947 */
    case 75: apply_blood_drinking_effect(&current_game, target, node); break; /* OVL_0038_176F */
    case 76: attach_linked_pair_effects(target); break; /* OVL_0038_18B5 */
    case 77: trigger_linked_pair_if_strength_below_19(target); break; /* OVL_0038_1935 */
    case 78: request_recovery_effect_if_down(target, node, false); break; /* OVL_0038_19D9 */
    case 79: apply_linked_dice_damage(target, LINKED_DAMAGE_FLAG_09); break; /* OVL_0038_1A19 */
    case 80: apply_linked_dice_damage(target, LINKED_DAMAGE_FLAG_10); break; /* OVL_0038_1A4C */
    case 81: apply_hold_effect_to_party_by_class(&current_game, target); break; /* OVL_0038_1AAA */
    case 82: remove_key_and_stage_effect_on_party(&current_game, target); break; /* OVL_0038_1BA8 */
    case 83: apply_petrifying_gaze_effect(&current_game, target); break; /* OVL_0038_1CAD */
    case 84: gaze_driven_charm_effect_application(mode, node, target, id); break; /* OVL_0038_1E77 */
    case 85: apply_linked_level_drain(target, 1); break; /* OVL_0038_23A4 */
    case 86: apply_linked_level_drain(target, 2); break; /* OVL_0038_23C2 */
    case 87: attach_paired_disease_effects(target); break; /* OVL_0038_23EC */
    case 88: execute_breath_attack(&current_game, target, node); break; /* OVL_0086_30D9 */
    case 89: update_modified_roll_and_payload_flag(node); break; /* OVL_0038_2490 */
    case 90: apply_constitution_save_bonus(target, false); break; /* OVL_0038_24D9 */
    case 91: clear_pending_on_missile_or_flag(&current_game, target); break; /* OVL_0038_2556 */
    case 92: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_319B */
    case 93: halve_pending_damage_if_flag(&current_game, 0x01); break; /* OVL_0038_25A2 */
    case 94: halve_pending_damage_on_item_mask(); break; /* OVL_0038_25BC */
    case 95: announce_fall_and_incapacitate(&current_game, target, node); break; /* OVL_0038_2610 */
    case 96: clear_pending_damage_unless_item_blocks(); break; /* OVL_0038_264B */
    case 97: apply_constitution_save_bonus(target, true); break; /* OVL_0038_268A */
    case 98: add_three_hp_capped(target); break; /* OVL_0038_2700 */
    case 99: try_recover_and_swap_effect(target, node); break; /* OVL_0038_2730 */
    case 100: append_recovery_effect_if_flags_clear(&current_game, target); break; /* OVL_0038_27D9 */
    case 101: append_effect_3b_if_absent(target); break; /* OVL_0038_2814 */
    case 102: request_recovery_effect_if_down(target, node, true); break; /* OVL_0038_2866 */
    case 103: clear_guard_and_remove_from_combat(target, node); break; /* OVL_0038_28BF */
    case 104: trigger_avoidance_threshold_60(target); break; /* OVL_0038_2901 */
    case 105: apply_standard_resistance_threshold(&current_game, RESISTANCE_THRESHOLD_50); break; /* OVL_0038_2976 */
    case 106: apply_standard_resistance_threshold(&current_game, RESISTANCE_THRESHOLD_15); break; /* OVL_0038_2984 */
    case 107: roll_percent_clear_pending_keys(&current_game, RESISTANCE_PERCENT_90); break; /* OVL_0038_2992 */
    case 108: clear_pending_for_keys(&current_game, RESISTANCE_CLEAR_0B_35); break; /* OVL_0038_29B6 */
    case 109: clear_pending_for_keys(&current_game, RESISTANCE_CLEAR_34); break; /* OVL_0038_29CB */
    case 110: clear_pending_if_damage_flag_set(&current_game, RESISTANCE_FLAG_BIT_1); break; /* OVL_0038_29D9 */
    case 111: clear_keys_and_force_save_roll(&current_game, RESISTANCE_SAVE_KEYS_TWO); break; /* OVL_0038_29F0 */
    case 112: clear_pending_if_damage_flag_set(&current_game, RESISTANCE_FLAG_BIT_0); break; /* OVL_0038_2A11 */
    case 113: decrement_pending_damage_with_floor(&current_game); break; /* OVL_0038_2A28 */
    case 114: halve_pending_damage_if_flag(&current_game, 0x04); break; /* OVL_0038_2A6D */
    case 115: halve_pending_damage_on_zero_or_odd_flag(); break; /* OVL_0038_2A87 */
    case 116: halve_pending_damage_for_positive_modifier(); break; /* OVL_0038_2AE6 */
    case 117: apply_weapon_link_damage_bonus(&current_game, false); break; /* OVL_0038_2B20 */
    case 118: halve_pending_damage_if_flag(&current_game, 0x02); break; /* OVL_0038_2B63 */
    case 119: clear_pending_damage_for_member_gate(); break; /* OVL_0038_2B7D */
    case 120: gate_avoidance_50_by_weapon_type(target); break; /* OVL_0038_2BC8 */
    case 121: execute_acid_spit_effect(&current_game, target, node); break; /* OVL_0038_2C1C */
    case 122: apply_weapon_link_damage_bonus(&current_game, true); break; /* OVL_0038_2D38 */
    case 123: halve_or_clear_pending_damage_from_item(); break; /* OVL_0038_2D88 */
    case 124: roll_percent_clear_pending_keys(&current_game, RESISTANCE_PERCENT_30); break; /* OVL_0038_2DE4 */
    case 125: clear_keys_and_force_save_roll(&current_game, RESISTANCE_SAVE_KEYS_FOUR); break; /* OVL_0038_2E08 */
    case 126: linked_inventory_target_veto_scan(target); break; /* OVL_0038_2E37 */
    case 127: effect_handler_noop(mode, node, target, id); break; /* OVL_0038_319B */
    default: abort();
    }
}

void dispatch_equipment_effect(uint8_t id, struct character *target, struct item *item, bool mode)
{
    switch (id) {
    case 128: toggle_item_linked_effect(target, item, mode); break; /* OVL_0038_2EDA */
    case 129: toggle_item_linked_effect(target, item, mode); break; /* OVL_0038_2EDA */
    case 130: toggle_item_linked_effect(target, item, mode); break; /* OVL_0038_2EDA */
    case 131: apply_strength_pair_or_remove(&current_game, target, mode); break; /* OVL_0038_2F57 */
    case 132: check_item_alignment_mismatch(&current_game, target, item, mode); break; /* OVL_0038_30A5 */
    case 133: toggle_item_linked_effect(target, item, mode); break; /* OVL_0038_2EDA */
    case 134: toggle_item_linked_effect(target, item, mode); break; /* OVL_0038_2EDA */
    case 135: check_item_strength_requirement(target, item, mode); break; /* OVL_0038_3134 */
    case 136: toggle_item_linked_effect(target, item, mode); break; /* OVL_0038_2EDA */
    case 137: remove_spiritual_hammer_effect(target, mode); break; /* OVL_0038_317A */
    case 138: toggle_item_linked_effect(target, item, mode); break; /* OVL_0038_2EDA */
    case 139: toggle_item_linked_effect(target, item, mode); break; /* OVL_0038_2EDA */
    default: abort();
    }
}

void install_effect_handlers(void)
{
    for (unsigned id=1;id<128;id++) effect_handlers[id]=call_effect;
}

void effect_dispatch(uint8_t id, struct character *target, struct effect *node, uint8_t mode)
{
    if (!id || id>=128 || !effect_handlers[id]) abort();
    effect_handlers[id](mode,node,target,id);
}

/* Check whether a party member's effect reaches the target in combat mode. */
static bool member_effect_reaches_target(const struct character *member,
                                         const struct character *target,
                                         uint8_t effect_id)
{
    uint8_t range = (effect_id == EFFECT_ID_WIDE_AURA)
        ? EFFECT_WIDE_AURA_RANGE
        : EFFECT_DEFAULT_RANGE;
    int x = get_combatant_x(member);
    int y = get_combatant_y(member);
    int slot_hint = get_combatant_slot_hint(member);

    build_and_sort_combat_candidates(current_game.battlefield, x, y, range, 0xFF, slot_hint);

    uint8_t target_slot = find_combat_slot_index(current_game.battlefield, target);
    for (uint8_t i = 1; i <= combat_candidate_count; ++i) {
        if (combat_candidates[i].slot == target_slot)
            return true;
    }
    return false;
}

/* Find a party member's active effect, checking reach only in combat. */
static bool find_party_aura_effect(const struct character *target, uint8_t effect_id,
                                   struct effect **found_node)
{
    struct combat_candidate saved[COMBAT_CANDIDATE_CAPACITY];
    bool found = false;

    memcpy(saved, combat_candidates, sizeof(saved));
    for (const struct character *member = current_game.party.members; member != NULL; member = member->next) {
        if (found)
            break;
        if (!effect_list_find(member, effect_id, found_node))
            continue;
        if (current_game.mode == COMBAT_GAME_MODE) {
            if (member_effect_reaches_target(member, target, effect_id))
                found = true;
        } else {
            found = true;
        }
    }
    memcpy(combat_candidates, saved, sizeof(saved));
    return found;
}

/* Look up an effect on the target (or nearby party member) and invoke its query handler. */
void lookup_and_dispatch_member_effect_key(struct character *target, uint8_t effect_id)
{
    struct effect *node = NULL;
    bool found = effect_list_find(target, effect_id, &node);

    if (!found && (effect_id == 21 || effect_id == 45 || effect_id == 46 || effect_id == 49))
        found = find_party_aura_effect(target, effect_id, &node);

    if (found)
        effect_dispatch(effect_id, target, node, EFFECT_MODE_QUERY);
}

struct effect_key_sequence {
    const uint8_t *keys;
    size_t count;
};

/* The sequence names follow selector order; the selectors' meanings are not known here. */
static const uint8_t seq_00[] = { 0x7E };
static const uint8_t seq_01[] = { 0x3F, 0x25, 0x19, 0x47 };
static const uint8_t seq_02[] = { 0x55, 0x56, 0x57, 0x44, 0x4F, 0x50, 0x4C, 0x49, 0x4D };
static const uint8_t seq_03[] = { 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x4F, 0x55, 0x56, 0x57 };
static const uint8_t seq_04[] = { 0x1D, 0x03, 0x06 };
static const uint8_t seq_05[] = {
    0x1C, 0x29, 0x68, 0x78, 0x65, 0x73, 0x74, 0x77, 0x7B, 0x60, 0x5E, 0x3C, 0x7A, 0x75
};
static const uint8_t seq_06[] = {
    0x71, 0x3D, 0x7A, 0x3C, 0x5B, 0x0A, 0x14, 0x69, 0x6A, 0x70, 0x72, 0x76, 0x11, 0x5D, 0x65, 0x1C
};
static const uint8_t seq_07[] = { 0x33, 0x34, 0x35, 0x1F };
static const uint8_t seq_08[] = { 0x63, 0x51, 0x52, 0x59, 0x48, 0x38 };
static const uint8_t seq_09[] = { 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x7C, 0x7D };
static const uint8_t seq_0a[] = { 0x01, 0x02, 0x21, 0x24, 0x31, 0x03, 0x06, 0x12, 0x1A };
static const uint8_t seq_0b[] = { 0x21, 0x11, 0x08, 0x09, 0x2D, 0x2E, 0x1E };
static const uint8_t seq_0c[] = {
    0x08, 0x09, 0x0A, 0x11, 0x14, 0x21, 0x24, 0x2D, 0x2E, 0x31, 0x3D, 0x6F, 0x7D, 0x5A, 0x61
};
static const uint8_t seq_0d[] = { 0x63, 0x64, 0x67, 0x4B, 0x4A };
static const uint8_t seq_0e[] = { 0x53, 0x54, 0x58, 0x79 };
static const uint8_t seq_0f[] = { 0x15, 0x1E, 0x4A, 0x4B, 0x0B };
static const uint8_t seq_10[] = { 0x19, 0x47, 0x25, 0x2F, 0x30, 0x59 };
static const uint8_t seq_11[] = { 0x01, 0x02, 0x0B };
static const uint8_t seq_12[] = { 0x27, 0x2A, 0x3A };
static const uint8_t seq_13[] = { 0x62, 0x17, 0x48, 0x38, 0x0B };

#define SEQ(arr) { (arr), sizeof(arr) / sizeof((arr)[0]) }

static const struct effect_key_sequence effect_sequences[] = {
    SEQ(seq_00), SEQ(seq_01), SEQ(seq_02), SEQ(seq_03), SEQ(seq_04),
    SEQ(seq_05), SEQ(seq_06), SEQ(seq_07), SEQ(seq_08), SEQ(seq_09),
    SEQ(seq_0a), SEQ(seq_0b), SEQ(seq_0c), SEQ(seq_0d), SEQ(seq_0e),
    SEQ(seq_0f), SEQ(seq_10), SEQ(seq_11), SEQ(seq_12), SEQ(seq_13)
};

/* Query a predefined sequence of effect keys against a character in order. */
void dispatch_effect_sequence(struct character *target, uint8_t selector)
{
    if (selector >= sizeof(effect_sequences) / sizeof(effect_sequences[0]))
        return;

    const struct effect_key_sequence *sequence = &effect_sequences[selector];
    for (size_t i = 0; i < sequence->count; ++i)
        lookup_and_dispatch_member_effect_key(target, sequence->keys[i]);
}
