#include "../common/runtime.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>









enum {
    COMBAT_GAME_MODE = 5,
    CONDITION_PREVENTS_SPELL_ACTION = 1,
    CAST_MESSAGE_COLOR = 10,
    CAST_MESSAGE_MODE = 1,
    SPELL_ACTION_CAST = 1,
    SPELL_ACTION_USE_ITEM = 2,
    SPELL_ACTION_MEMORIZE = 3,
    TARGET_MODE_SELF = 0,
    TARGET_MODE_MASK = 0x0F,
    AREA_RADIUS_MASK = 0x07,
    MULTIPLE_TARGET_COUNT_MASK = 0x03,
    AREA_RADIUS_SHIFT = 4,
    TARGET_MODE_AREA_MIN = 8,
    TARGET_MODE_AREA_MAX = 14,
    TARGET_MODE_SINGLE_OR_AREA = 15,
    SPELL_KIND_CLERIC = 0,
    SPELL_KIND_MAGIC_USER = 1,
    SPELL_KIND_FIXED_12 = 2,
    SPELL_FIXED_LEVEL_12 = 12,
    SPELL_OVERRIDE_LEVEL_6 = 6,
    SPELL_EFFECT_RESISTANCE_FLAG = 0xFF,
    SPELL_PREPARE_SELF = 1,
    SPELL_PREPARE_PICK_MEMBER = 2,
    SPELL_PREPARE_ALL_PARTY = 4,
    SPELL_SOUND_ALT_A = 0x2F,
    SPELL_SOUND_ALT_B = 0x33,
    MAX_SPELL_TARGETS = 64
};

/* Return the effective caster level for a spell, or 12 for fixed-level spells. */
uint8_t select_spell_caster_level(uint8_t spell_id)
{
    uint8_t kind = spell_table[spell_id].school;
    uint8_t level = 0;

    if (kind == SPELL_KIND_CLERIC)
        level = (uint8_t)current_game.party.active->class_levels[LEVEL_CLERIC];
    else if (kind == SPELL_KIND_MAGIC_USER)
        level = (uint8_t)current_game.party.active->class_levels[LEVEL_MAGIC_USER];
    else if (kind == SPELL_KIND_FIXED_12)
        level = SPELL_FIXED_LEVEL_12;

    if (spell_level_override_flag != 0 && kind != SPELL_KIND_FIXED_12)
        level = SPELL_OVERRIDE_LEVEL_6;
    return level;
}

/* Calculate a spell's range or target count at the effective caster level. */
uint8_t compute_spell_scaled_range(uint8_t spell_id)
{
    const struct spell_row *row = &spell_table[spell_id];
    uint8_t factor = (spell_level_override_flag != 0)
        ? SPELL_OVERRIDE_LEVEL_6
        : select_spell_caster_level(spell_id);
    uint8_t value = (uint8_t)(row->base_range_tiles + row->range_per_level_tiles * factor);

    /* Keep a minimum of one for non-self targeting or a scaled value of 255. */
    if (value == 0 && row->target_mode != TARGET_MODE_SELF)
        value = 1;
    if (value == 0xFF)
        value = 1;
    return value;
}

/* Calculate a spell's duration or power, including spells with special rules. */
uint16_t compute_spell_duration_or_value(uint8_t spell_id)
{
    switch (spell_id) {
    case 0x28:
        return (uint16_t)(roll_dice(1, 6, &poolrad_random_seed) * 10);
    case 0x39:
    case 0x3D:
        return roll_dice(5, 4, &poolrad_random_seed);
    case 0x3B:
        return (uint16_t)(roll_dice(1, 4, &poolrad_random_seed) * 10 + 40);
    case 0x3F:
        return (current_game.mode == COMBAT_GAME_MODE)
            ? (uint16_t)(roll_dice(2, 10, &poolrad_random_seed) * 10)
            : (uint16_t)((roll_dice(1, 10, &poolrad_random_seed) + 10) * 10);
    case 0x43:
        return 1440;
    default: {
        uint8_t level = select_spell_caster_level(spell_id);
        const struct spell_row *row = &spell_table[spell_id];
        return (uint16_t)(row->duration_base + (uint16_t)row->duration_per_level * level);
    }
    }
}

