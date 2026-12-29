#include "../common/runtime.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>






enum {
    EFFECT_MODE_REMOVE = 1,
    EFFECT_KEY_REMOVABLE_25 = 25, /* The effect's meaning is not known yet. */
    EFFECT_SIDE_PARAMETER_MASK = 0x10,
    EFFECT_SIDE_PARAMETER_SHIFT = 4,
    EFFECT_CHUNK_SIZE = 10,
    EFFECT_REST_MODE = 2,
    EFFECT_CHECK_SELECTOR = 9, /* The selector's meaning is not known yet. */
    EFFECT_MESSAGE_COLOR = 10,
    EFFECT_MESSAGE_MODE = 1
};

/* Find the first active effect matching effect_number and store it in *found. */
bool effect_list_find(const struct character *character, uint8_t effect_number,
                      struct effect **found)
{
    assert(character != NULL && found != NULL);

    *found = character->effects;
    while (*found != NULL) {
        if ((*found)->number == effect_number)
            return true;
        *found = (*found)->next;
    }
    return false;
}

/* Allocate and append a new effect node to the tail of a character's effect list. */
struct effect *effect_list_append(struct character *character, uint8_t effect_number,
                                  uint16_t time_left, uint8_t parameter,
                                  uint8_t trigger_on_removal)
{
    assert(character != NULL);

    struct effect *node = malloc(sizeof(*node));
    assert(node != NULL);

    if (character->effects == NULL) {
        character->effects = node;
    } else {
        struct effect *tail = character->effects;
        while (tail->next != NULL)
            tail = tail->next;
        tail->next = node;
    }

    node->next = NULL;
    node->number = effect_number;
    node->time_left = time_left;
    node->parameter = parameter;
    node->trigger_on_removal = trigger_on_removal;
    return node;
}

/* Remove a specific effect node (or the first matching effect_number) and free it. */
void effect_list_remove(struct character *character, uint8_t effect_number, struct effect *node)
{
    assert(character != NULL);

    if (node == NULL) {
        node = character->effects;
        while (node != NULL && node->number != effect_number)
            node = node->next;
    }
    if (node == NULL)
        return;

    /* Removal dispatches the caller's effect_number, which need not match node->number. */
    if (node->trigger_on_removal != 0)
        effect_dispatch(effect_number, character, node, EFFECT_MODE_REMOVE);

    if (character->effects == node) {
        character->effects = node->next;
    } else {
        struct effect *prev = character->effects;
        while (prev != NULL && prev->next != node)
            prev = prev->next;
        /* A supplied effect must belong to this character's list. */
        assert(prev != NULL);
        prev->next = node->next;
    }
    free(node);
}

/* Append an effect with trigger_on_removal set unless the removal-blocked flag is raised. */
bool append_effect_if_unblocked(struct character *character, uint8_t effect_number,
                                uint16_t time_left, uint8_t parameter)
{
    if (effect_removal_blocked != 0)
        return false;

    effect_list_append(character, effect_number, time_left, parameter, 1);
    return true;
}

/* Raise check rolls when an effect parameter bit matches the character's side; else lower them. */
void update_effect_counters_by_side_match(struct character *target, const struct effect *node,
                                          uint8_t bonus)
{
    /* bonus is unused; readable 12B2 and 0C06 fix the adjustment at +1/-1. */
    (void)bonus;
    uint8_t effect_side = (node->parameter & EFFECT_SIDE_PARAMETER_MASK)
        >> EFFECT_SIDE_PARAMETER_SHIFT;
    if (target->combat_side == (int8_t)effect_side) {
        {
            struct saving_throw_state pair={saving_throw_roll,(int8_t)modified_check_roll};
            adjust_saving_and_check_rolls(&pair,1);
            saving_throw_roll=pair.saving_throw_roll;
            modified_check_roll=(uint8_t)pair.modified_check_roll;
        }
    } else {
        modified_check_roll = (int8_t)((uint8_t)modified_check_roll - 1);
        saving_throw_roll = (uint8_t)(saving_throw_roll - 1);
    }
}

/* Find the tail node of a character's effect list, or NULL if empty. */
static struct effect *effect_list_tail(struct effect *head)
{
    if (head == NULL)
        return NULL;
    while (head->next != NULL)
        head = head->next;
    return head;
}

/* Find the node preceding target in the list, or head if target is the head. */
static struct effect *find_predecessor(struct effect *head, const struct effect *target)
{
    struct effect *prev = head;
    while (prev != NULL && prev != target && prev->next != target)
        prev = prev->next;
    return prev;
}

/* Start tracking every party member outside rest; during rest, check who is still tracked. */
static bool prepare_rest_effect_flags(void)
{
    if (current_game.mode != EFFECT_REST_MODE) {
        memset(member_effect_active_flags, 1, sizeof member_effect_active_flags);
        return true;
    }

    for (uint16_t i = 1; i <= current_game.party.size; ++i) {
        if (member_effect_active_flags[i - 1] != 0)
            return true;
    }
    return false;
}

