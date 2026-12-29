#include "../common/runtime.h"



enum {
    MODE_COMBAT = 5,
    NOTICE_COLOR = 10,
    NOTICE_DELAY = 1,
    EFFECT_KEY_DISEASE_FINAL = 0x32,
    EFFECT_KEY_DISEASE_EXTRA = 0x1F, /* meaning not known yet */
    EFFECT_KEY_HEAL_SHORT = 0x3E,
    EFFECT_KEY_POISON = 0x37,
    EFFECT_KEY_STAND_UP = 0x4E,
    HEAL_TICK_LONG_DURATION = 14400,
    HEAL_TICK_SHORT_DURATION = 60,
    HEAL_SMALL_AMOUNT = 3,
    DISPEL_BASE_CHANCE = 50,
    DISPEL_LEVEL_BONUS = 5,
    DISPEL_LEVEL_PENALTY = 2,
    DISPEL_LEVEL_MASK = 0x0F,
    DISPEL_NO_RESIST_PARAM = 0xFF,
    CONDITION_UNCONSCIOUS = 4,
    CONDITION_DYING = 5
};

/* Report whether a character is fully or partially healed and refresh the party list outside combat. */
void report_healing_status(const struct game_state *game, const struct character *member)
{
    const char *text = (member->current_hp == member->maximum_hp)
                           ? game_text(TEXT_FULLY_HEALED)
                           : game_text(TEXT_PARTIALLY_HEALED);
    show_character_message(member, text, NOTICE_COLOR, NOTICE_DELAY);
    if (game->mode != MODE_COMBAT)
        draw_party_status_list(game->party.active);
}

/* Attempt a periodic healing tick for either the regeneration or disease-recovery effect. */
void apply_heal_tick(const struct game_state *game, struct character *member,
                     const struct effect *effect, bool short_duration)
{
    uint8_t key = short_duration ? EFFECT_KEY_HEAL_SHORT : EFFECT_KEY_DISEASE_FINAL;
    uint16_t duration = short_duration ? HEAL_TICK_SHORT_DURATION : HEAL_TICK_LONG_DURATION;

    if (!append_effect_if_unblocked(member, key, duration, effect->parameter))
        return;
    if (!apply_healing(game, member, 1, true))
        return;
    report_healing_status(game, member);
}

/* Add 3 hit points with 8-bit wraparound and cap at maximum HP. */
void add_three_hp_capped(struct character *member)
{
    /* Matches original byte wraparound before the cap check. */
    member->current_hp = (uint8_t)(member->current_hp + HEAL_SMALL_AMOUNT);
    if (member->current_hp > member->maximum_hp)
        member->current_hp = member->maximum_hp;
}

/* Cast Cure Light Wounds on the selected spell target. */
void spell_cure_light_wounds(const struct game_state *game)
{
    if (spell_target_count == 0)
        return;
    uint8_t amount = roll_dice(1, 8, &poolrad_random_seed);
    if (apply_healing(game, spell_target_list[1], amount, false))
        report_healing_status(game, spell_target_list[1]);
}

/* Cast Cure Blindness on the selected spell target. */
void spell_cure_blindness(void)
{
    if (remove_effect_with_message(spell_target_list[1], EFFECT_SLOT_BLINDNESS_PENALTY))
        display_message(spell_target_list[1], game_text(TEXT_CURE_BLINDNESS), true);
}

/* Remove disease-related effects from the selected spell target and report whether any existed. */
bool remove_disease(void)
{
    bool removed = false;
    effect_removal_blocked = 1;

    if (remove_effect_with_message(spell_target_list[1], EFFECT_SLOT_CAUSE_DISEASE))
        removed = true;

    if (remove_effect_with_message(spell_target_list[1], EFFECT_SLOT_DISEASE_STRENGTH_LOSS)) {
        removed = true;
        effect_list_remove(spell_target_list[1], EFFECT_SLOT_DISEASE_DAMAGE, NULL);
        effect_list_remove(spell_target_list[1], EFFECT_KEY_DISEASE_EXTRA, NULL);
    }

    if (remove_effect_with_message(spell_target_list[1], EFFECT_KEY_DISEASE_FINAL)) {
        removed = true;
        effect_list_remove(spell_target_list[1], EFFECT_SLOT_ROT, NULL);
    }

    effect_removal_blocked = 0;
    return removed;
}

/* Cast Cure Disease on the selected spell target. */
void spell_cure_disease(void)
{
    (void)remove_disease();
}