/* Copy the sorted combat candidate slots into the active spell target list. */
static void copy_candidates_to_spell_targets(uint8_t spell_id, uint8_t mask, bool use_upper_radius)
{
    uint8_t radius = spell_table[spell_id].target_mode & mask;
    if (use_upper_radius)
        radius >>= AREA_RADIUS_SHIFT;

    build_and_sort_combat_candidates(current_game.battlefield, 
        (uint8_t)aim_target_x, (uint8_t)aim_target_y, radius, 0xFF, 1);

    for (uint8_t i = 1; i <= combat_candidate_count; ++i) {
        uint8_t slot_id = combat_candidates[i].slot;
        spell_target_list[i] = combat_slots[slot_id].actor;
    }
    spell_target_count = combat_candidate_count;
    spell_area_effect_active = 1;
}

/* Interactively collect one or more distinct combat targets for a spell. */
static void collect_multiple_spell_targets(uint8_t spell_id, uint8_t auto_mode, bool *ok)
{
    uint8_t remaining = (uint8_t)((spell_table[spell_id].target_mode & MULTIPLE_TARGET_COUNT_MASK) + 1);
    uint8_t count = 0;

    while (remaining > 0) {
        struct character *picked = NULL;
        if (!resolve_aim_target_and_publish_coordinates(spell_id, auto_mode, 0, &picked)) {
            --remaining;
            continue;
        }

        bool duplicate = false;
        for (uint8_t j = 1; j <= count; ++j) {
            if (spell_target_list[j] == picked)
                duplicate = true;
        }

        if (!duplicate) {
            ++count;
            assert(count < MAX_SPELL_TARGETS);
            spell_target_list[count] = picked;
            --remaining;
        } else if (auto_mode == 0) {
            show_timed_status_message(game_text(TEXT_ALREADY_TARGETED));
        } else {
            --remaining;
        }

        /* Update the marker even when no target has been added yet. */
        int x = get_combatant_x(spell_target_list[count]);
        int y = get_combatant_y(spell_target_list[count]);
        redraw_combat_cell(x, y);
    }

    spell_target_count = count;
    if (count == 0)
        *ok = false;
}

/* Collect spell target pointers in combat according to the spell row's target mode bits. */
void collect_spell_target_pointers(uint8_t spell_id, uint8_t auto_mode, bool *ok)
{
    *ok = true;
    spell_target_count = 0;
    spell_area_effect_active = 0;

    aim_target_x = (int8_t)get_combatant_x(current_game.party.active);
    aim_target_y = (int8_t)get_combatant_y(current_game.party.active);

    uint8_t mode = spell_table[spell_id].target_mode & TARGET_MODE_MASK;
    if (mode == TARGET_MODE_SELF) {
        spell_target_list[1] = current_game.party.active;
        spell_target_count = 1;
        return;
    }

    if (mode == TARGET_MODE_SINGLE_OR_AREA) {
        struct character *picked = NULL;
        if (!resolve_aim_target_and_publish_coordinates(spell_id, auto_mode, 0, &picked)) {
            *ok = false;
            return;
        }
        if (current_game.party.active->combat->target != NULL) {
            spell_target_list[1] = current_game.party.active->combat->target;
            spell_target_count = 1;
            return;
        }
        copy_candidates_to_spell_targets(spell_id, TARGET_MODE_MASK, true);
        return;
    }

    if (mode >= TARGET_MODE_AREA_MIN && mode <= TARGET_MODE_AREA_MAX) {
        struct character *picked = NULL;
        if (!resolve_aim_target_and_publish_coordinates(spell_id, auto_mode, 1, &picked)) {
            *ok = false;
            return;
        }
        copy_candidates_to_spell_targets(spell_id, AREA_RADIUS_MASK, false);
        return;
    }

    collect_multiple_spell_targets(spell_id, auto_mode, ok);
}

