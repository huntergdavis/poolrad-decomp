#include "../common/runtime.h"
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>






enum {
    CLASS_SLOT_COUNT = 8,
    DRAIN_CONDITION_CHECK = 1, /* meaning not known yet */
    CONDITION_DEAD = 6,
    CONDITION_GONE = 8,
    DRAIN_MESSAGE_COLOR = 10
};

/* Select the class slot used to recalculate level and experience after drain. */
uint8_t select_drain_class_slot(const struct character *target, uint32_t *best_xp_out)
{
    uint32_t best_xp = 0;
    int8_t best_level = 0;
    uint8_t selected = 0;
    bool have_selection = false;

    for (uint8_t i = 0; i < CLASS_SLOT_COUNT; ++i) {
        int8_t level = target->class_levels[i];
        uint32_t candidate = (level <= 1) ? 0 : class_level_xp_table[i][level];

        if (level < best_level)
            continue;

        bool qualifies = false;
        if ((int32_t)candidate > (int32_t)best_xp)
            qualifies = true;
        else if (candidate == best_xp)
            qualifies = true;
        else if (candidate == UINT32_MAX)
            qualifies = true;

        if (qualifies) {
            best_xp = candidate;
            best_level = level;
            selected = i;
            have_selection = true;
        }
    }

    *best_xp_out = best_xp;
    /* The caller needs a class slot that passes the level and XP checks. */
    assert(have_selection);
    return selected;
}

/* Format and display the level-drain message for the affected character. */
static void show_level_drain_message(struct character *target, uint8_t levels)
{
    char count_text[64];
    char suffix[41];

    if (levels > 1) {
        format_decimal(levels, false, count_text, sizeof count_text);
        strncat(count_text, game_text(TEXT_DRAIN_LEVELS_SUFFIX),
                sizeof(count_text) - strlen(count_text) - 1);
        strncpy(suffix, count_text, sizeof(suffix) - 1);
        suffix[sizeof(suffix) - 1] = '\0';
    } else {
        strncpy(suffix, game_text(TEXT_DRAIN_ONE_LEVEL), sizeof(suffix) - 1);
        suffix[sizeof(suffix) - 1] = '\0';
    }

    char message[128];
    snprintf(message, sizeof(message), "%s%s%s",
             count_text, game_text(TEXT_DRAIN_PREFIX), suffix);
    show_character_message(target, message, DRAIN_MESSAGE_COLOR, 1);
}

/* Subtract a share of HP from a character during one drained level. */
static uint8_t subtract_drained_hp(struct character *target)
{
    uint8_t total_levels = 0;
    for (uint8_t i = 0; i < CLASS_SLOT_COUNT; ++i)
        total_levels = (uint8_t)(total_levels + (uint8_t)target->class_levels[i]);

    assert(total_levels > 0);
    uint8_t share = (uint8_t)(target->maximum_hp / total_levels);
    show_debug_triple(game_text(TEXT_DRAIN_HP_PROMPT), target->maximum_hp, target->current_hp, target->drained_hp);

    for (uint8_t i = 0; i < share; ++i) {
        if (target->maximum_hp > 0)
            target->maximum_hp = (uint8_t)(target->maximum_hp - 1);
        if (target->hp_seed > 0)
            target->hp_seed = (uint8_t)(target->hp_seed - 1);
        if (target->current_hp > 0)
            target->current_hp = (uint8_t)(target->current_hp - 1);
        target->drained_hp = (uint8_t)(target->drained_hp + 1);
    }
    return share;
}

/* Apply level drain to a target for the requested number of levels. */
void apply_level_drain(struct character *target, uint8_t levels)
{
    show_level_drain_message(target, levels);

    if (target->condition == DRAIN_CONDITION_CHECK) {
        set_incapacitation_status(&current_game, 
            target, CONDITION_GONE, game_text(TEXT_DRAIN_DESTROYED));
        target->maximum_hp = 0;
        return;
    }

    for (uint8_t pass = 0; pass < levels; ++pass) {
        if (target->condition == CONDITION_GONE)
            continue;

        target->level_drains = (uint8_t)(target->level_drains + 1);
        subtract_drained_hp(target);

        uint32_t new_xp = 0;
        if (target->highest_class_level < 2) {
            set_incapacitation_status(&current_game, 
                target, CONDITION_GONE, game_text(TEXT_DRAIN_DESTROYED));
            target->maximum_hp = 0;
            uint8_t slot = select_drain_class_slot(target, &new_xp);
            if (target->class_levels[slot] > 0 && levels == 2)
                target->class_levels[slot] = 0;
        } else {
            uint8_t slot = select_drain_class_slot(target, &new_xp);
            target->class_levels[slot] = (int8_t)(target->class_levels[slot] - 1);
            if (target->current_hp == 0 && target->condition != CONDITION_DEAD) {
                set_incapacitation_status(&current_game, 
                    target, CONDITION_DEAD, game_text(TEXT_DRAIN_KILLED));
            }
            update_character_from_class_tables(target);
        }

        uint8_t updated_slot = select_drain_class_slot(target, &new_xp);
        target->highest_class_level = target->class_levels[updated_slot];
        target->experience = new_xp;
        rebuild_equipment_and_derived_fields(target);
    }
}

/* Drain the requested number of levels from the attacker's combat target. */
void apply_linked_level_drain(const struct character *attacker, uint8_t levels)
{
    apply_level_drain(attacker->combat->target, levels);
}

/* Look for a class slot whose level, XP threshold, and spell rule allow restoration. */
static bool find_restorable_class_slot(struct character *target, uint8_t *slot_out,
                                       uint32_t *xp_out)
{
    int8_t best_level = INT8_MAX;
    uint32_t best_xp = UINT32_MAX;
    uint8_t best_slot = 0;
    bool found = false;

    for (uint8_t i = 0; i < CLASS_SLOT_COUNT; ++i) {
        int8_t level = target->class_levels[i];
        if (level <= 0 || level > best_level)
            continue;

        uint32_t candidate_xp = class_level_xp_table[i][level + 1];
        if ((int32_t)candidate_xp <= 0)
            continue;
        if ((int32_t)candidate_xp >= (int32_t)best_xp)
            continue;
        if (matches_spell_level_rule(target, i))
            continue;

        best_level = level;
        best_slot = i;
        best_xp = candidate_xp;
        found = true;
    }

    *slot_out = best_slot;
    *xp_out = best_xp;
    return found;
}

/* Restore a drained level and a share of lost HP to the selected spell target. */
void restore_drained_level(void)
{
    struct character *target = spell_target_list[1];
    if (target->level_drains == 0)
        return;

    uint8_t hp_share = (uint8_t)(target->drained_hp / target->level_drains);
    target->maximum_hp = (uint8_t)(target->maximum_hp + hp_share);
    target->current_hp = (uint8_t)(target->current_hp + hp_share);
    target->hp_seed = (uint8_t)(target->hp_seed + hp_share);
    target->drained_hp = (uint8_t)(target->drained_hp - hp_share);
    target->level_drains = (uint8_t)(target->level_drains - 1);

    uint8_t slot = 0;
    uint32_t restored_xp = 0;
    find_restorable_class_slot(target, &slot, &restored_xp);

    target->class_levels[slot] = (int8_t)(target->class_levels[slot] + 1);
    if ((int32_t)target->experience < (int32_t)restored_xp)
        target->experience = restored_xp;

    update_character_from_class_tables(target);
    show_character_message(target, game_text(TEXT_LEVEL_RESTORED),
                                  DRAIN_MESSAGE_COLOR, 1);
}