/* Compute the dispel percentage chance, wrapping to 8 bits as the original does. */
static uint8_t dispel_chance(uint8_t caster_level, uint8_t effect_level)
{
    if (caster_level > effect_level)
        return (uint8_t)(DISPEL_BASE_CHANCE + DISPEL_LEVEL_BONUS * (caster_level - effect_level));
    if (caster_level < effect_level)
        return (uint8_t)(DISPEL_BASE_CHANCE - DISPEL_LEVEL_PENALTY * (effect_level - caster_level));
    return DISPEL_BASE_CHANCE;
}

/* Attempt to dispel each eligible active effect on every current spell target. */
void spell_dispel_magic(const struct game_state *game)
{
    spell_area_effect_active = 1;
    uint8_t caster_level = select_spell_caster_level(game->current_spell);
    uint8_t count = spell_target_count;

    for (uint8_t i = 0; i < count; i++) {
        /* Original reads spell_target_list[1] on every pass rather than indexing spell_targets. */
        struct character *target = spell_target_list[1];
        struct effect *node = target->effects;
        bool removed_any = false;

        while (node != NULL) {
            struct effect *next = node->next;
            if (node->parameter < DISPEL_NO_RESIST_PARAM) {
                uint8_t effect_level = (uint8_t)(node->parameter & DISPEL_LEVEL_MASK);
                uint8_t chance = dispel_chance(caster_level, effect_level);
                if (roll_dice(1, 100, &poolrad_random_seed) <= chance) {
                    effect_list_remove(target, node->number, node);
                    removed_any = true;
                }
            }
            node = next;
        }

        if (removed_any)
            display_message(target, game_text(TEXT_DISPEL_REMOVED), true);
    }
}

/* Remove a curse effect or uncurse the first cursed item on the selected spell target. */
void spell_remove_curse(void)
{
    if (remove_effect_with_message(spell_target_list[1], EFFECT_SLOT_BESTOW_CURSE)) {
        display_message(spell_target_list[1], game_text(TEXT_REMOVE_CURSE_EFFECT), true);
        return;
    }

    bool found = false;
    for (struct item *item = spell_target_list[1]->inventory; item != NULL && !found; item = item->next) {
        if (item->curse_marker != 0) {
            item->curse_marker = 0;
            found = true;
        }
    }

    if (found)
        display_message(spell_target_list[1], game_text(TEXT_REMOVE_CURSE_ITEM), true);
}

/* Neutralize poison, else cure disease, else restore 1d4+8 hit points on the selected target. */
void spell_healing(const struct game_state *game)
{
    if (remove_effect_with_message(spell_target_list[1], EFFECT_KEY_POISON)) {
        effect_removal_blocked = 1;
        effect_list_remove(spell_target_list[1], EFFECT_SLOT_SLOW_POISON, NULL);
        effect_removal_blocked = 0;
        return;
    }

    if (remove_disease())
        return;

    uint8_t amount = (uint8_t)(roll_dice(1, 4, &poolrad_random_seed) + 8);
    if (apply_healing(game, spell_target_list[1], amount, false))
        display_message(spell_target_list[1], game_text(TEXT_HEALING_RESTORED), true);
}

/* Restore 2d4+2 hit points on the selected spell target. */
void spell_cure_serious_wounds(const struct game_state *game)
{
    uint8_t amount = (uint8_t)(roll_dice(2, 4, &poolrad_random_seed) + 2);
    if (apply_healing(game, spell_target_list[1], amount, false))
        display_message(spell_target_list[1], game_text(TEXT_CURE_SERIOUS_WOUNDS), true);
}

/* Return whether healing should proceed based on current HP, flag, and the final disease effect. */
static bool should_apply_healing(const struct character *member, bool ignore_effect_flag)
{
    if (member->current_hp < member->maximum_hp && ignore_effect_flag)
        return true;

    struct effect *found = NULL;
    if (effect_list_find(member, EFFECT_KEY_DISEASE_FINAL, &found))
        return false;
    return !ignore_effect_flag;
}

/* Restore hit points to a character when eligible and update incapacitated status if needed. */
bool apply_healing(const struct game_state *game, struct character *member,
                   uint8_t amount, bool ignore_effect_flag)
{
    if (member->condition > 5 || (0x33u & (1u << member->condition)) == 0)
        return false;
    if (!should_apply_healing(member, ignore_effect_flag))
        return false;

    /* Matches original byte wraparound before capping at maximum HP. */
    member->current_hp = (uint8_t)(member->current_hp + amount);
    if (member->current_hp > member->maximum_hp)
        member->current_hp = member->maximum_hp;

    if (member->active_in_combat == 0) {
        if (member->condition == CONDITION_DYING)
            member->condition = CONDITION_UNCONSCIOUS;
        if (member->condition == CONDITION_UNCONSCIOUS && game->mode != MODE_COMBAT)
            effect_dispatch(EFFECT_KEY_STAND_UP, member, NULL, true);
    }

    return true;
}
