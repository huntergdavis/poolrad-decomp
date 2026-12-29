#include "../common/runtime.h"



#include <stddef.h>
#include <stdlib.h>

enum {
    COND_UNCONSCIOUS = 5,
    COND_DYING_ALT = 4,
    COND_PETRIFIED = 7,
    COND_TURNED_DESTROYED = 8,
    MAX_TURN_CAP = 6,
    TURN_CLERIC_MAX_DIRECT = 8,
    TURN_CLERIC_MID_MAX = 13,
    TURN_CATEGORY_MID = 9,
    TURN_CATEGORY_HIGH = 10,
    TURN_MAX_UNDEAD_TYPE = 13,
    BREATH_SKIP_CHANCE = 50,
    BREATH_EFFECT_KIND = 0x58,
    BLOOD_DRAIN_ITEM_EFFECT = 0x3A,
    BLOOD_DRAIN_SELF_EFFECT = 0x4B,
    ACID_SPIT_MAX_CHANCE = 25,
    ACID_SPIT_MAX_RANGE = 4,
    ACID_SPIT_EFFECT_A = 0x79,
    ACID_SPIT_EFFECT_B = 0x50,
    ITEM_REFLECTION_PART = 0x76,
    EFFECT_REFLECTION_CHECK = 0x7F,
    LINK_MATCH_DAMAGE_PLUS_ONE = 0x55,
    LINK_MATCH_ROLL_3D8 = 0x56,
    DAMAGE_FLAG_COUNT_MASK = 0x09,
    RAKE_HIT_MODE = 2,
    RAKE_COUNT = 2
};

/* Bandage the first unconscious party member; return true if any candidate existed. */
bool combat_bandage_action(struct game_state *game, bool perform)
{
    bool found = false;
    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        if (member->combat->beyond_party != 0 || member->combat_side != 0)
            continue;
        if (member->condition != COND_UNCONSCIOUS)
            continue;

        found = true;
        if (perform) {
            member->condition = COND_DYING_ALT;
            member->combat->condition_progress = 0;
            show_character_message(member, game_text(TEXT_BANDAGED), 10, 1);
            perform = false;
        }
    }
    return found;
}

/* Clear the display and guard if the combatant can still act, otherwise reset its turn. */
bool guard_or_reset_combatant(struct game_state *game, struct character *actor)
{
    (void)game;
    clear_mode_text_rectangle();
    if (is_character_helpless(actor) || has_ranged_weapon(actor) || actor->combat->turn_rank == 0)
        return reset_combat_turn_state(actor);
    return set_combatant_guarding(actor);
}

/* Set guarding on actor after resetting its other turn fields and show a notice. */
bool set_combatant_guarding(struct character *actor)
{
    bool result = reset_combat_turn_state(actor);
    actor->combat->guarding = 1;
    show_timed_status_message(game_text(TEXT_GUARDING));
    return result;
}

/* Map a cleric's level to the turning table column. */
static int select_turn_category(const struct character *cleric)
{
    int8_t level = cleric->class_levels[LEVEL_CLERIC];
    if (level >= 1 && level <= TURN_CLERIC_MAX_DIRECT)
        return level;
    if (level >= TURN_CATEGORY_MID && level <= TURN_CLERIC_MID_MAX)
        return TURN_CATEGORY_MID;
    return TURN_CATEGORY_HIGH;
}

/* Attempt to turn or destroy undead around the acting cleric. */
void try_turn_undead(struct game_state *game, struct character *cleric)
{
    show_character_message(cleric, game_text(TEXT_ATTEMPTS_TO_TURN), 10, 0);
    clear_status_row();
    delay_by_calibration();

    bool any_turned = false;
    bool stopped = false;
    cleric->combat->attempted_turning = 1;
    uint8_t destroy_cap = MAX_TURN_CAP;
    uint8_t remaining = roll_dice(1, 12, &poolrad_random_seed);
    uint8_t roll = roll_dice(1, 20, &poolrad_random_seed);
    int category = select_turn_category(cleric);

    while (!stopped && remaining > 0) {
        struct character *target = NULL;
        if (!find_turning_candidate(game->battlefield, cleric, &target))
            break;

        int8_t needed = turn_undead_table[target->unknown_a][category];
        if ((int)roll < abs((int)needed)) {
            stopped = true;
            continue;
        }

        any_turned = true;
        redraw_combat_slot_shape(target, 3, 0);
        draw_combatant_status_box(target);

        if (needed > 0) {
            target->combat->turned = 1;
            display_message(target, game_text(TEXT_TURNED_UNDEAD), true);
        } else {
            show_character_message(target, game_text(TEXT_DESTROYED_UNDEAD), 10, 0);
            clear_combat_slot_and_rebuild(game->battlefield, target);
            target->condition = COND_TURNED_DESTROYED;
            target->active_in_combat = 0;
        }

        if (destroy_cap > 0)
            destroy_cap = (uint8_t)(destroy_cap - 1);
        remaining = (uint8_t)(remaining - 1);
        if (remaining == 0 && destroy_cap > 0 && needed < 0)
            remaining = (uint8_t)(remaining + 1);
        clear_mode_text_rectangle();
    }

    if (!any_turned)
        show_timed_status_message(game_text(TEXT_TURN_FAILED));
    count_active_characters_by_side(&game->party);
    last_attack_hit = reset_combat_turn_state(cleric);
    clear_mode_text_rectangle();
}

