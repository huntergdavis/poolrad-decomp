#include "../common/runtime.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>







enum {
    MODE_APPLY = 0,
    COMBAT_GAME_MODE = 5,
    CONTROL_MESSAGE_COLOR = 10,

    CHARM_SPELL_ID = 0x0A,
    CHARM_EFFECT_ID = 0x0B,
    CHARM_MORALE_VALUE = 0xB3,
    CHARM_MORALE_ALT = 0xB2,
    CHARM_MORALE_RESET = 100,
    CHARM_SIDE_STORED = 0x20,
    CHARM_ORIGINAL_SIDE_MASK = 0x40,
    CHARM_ORIGINAL_SIDE_SHIFT = 6,
    CHARM_CASTER_SIDE_SHIFT = 7,
    CHARM_GAZE_EFFECT_VALUE = 12, /* meaning not known yet */
    ANIMATE_DEAD_ORIGINAL_SIDE_SHIFT = 4,

    ANIMATE_DEAD_EFFECT_ID = 0x20,
    ANIMATE_DEAD_CREATURE_TYPE = 4,
    ANIMATE_DEAD_MOVE_RATE = 6,
    ANIMATE_DEAD_BASE_MOVE_RESET = 12,
    CONDITION_DEAD = 6,

    SLEEP_EFFECT_ID = 0x35,
    HOLD_PERSON_SPELL_ID = 0x17,
    SNAKE_CREATURE_TYPE = 0x0E
};

/* Apply or remove the Charm Person side-change effect on a target character. */
void charm_person_side_state_callback(uint8_t mode, struct effect *node,
                                      struct character *target, uint8_t effect_id)
{
    (void)effect_id;

    if (mode != MODE_APPLY) {
        target->combat_side = (int8_t)((node->parameter & CHARM_ORIGINAL_SIDE_MASK)
                                      >> CHARM_ORIGINAL_SIDE_SHIFT);
        if (target->npc_morale == CHARM_MORALE_VALUE)
            target->npc_morale = 0;
        return;
    }

    if ((node->parameter & CHARM_SIDE_STORED) == 0) {
        uint8_t original_side_bits =
            (uint8_t)((int8_t)target->combat_side << CHARM_ORIGINAL_SIDE_SHIFT);
        node->parameter = (uint8_t)(node->parameter + CHARM_SIDE_STORED + original_side_bits);
        target->combat_side = (int8_t)(node->parameter >> CHARM_CASTER_SIDE_SHIFT);
        target->automatic_turn = 1;
        if (target->npc_morale <= 0x7F)
            target->npc_morale = CHARM_MORALE_VALUE;
        target->combat->target = NULL;
        count_active_characters_by_side(&current_game.party);
    }
    morale_score = CHARM_MORALE_RESET;
}

/* Clear Silence state and show a recovery notice if the target was silenced. */
void silence_target_state_callback(uint8_t mode, struct effect *node,
                                   struct character *target, uint8_t effect_id)
{
    (void)mode;
    (void)node;
    (void)effect_id;

    if (target->combat->item_commands != 0) {
        show_character_message(target, game_text(TEXT_SILENCE_RECOVERS),
                                      CONTROL_MESSAGE_COLOR, 1);
    }
    target->combat->item_commands = 0;
    target->combat->count_spells = 0;
}

/* End Animate Dead control on a character, restoring its original side and stats. */
void animate_dead_state_callback(uint8_t mode, struct effect *node,
                                 struct character *target, uint8_t effect_id)
{
    (void)mode;
    (void)effect_id;

    node->trigger_on_removal = 0;
    if (effect_removal_blocked == 0) {
        set_incapacitation_status(&current_game, 
            target, CONDITION_DEAD, game_text(TEXT_ANIMATE_DEAD_FALLS));
    }

    target->combat_side = (int8_t)(node->parameter >> ANIMATE_DEAD_ORIGINAL_SIDE_SHIFT);
    target->automatic_turn = 1;
    target->unknown_a = 0; /* meaning not known yet */
    target->sweep_target_limit = (uint8_t)target->class_levels[LEVEL_FIGHTER];
    target->base_movement_rate = ANIMATE_DEAD_BASE_MOVE_RESET;
    if (target->npc_morale == CHARM_MORALE_VALUE)
        target->npc_morale = 0;
    target->creature_type = 0;
}

