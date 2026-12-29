#include "../common/runtime.h"


#include <stddef.h>

enum {
    REFRESH_OPTION_BIT = 128,
    PARTY_INDEX_MASK = 127,
    ARMOR_SCORE_THRESHOLD = 60,
    ATTACK_SCORE_THRESHOLD = 39,
    SCORE_WEIGHT_ARMOR = 5,
    SCORE_WEIGHT_ATTACK = 5,
    SCORE_WEIGHT_MAGIC_USER = 8,
    SCORE_WEIGHT_CLERIC = 4,
    SCORE_DIVISOR = 10,
    PARTY_STAT_MIN_INIT = 255,
    THIEF_SKILL_QUERY_INDEX = 2,
    STAT_QUERY_THIEF_SKILL = ECL_VARS_BASE + 167,
    STAT_QUERY_MOVEMENT = ECL_VARS_BASE + 283,
    CLASS_CODE_MATCH_A = 4,
    CLASS_CODE_MATCH_B = 10,
    NPC_MORALE_FLAG_BIT = 0x80,
    NPC_ENEMY_SIDE_ID = 24,
    SEARCH_LAST_INCREMENTABLE = 81,
    SEARCH_NOT_FOUND = 255,
    SEARCH_BYTE_BASE = 23,
    SCAN_MEMORIZED_FIRST = 23,
    SCAN_MEMORIZED_END = 44,
    SCAN_TAGGED_SPELL_TIER = 44,
    SCAN_BASE_ATTACK_RATING = 45,
    SCAN_RACE = 46,
    SCAN_CLASS_CODE = 47,
    SCAN_AGE_LOW = 48,
    SCAN_AGE_HIGH = 49,
    SCAN_MAX_HP = 50,
    SCAN_KNOWN_FIRST = 51,
    SCAN_KNOWN_END = 107,
    BYTE_MASK = 0xFF,
    BYTE_BITS = 8
};

/* Select the active party member by masked index and optionally refresh the display and party flags. */
void ecl_select_active_party_record_by_index(struct ecl_vm *vm)
{
    struct game_state *game = vm->game;
    struct party *party = &game->party;

    vm->refresh_pending = 1;
    load_tagged_ecl_operands(vm, 1);
    uint8_t raw = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    bool want_refresh = (raw & REFRESH_OPTION_BIT) != 0;
    uint8_t target_index = (uint8_t)(raw & PARTY_INDEX_MASK);

    struct character *member = party->members;
    for (uint8_t i = 0; i < target_index && member; ++i)
        member = member->next;

    if (member)
        party->active = member;

    if (!want_refresh || !vm->refresh_char_zero || !vm->refresh_party_zero)
        return;

    if (vm->saved_refresh_char == party->active)
        vm->refresh_pending = 0;

    unlink_and_release_active_member(game, false, true);
    draw_party_status_list(party->active);
    vm->refresh_char_zero = 0;
    vm->refresh_party_zero = 0;
}

/* Compute one member's contribution to the ECL party strength score. */
static uint8_t member_strength_contribution(const struct character *member)
{
    uint16_t armor_excess = (member->armor_rating > ARMOR_SCORE_THRESHOLD)
        ? (uint16_t)(member->armor_rating - ARMOR_SCORE_THRESHOLD) : 0;
    uint16_t attack_excess = (member->attack_rating > ATTACK_SCORE_THRESHOLD)
        ? (uint16_t)(member->attack_rating - ATTACK_SCORE_THRESHOLD) : 0;
    uint16_t magic_user_level = (uint8_t)member->class_levels[LEVEL_MAGIC_USER];
    uint16_t cleric_level = (uint8_t)member->class_levels[LEVEL_CLERIC];

    uint16_t sum = (uint16_t)(member->current_hp
                              + (unsigned)SCORE_WEIGHT_ARMOR * armor_excess
                              + (unsigned)SCORE_WEIGHT_ATTACK * attack_excess
                              + (unsigned)SCORE_WEIGHT_MAGIC_USER * magic_user_level
                              + (unsigned)SCORE_WEIGHT_CLERIC * cleric_level);
    return (uint8_t)(sum / (unsigned)SCORE_DIVISOR);
}

