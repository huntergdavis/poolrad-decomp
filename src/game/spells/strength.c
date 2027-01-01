#include "../common/runtime.h"



enum {
    MODE_EXPLORE = 2,
    MODE_COMBAT = 5,
    EFFECT_KEY_STRENGTH_ALT = 0x0C,
    EFFECT_KEY_STRENGTH = 0x26,
    EFFECT_PARAM_UNENCODED_LIMIT = 0x7F,
    EFFECT_PARAM_ENCODED_BIAS = 0x80,
    STRENGTH_EXCEPTIONAL_BASE = 18,
    STRENGTH_EXCEPTIONAL_MAX = 100,
    STRENGTH_FIXED_HIGH = 21,
    STRENGTH_ENCODE_OFFSET = 100,
    STRENGTH_DECODE_SPLIT = 101,
    EFFECT_KEY_HOLD_CHECK = 0x0C, /* shares key with EFFECT_KEY_STRENGTH_ALT; meaning not known yet */
    NOTICE_COLOR = 10,
    NOTICE_DELAY = 1
};

/* Return true when the effect key holds a stored Strength pair. */
static bool is_strength_effect(uint8_t effect_number)
{
    return effect_number == EFFECT_KEY_STRENGTH_ALT || effect_number == EFFECT_KEY_STRENGTH;
}

/* Decode an effect node's Strength pair and exchange it with a lower stored Strength pair if found. */
void exchange_strength_pair_from_effect(struct character *member, struct effect *source)
{
    if (source->parameter > EFFECT_PARAM_UNENCODED_LIMIT)
        return;

    uint8_t primary = 0;
    uint8_t secondary = 0;
    decode_strength_pair(source, &primary, &secondary);
    member->abilities.strength = primary;
    member->abilities.exceptional_strength = secondary;

    struct effect *best_node = NULL;
    uint8_t best_primary = 0;
    uint8_t best_secondary = 0;

    for (struct effect *node = member->effects; node != NULL; node = node->next) {
        if (!is_strength_effect(node->number) || node == source)
            continue;

        decode_strength_pair(node, &primary, &secondary);
        if (primary > best_primary || (best_primary == STRENGTH_EXCEPTIONAL_BASE &&
                                       secondary > best_secondary)) {
            best_primary = primary;
            best_secondary = secondary;
            best_node = node;
        }
    }

    if (best_node == NULL)
        return;

    best_node->parameter = encode_strength_pair(member->abilities.strength,
                                                member->abilities.exceptional_strength);
    member->abilities.strength = best_primary;
    member->abilities.exceptional_strength = best_secondary;
}

/* Remove one matching displaced Strength effect node when removing the 18/00 Strength boost. */
static void remove_matching_strength_effect(struct character *member)
{
    bool is_max = (member->abilities.strength == STRENGTH_EXCEPTIONAL_BASE &&
                   member->abilities.exceptional_strength == STRENGTH_EXCEPTIONAL_MAX);

    for (struct effect *node = member->effects; node != NULL; node = node->next) {
        if (node->number != EFFECT_KEY_STRENGTH)
            continue;

        uint8_t strength = 0;
        uint8_t exceptional = 0;
        decode_strength_pair(node, &strength, &exceptional);

        /* Original compares node->number (always 0x26) against 0x80 instead of node->parameter. */
        bool remove = (is_max && node->number < EFFECT_PARAM_ENCODED_BIAS) ||
                      (!is_max && strength == STRENGTH_EXCEPTIONAL_BASE &&
                       exceptional == STRENGTH_EXCEPTIONAL_MAX);
        if (remove) {
            effect_list_remove(member, EFFECT_KEY_STRENGTH, node);
            return;
        }
    }
}

