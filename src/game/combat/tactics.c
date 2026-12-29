#include "../common/runtime.h"



#include <assert.h>
#include <stddef.h>

enum {
    COMMON_PATTERNS = 4,
    RARE_ROLL = 8,
    ANY_DIRECTION = 0xFF,
    NEIGHBOR_ROW = 3,
    FIRST_SPELL_LEVEL = 7,
    PICKS_PER_LEVEL = 3,
    MORALE_ENABLED = 0x80,
    SCORE_LIMIT = 102,
    MORALE_CHECK_CODE = 17,
    MORALE_EVENT_A = 74,
    MORALE_EVENT_B = 75,
    INTELLIGENCE_LIMIT = 5,
    HAND_LIMIT = 3,
    TARGET_DEPENDENT_TYPE = 85,
    CHECK_ALIGNMENT = 132,
    REJECTED_EFFECT = 83,
    ALIGNMENT_MASK = 15,
    WEAPON_KIND = 0,
    SECOND_KIND = 1,
    SECOND_SLOT = 1,
    FIRST_ALTERNATE = 11,
    LAST_ALTERNATE = 12,
    FLAG_USE_FIRST = 0x01,
    FLAG_ADJUST_SCORE = 0x08,
    FLAG_GROUP_B_ONLY = 0x08,
    FLAG_ALSO_GROUP_B = 0x10,
    FLAG_SPECIAL_PAIR = 0x14,
    FLAG_USE_LAST = 0x80,
    NO_ALTERNATE_NEEDED = 0x0A,
    NO_DIRECTION = 8,
    ACTION_CHECK_CODE = 14,
    STOP_RANK = 20,
    TRY_LIMIT = 20,
    ATTACK_MODE = 2,
    VAR_B_MORALE_BASE = 4
};

struct equip_choice {
    struct item *item;
    uint8_t score;
};

struct equip_choices {
    struct equip_choice regular;
    struct equip_choice alternate;
    struct equip_choice second;
};

/* Keep most common movement patterns; rare patterns always get rerolled. */
static uint8_t next_movement_pattern(uint8_t pattern)
{
    if (pattern != 0 && pattern <= COMMON_PATTERNS && roll_dice(1, 4, &poolrad_random_seed) != 1)
        return pattern;
    if (roll_dice(1, 8, &poolrad_random_seed) == RARE_ROLL)
        return (uint8_t)(COMMON_PATTERNS + roll_dice(1, 2, &poolrad_random_seed));
    return roll_dice(1, COMMON_PATTERNS, &poolrad_random_seed);
}

/* Resolve pending actions before choosing equipment and ordinary attacks. */
static void take_turn_actions(struct game_state *game, struct character *actor)
{
    if (select_and_use_eligible_item(actor)) {
        reset_combat_turn_state(actor);
        return;
    }
    if (actor->combat->pending_spell_index != 0) {
        bool done = false;
        dispatch_selected_spell(actor->combat->pending_spell_index, true, true, &done);
        reset_combat_turn_state(actor);
        return;
    }
    if (attempt_turning_if_eligible(actor)) {
        reset_combat_turn_state(actor);
        return;
    }
    if (select_and_cast_combat_spell(game, actor))
        return;

    select_and_ready_combat_equipment(game->battlefield, actor);
    if (handle_combat_turn_keys(game, actor))
        return;

    for (;;) {
        if (retain_or_select_combat_target(game->battlefield, actor, ANY_DIRECTION, 1, 0) &&
            actor->combat->turn_rank > 0) {
            if (select_and_execute_combat_action(game, actor))
                return;
        } else if (guard_or_reset_combatant(game, actor)) {
            return;
        }
    }
}

/* Run an automatic combat turn, checking morale and dispatching actions. */
void run_combatant_turn_actions(struct game_state *game, struct character *actor)
{
    bool done = handle_combat_turn_keys(game, actor);
    clear_status_row();
    clear_mode_text_rectangle();
    if (actor->active_in_combat == 0)
        done = reset_combat_turn_state(actor);

    actor->combat->movement_pattern = next_movement_pattern(actor->combat->movement_pattern);
    if (!done)
        done = check_combat_morale(game, actor);
    if (actor->combat->alternate_movement != 0 && actor->combat->turned == 0)
        show_character_message(actor, game_text(TEXT_MORALE_BROKEN), 10, 1);
    if (!done)
        take_turn_actions(game, actor);
}