/* Prepare spell targets outside combat according to the spell row's selector. */
void prepare_spell_target_list(uint8_t spell_id, bool *ok)
{
    if (selected_spell_target == NULL)
        selected_spell_target = current_game.party.active;

    spell_target_list[1] = current_game.party.active;
    spell_target_count = 1;
    *ok = true;

    uint8_t selector = spell_table[spell_id].camp_target_mode;
    if (selector == SPELL_PREPARE_SELF)
        return;

    if (selector == SPELL_PREPARE_PICK_MEMBER) {
        redraw_screen_for_game_mode();
        show_timed_status_message(game_text(TEXT_SELECT_TARGET_PROMPT));
        select_party_member_with_wrapping_pointer_navigation(game_text(TEXT_SELECT_TARGET_PROMPT), &selected_spell_target, true);
        if (selected_spell_target == NULL) {
            spell_target_list[1] = NULL;
            spell_target_count = 0;
            *ok = false;
        } else {
            spell_target_list[1] = selected_spell_target;
        }
        return;
    }

    if (selector == SPELL_PREPARE_ALL_PARTY) {
        struct character *member = current_game.party.members;
        spell_target_list[spell_target_count] = member;
        while (member->next != NULL) {
            member = member->next;
            assert(spell_target_count + 1 < MAX_SPELL_TARGETS);
            spell_target_count = (uint8_t)(spell_target_count + 1);
            spell_target_list[spell_target_count] = member;
        }
        return;
    }

    *ok = false;
}

/* Apply damage and/or a timed effect for spell_id to one target in the list. */
static void apply_spell_to_one_target(struct character *target, const char *message,
                                      uint8_t *damage_dice, uint8_t effect_trigger,
                                      uint8_t duration_or_param, uint8_t spell_id)
{
    const struct spell_row *row = &spell_table[spell_id];
    uint8_t saved = 0;

    if (row->save_flag != 0)
        saved = roll_and_test_indexed_save_threshold(target, row->save_category, 0);

    if (spell_table[current_game.current_spell].base_range_tiles == SPELL_EFFECT_RESISTANCE_FLAG) {
        rebuild_equipment_and_derived_fields(target);
        dispatch_effect_sequence(target, 0x0B);
        if (!test_attack_roll_against_threshold(&current_game, current_game.party.active, target, target->armor_rating)) {
            *damage_dice = 0;
            saved = 1;
        }
    }

    if (*damage_dice > 0)
        apply_effect_scaled_damage(&current_game, target, *damage_dice, row->save_flag, saved);

    if (row->effect_id > 0) {
        uint16_t duration = compute_spell_duration_or_value(spell_id);
        attach_effect_with_replacement(target, row->effect_id, duration, duration_or_param,
                                       effect_trigger, row->save_flag != 0, saved != 0, message);
    }
}

/* Apply damage and/or effect of spell_id to every target currently in spell_target_list. */
void apply_spell_to_target_list(uint8_t spell_id, uint8_t param_override,
                                uint8_t effect_trigger, uint8_t damage_dice,
                                uint8_t damage_flags, const char *message)
{
    current_game.damage_flags = (damage_dice == 0) ? 0 : damage_flags;
    if (spell_target_count == 0)
        return;

    uint8_t param = (param_override == 0)
        ? select_spell_caster_level(spell_id)
        : param_override;

    for (uint8_t i = 1; i <= spell_target_count; ++i) {
        struct character *target = spell_target_list[i];
        if (target == NULL)
            continue;
        apply_spell_to_one_target(target, message, &damage_dice, effect_trigger, param, spell_id);
    }
    current_game.damage_flags = 0;
}

/* Check whether the active character is allowed to perform a spell action, reporting any refusal. */
bool check_spell_action_allowed(uint8_t action_mode)
{
    const char *reason = NULL;
    char refusal[41];

    if (action_mode == SPELL_ACTION_CAST &&
        (&current_game.encounter)->area.spellcasting_blocked > 0) {
        reason = game_text(TEXT_SPELLS_BLOCKED);
    } else if (current_game.party.active->condition == CONDITION_PREVENTS_SPELL_ACTION ||
               current_game.party.active->active_in_combat == 0) {
        const char *suffix = NULL;
        if (action_mode == SPELL_ACTION_CAST)
            suffix = game_text(TEXT_CANNOT_CAST_SPELL);
        else if (action_mode == SPELL_ACTION_USE_ITEM)
            suffix = game_text(TEXT_CANNOT_USE_ITEM);
        else if (action_mode == SPELL_ACTION_MEMORIZE)
            suffix = game_text(TEXT_CANNOT_MEMORIZE);
        if (suffix) {
            snprintf(refusal, sizeof refusal, "%s%s", game_text(TEXT_SPELL_ACTION_BLOCKED_PREFIX), suffix);
            reason = refusal;
        }
    }

    if (reason == NULL)
        return true;

    show_character_message(current_game.party.active, reason, CAST_MESSAGE_COLOR, CAST_MESSAGE_MODE);
    return false;
}