/* Apply gaze-driven Charm Person if the caster can see and reach its combat target. */
void gaze_driven_charm_effect_application(uint8_t mode, struct effect *node,
                                          struct character *caster, uint8_t effect_id)
{
    (void)mode;
    (void)node;
    (void)effect_id;

    struct character *target = caster->combat->target;
    effect_target_character = target;

    int8_t target_x = (int8_t)get_combatant_x(target);
    int8_t target_y = (int8_t)get_combatant_y(target);
    if (!probe_target_with_temp_link(target, caster))
        return;

    int8_t caster_x = (int8_t)get_combatant_x(caster);
    int8_t caster_y = (int8_t)get_combatant_y(caster);
    uint16_t line_clear = 0;
    if (!trace_grid_line(current_game.battlefield,
            caster_x, caster_y, &target_x, &target_y, &line_clear)) {
        return;
    }

    show_character_message(caster, game_text(TEXT_CHARM_GAZE_USES),
                                  CONTROL_MESSAGE_COLOR, 0);
    populate_projectile_sprites(0x12);
    animate_projectile_flight(
        caster_x, caster_y,
        (uint8_t)get_combatant_x(target), (uint8_t)get_combatant_y(target),
        4, 45);

    current_game.current_spell = CHARM_SPELL_ID;
    uint8_t charm_parameter = (uint8_t)(((uint8_t)(int8_t)caster->combat_side
                                        << CHARM_CASTER_SIDE_SHIFT) + CHARM_GAZE_EFFECT_VALUE);
    uint8_t saved = roll_and_test_indexed_save_threshold(target, 4, -2);
    attach_effect_with_replacement(
        target, CHARM_EFFECT_ID, 0, charm_parameter, 1, true, saved != 0,
        game_text(TEXT_IS_CHARMED));

    struct effect *charm_node = NULL;
    if (effect_list_find(target, CHARM_EFFECT_ID, &charm_node))
        effect_dispatch(CHARM_EFFECT_ID, target, charm_node, MODE_APPLY);
}

/* Cast Charm Person on the single selected target if eligible. */
void cast_charm_person(void)
{
    struct character *target = spell_target_list[1];
    if (target->creature_type > 1 || target->combat_shape_flags > 1) {
        show_character_message(target, game_text(TEXT_CHARM_PERSON_UNAFFECTED),
                                      CONTROL_MESSAGE_COLOR, 1);
        return;
    }

    uint8_t level = select_spell_caster_level(current_game.current_spell);
    uint8_t charm_parameter = (uint8_t)(((uint8_t)(int8_t)current_game.party.active->combat_side
                                        << CHARM_CASTER_SIDE_SHIFT) + level);
    apply_spell_to_target_list(current_game.current_spell, charm_parameter, 1, 0, 0,
                               game_text(TEXT_IS_CHARMED));

    struct effect *charm_node = NULL;
    if (effect_list_find(target, CHARM_EFFECT_ID, &charm_node))
        effect_dispatch(CHARM_EFFECT_ID, target, charm_node, MODE_APPLY);
}

/* Return the Sleep hit-dice budget cost for one target. */
static uint8_t sleep_target_cost(const struct character *target)
{
    int8_t level = target->highest_class_level;
    if (level >= 0 && level <= 1)
        return 1;
    if (level == 2)
        return 2;
    if (level == 3)
        return 4;
    if (level == 4)
        return 6;
    if (level == 5)
        return (target->race == 0) ? 10 : 20;
    return 20;
}

/* Put eligible targets to sleep if their cost fits the remaining hit-dice budget. */
void cast_sleep_spell(void)
{
    spell_area_effect_active = 1;
    sleep_budget_remaining = roll_dice(4, 4, &poolrad_random_seed);
    uint8_t count = spell_target_count;

    for (uint8_t i = 1; i <= count; ++i) {
        struct character *target = spell_target_list[i];
        uint8_t cost = sleep_target_cost(target);
        last_sleep_target_cost = cost;

        struct effect *existing = NULL;
        bool drop = (target->condition == 1) ||
                    effect_list_find(target, SLEEP_EFFECT_ID, &existing) ||
                    (sleep_budget_remaining < cost);
        if (drop)
            spell_target_list[i] = NULL;
        else
            sleep_budget_remaining = (uint8_t)(sleep_budget_remaining - cost);
    }

    apply_spell_to_target_list(current_game.current_spell, 0, 0, 0, 0,
                               game_text(TEXT_FALLS_ASLEEP));
}