/* Remove a displaced Strength effect or raise the character's Strength to 18/00 and append the Strength effect. */
void apply_strength_pair_or_remove(struct game_state *game, struct character *member,
                                   bool removing)
{
    if (removing) {
        remove_matching_strength_effect(member);
        return;
    }

    uint8_t displaced = 0;
    if (update_strength_pair(member, STRENGTH_EXCEPTIONAL_BASE,
                             STRENGTH_EXCEPTIONAL_MAX, &displaced)) {
        if (game->mode == MODE_COMBAT) {
            game->mode = MODE_EXPLORE;
            show_character_message(member, game_text(TEXT_STRENGTH_MAXED),
                                          NOTICE_COLOR, NOTICE_DELAY);
            game->mode = MODE_COMBAT;
        } else {
            show_character_message(member, game_text(TEXT_STRENGTH_MAXED),
                                          NOTICE_COLOR, NOTICE_DELAY);
        }
    }

    character_view_redraw_pending = 1;
    effect_list_append(member, EFFECT_KEY_STRENGTH, 0, displaced, 1);
}

/* Apply a spell-leveled 18/xx Strength pair and its alternate effect. */
void apply_spell_strength_pair(const struct game_state *game)
{
    static const uint8_t exceptional_by_level[6] = { 0, 1, 0x33, 0x4C, 0x5B, 0x64 };

    sleep_budget_remaining = STRENGTH_EXCEPTIONAL_BASE;
    uint8_t level = select_spell_caster_level(game->current_spell);
    if (level >= 1 && level <= 6)
        last_sleep_target_cost = exceptional_by_level[level - 1];

    uint8_t displaced = 0;
    if (update_strength_pair(spell_target_list[1], sleep_budget_remaining, last_sleep_target_cost, &displaced)) {
        show_character_message(spell_target_list[1], game_text(TEXT_STRENGTH_SPELL_CHANGED),
                                      NOTICE_COLOR, NOTICE_DELAY);
    }

    /* The original takes the target before it works out the duration. */
    struct character *target = spell_target_list[1];
    uint16_t duration = compute_spell_duration_or_value(game->current_spell);
    effect_list_append(target, EFFECT_KEY_STRENGTH_ALT, duration, displaced, 1);
}

/* Show a Strength reduction notice when the target is held and not protected by a save. */
void show_reduction_notice_if_held(void)
{
    if (spell_target_count == 0)
        return;
    if (roll_and_test_indexed_save_threshold(spell_target_list[1], 4, 0))
        return;
    if (!remove_effect_with_message(spell_target_list[1], EFFECT_KEY_HOLD_CHECK))
        return;

    show_character_message(spell_target_list[1], game_text(TEXT_STRENGTH_REDUCED_NOTICE),
                                  NOTICE_COLOR, NOTICE_DELAY);
}

/* Roll and apply the Strength spell bonus to the selected target and append the Strength effect. */
void spell_strength(const struct game_state *game)
{
    struct character *target = spell_target_list[1];
    uint8_t bonus = 0;

    if (target->class_levels[LEVEL_MAGIC_USER] > 0)
        bonus = roll_dice(1, 4, &poolrad_random_seed);
    if (target->class_levels[LEVEL_CLERIC] > 0 || target->class_levels[LEVEL_THIEF] > 0)
        bonus = roll_dice(1, 6, &poolrad_random_seed);
    if (target->class_levels[LEVEL_FIGHTER] > 0)
        bonus = roll_dice(1, 8, &poolrad_random_seed);

    uint8_t new_strength = (uint8_t)(target->abilities.strength + bonus);
    uint8_t new_exceptional = 0;

    if (new_strength > STRENGTH_EXCEPTIONAL_BASE) {
        if (target->class_levels[LEVEL_FIGHTER] > 0) {
            uint16_t exc = (uint16_t)((new_strength - STRENGTH_EXCEPTIONAL_BASE) * 10 +
                                      target->abilities.exceptional_strength);
            new_exceptional = (exc > STRENGTH_EXCEPTIONAL_MAX)
                                  ? STRENGTH_EXCEPTIONAL_MAX
                                  : (uint8_t)exc;
        }
        new_strength = STRENGTH_EXCEPTIONAL_BASE;
    }

    uint8_t displaced = 0;
    if (update_strength_pair(target, new_strength, new_exceptional, &displaced))
        show_character_message(target, game_text(TEXT_STRENGTH_CHANGED), NOTICE_COLOR, NOTICE_DELAY);

    uint16_t duration = compute_spell_duration_or_value(game->current_spell);
    effect_list_append(target, EFFECT_KEY_STRENGTH, duration, displaced, 1);
}

