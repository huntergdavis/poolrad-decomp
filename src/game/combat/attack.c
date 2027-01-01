#include "../common/runtime.h"
#include <stdlib.h>
#include <stdio.h>



#include <assert.h>
#include <stddef.h>

enum {
    REPORT_MODE_FLANK = 1,
    REPORT_MODE_BACKSTAB = 2,
    REPORT_MODE_HELPLESS = 3,
    COND_UNCONSCIOUS = 5,
    LARGE_SHAPE_THRESHOLD = 0x80,
    ITEM_TYPE_SPECIAL_AMMO = 0x2F,
    AMMO_NO_CLONE_EFFECT = 0x89,
    RESULT_PANEL_LEFT = 23,
    RESULT_PANEL_RIGHT = 38,
    RESULT_PANEL_COLOR = 10,
    MAX_CANDIDATES = 72
};

/* Return true if condition belongs to the given bitmap set (32 bytes / 256 bits). */
static bool condition_in_set(uint8_t condition, const uint8_t bitmap[32])
{
    return (bitmap[condition >> 3] & (1u << (condition & 7))) != 0;
}

/* Report the outcome of an attack, apply damage on hit, and run post-hit cleanup. */
void report_attack_outcome(struct game_state *game,
                           struct character *attacker,
                           struct character *target,
                           uint8_t mode,
                           uint8_t displayed_damage,
                           uint8_t applied_damage,
                           bool hit)
{
    const char *header = game_text(TEXT_ATTACKS);
    if (mode == REPORT_MODE_BACKSTAB)
        header = game_text(TEXT_BACKSTABS);
    else if (mode == REPORT_MODE_HELPLESS)
        header = game_text(TEXT_SLAYS_HELPLESS);

    show_character_message(attacker, header, RESULT_PANEL_COLOR, 0);

    uint8_t row = 12;
    print_character_name(target, RESULT_PANEL_LEFT, row, 0);
    row = (uint8_t)(row + 1);

    char hit_text[64];
    const char *detail = game_text(TEXT_MISSES);
    if (hit) {
        if (mode == REPORT_MODE_HELPLESS)
            detail = game_text(TEXT_IS_SLAIN);
        else {
            snprintf(hit_text, sizeof hit_text, "%s%u%s%s", game_text(TEXT_ATTACK_HIT_PREFIX),
                     (unsigned)displayed_damage, displayed_damage == 1 ? game_text(TEXT_ATTACK_HIT_SINGLE_POINT) : game_text(TEXT_ATTACK_HIT_MULTIPLE_POINTS),
                     game_text(TEXT_ATTACK_HIT_DAMAGE));
            detail = hit_text;
        }
        apply_character_damage(game, target, applied_damage);
    }

    char flank_text[82];
    if (mode == REPORT_MODE_FLANK) {
        snprintf(flank_text, sizeof flank_text, "%s%s", game_text(TEXT_ATTACK_FLANK_PREFIX), detail);
        detail = flank_text;
    }
    print_wrapped_text(RESULT_PANEL_LEFT, row, RESULT_PANEL_RIGHT,
                                 (uint8_t)(row + 3), RESULT_PANEL_COLOR, 1, detail);
    row = (uint8_t)(text_cursor_y + 1);

    if (applied_damage > 0) {
        target->combat->count_spells = 0;
        if (target->combat->pending_spell_index > 0) {
            delay_by_calibration();
            show_character_message(target, game_text(TEXT_SPELL_INTERRUPTED), 12, 1);
            clear_first_matching_memorized_spell(&current_game, target->combat->pending_spell_index);
            target->combat->pending_spell_index = 0;
        } else {
            delay_by_calibration();
        }
    } else {
        delay_by_calibration();
    }

    if (target->active_in_combat == 0) {
        show_character_message(target, game_text(TEXT_IS_DOWN), row, 0);
        row = (uint8_t)(row + 2);
        if (target->condition == COND_UNCONSCIOUS)
            print_text_at(RESULT_PANEL_LEFT, row, RESULT_PANEL_COLOR, game_text(TEXT_IS_DYING));
        if (condition_in_set(target->condition, death_slain_conditions))
            show_character_message(target, game_text(TEXT_IS_DEAD), row, 0);

        remove_effect_key_set(target, EFFECT_REMOVE_SET_SIXTEEN);
        dispatch_effect_sequence(target, 13);
        if (target->active_in_combat == 0)
            clear_combat_slot_and_rebuild(game->battlefield, target);
        else
            delay_by_calibration();
    }

    clear_mode_text_rectangle();
}