/* Check a spell target row's level limit, shortcuts, and filtered slot origins. */
bool test_target_row_eligibility(const struct grid *grid, struct character *actor,
                                 uint8_t row, uint8_t level)
{
    if (level > spell_table[row].target_level_limit)
        return false;

    if (row == NEIGHBOR_ROW) {
        struct character *neighbor = NULL;
        if (select_neighbor_ally_or_fallback(grid, actor, &neighbor))
            return true;
    } else if (spell_table[row].target_filter == 0) {
        return true;
    }

    uint8_t range = compute_spell_scaled_range(row);
    uint8_t count = filter_candidates_by_side(grid, actor, range);
    if (count == 0)
        return false;
    if (spell_table[row].target_radius == 0)
        return true;

    for (uint8_t i = 1; i <= count; i++) {
        uint8_t slot = filtered_slot_ids[i];
        if (candidate_side_differs(grid, combat_slots[slot].x, combat_slots[slot].y, row))
            return false;
    }
    return true;
}

/* Pick a memorized spell with replacement, lowering the tier after every three misses. */
bool select_and_cast_combat_spell(struct game_state *game, struct character *actor)
{
    uint8_t spells[sizeof(actor->memorized_spells)];
    uint8_t count = 0;
    if (actor->combat->count_spells != 0) {
        for (size_t i = 0; i < sizeof(spells); i++) {
            if (actor->memorized_spells[i] != 0)
                spells[count++] = actor->memorized_spells[i];
        }
    }

    /* Even a combatant with no spells consumes this roll. */
    uint8_t rounds = roll_dice(1, FIRST_SPELL_LEVEL, &poolrad_random_seed);
    if (count == 0 || (actor->npc_morale < MORALE_ENABLED && !combat_toggle_flag))
        return false;
    if (side_active_character_count[is_character_on_side_zero(actor)] == 0)
        return false;

    for (uint8_t round = 0; round < rounds; round++) {
        for (uint8_t pick = 0; pick < PICKS_PER_LEVEL; pick++) {
            uint8_t spell = spells[roll_dice(1, count, &poolrad_random_seed) - 1];
            if (test_target_row_eligibility(game->battlefield, actor, spell,
                                            (uint8_t)(FIRST_SPELL_LEVEL - round))) {
                bool result = false;
                cast_spell_in_combat(spell, true, &result);
                return result;
            }
        }
    }
    return false;
}

/* Return the effective weapon reach (minimum 1). */
static uint8_t weapon_reach(const struct character *actor)
{
    const struct item *weapon = actor->readied[SLOT_WEAPON];
    uint8_t value = (weapon != NULL) ? item_type_table[weapon->type].range : 0;
    return value > 1 ? (uint8_t)(value - 1) : 1;
}

/* Keep the stored target only if it passes target and line-of-sight range checks. */
static struct character *validate_stored_target(const struct grid *grid,
                                                struct character *actor,
                                                uint8_t range)
{
    struct character *target = actor->combat->target;
    if (target == NULL || target->active_in_combat == 0 ||
        target->combat_side == 0 || !probe_target_with_temp_link(target, actor)) {
        return NULL;
    }

    int8_t tx = (int8_t)read_combat_slot_field(grid, target, SLOT_FIELD_X);
    int8_t ty = (int8_t)read_combat_slot_field(grid, target, SLOT_FIELD_Y);
    int8_t ax = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_X);
    int8_t ay = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_Y);
    uint16_t distance = range;
    if (!trace_grid_line(grid, ax, ay, &tx, &ty, &distance))
        return NULL;
    return (distance / 2 <= range) ? target : NULL;
}