/* Return the saving throw penalty for the selected number of Hold targets. */
static int8_t hold_save_modifier(uint8_t target_count)
{
    if (target_count == 1)
        return (current_game.current_spell == HOLD_PERSON_SPELL_ID) ? -2 : -3;
    if (target_count == 2)
        return -1;
    return 0;
}

/* Apply Hold Person to each eligible target in reverse slot order. */
void cast_hold_person(void)
{
    const struct spell_row *row = &spell_table[current_game.current_spell];
    int8_t save_mod = hold_save_modifier(spell_target_count);

    for (uint8_t i = spell_target_count; i >= 1; --i) {
        struct character *target = spell_target_list[i];
        if (target == NULL)
            continue;

        if (i < spell_target_count) {
            set_sound_active_state(0);
            dispatch_sound_command(spell_sound_default);
            populate_projectile_sprites(0x12);
            animate_projectile_flight(
                (uint8_t)get_combatant_x(current_game.party.active),
                (uint8_t)get_combatant_y(current_game.party.active),
                (uint8_t)get_combatant_x(target),
                (uint8_t)get_combatant_y(target),
                4, 30);
            set_sound_active_state(10);
        }

        uint8_t saved = roll_and_test_indexed_save_threshold(
            target, row->save_category, save_mod);
        if (target->creature_type > 1 || target->combat_shape_flags > 1)
            saved = 1;

        uint16_t duration = compute_spell_duration_or_value(current_game.current_spell);
        uint8_t level = select_spell_caster_level(current_game.current_spell);
        attach_effect_with_replacement(
            target, row->effect_id, duration, level, 0,
            row->save_flag != 0, saved != 0, game_text(TEXT_IS_HELD));
    }
}

/* Charm snakes whose combined hit points fit within the caster's current HP. */
void cast_snake_charm(void)
{
    uint8_t budget = current_game.party.active->current_hp;
    uint8_t count = 0;

    for (struct character *member = current_game.party.members; member != NULL; member = member->next) {
        if (member->creature_type == SNAKE_CREATURE_TYPE && budget >= member->current_hp) {
            budget = (uint8_t)(budget - member->current_hp);
            ++count;
            spell_target_list[count] = member;
        }
    }

    sleep_budget_remaining = budget;
    spell_target_count = count;
    apply_spell_to_target_list(current_game.current_spell, 0, 0, 0, 0,
                               game_text(TEXT_IS_CHARMED));
}

/* Animate eligible dead humanoids near the caster up to the caster's level limit. */
void cast_animate_dead(void)
{
    spell_area_effect_active = 1;
    uint8_t remaining = select_spell_caster_level(current_game.current_spell);
    spell_target_count = 0;

    for (struct character *target = current_game.party.members;
         target != NULL && remaining > 0;
         target = target->next) {
        if (target->condition != CONDITION_DEAD || target->creature_type != 0)
            continue;

        if (!try_place_combat_slot(current_game.battlefield,
                target, get_combatant_x(target), get_combatant_y(target), 1)) {
            continue;
        }

        uint8_t caster_level = select_spell_caster_level(current_game.current_spell);
        uint8_t animation_parameter = (uint8_t)(((uint8_t)(int8_t)target->combat_side
                                                << ANIMATE_DEAD_ORIGINAL_SIDE_SHIFT) + caster_level);
        target->combat_side = current_game.party.active->combat_side;
        target->automatic_turn = 1;
        target->unknown_a = 2; /* meaning not known yet */
        target->sweep_target_limit = 0;
        target->base_movement_rate = ANIMATE_DEAD_MOVE_RATE;

        for (uint8_t i = 0; i < 21; ++i)
            target->memorized_spells[i] = 0;

        target->npc_morale = (target->npc_morale > 0x7F)
            ? CHARM_MORALE_ALT
            : CHARM_MORALE_VALUE;
        target->creature_type = ANIMATE_DEAD_CREATURE_TYPE;

        if (current_game.mode == COMBAT_GAME_MODE)
            target->combat->target = NULL;

        --remaining;
        if (try_get_up_from_downed(&current_game, target, target->maximum_hp)) {
            attach_effect_with_replacement(
                target, ANIMATE_DEAD_EFFECT_ID, 0, animation_parameter, 1,
                false, false, game_text(TEXT_IS_ANIMATED));
            target->condition = 1;
        }
    }
}