/* Trigger opportunity attacks from adjacent active enemies facing mover. */
void dispatch_adjacent_attacks(struct game_state *game, struct character *mover)
{
    uint8_t count = filter_candidates_by_side(game->battlefield, mover, 1);
    for (uint8_t i = 1; i <= count; i++) {
        if (mover->active_in_combat == 0)
            continue;

        struct character *attacker = combat_slots[filtered_slot_ids[i]].actor;
        if (attacker->combat->guarding == 0 || is_character_helpless(attacker))
            continue;

        int8_t mx = (int8_t)read_combat_slot_field(game->battlefield, mover, SLOT_FIELD_X);
        int8_t my = (int8_t)read_combat_slot_field(game->battlefield, mover, SLOT_FIELD_Y);
        redraw_combat_viewport(mx, my, 2, 8);

        attacker->combat->guarding = 0;
        accumulate_folded_direction_delta(game->battlefield, attacker, mover);

        bool unused_done = false;
        resolve_combat_weapon_attack(game, attacker, mover, false, NULL, &unused_done);
    }
}

/* Halve a half-attack count, incrementing first when the rounding flag bit is set. */
uint8_t halve_half_attack_count(uint8_t half_attacks)
{
    uint8_t adjusted = half_attacks;
    if ((half_attack_round_flag & 1) != 0)
        adjusted = (uint8_t)(adjusted + 1);
    return (uint8_t)(adjusted >> 1);
}

/* Recompute a combatant's working primary attack count for the current turn. */
void update_combat_attack_count(struct character *actor)
{
    uint8_t previous = actor->attacks[0].count;
    actor->attacks[0].count = actor->base_attacks[0].count;

    bool uses_item = false;
    struct item *selected_item = NULL;
    if (has_ranged_weapon(actor) && select_attack_item(actor, &selected_item)) {
        uses_item = true;
        uint8_t rate = item_type_table[actor->readied[SLOT_WEAPON]->type].ranged_rate;
        if (rate < 2)
            rate = 2;
        attack_count_input = rate;
    } else {
        attack_count_input = actor->attacks[0].count;
    }

    attack_count_effect_flag = 0;
    dispatch_effect_sequence(actor, 18);
    uint8_t next_count = halve_half_attack_count(attack_count_input);

    if (uses_item && selected_item != NULL) {
        uint8_t cap = selected_item->stack_count > 1 ? selected_item->stack_count : 1;
        if (cap < next_count)
            next_count = cap;
    }

    bool store = true;
    if (actor->combat->attack_started != 0 && next_count >= previous) {
        if ((int)next_count >= (int)previous * 2 || uses_item)
            store = false;
    }
    if (store)
        actor->attacks[0].count = next_count;
}

/* Sweep through eligible adjacent targets up to the combatant's sweep limit. */
bool attack_sweep_targets(struct game_state *game,
                          struct character *attacker,
                          struct character *initial_target)
{
    if (attacker->attacks[0].count >= attacker->combat->sweep_target_limit ||
        initial_target->highest_class_level != 0 ||
        read_halved_candidate_distance(game->battlefield, attacker, initial_target) != 1) {
        return false;
    }

    uint8_t count = filter_candidates_by_side(game->battlefield, attacker, 1);
    uint8_t eligible = 0;
    uint8_t target_index = 0;

    for (uint8_t i = 1; i <= count; i++) {
        struct character *cand = combat_slots[filtered_slot_ids[i]].actor;
        if (cand == initial_target)
            target_index = i;
        if (cand->highest_class_level == 0)
            eligible = (uint8_t)(eligible + 1);
    }

    if (eligible <= attacker->attacks[0].count)
        return false;
    if (eligible > attacker->combat->sweep_target_limit)
        eligible = attacker->combat->sweep_target_limit;

    show_character_message(attacker, game_text(TEXT_SWEEPS), 10, 1);

    /* Ensure the initial target occupies slot 1 before iterating. */
    filtered_slot_ids[target_index] = filtered_slot_ids[1];
    filtered_slot_ids[1] = find_combat_slot_index(game->battlefield, initial_target);