/* Choose a target from filtered slots, or step/swap equipment instead. */
static struct character *choose_new_target(struct game_state *game,
                                           struct character *actor,
                                           uint8_t range,
                                           bool *done_out)
{
    struct grid *grid = game->battlefield;
    uint8_t count = filter_candidates_by_side(grid, actor, range);
    if (count == 0) {
        if (retain_or_select_combat_target(game->battlefield, actor, ANY_DIRECTION, 0, 0))
            process_combatant_movement_step(game, actor);
        else
            *done_out = guard_or_reset_combatant(game, actor);
        return NULL;
    }

    struct character *target = combat_slots[filtered_slot_ids[roll_dice(1, count, &poolrad_random_seed)]].actor;
    if (has_ranged_weapon(actor) && !has_melee_target_override(actor) &&
        filter_candidates_by_side(grid, actor, 1) > 0) {
        select_and_ready_combat_equipment(grid, actor);
        *done_out = true;
        return NULL;
    }
    if (read_halved_candidate_distance(grid, actor, target) == 1 ||
        probe_target_with_temp_link(target, actor)) {
        return target;
    }
    return NULL;
}

/* Face target, verify legality, and execute the weapon attack. */
static bool execute_target_attack(struct game_state *game,
                                  struct character *actor,
                                  struct character *target,
                                  bool *done_out)
{
    struct grid *grid = game->battlefield;
    int8_t ax = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_X);
    int8_t ay = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_Y);
    redraw_combat_viewport(ax, ay, ATTACK_MODE, find_first_direction_between(grid, actor, target));

    if (attack_sweep_targets(game, actor, target)) {
        *done_out = reset_combat_turn_state(actor);
        return false;
    }
    accumulate_folded_direction_delta(game->battlefield, actor, target);

    struct item *ammo = NULL;
    if (has_ranged_weapon(actor)) {
        select_attack_item(actor, &ammo);
        if (has_melee_target_override(actor) &&
            read_halved_candidate_distance(grid, actor, target) == 1) {
            ammo = NULL;
        }
    }

    resolve_combat_weapon_attack(game, actor, target, false, ammo, done_out);
    if (*done_out)
        return true;
    if (target->active_in_combat == 0)
        *done_out = true;
    return false;
}

/* Move as needed and execute an automated combat action, returning true if the turn ended. */
bool select_and_execute_combat_action(struct game_state *game, struct character *actor)
{
    last_step_direction = NO_DIRECTION;
    stuck_step_count = 0;
    unknown_action_byte = 0; /* meaning not known yet */

    dispatch_effect_sequence(actor, ACTION_CHECK_CODE);
    if (actor->combat->turn_rank == 0)
        return true;

    bool ended = false;
    bool done = false;
    uint8_t tries = 0;

    while (!done && !ended) {
        if (actor->combat->alternate_movement != 0) {
            while (actor->combat->movement_left > 0 && actor->combat->turn_rank > 0 &&
                   actor->combat->turn_rank < STOP_RANK) {
                process_combatant_movement_step(game, actor);
            }
        }
        if (actor->combat->turn_rank == 0 || actor->combat->turn_rank == STOP_RANK)
            return true;

        tries = (uint8_t)(tries + 1);
        if (tries > TRY_LIMIT) {
            done = true;
            ended = guard_or_reset_combatant(game, actor);
        }

        uint8_t range = weapon_reach(actor);
        struct character *target = validate_stored_target(game->battlefield, actor, range);
        if (target == NULL)
            target = choose_new_target(game, actor, range, &done);
        if (target != NULL && execute_target_attack(game, actor, target, &done))
            ended = true;
    }
    return ended;
}

/* Resolve a failed morale check by fleeing or stopping depending on intelligence. */
static bool resolve_failed_morale(struct game_state *game, struct character *actor)
{
    uint8_t actor_speed = double_adjusted_movement_rate(actor);
    uint8_t max_enemy_speed = find_max_halved_movement_on_side(&game->party, actor);
    if (actor_speed <= max_enemy_speed / 2) {
        actor->combat->alternate_movement = 1;
        effect_list_remove(actor, MORALE_EVENT_A, 0);
        effect_list_remove(actor, MORALE_EVENT_B, 0);
        return false;
    }
    if (actor->abilities.intelligence <= INTELLIGENCE_LIMIT)
        return false;

    announce_and_remove_from_combat(game, actor, 4, game_text(TEXT_COMBAT_MORALE_SURRENDER));
    return reset_combat_turn_state(actor);
}