/* Select the nearest unturned candidate with the lowest positive turn category byte. */
bool find_turning_candidate(const struct grid *grid, const struct character *actor,
                            struct character **selected_out)
{
    int8_t best_type = TURN_MAX_UNDEAD_TYPE;
    bool found = false;
    *selected_out = NULL;

    uint8_t count = filter_candidates_by_side(grid, actor, 0xFF);
    for (uint8_t i = 1; i <= count; i++) {
        struct character *cand = combat_slots[filtered_slot_ids[i]].actor;
        if (cand->combat->turned != 0)
            continue;

        int8_t kind = (int8_t)cand->unknown_a;
        if (kind > 0 && kind < best_type) {
            best_type = kind;
            *selected_out = cand;
            found = true;
        }
    }
    return found;
}

/* Clamp a breath target coordinate offset relative to the actor's coordinate. */
static void adjust_breath_coordinate(int8_t base, int8_t *coord)
{
    int offset = signed_word_sign((int)*coord - (int)base);
    *coord = (int8_t)(base + offset);
    if (*coord == base + 1)
        *coord = (int8_t)(*coord + 1);
}

/* Prepare and execute a breath area attack from actor using effect. */
void execute_breath_attack(struct game_state *game, struct character *actor,
                           struct effect *effect)
{
    if (half_attack_round_flag != 0 && roll_dice(1, 100, &poolrad_random_seed) <= BREATH_SKIP_CHANCE)
        return;

    int8_t ax = (int8_t)read_combat_slot_field(game->battlefield, actor, SLOT_FIELD_X);
    int8_t ay = (int8_t)read_combat_slot_field(game->battlefield, actor, SLOT_FIELD_Y);
    show_character_message(actor, game_text(TEXT_BREATHES), 10, 1);

    bool picked;
    select_spell_targets_for_mode(0x33, 1, &picked);
    adjust_breath_coordinate(ax, &aim_target_x);
    adjust_breath_coordinate(ay, &aim_target_y);
    remove_all_effects_with_key_25(actor);
    populate_projectile_sprites(0x13);
    animate_projectile_flight(ax, ay, aim_target_x, aim_target_y, 4, 0x32);

    bool hit_flag = false;
    apply_square_damage_after_save(aim_target_x, aim_target_y, actor->maximum_hp, 3, &hit_flag);
    trace_and_apply_line_area_effect(10, actor->maximum_hp, 3, false);

    if (effect->parameter > 0xFD) {
        effect->parameter = (uint8_t)(effect->parameter - 1);
    } else {
        effect_list_remove(actor, BREATH_EFFECT_KIND, effect);
    }
    reset_combat_turn_state(actor);
}

/* Apply a blood-drinking damage effect from actor using the given effect node. */
void apply_blood_drinking_effect(struct game_state *game, struct character *actor,
                                 struct effect *effect)
{
    struct character *target = combat_slots[effect->parameter].actor;
    effect_target_character = target;

    if (actor->active_in_combat == 0 || target->active_in_combat == 0) {
        effect_list_remove(target, BLOOD_DRAIN_ITEM_EFFECT, NULL);
        effect->trigger_on_removal = 0;
        effect_list_remove(actor, BLOOD_DRAIN_SELF_EFFECT, effect);
        return;
    }

    show_character_message(actor, game_text(TEXT_DRINKS_BLOOD), 10, 1);
    last_dice_count = 1;
    uint8_t amount = roll_dice_sum(1, 4);
    game->damage_flags = 0;
    apply_effect_scaled_damage(game, target, amount, 0, false);
    reset_combat_turn_state(actor);

    if (target->active_in_combat != 0 && (effect->time_left >> 4) > amount) {
        effect->time_left = (uint16_t)(effect->time_left - (uint16_t)(amount << 4));
        return;
    }
    effect_list_remove(actor, BLOOD_DRAIN_SELF_EFFECT, effect);
}

/* Animate a petrifying gaze beam between two combatants. */
static void animate_gaze_beam(const struct grid *grid,
                              const struct character *from,
                              const struct character *to)
{
    int8_t fx = (int8_t)read_combat_slot_field(grid, from, SLOT_FIELD_X);
    int8_t fy = (int8_t)read_combat_slot_field(grid, from, SLOT_FIELD_Y);
    int8_t tx = (int8_t)read_combat_slot_field(grid, to, SLOT_FIELD_X);
    int8_t ty = (int8_t)read_combat_slot_field(grid, to, SLOT_FIELD_Y);
    animate_projectile_flight(fx, fy, tx, ty, 4, 0x2D);
}