/* Convert a time-column count and base amount into total duration ticks. */
static uint16_t compute_duration_ticks(uint8_t unit_count, uint8_t base_amount)
{
    uint16_t total = base_amount;
    for (int8_t step = (int8_t)unit_count; step > 1; --step)
        total = (uint16_t)(total * time_column_thresholds[step - 1]);
    return total;
}

/* Advance one party member's active effects by chunk ticks up to the initial tail. */
static void tick_member_effects(struct character *member, uint8_t member_index, uint8_t chunk)
{
    if (member_effect_active_flags[member_index - 1] == 0)
        return;

    member_effect_active_flags[member_index - 1] = 0;

    struct effect *cur = member->effects;
    struct effect *tail = effect_list_tail(member->effects);
    struct effect *prev = member->effects;
    bool at_tail = false;

    while (cur != NULL && !at_tail) {
        if (cur == tail)
            at_tail = true;

        if (cur->time_left == 0) {
            cur = cur->next;
        } else if (chunk < cur->time_left) {
            cur->time_left = (uint16_t)(cur->time_left - chunk);
            member_effect_active_flags[member_index - 1] = 1;
            cur = cur->next;
        } else {
            struct effect *next = cur->next;
            effect_list_remove(member, cur->number, cur);
            cur = (prev == member->effects) ? member->effects : next;
        }
        prev = find_predecessor(member->effects, cur);
    }

    while (cur != NULL) {
        if (cur->time_left > 0)
            member_effect_active_flags[member_index - 1] = 1;
        cur = cur->next;
    }
}

/* Count down active party effect durations in steps of up to ten ticks. */
void count_down_party_effect_durations(uint8_t unit_count, uint8_t base_amount)
{
    if (!prepare_rest_effect_flags())
        return;

    uint16_t remaining = compute_duration_ticks(unit_count, base_amount);
    while (remaining > 0) {
        uint8_t chunk = (remaining > EFFECT_CHUNK_SIZE) ? EFFECT_CHUNK_SIZE : (uint8_t)remaining;
        uint8_t member_index = 1;
        for (struct character *member = current_game.party.members; member != NULL; member = member->next) {
            tick_member_effects(member, member_index, chunk);
            ++member_index;
        }
        remaining = (remaining > EFFECT_CHUNK_SIZE)
            ? (uint16_t)(remaining - EFFECT_CHUNK_SIZE)
            : 0;
    }
}

/* Remove all instances of effect 25 from a character. */
void remove_all_effects_with_key_25(struct character *character)
{
    struct effect *node = NULL;
    while (effect_list_find(character, EFFECT_KEY_REMOVABLE_25, &node))
        effect_list_remove(character, EFFECT_KEY_REMOVABLE_25, node);
}

/* Remove the first matching effect node for each key in the selected table. */
void remove_effect_key_set(struct character *character, enum effect_removal_set set)
{
    const uint8_t *keys = (set == EFFECT_REMOVE_SET_SIXTEEN)
        ? effect_removal_keys_sixteen
        : effect_removal_keys_two;
    size_t count = (set == EFFECT_REMOVE_SET_SIXTEEN)
        ? sizeof effect_removal_keys_sixteen : sizeof effect_removal_keys_two;

    for (size_t i = 0; i < count; ++i)
        effect_list_remove(character, keys[i], NULL);
}

/* Remove one matching effect node after showing a notice if the character has it. */
bool remove_effect_with_message(struct character *character, uint8_t effect_number)
{
    struct effect *node = NULL;
    if (!effect_list_find(character, effect_number, &node))
        return false;

    show_character_message(character, game_text(TEXT_EFFECT_REMOVED),
                                  EFFECT_MESSAGE_COLOR, EFFECT_MESSAGE_MODE);
    effect_list_remove(character, effect_number, node);
    return true;
}

/* Decide whether the existing effect node should be replaced by a new duration. */
static bool should_replace_existing(const struct effect *existing, uint16_t new_duration)
{
    if (existing->time_left > 0 && new_duration > existing->time_left)
        return true;
    return new_duration == 0;
}

/* Apply an effect after resistance checks, replacing an existing effect when required. */
void attach_effect_with_replacement(struct character *character, uint8_t effect_number,
                                    uint16_t duration, uint8_t parameter,
                                    uint8_t trigger_on_removal, bool saved,
                                    bool check_save, const char *message)
{
    current_game.pending_effect = effect_number;
    dispatch_effect_sequence(character, EFFECT_CHECK_SELECTOR);

    if (current_game.pending_effect == 0 || (check_save && saved)) {
        show_character_message(character, game_text(TEXT_IS_UNAFFECTED),
                                      EFFECT_MESSAGE_COLOR, EFFECT_MESSAGE_MODE);
        return;
    }

    struct effect *existing = NULL;
    if (effect_list_find(character, effect_number, &existing) &&
        should_replace_existing(existing, duration)) {
        effect_list_remove(character, effect_number, existing);
    }

    effect_list_append(character, effect_number, duration, parameter, trigger_on_removal);
    if (message != NULL && message[0] != '\0') {
        display_message(character, message, EFFECT_MESSAGE_MODE);
        clear_mode_text_rectangle();
    }
}
