#include "../common/runtime.h"
#include <stdbool.h>
#include <stdint.h>





enum {
    AVOIDANCE_THRESHOLD_FULL = 100,
    AVOIDANCE_THRESHOLD_60 = 60,
    AVOIDANCE_THRESHOLD_50 = 50,
    HALVING_MASK_BITS_0_7 = 0x81,
    HALVING_MASK_BIT_0 = 0x01,
    DAMAGE_PROTECTION_NAME_PART_INDEX = 2,
    DAMAGE_PROTECTION_NAME_PART = 0xB1, /* Item identity not known yet. */
    AVOIDANCE_WEAPON_TYPE_A = 0x57, /* Weapon identity not known yet. */
    AVOIDANCE_WEAPON_TYPE_B = 0x58, /* Weapon identity not known yet. */
    DAMAGE_CLEAR_RACE_CUTOFF = 0, /* Race identity not known yet. */
    DAMAGE_CLEAR_LEVEL_CUTOFF = 4
};

/* Find a linked target item if a weapon is readied, or use the weapon itself. */
struct item *select_linked_item_with_fallback(struct character *owner)
{
    struct item *selected = NULL;
    struct item *weapon = owner->readied[SLOT_WEAPON];

    if (weapon != NULL) {
        bool found = select_attack_item(owner, &selected);
        if (!found || selected == NULL)
            selected = weapon;
    }
    return selected;
}

/* Roll at the full avoidance threshold when the selected item has no modifier. */
void gate_avoidance_100_by_selected_item(struct character *attacker)
{
    if (select_linked_item_with_fallback(current_game.party.active) == NULL)
        return;

    /* Check the item returned by the second lookup, which can also be empty. */
    struct item *item = select_linked_item_with_fallback(current_game.party.active);
    if (item == NULL || item->modifier != 0)
        return;

    roll_avoid_pending_damage(&current_game, attacker, AVOIDANCE_THRESHOLD_FULL);
}

/* Halve pending damage if the active character's selected item flags have bit 0 or bit 7 set. */
void halve_pending_damage_on_item_mask(void)
{
    struct item *item = select_linked_item_with_fallback(current_game.party.active);
    if (item == NULL)
        return;

    if ((item_type_table[item->type].unknown_a[0] & HALVING_MASK_BITS_0_7) != 0)
        current_game.pending_damage = (uint8_t)(current_game.pending_damage >> 1);
}

/* Clear pending damage unless the selected item has a modifier or the protection name part. */
void clear_pending_damage_unless_item_blocks(void)
{
    struct item *item = select_linked_item_with_fallback(current_game.party.active);
    if (item == NULL) {
        current_game.pending_damage = 0;
        return;
    }
    if (item->modifier == 0 && item->name_parts[DAMAGE_PROTECTION_NAME_PART_INDEX] != DAMAGE_PROTECTION_NAME_PART)
        current_game.pending_damage = 0;
}

/* Trigger a 60% avoidance roll against the attacker. */
void trigger_avoidance_threshold_60(struct character *attacker)
{
    roll_avoid_pending_damage(&current_game, attacker, AVOIDANCE_THRESHOLD_60);
}

/* Halve pending damage if the selected item's halving flags are zero or odd. */
void halve_pending_damage_on_zero_or_odd_flag(void)
{
    struct item *item = select_linked_item_with_fallback(current_game.party.active);
    if (item == NULL)
        return;

    uint8_t flags = item_type_table[item->type].unknown_a[0];
    if (flags == 0 || (flags & HALVING_MASK_BIT_0) != 0)
        current_game.pending_damage = (uint8_t)(current_game.pending_damage >> 1);
}

/* Halve pending damage when the selected item has a strictly positive modifier. */
void halve_pending_damage_for_positive_modifier(void)
{
    struct item *item = select_linked_item_with_fallback(current_game.party.active);
    if (item != NULL && item->modifier > 0)
        current_game.pending_damage = (uint8_t)(current_game.pending_damage >> 1);
}

/* Clear pending damage if the race or level test passes and no item modifier blocks it. */
void clear_pending_damage_for_member_gate(void)
{
    struct item *item = select_linked_item_with_fallback(current_game.party.active);
    if (item != NULL && item->modifier != 0)
        return;

    if (current_game.party.active->race > DAMAGE_CLEAR_RACE_CUTOFF ||
        current_game.party.active->highest_class_level < DAMAGE_CLEAR_LEVEL_CUTOFF)
        current_game.pending_damage = 0;
}

/* Roll at the 50% avoidance threshold for either qualifying readied weapon type. */
void gate_avoidance_50_by_weapon_type(struct character *attacker)
{
    struct item *weapon = current_game.party.active->readied[SLOT_WEAPON];
    if (weapon == NULL)
        return;

    if (weapon->type == AVOIDANCE_WEAPON_TYPE_A || weapon->type == AVOIDANCE_WEAPON_TYPE_B)
        roll_avoid_pending_damage(&current_game, attacker, AVOIDANCE_THRESHOLD_50);
}

/* Let an item modifier preserve pending damage; otherwise halve or clear it by name part. */
void halve_or_clear_pending_damage_from_item(void)
{
    struct item *item = select_linked_item_with_fallback(current_game.party.active);
    if (item == NULL) {
        current_game.pending_damage = 0;
        return;
    }

    if (item->modifier != 0)
        return;

    if (item->name_parts[DAMAGE_PROTECTION_NAME_PART_INDEX] == DAMAGE_PROTECTION_NAME_PART)
        current_game.pending_damage = (uint8_t)(current_game.pending_damage >> 1);
    else
        current_game.pending_damage = 0;
}
