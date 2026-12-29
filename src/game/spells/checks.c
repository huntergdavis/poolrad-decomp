#include "../common/runtime.h"
#include "../common/runtime.h"
#include <string.h>
struct name_row { enum text_id id; uint8_t length; };
static const struct name_row check_name_table_four[]={{TEXT_FOUR_ROW_NAME_MATCH_1,6},{TEXT_FOUR_ROW_NAME_MATCH_2,13},{TEXT_FOUR_ROW_NAME_MATCH_3,6},{TEXT_FOUR_ROW_NAME_MATCH_4,13}};
static const struct name_row check_name_table_eight[]={{TEXT_EIGHT_ROW_NAME_MATCH_1,3},{TEXT_EIGHT_ROW_NAME_MATCH_2,10},{TEXT_EIGHT_ROW_NAME_MATCH_3,6},{TEXT_EIGHT_ROW_NAME_MATCH_4,13},{TEXT_EIGHT_ROW_NAME_MATCH_5,9},{TEXT_EIGHT_ROW_NAME_MATCH_6,15},{TEXT_EIGHT_ROW_NAME_MATCH_7,6},{TEXT_EIGHT_ROW_NAME_MATCH_8,4}};
static const struct name_row check_penalty_name_table[]={{TEXT_NAME_PENALTY_MATCH_1,4},{TEXT_NAME_PENALTY_MATCH_2,11},{TEXT_NAME_PENALTY_MATCH_3,5},{TEXT_NAME_PENALTY_MATCH_4,10},{TEXT_NAME_PENALTY_MATCH_5,10},{TEXT_NAME_PENALTY_MATCH_6,10},{TEXT_NAME_PENALTY_MATCH_7,0},{TEXT_NAME_PENALTY_MATCH_8,13}};
static const struct name_row literal_name[]={{TEXT_CHECK_NAME_LITERAL_1,7},{TEXT_CHECK_NAME_LITERAL_2,5}};
static bool compare_short_text(const struct short_text *name, struct name_row row)
{
    return name->length == row.length && row.length <= sizeof name->text &&
           memcmp(name->text,game_text(row.id),row.length)==0;
}
#include <stdbool.h>
#include <stdint.h>







enum {
    CREATURE_TYPE_HUMAN = 1,
    CREATURE_TYPE_SPECIAL_4 = 4,
    CREATURE_TYPE_SPECIAL_9 = 9,
    CREATURE_TYPE_SPECIAL_10 = 0x0A,
    CREATURE_TYPE_SPECIAL_12 = 0x0C,
    /* The game meanings of these two shape flag values are not known yet. */
    SHAPE_FLAGS_FOR_NAME_BONUS = 1,
    SHAPE_FLAGS_FOR_NAME_PENALTY = 2,
    SHAPE_FLAG_MASK = 0x7F,
    SCALING_DAMAGE_FLAGS = 9, /* meaning not known yet */
    CATEGORY_CHECK_BONUS = 2,
    NAME_TABLE_FOUR_ROWS = 4,
    NAME_TABLE_EIGHT_ROWS = 8,
    NAME_PENALTY_TABLE_ROWS = 8,
    NAME_MATCH_PENALTY = 4,
    CHECK_OVERRIDE_BIT = 0x10,
    CHECK_LOWER_NIBBLE_MASK = 0x0F,
    BLINDNESS_PENALTY = 4
};

/* Remember a character's current combat target for spell checks. */
static struct character *cache_linked_target(const struct character *character)
{
    effect_target_character = character->combat->target;
    return effect_target_character;
}

/* Give the check roll and pending damage a bonus against creature type 4. */
void linked_category_check_plus_two(const struct character *character)
{
    struct character *target = cache_linked_target(character);
    if (target->creature_type == CREATURE_TYPE_SPECIAL_4) {
        modified_check_roll = (int8_t)((uint8_t)modified_check_roll + CATEGORY_CHECK_BONUS);
        current_game.pending_damage = (uint8_t)(current_game.pending_damage + CATEGORY_CHECK_BONUS);
    }
}