/* Check turning state and morale thresholds for actor, returning true if its turn ends. */
bool check_combat_morale(struct game_state *game, struct character *actor)
{
    actor->combat->alternate_movement = 0;
    remove_effect_key_set(actor, EFFECT_REMOVE_SET_TWO);

    if (actor->combat->turned != 0) {
        actor->combat->alternate_movement = 1;
        show_character_message(actor, game_text(TEXT_TURNED_FLEEING), 10, 1);
        return false;
    }
    if (actor->npc_morale < MORALE_ENABLED)
        return false;

    morale_score = (uint8_t)(2 * (actor->npc_morale - MORALE_ENABLED));
    if (morale_score > SCORE_LIMIT)
        morale_score = 0;
    dispatch_effect_sequence(actor, MORALE_CHECK_CODE);

    assert(actor->maximum_hp > 0);
    int injury = 100 - (100 * (int)actor->current_hp) / (int)actor->maximum_hp;
    if (morale_score != 0 && morale_score >= injury)
        return false;

    morale_score = party_hp_ratio_percent;
    dispatch_effect_sequence(actor, MORALE_CHECK_CODE);

    uint16_t threshold = (uint16_t)(100u - game->encounter.variables.unknown_b[VAR_B_MORALE_BASE]);
    if (morale_score != 0 && morale_score >= threshold && actor->combat_side != 0)
        return false;
    return resolve_failed_morale(game, actor);
}

/* Score a candidate weapon for actor, returning zero if rejected. */
uint8_t score_combat_weapon(const struct character *actor, const struct item *item)
{
    uint8_t type = item->type;
    const struct item_type_entry *info = &item_type_table[type];
    uint8_t hands = info->hands_required;

    if (actor->hands_in_use + hands > HAND_LIMIT || item->curse_marker != 0)
        return 0;
    if (item->effects[1] == REJECTED_EFFECT)
        return 0;
    if (item->effects[2] == CHECK_ALIGNMENT &&
        (item->effects[1] & ALIGNMENT_MASK) != (uint8_t)actor->alignment) {
        return 0;
    }

    int score = (int)info->damage_dice * (int)info->damage_sides;
    if (item->modifier > 0)
        score += 8 * item->modifier;
    if (info->damage_modifier > 0)
        score += 2 * info->damage_modifier;

    if (type == TARGET_DEPENDENT_TYPE) {
        const struct character *target = actor->combat->target;
        if (target != NULL && (int8_t)target->unknown_a > 0)
            score = 8;
    }
    if ((info->flags & FLAG_ADJUST_SCORE) != 0)
        score += 2 * ((int)info->ranged_rate - 1);
    if (hands <= 1)
        score += 3;
    return (uint8_t)score;
}

/* Replace best if the candidate's score is strictly higher (earlier entry wins ties). */
static void update_best_choice(struct equip_choice *best, struct item *item, uint8_t score)
{
    if (score > best->score) {
        best->item = item;
        best->score = score;
    }
}

/* Scan actor's inventory for the best regular, alternate, and secondary equipment. */
static struct equip_choices scan_combat_inventory(const struct character *actor)
{
    struct attack base = actor->base_attacks[0];
    struct equip_choices best = { .alternate = { NULL, 1 } };
    best.regular.score = (uint8_t)(base.dice * base.sides);
    if (base.modifier > 0)
        best.regular.score = (uint8_t)(best.regular.score + 2 * base.modifier);