/* Compute a weighted party strength score across all members and store its low byte at operand 1. */
void ecl_store_party_strength_score(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 1);

    uint8_t total = 0;
    for (const struct character *member = vm->game->party.members; member; member = member->next)
        total = (uint8_t)(total + member_strength_contribution(member));

    uint16_t destination = ecl_pack_word(vm->operand_low[1], vm->operand_high[1]);
    store_classified_ecl_value(vm, destination, total);
}

/* Store the min, max, mean, and effect-lookup results into the four caller-provided destinations. */
void store_party_query_results_in_ecl_variables(struct ecl_vm *vm,
                                                const uint16_t destinations[4],
                                                uint8_t min_val, uint8_t max_val,
                                                uint8_t mean_val, int8_t effect_result)
{
    store_classified_ecl_value(vm, destinations[0], min_val);
    store_classified_ecl_value(vm, destinations[1], max_val);
    store_classified_ecl_value(vm, destinations[2], mean_val);
    store_classified_ecl_value(vm, destinations[3], (uint16_t)(int16_t)effect_result);
}

/* Scan party members to find whether any carries the requested effect number. */
static void run_party_effect_query(struct ecl_vm *vm, const uint16_t destinations[4],
                                   uint8_t effect_key)
{
    int8_t found = 0;
    for (const struct character *member = vm->game->party.members; member && !found; member = member->next) {
        if (has_effect_number(member, effect_key))
            found = 1;
    }

    store_party_query_results_in_ecl_variables(vm, destinations, 0, 0, 0, found);
}

/* Compute min, max, and mean of one byte statistic across all party members. */
static void run_party_stat_query(struct ecl_vm *vm, const uint16_t destinations[4],
                                 bool use_movement)
{
    uint8_t minimum = PARTY_STAT_MIN_INIT;
    uint8_t maximum = 0;
    uint16_t sum = 0;
    uint8_t count = 0;

    for (const struct character *member = vm->game->party.members; member; member = member->next) {
        uint8_t value = use_movement ? member->movement_rate : member->thief_skills[THIEF_SKILL_QUERY_INDEX];
        count++;
        if (value < minimum)
            minimum = value;
        if (value > maximum)
            maximum = value;
        sum = (uint16_t)(sum + value);
    }

    /* An empty party triggers a divide error in the original; guard and report 0 here. */
    uint8_t mean = (count > 0) ? (uint8_t)(sum / count) : 0;
    store_party_query_results_in_ecl_variables(vm, destinations, minimum, maximum, mean, 0);
}

/* Query the party for an active effect or compute min, max, and mean of a member statistic. */
void ecl_query_party_statistics_or_sidecar(struct ecl_vm *vm)
{
    uint16_t destinations[4];

    load_tagged_ecl_operands(vm, 6);
    uint16_t selector = (vm->operand_tags[1] == ECL_TAG_ADDRESS)
        ? ecl_pack_word(vm->operand_low[1], vm->operand_high[1])
        : read_tagged_ecl_operand_value(vm, 1);
    uint8_t effect_key = (uint8_t)read_tagged_ecl_operand_value(vm, 2);

    for (int i = 0; i < 4; ++i)
        destinations[i] = ecl_pack_word(vm->operand_low[3 + i], vm->operand_high[3 + i]);

    if (selector == 0)
        run_party_effect_query(vm, destinations, effect_key);
    else if (selector == STAT_QUERY_THIEF_SKILL)
        run_party_stat_query(vm, destinations, false);
    else if (selector == STAT_QUERY_MOVEMENT)
        run_party_stat_query(vm, destinations, true);
}

