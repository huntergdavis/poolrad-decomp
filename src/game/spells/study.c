#include "../common/runtime.h"
#include <assert.h>




enum {
    MEMORIZED_SLOT_COUNT = 21,
    ITEM_EFFECT_SLOTS = 3,
    SCROLL_KEPT_MIN_COUNT = 0xD2, /* below this the clear releases the scroll */
    PENDING_BIT = 0x80,
    SPELL_ID_MASK = 0x7F,
    TIER_NONE = 0,
    TIER_LOW = 4,
    TIER_HIGH = 6,
    TIER_HIGH_LEVEL_THRESHOLD = 2,
    MINUTES_PER_TIER = 60,
    MINUTES_PER_LEVEL = 15,
    STUDY_DELAY_PER_LEVEL = 3,
    STUDY_TICKS_PER_STEP = 12,
    MAX_SPELL_ID = 56
};

/* Accumulate the highest spell level and total spell levels for tagged entries. */
static void accumulate_tagged_entry(uint8_t entry, uint8_t *max_level, uint8_t *sum_levels)
{
    uint8_t level = spell_table[entry & SPELL_ID_MASK].level;
    if (level > *max_level)
        *max_level = level;
    *sum_levels = (uint8_t)(*sum_levels + level);
}

/* Score pending memorized spells and scroll spells, store the tier, and return study time in minutes. */
uint16_t compute_pending_study_time(struct character *member)
{
    uint8_t record_max = 0;
    uint8_t record_sum = 0;
    uint8_t item_max = 0;
    uint8_t item_sum = 0;

    for (uint8_t i = 0; i < MEMORIZED_SLOT_COUNT; i++) {
        uint8_t entry = member->memorized_spells[i];
        if (entry >= PENDING_BIT)
            accumulate_tagged_entry(entry, &record_max, &record_sum);
    }

    for (struct item *item = member->inventory; item != NULL; item = item->next) {
        if (!is_item_table_byte_in_range(item))
            continue;
        for (int i = 0; i < ITEM_EFFECT_SLOTS; i++) {
            uint8_t entry = item->effects[i];
            if (entry >= PENDING_BIT)
                accumulate_tagged_entry(entry, &item_max, &item_sum);
        }
    }

    uint8_t tier = TIER_NONE;
    if (record_sum > 0 || item_sum > 0)
        tier = TIER_LOW;
    if (record_max > TIER_HIGH_LEVEL_THRESHOLD || item_max > TIER_HIGH_LEVEL_THRESHOLD)
        tier = TIER_HIGH;

    member->tagged_spell_tier = tier;
    return (uint16_t)(tier * MINUTES_PER_TIER +
                      (record_sum + item_sum) * MINUTES_PER_LEVEL);
}

/* Clear all pending memorized spell slots and reset the character's tagged spell tier. */
void clear_pending_memorized_spells(struct character *member)
{
    for (uint8_t i = 0; i < MEMORIZED_SLOT_COUNT; i++) {
        if (member->memorized_spells[i] >= PENDING_BIT)
            member->memorized_spells[i] = 0;
    }
    member->tagged_spell_tier = 0;
}

/* Clear pending scribing high bits on all eligible inventory items for a character. */
void clear_pending_scribing_flags(struct character *member)
{
    for (struct item *item = member->inventory; item != NULL; item = item->next) {
        if (!is_item_table_byte_in_range(item))
            continue;
        for (int i = 0; i < ITEM_EFFECT_SLOTS; i++)
            item->effects[i] = (uint8_t)(item->effects[i] & SPELL_ID_MASK);
    }
}

/* Clear pending memorization and scribing state across every member of the party. */
void clear_party_pending_study_state(const struct game_state *game)
{
    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        clear_pending_memorized_spells(member);
        clear_pending_scribing_flags(member);
    }
}

/* Complete the next pending memorization slot or return the level of the next one waiting. */
uint8_t complete_or_scan_memorization(struct character *member, bool *scan_only)
{
    uint8_t next_level = 0;

    for (uint8_t i = 0; i < MEMORIZED_SLOT_COUNT && next_level == 0; i++) {
        uint8_t entry = member->memorized_spells[i];
        if (entry < PENDING_BIT)
            continue;

        if (*scan_only) {
            next_level = spell_table[entry & SPELL_ID_MASK].level;
            continue;
        }

        member->memorized_spells[i] = (uint8_t)(entry - PENDING_BIT);
        draw_rest_time_with_highlight(0);
        /* The original names the spell now in the slot, read after the redraw. */
        display_spell_name_by_game_mode(member, game_text(TEXT_MEMORIZATION_COMPLETE), member->memorized_spells[i]);
        *scan_only = true;
    }

    return next_level;
}