    for (struct item *item = actor->inventory; item != NULL; item = item->next) {
        const struct item_type_entry *info = &item_type_table[item->type];
        if ((info->ready_class_mask & actor->ready_mask) == 0)
            continue;
        if (info->slot_code == WEAPON_KIND) {
            uint8_t score = score_combat_weapon(actor, item);
            if ((info->flags & (FLAG_GROUP_B_ONLY | FLAG_ALSO_GROUP_B)) != 0)
                update_best_choice(&best.alternate, item, score);
            if ((info->flags & FLAG_GROUP_B_ONLY) == 0)
                update_best_choice(&best.regular, item, score);
        } else if (info->slot_code == SECOND_KIND && item->modifier >= 0) {
            update_best_choice(&best.second, item, (uint8_t)(item->modifier + 1));
        }
    }
    return best;
}

/* Decide whether the alternate weapon overrides the regular weapon choice. */
static struct item *choose_best_weapon(const struct grid *grid,
                                       const struct character *actor,
                                       struct equip_choices best)
{
    struct item *alt_weapon = best.alternate.item;
    if (alt_weapon == NULL || best.alternate.score <= best.regular.score / 2)
        return best.regular.item;

    const struct item_type_entry *info = &item_type_table[alt_weapon->type];
    struct item *ammo = ((info->flags & FLAG_ALSO_GROUP_B) != 0) ? alt_weapon : NULL;
    if ((info->flags & FLAG_GROUP_B_ONLY) != 0) {
        if ((info->flags & FLAG_USE_FIRST) != 0)
            ammo = actor->readied[FIRST_ALTERNATE];
        if ((info->flags & FLAG_USE_LAST) != 0)
            ammo = actor->readied[LAST_ALTERNATE];
    }
    if (ammo == NULL && info->flags != NO_ALTERNATE_NEEDED)
        return best.regular.item;

    if (info->range > 1 && (info->flags & FLAG_SPECIAL_PAIR) == FLAG_SPECIAL_PAIR)
        return alt_weapon;
    return filter_candidates_by_side(grid, actor, 1) > 0 ? best.regular.item : alt_weapon;
}

/* Temporarily discount the hands used by an equipped item while comparing choices. */
static void discount_item_hands(struct character *actor, const struct item *item)
{
    if (item != NULL)
        actor->hands_in_use = (uint8_t)(actor->hands_in_use -
                                        item_type_table[item->type].hands_required);
}

/* Swap an equipment slot if uncursed and different; return true when a change occurred. */
static bool replace_readied_slot(struct character *actor, unsigned slot, struct item *choice)
{
    struct item *old = actor->readied[slot];
    if (old != NULL && (old == choice || old->curse_marker != 0))
        return false;
    if (old != NULL)
        toggle_item_readied(&current_game, old);
    rebuild_equipment_and_derived_fields(actor);
    if (slot == SLOT_WEAPON) {
        struct item *second = actor->readied[SECOND_SLOT];
        if (second != NULL && second->curse_marker == 0)
            discount_item_hands(actor, second);
    }
    if (choice != NULL)
        toggle_item_readied(&current_game, choice);
    return true;
}

/* Pick and ready the best available weapon and off-hand equipment for actor. */
void select_and_ready_combat_equipment(const struct grid *grid, struct character *actor)
{
    discount_item_hands(actor, actor->readied[SLOT_WEAPON]);
    discount_item_hands(actor, actor->readied[SECOND_SLOT]);

    struct equip_choices best = scan_combat_inventory(actor);
    struct item *weapon = choose_best_weapon(grid, actor, best);
    bool changed = replace_readied_slot(actor, SLOT_WEAPON, weapon);
    rebuild_equipment_and_derived_fields(actor);
    update_combat_attack_count(actor);

    if (actor->hands_in_use > 2) {
        struct item *second = actor->readied[SECOND_SLOT];
        struct item *to_remove = (second != NULL && second->curse_marker == 0) ? second : weapon;
        if (to_remove != NULL)
            toggle_item_readied(&current_game, to_remove);
        changed = true;
    } else if (actor->hands_in_use < 2) {
        if (replace_readied_slot(actor, SECOND_SLOT, best.second.item))
            changed = true;
    }

    rebuild_equipment_and_derived_fields(actor);
    if (changed)
        draw_combatant_status_box(actor);
}