    for (uint8_t i = 1; i <= count && eligible > 0; i++) {
        struct character *target = combat_slots[filtered_slot_ids[i]].actor;
        if (target->highest_class_level != 0)
            continue;

        accumulate_folded_direction_delta(game->battlefield, attacker, target);
        attacker->attacks[0].count = 1;
        resolve_combat_weapon_attack(game, attacker, target, false, NULL, &last_attack_hit);
        eligible = (uint8_t)(eligible - 1);
    }
    return true;
}

/* Resolve an automatic hit against a helpless target. */
static void hit_helpless_target(struct game_state *game,
                                struct character *attacker,
                                struct character *target,
                                bool *done_out)
{
    dispatch_sound_command(blocked_sound_command);

    uint8_t selector = attacker->combat->attack_selector;
    while (attacker->attacks[selector - 1].count == 0) {
        selector = (uint8_t)(selector - 1);
        assert(selector > 0); /* original wraps past zero if both counts are zero */
    }
    attacker->combat->attack_selector = selector;
    attack_swing_counts[selector] = (uint8_t)(attack_swing_counts[selector] + 1);

    uint8_t lethal = (uint8_t)(target->current_hp + 5);
    report_attack_outcome(game, attacker, target, REPORT_MODE_HELPLESS, lethal, lethal, true);
    remove_all_effects_with_key_25(attacker);

    attacker->attacks[0].count = 0;
    attacker->attacks[1].count = 0;
    *done_out = true;
}

/* Switch attacker's primary dice to large-creature values when the target is large. */
static void adjust_weapon_for_target_size(struct character *attacker,
                                          const struct character *target)
{
    const struct item *weapon = attacker->readied[SLOT_WEAPON];
    if (weapon == NULL)
        return;

    uint8_t shape = target->combat_shape_flags;
    if (shape <= LARGE_SHAPE_THRESHOLD && (shape & 7) <= 1)
        return;

    const struct item_type_entry *info = &item_type_table[weapon->type];
    attacker->attacks[0].dice = info->large_damage_dice;
    attacker->attacks[0].sides = info->large_damage_sides;
    attacker->attacks[0].modifier = (int8_t)(attacker->attacks[0].modifier -
                                             info->damage_modifier +
                                             info->large_damage_modifier);
}

/* Compute target armor rating and attack report mode for directional modifiers. */
static uint8_t compute_target_armor(const struct grid *grid,
                                    struct character *attacker,
                                    struct character *target,
                                    bool flank_requested,
                                    uint8_t *report_mode_out)
{
    bool flank = flank_requested;
    uint8_t armor = 0;

    if (test_gated_direction_match(grid, attacker, target)) {
        armor = (uint8_t)(target->alternate_armor_rating - 2);
    } else {
        if (target->combat->direction_updates > 1 &&
            find_first_direction_between(grid, attacker, target) == target->combat->direction &&
            target->combat->folded_direction_total > 4) {
            flank = true;
        }
        armor = flank ? target->alternate_armor_rating : target->armor_rating;
    }

    add_directional_distance_bonuses(grid, attacker, target, &armor);

    *report_mode_out = 0;
    if (flank)
        *report_mode_out = REPORT_MODE_FLANK;
    if (test_gated_direction_match(grid, attacker, target))
        *report_mode_out = REPORT_MODE_BACKSTAB;
    return armor;
}