/* Scale the check roll and pending damage by the target's creature type. */
void linked_category_check_scaling(const struct character *character)
{
    struct character *target = cache_linked_target(character);
    uint8_t bonus = 0;

    if (target->creature_type == CREATURE_TYPE_SPECIAL_10)
        bonus = 1;
    else if (target->creature_type == CREATURE_TYPE_SPECIAL_9 ||
             target->creature_type == CREATURE_TYPE_SPECIAL_12)
        bonus = 2;
    else if (target->creature_type == CREATURE_TYPE_SPECIAL_4)
        bonus = 3;

    modified_check_roll = (int8_t)((uint8_t)modified_check_roll + bonus);
    current_game.pending_damage = (uint8_t)(current_game.pending_damage + bonus);
    /* Set the damage flags even when the target earns no bonus. */
    current_game.damage_flags = SCALING_DAMAGE_FLAGS;
}

/* Raise the check roll once per match in the selected target-name list. */
void increment_check_for_name_matches(const struct character *character,
                                      enum name_match_table table_kind)
{
    struct character *target = cache_linked_target(character);
    if (target->creature_type != CREATURE_TYPE_HUMAN ||
        target->combat_shape_flags != SHAPE_FLAGS_FOR_NAME_BONUS) {
        return;
    }

    const struct name_row *table = (table_kind == NAME_TABLE_FOUR)
        ? check_name_table_four
        : check_name_table_eight;
    uint8_t row_count = (table_kind == NAME_TABLE_FOUR)
        ? NAME_TABLE_FOUR_ROWS
        : NAME_TABLE_EIGHT_ROWS;

    for (uint8_t row = 0; row < row_count; ++row) {
        if (compare_short_text(&target->name, table[row]))
            modified_check_roll = (int8_t)((uint8_t)modified_check_roll + 1);
    }
}

/* Apply the -4 blindness penalty to check rolls, armor ratings, and saving throw roll. */
void apply_blindness_roll_and_armor_penalty(struct character *character)
{
    modified_check_roll = (int8_t)((uint8_t)modified_check_roll - BLINDNESS_PENALTY);
    character->armor_rating = (uint8_t)(character->armor_rating - BLINDNESS_PENALTY);
    character->alternate_armor_rating =
        (uint8_t)(character->alternate_armor_rating - BLINDNESS_PENALTY);
    saving_throw_roll = (uint8_t)(saving_throw_roll - BLINDNESS_PENALTY);
}

/* Penalize the check for each target-name match when the active human qualifies. */
void subtract_four_per_name_match(const struct character *character)
{
    struct character *target = cache_linked_target(character);
    if (current_game.party.active->creature_type != CREATURE_TYPE_HUMAN)
        return;
    if ((current_game.party.active->combat_shape_flags & SHAPE_FLAG_MASK) != SHAPE_FLAGS_FOR_NAME_PENALTY)
        return;

    for (uint8_t row = 0; row < NAME_PENALTY_TABLE_ROWS; ++row) {
        if (compare_short_text(&target->name, check_penalty_name_table[row]))
            modified_check_roll = (int8_t)((uint8_t)modified_check_roll - NAME_MATCH_PENALTY);
    }
}

/* Penalize the check once if the active human matches either name. */
void subtract_four_for_either_named_opponent(void)
{
    if (current_game.party.active->creature_type != CREATURE_TYPE_HUMAN)
        return;

    if (compare_short_text(&current_game.party.active->name, literal_name[0]) ||
        compare_short_text(&current_game.party.active->name, literal_name[1])) {
        modified_check_roll = (int8_t)((uint8_t)modified_check_roll - NAME_MATCH_PENALTY);
    }
}

/* Record the check override on the effect, or clear the upper flags for a zero roll without an override. */
void update_modified_roll_and_payload_flag(struct effect *effect)
{
    if (half_attack_round_flag == 0 && modified_check_roll == 0) {
        effect->parameter &= CHECK_LOWER_NIBBLE_MASK;
    } else if ((effect->parameter & CHECK_OVERRIDE_BIT) == 0) {
        modified_check_roll = -1;
        effect->parameter |= CHECK_OVERRIDE_BIT;
    }
}