/* Check whether any party member has class code 4 or 10 and store the match flag and 0. */
void ecl_store_party_byte_2f_match_results(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 2);

    uint8_t match_found = 0;
    for (const struct character *member = vm->game->party.members; member; member = member->next) {
        if ((uint8_t)member->class_code == CLASS_CODE_MATCH_A ||
            (uint8_t)member->class_code == CLASS_CODE_MATCH_B) {
            match_found = 1;
        }
    }

    uint16_t first_dest = ecl_pack_word(vm->operand_low[1], vm->operand_high[1]);
    uint16_t second_dest = ecl_pack_word(vm->operand_low[2], vm->operand_high[2]);
    store_classified_ecl_value(vm, first_dest, match_found);
    store_classified_ecl_value(vm, second_dest, 0);
}

/* Recruit an NPC by operand 1, set its packed morale from operand 2, and set combat side. */
void ecl_set_active_record_bytes_84_and_10e(struct ecl_vm *vm)
{
    struct game_state *game = vm->game;
    load_tagged_ecl_operands(vm, 2);

    uint8_t npc_id = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    add_npc_to_party(game, npc_id);

    uint8_t morale = (uint8_t)read_tagged_ecl_operand_value(vm, 2);
    struct character *active = game->party.active;
    active->npc_morale = (uint8_t)((morale >> 1) | (unsigned)NPC_MORALE_FLAG_BIT);
    active->combat_side = (npc_id == NPC_ENEMY_SIDE_ID) ? 1 : 0;

    rebuild_equipment_and_derived_fields(active);
    draw_party_status_list(active);
}

/* Read one byte from the character fields covered by ECL scan indices (callers pass 24..105). */
static uint8_t read_character_scan_byte(const struct character *member, uint8_t scan_index)
{
    if (scan_index >= SCAN_MEMORIZED_FIRST && scan_index < SCAN_MEMORIZED_END)
        return member->memorized_spells[scan_index - SCAN_MEMORIZED_FIRST];
    if (scan_index == SCAN_TAGGED_SPELL_TIER)
        return member->tagged_spell_tier;
    if (scan_index == SCAN_BASE_ATTACK_RATING)
        return member->base_attack_rating;
    if (scan_index == SCAN_RACE)
        return (uint8_t)member->race;
    if (scan_index == SCAN_CLASS_CODE)
        return (uint8_t)member->class_code;
    if (scan_index == SCAN_AGE_LOW)
        return (uint8_t)(member->age & (unsigned)BYTE_MASK);
    if (scan_index == SCAN_AGE_HIGH)
        return (uint8_t)(member->age >> BYTE_BITS);
    if (scan_index == SCAN_MAX_HP)
        return member->maximum_hp;
    if (scan_index >= SCAN_KNOWN_FIRST && scan_index < SCAN_KNOWN_END)
        return member->known_spells[scan_index - SCAN_KNOWN_FIRST];
    return 0;
}

/* Search the first party member's record bytes for operand 1 and store index and count. */
void ecl_store_party_record_byte_search_result(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 3);
    uint8_t key = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    /* The original keeps only the low byte of both packed destination addresses. */
    uint8_t index_dest_low = (uint8_t)ecl_pack_word(vm->operand_low[2], vm->operand_high[2]);
    uint8_t count_dest_low = (uint8_t)ecl_pack_word(vm->operand_low[3], vm->operand_high[3]);

    uint8_t result_index = 1;
    uint8_t record_count = 0;
    bool stop = false;

    for (const struct character *member = vm->game->party.members; member && !stop; member = member->next) {
        while (!stop) {
            if (read_character_scan_byte(member, (uint8_t)(SEARCH_BYTE_BASE + result_index)) == key) {
                stop = true;
            } else if (result_index <= SEARCH_LAST_INCREMENTABLE) {
                /* A miss at 81 still advances once to probe index 82. */
                result_index++;
            } else {
                result_index = SEARCH_NOT_FOUND;
                stop = true;
            }
        }
        record_count++;
    }

    store_classified_ecl_value(vm, index_dest_low, result_index);
    store_classified_ecl_value(vm, count_dest_low, record_count);
}