/* Work out the slots a scroll holds once spell_id is cleared from it; true if that uses the scroll up.
 * Same rule as clear_last_matching_item_spell_slot, for a spell known to be on the scroll. */
static bool find_slots_after_scribing(const struct item *scroll, uint8_t spell_id,
                                      uint8_t slots_left[ITEM_EFFECT_SLOTS])
{
    int cleared = 0;
    for (int i = 0; i < ITEM_EFFECT_SLOTS; i++) {
        slots_left[i] = scroll->effects[i];
        if ((slots_left[i] & SPELL_ID_MASK) == spell_id)
            cleared = i;
    }
    slots_left[cleared] = 0;
    return (uint8_t)(scroll->name_parts[1] - 1) < SCROLL_KEPT_MIN_COUNT;
}

/* Scribe the next pending scroll spell or return the level of the next one waiting.
 * The original unlinks a used-up scroll and zeroes its next pointer, then still searches its
 * remaining slots: the walk ends there, and later scrolls wait for another call. */
uint8_t scribe_or_scan_scribing(struct character *member, bool *scan_only)
{
    uint8_t next_level = 0;
    bool used_up = false;
    uint8_t slots_left[ITEM_EFFECT_SLOTS];

    for (struct item *item = member->inventory; item != NULL && next_level == 0;
         item = used_up ? NULL : item->next) {
        if (!is_item_table_byte_in_range(item))
            continue;

        for (int i = 0; i < ITEM_EFFECT_SLOTS && next_level == 0; i++) {
            uint8_t entry = used_up ? slots_left[i] : item->effects[i];
            if (entry <= PENDING_BIT)
                continue;

            uint8_t spell_id = (uint8_t)(entry & SPELL_ID_MASK);
            if (*scan_only) {
                next_level = spell_table[spell_id].level;
                continue;
            }

            assert(spell_id >= 1 && spell_id <= MAX_SPELL_ID);
            member->known_spells[spell_id - 1] = 1;
            used_up = find_slots_after_scribing(item, spell_id, slots_left);
            clear_last_matching_item_spell_slot(member, item, spell_id); /* frees a used-up scroll */
            draw_rest_time_with_highlight(0);
            display_spell_name_by_game_mode(member, game_text(TEXT_SCRIBING_COMPLETE), spell_id);
            *scan_only = true;
        }
    }

    return next_level;
}

/* Advance per-member study delays and trigger pending scribing or memorization when due. */
void tick_party_study_delays(const struct game_state *game)
{
    uint8_t slot = 1;
    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        pending_study_counters[slot] = (uint8_t)(pending_study_counters[slot] - 1);
        if (pending_study_counters[slot] == 0 && member->tagged_spell_tier == 0) {
            bool scan_only = false;
            uint8_t level = scribe_or_scan_scribing(member, &scan_only);
            if (level == 0)
                level = complete_or_scan_memorization(member, &scan_only);
            pending_study_counters[slot] = (uint8_t)(level * STUDY_DELAY_PER_LEVEL);
        }
        slot = (uint8_t)(slot + 1);
    }
}

/* Increment the study tick counter and step party spell countdowns every 12 ticks. */
void step_party_spell_countdowns(const struct game_state *game, uint8_t *counter)
{
    *counter = (uint8_t)(*counter + 1);
    if (*counter < STUDY_TICKS_PER_STEP)
        return;
    *counter = 0;

    uint8_t slot = 1;
    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        if ((int8_t)member->tagged_spell_tier > 0) {
            member->tagged_spell_tier = (uint8_t)(member->tagged_spell_tier - 1);
            if (member->tagged_spell_tier == 0) {
                bool scan_only = true;
                uint8_t level = scribe_or_scan_scribing(member, &scan_only);
                if (level == 0)
                    level = complete_or_scan_memorization(member, &scan_only);
                pending_study_counters[slot] = (uint8_t)(level * STUDY_DELAY_PER_LEVEL);
            }
        }
        slot = (uint8_t)(slot + 1);
    }
}