/* Wait for the combat cast animation/sound and facing update before resolving the spell. */
static void play_combat_cast_animation(struct character *caster, uint8_t spell_id)
{
    populate_projectile_sprites(0x12);
    uint8_t x = (uint8_t)get_combatant_x(caster);
    uint8_t y = (uint8_t)get_combatant_y(caster);
    uint8_t dir = 0;
    while (!test_target_in_direction(x, y, (uint8_t)aim_target_x, (uint8_t)aim_target_y, dir))
        dir = (uint8_t)(dir + 1);

    update_combatant_direction(current_game.battlefield, caster, dir, 1, 0);
    set_sound_active_state(0);

    uint16_t sound = (spell_id == SPELL_SOUND_ALT_A) ? sound_command_b
                   : (spell_id == SPELL_SOUND_ALT_B) ? spell_sound_alt_b
                   : spell_sound_default;
    dispatch_sound_command(sound);

    animate_projectile_flight(x, y, (uint8_t)aim_target_x, (uint8_t)aim_target_y, 4, 30);
    set_sound_active_state(10);

    if (is_slot_in_viewport(current_game.battlefield, caster, 0)) {
        update_combatant_direction(current_game.battlefield, caster, caster->combat->direction_updates, 1, 1);
        update_combatant_direction(current_game.battlefield, caster, caster->combat->direction_updates, 0, 0);
    }
}

/* Ask whether to drop or abort an out-of-context camp spell. */
static void handle_noncombat_spell_prompt(uint8_t spell_id, bool *cancelled, uint8_t *show_name)
{
    if (spell_level_override_flag == 0) {
        print_text_at(1, 19, 10, spell_names[spell_id]);
        print_text_at(1, 20, 10, game_text(TEXT_CANT_CAST_HERE_PROMPT));
        if (prompt_yes_no(game_text(TEXT_YES_NO_PROMPT), 13, 15, 10) == 'Y')
            clear_first_matching_memorized_spell(&current_game, spell_id);
    } else {
        print_text_at(1, 19, 10, game_text(TEXT_CANT_USE_HERE_LINE1));
        print_text_at(1, 20, 10, game_text(TEXT_CANT_USE_HERE_LINE2));
        if (prompt_yes_no(game_text(TEXT_SPELL_USE_ITEM_ANYWAY), 13, 15, 10) == 'Y')
            *cancelled = true;
    }
    *show_name = 0;
}

/* Resolve a selected spell in camp or combat, consuming a slot unless overridden. */
void dispatch_selected_spell(uint8_t spell_id, uint8_t auto_mode, uint8_t show_name, bool *succeeded)
{
    struct character *caster = current_game.party.active;
    bool keep_trying = true;

    if (current_game.mode != COMBAT_GAME_MODE && spell_table[spell_id].camp_target_mode == 0) {
        handle_noncombat_spell_prompt(spell_id, succeeded, &show_name);
        keep_trying = false;
    }

    if (show_name != 0 && spell_level_override_flag == 0) {
        display_spell_name_by_game_mode(caster, game_text(TEXT_CASTS_PREFIX), spell_id);
    }

    while (keep_trying) {
        select_spell_targets_for_mode(spell_id, auto_mode, succeeded);
        if (*succeeded) {
            keep_trying = false;
            if (current_game.mode == COMBAT_GAME_MODE)
                play_combat_cast_animation(caster, spell_id);
            remove_all_effects_with_key_25(caster);
            if (spell_level_override_flag == 0)
                clear_first_matching_memorized_spell(&current_game, spell_id);
            current_game.current_spell = spell_id;
            invoke_spell_handler(spell_id);
            current_game.current_spell = 0;
            spell_area_effect_active = 0;
        } else if (current_game.mode != COMBAT_GAME_MODE) {
            keep_trying = false;
        } else {
            if (auto_mode == 0 &&
                prompt_yes_no(game_text(TEXT_ABORT_SPELL_PROMPT), 14, 10, 15) != 'Y') {
                continue;
            }
            show_timed_status_message(game_text(TEXT_SPELL_ABORTED));
            if (spell_level_override_flag == 0)
                clear_first_matching_memorized_spell(&current_game, spell_id);
            keep_trying = false;
        }
    }

    clear_mode_text_rectangle();
    if (current_game.mode == COMBAT_GAME_MODE)
        clear_display_rectangle(0, 23, 39, 23, CLEAR_LAYER_FRAME);
}