/* Check whether target carries a readied reflective item and reflect the gaze. */
static void maybe_reflect_gaze(struct game_state *game, struct character *attacker)
{
    for (struct item *item = effect_target_character->inventory; item != NULL; item = item->next) {
        if (item->readied == 0)
            continue;
        bool reflective = (item->name_parts[0] == ITEM_REFLECTION_PART ||
                           item->name_parts[1] == ITEM_REFLECTION_PART ||
                           item->name_parts[2] == ITEM_REFLECTION_PART);
        if (!reflective)
            continue;

        show_character_message(effect_target_character, game_text(TEXT_REFLECTS_GAZE), 12, 0);
        animate_gaze_beam(game->battlefield, effect_target_character, attacker);
        effect_target_character = attacker;
        return;
    }
}

/* Apply a petrifying gaze attack, checking for reflective equipment first. */
void apply_petrifying_gaze_effect(struct game_state *game, struct character *attacker)
{
    effect_target_character = attacker->combat->target;
    show_character_message(attacker, game_text(TEXT_PETRIFYING_GAZE), 10, 0);
    populate_projectile_sprites(0x12);
    animate_gaze_beam(game->battlefield, attacker, effect_target_character);

    struct effect *match = NULL;
    if (effect_list_find(attacker, EFFECT_REFLECTION_CHECK, &match))
        maybe_reflect_gaze(game, attacker);

    if (!roll_saving_throw(effect_target_character, 1, 0, NULL)) {
        set_incapacitation_status(game, effect_target_character, 7, game_text(TEXT_TURNED_TO_STONE));
    }
}

/* Adjust pending damage when the active member's weapon matches 0x55 or 0x56. */
void apply_weapon_link_damage_bonus(struct game_state *game, bool roll_3d8_mode)
{
    const struct item *weapon = game->party.active->readied[SLOT_WEAPON];
    if (!roll_3d8_mode) {
        if (weapon != NULL && weapon->type == LINK_MATCH_DAMAGE_PLUS_ONE) {
            last_dice_count = 1;
            game->pending_damage = (uint8_t)(roll_dice_sum(1, 6) + 1);
        }
        return;
    }

    if (weapon != NULL && weapon->type == LINK_MATCH_ROLL_3D8) {
        last_dice_count = 3;
        game->pending_damage = roll_dice_sum(3, 8);
    }
    if ((game->damage_flags & DAMAGE_FLAG_COUNT_MASK) != 0)
        game->pending_damage = (uint8_t)(game->pending_damage + last_dice_count);
}

/* Attempt a monster acid spit attack against its target when range and roll pass. */
void execute_acid_spit_effect(struct game_state *game, struct character *actor,
                              struct effect *effect)
{
    struct character *target = actor->combat->target;
    effect_target_character = target;

    if (roll_dice(1, 100, &poolrad_random_seed) > ACID_SPIT_MAX_CHANCE)
        return;
    if (read_halved_candidate_distance(game->battlefield, actor, target) >= ACID_SPIT_MAX_RANGE)
        return;

    reset_combat_turn_state(actor);
    show_character_message(actor, game_text(TEXT_SPITS_ACID), 10, 1);
    populate_projectile_sprites(0x17);

    int8_t ax = (int8_t)read_combat_slot_field(game->battlefield, actor, SLOT_FIELD_X);
    int8_t ay = (int8_t)read_combat_slot_field(game->battlefield, actor, SLOT_FIELD_Y);
    int8_t tx = (int8_t)read_combat_slot_field(game->battlefield, target, SLOT_FIELD_X);
    int8_t ty = (int8_t)read_combat_slot_field(game->battlefield, target, SLOT_FIELD_Y);
    animate_projectile_flight(ax, ay, tx, ty, 1, 0x1E);

    last_dice_count = 8;
    uint8_t dmg = roll_dice_sum(8, 4);
    bool saved = roll_saving_throw(target, 3, 0, NULL);
    apply_effect_scaled_damage(game, target, dmg, 2, saved);

    effect_list_remove(actor, ACID_SPIT_EFFECT_A, effect);
    effect_list_remove(actor, ACID_SPIT_EFFECT_B, NULL);
}

/* Configure a rake follow-up attack when the previous hit count equals two. */
void execute_rake_attack(struct game_state *game, struct character *actor)
{
    if (attack_hit_counts[1] != RAKE_HIT_MODE)
        return;

    struct character *target = actor->combat->target;
    if (target->active_in_combat == 0)
        return;

    actor->combat->attack_selector = RAKE_COUNT;
    actor->attacks[0].count = RAKE_COUNT;
    actor->attacks[0].dice = 2;
    actor->attacks[0].sides = 4;
    actor->attacks[0].modifier = 0;

    show_character_message(actor, game_text(TEXT_RAKES), 10, 1);
    bool unused_done = false;
    resolve_combat_weapon_attack(game, actor, target, false, NULL, &unused_done);
    reset_combat_turn_state(actor);
}