/* Apply a fixed Strength of 21/00 to the selected target and append the Strength effect. */
void spell_fixed_strength_pair(const struct game_state *game)
{
    uint8_t displaced = 0;
    if (update_strength_pair(spell_target_list[1], STRENGTH_FIXED_HIGH, 0, &displaced)) {
        show_character_message(spell_target_list[1], game_text(TEXT_FIXED_STRENGTH_CHANGED),
                                      NOTICE_COLOR, NOTICE_DELAY);
    }

    /* The original takes the target before it works out the duration. */
    struct character *target = spell_target_list[1];
    uint16_t duration = compute_spell_duration_or_value(game->current_spell);
    effect_list_append(target, EFFECT_KEY_STRENGTH, duration, displaced, 1);
}

/* Encode a Strength and exceptional Strength pair into a single compact byte. */
uint8_t encode_strength_pair(uint8_t strength, uint8_t exceptional)
{
    if (strength == STRENGTH_EXCEPTIONAL_BASE)
        return (uint8_t)(exceptional + 1);
    return (uint8_t)(strength + STRENGTH_ENCODE_OFFSET);
}

/* Decode an effect node's compact Strength byte into Strength and exceptional Strength values. */
void decode_strength_pair(const struct effect *effect, uint8_t *strength, uint8_t *exceptional)
{
    uint8_t raw = (uint8_t)(effect->parameter & EFFECT_PARAM_UNENCODED_LIMIT);
    if (raw <= STRENGTH_DECODE_SPLIT) {
        *strength = STRENGTH_EXCEPTIONAL_BASE;
        *exceptional = (uint8_t)(raw - 1);
    } else {
        *strength = (uint8_t)(raw - STRENGTH_ENCODE_OFFSET);
        *exceptional = 0;
    }
}

/* Update a character's Strength pair while preserving any displaced value in an effect node. */
bool update_strength_pair(struct character *member, uint8_t new_strength,
                          uint8_t new_exceptional, uint8_t *displaced_out)
{
    uint8_t old_strength = member->abilities.strength;
    uint8_t old_exceptional = member->abilities.exceptional_strength;

    bool reject = (new_strength < old_strength) ||
                  (new_strength == STRENGTH_EXCEPTIONAL_BASE &&
                   new_exceptional < old_exceptional);
    if (reject) {
        *displaced_out = (uint8_t)(encode_strength_pair(new_strength, new_exceptional) +
                                   EFFECT_PARAM_ENCODED_BIAS);
        return false;
    }

    struct effect *stored = NULL;
    for (struct effect *node = member->effects; node != NULL && stored == NULL; node = node->next) {
        if (is_strength_effect(node->number) && node->parameter < EFFECT_PARAM_ENCODED_BIAS)
            stored = node;
    }

    if (stored != NULL) {
        uint8_t encoded_old = encode_strength_pair(old_strength, old_exceptional);
        decode_strength_pair(stored, &old_strength, &old_exceptional);
        stored->parameter = (uint8_t)(encoded_old + EFFECT_PARAM_ENCODED_BIAS);
    }

    member->abilities.strength = new_strength;
    member->abilities.exceptional_strength = new_exceptional;
    rebuild_equipment_and_derived_fields(member);

    *displaced_out = encode_strength_pair(old_strength, old_exceptional);
    return true;
}