/* Cast a memorized spell in combat, or queue it when its casting time spans rounds. */
void cast_spell_in_combat(uint8_t spell_id, uint8_t auto_mode, bool *succeeded)
{
    struct character *caster = current_game.party.active;
    bool count_spells = 1;
    int16_t start_index = -1;
    *succeeded = false;

    if (spell_id == 0)
        spell_id = show_spell_list_and_select(0, 1, &start_index, &count_spells);

    if (spell_id > 0 && spell_table[spell_id].usable_in_combat == 0) {
        show_timed_status_message(game_text(TEXT_SPELL_NOT_IN_COMBAT));
        spell_id = 0;
    }

    if (auto_mode == 0) {
        draw_combat_view_layout();
        update_combatant_direction(current_game.battlefield, caster, 3, 1, 0);
        draw_combatant_status_box(caster);
    }

    if (spell_id == 0)
        return;

    uint8_t delay_rounds = (uint8_t)(spell_table[spell_id].casting_time / 3);
    if (delay_rounds == 0) {
        dispatch_selected_spell(spell_id, auto_mode, 1, succeeded);
        reset_combat_turn_state(caster);
        return;
    }

    *succeeded = true;
    show_character_message(caster, game_text(TEXT_BEGINS_CASTING),
                                  CAST_MESSAGE_COLOR, CAST_MESSAGE_MODE);
    caster->combat->pending_spell_index = spell_id;
    if (caster->combat->movement_left > delay_rounds)
        caster->combat->movement_left = (uint8_t)(caster->combat->movement_left - delay_rounds);
    else
        caster->combat->movement_left = 1;
}

/* Repeatedly prompt the active character to select and cast a memorized spell outside combat. */
void select_and_dispatch_memorized_spell(void)
{
    bool redraw = false;
    int16_t start_index = -1;
    selected_spell_target = NULL;

    if (check_spell_action_allowed(SPELL_ACTION_CAST)) {
        uint8_t spell_id = 0;
        do {
            bool count_spells = 0;
            spell_id = show_spell_list_and_select(0, 1, &start_index, &count_spells);
            if (spell_id != 0) {
                redraw = true;
                draw_tile_border(1, 17, 38, 22, 0);
                clear_display_rectangle(1, 17, 38, 22, CLEAR_LAYER_FRAME);
                bool ok = false;
                dispatch_selected_spell(spell_id, 0, 1, &ok);
                start_index = -1;
            } else if (count_spells != 0) {
                redraw = true;
            } else {
                show_character_message(current_game.party.active, game_text(TEXT_NO_SPELLS_MEMORIZED),
                                              CAST_MESSAGE_COLOR, CAST_MESSAGE_MODE);
            }
        } while (spell_id != 0);
    }

    if (redraw)
        redraw_screen_for_game_mode();
}

/* Empty spell handler installed for spell slots with no action. */
void spell_handler_noop(void)
{
}

/* Install the spell handler table and reset shared casting state. */
void install_spell_handlers(void)
{
    effect_removal_blocked = 0;
    spell_level_override_flag = 0;
    selected_spell_target = NULL;
    character_view_redraw_pending = 1;

    rebind_default_combat_callback();
    /* Spell handlers are statically bound by 0086:3413 slot. */
}