/* Resolve all remaining swings for one attack exchange and update done_out. */
void resolve_attack_hits(struct game_state *game,
                         struct character *attacker,
                         struct character *target,
                         bool flank_requested,
                         bool *done_out)
{
    *done_out = false;
    attack_hit_counts[1] = 0;
    attack_hit_counts[2] = 0;
    attack_swing_counts[1] = 0;
    attack_swing_counts[2] = 0;
    game->pending_damage = 0;
    attacker->combat->attack_started = 1;

    if (is_character_helpless(target)) {
        hit_helpless_target(game, attacker, target, done_out);
        if (*done_out)
            *done_out = reset_combat_turn_state(attacker);
        return;
    }

    adjust_weapon_for_target_size(attacker, target);
    rebuild_equipment_and_derived_fields(target);
    dispatch_effect_sequence(target, 11);

    uint8_t report_mode = 0;
    uint8_t target_armor = compute_target_armor(game->battlefield, attacker, target,
                                                flank_requested, &report_mode);

    bool any_hit = false;
    bool stopped = false;

    for (uint8_t selector = attacker->combat->attack_selector; selector >= 1; selector--) {
        while (attacker->attacks[selector - 1].count > 0 && !stopped) {
            attacker->attacks[selector - 1].count =
                (uint8_t)(attacker->attacks[selector - 1].count - 1);
            attacker->combat->attack_selector = selector;
            attack_swing_counts[selector] = (uint8_t)(attack_swing_counts[selector] + 1);

            bool hit = test_attack_roll_against_threshold(game, attacker, target, target_armor) ||
                       is_character_helpless(target);
            if (!hit)
                continue;

            attack_hit_counts[selector] = (uint8_t)(attack_hit_counts[selector] + 1);
            dispatch_sound_command(blocked_sound_command);
            any_hit = true;

            roll_and_dispatch_attack_damage(game, attacker, target, selector);
            report_attack_outcome(game, attacker, target, report_mode,
                                  game->pending_damage, game->pending_damage, true);

            if (target->active_in_combat != 0)
                dispatch_effect_sequence(attacker, (uint8_t)(selector + 1));
            if (target->active_in_combat == 0) /* The effect can down the target too. */
                stopped = true;
        }
    }

    if (!any_hit) {
        dispatch_sound_command(sound_miss_id);
        report_attack_outcome(game, attacker, target, report_mode, 0, 0, false);
    }

    *done_out = (attacker->attacks[0].count == 0 && attacker->attacks[1].count == 0);
    attacker->combat->sweep_target_limit = 0;

    if (*done_out)
        *done_out = reset_combat_turn_state(attacker);
}

/* Consume ammunition and optionally drop a recoverable copy into loot. */
static void consume_attack_ammo(struct character *attacker, struct item *ammo)
{
    if (ammo == NULL)
        return;

    if (ammo->stack_count > 0)
        ammo->stack_count = (uint8_t)(ammo->stack_count - attack_swing_counts[1]);

    if (ammo->stack_count != 0)
        return;

    if (has_melee_target_override(attacker) && ammo->effects[2] != AMMO_NO_CLONE_EFFECT) {
        struct item *dropped = malloc(sizeof *dropped);
        if (!dropped) abort();
        *dropped = *ammo;
        dropped->next = current_vm.treasure_items;
        current_vm.treasure_items = dropped;
        loot_stop_marker = dropped;
        dropped->readied = 0;
        remove_item_from_character(attacker, ammo);
        last_dropped_ammo = dropped;
    } else {
        remove_item_from_character(attacker, ammo);
    }
}

/* Orient attacker and target, animate the attack, resolve hits, and consume ammo. */
void resolve_combat_weapon_attack(struct game_state *game,
                                  struct character *attacker,
                                  struct character *target,
                                  bool flank_requested,
                                  struct item *ammo,
                                  bool *done_out)
{
    struct grid *grid = game->battlefield;

    if (target->combat->direction_updates < 3 && !flank_requested) {
        uint8_t dir = find_first_direction_between(grid, target, attacker);
        if (is_slot_in_viewport(grid, target, false))
            update_combatant_direction(grid, target, dir, 0, 0);
        else
            target->combat->direction = dir;
    }

    uint8_t attack_dir = find_first_direction_between(grid, attacker, target);
    draw_combatant_status_box(attacker);
    update_combatant_direction(grid, attacker, attack_dir, 1, 0);
    attacker->combat->target = target;
    delay_milliseconds(100);

    if (ammo != NULL)
        draw_projectile_flight(attacker, target, ammo);
    if (attacker->readied[SLOT_WEAPON] != NULL &&
        attacker->readied[SLOT_WEAPON]->type == ITEM_TYPE_SPECIAL_AMMO) {
        draw_projectile_flight(attacker, target, attacker->readied[SLOT_WEAPON]);
    }

    *done_out = true;
    if (attacker->attacks[0].count > 0 || attacker->attacks[1].count > 0) {
        struct character *saved_attacker = current_attacker;
        current_attacker = attacker;

        resolve_attack_hits(game, attacker, target, flank_requested, done_out);
        consume_attack_ammo(attacker, ammo);
        rebuild_equipment_and_derived_fields(attacker);

        current_attacker = saved_attacker;
    }

    if (*done_out)
        *done_out = reset_combat_turn_state(attacker);

    if (is_slot_in_viewport(grid, attacker, false)) {
        update_combatant_direction(grid, attacker, attacker->combat->direction, 1, 1);
        update_combatant_direction(grid, attacker, attacker->combat->direction, 0, 0);
    }
}
