#include "../common/runtime.h"


#include <stddef.h>

enum {
    WEAPON_FLAG_OFFHAND_SLOT_11 = 0x01,
    WEAPON_FLAG_ADD_DEXTERITY = 0x02,
    WEAPON_FLAG_ADD_STRENGTH = 0x04,
    WEAPON_FLAG_OFFHAND_SLOT_12 = 0x80,
    RACE_ELF = 2,
    ITEM_TYPE_BOW_A = 0x24,
    ITEM_TYPE_BOW_B = 0x25,
    ITEM_TYPE_SWORD_MIN = 0x29,
    ITEM_TYPE_SWORD_MAX = 0x2C
};

/* Return the adjustment for a character's dexterity score. */
int8_t map_dexterity_modifier(const struct character *member,
                              enum dexterity_modifier_kind kind)
{
    uint8_t dex = member->abilities.dexterity;

    if (kind == DEX_MOD_ARMOR) {
        if (dex >= 1 && dex <= 3) return -4;
        if (dex >= 4 && dex <= 6) return (int8_t)(dex - 7);
        if (dex >= 15 && dex <= 18) return (int8_t)(dex - 14);
        if (dex >= 19 && dex <= 20) return 4;
        if (dex >= 21 && dex <= 23) return 5;
        if (dex >= 24 && dex <= 25) return 6;
        return 0;
    }

    if (dex <= 2) return -4;
    if (dex >= 3 && dex <= 5) return (int8_t)(dex - 6);
    if (dex >= 16 && dex <= 18) return (int8_t)(dex - 15);
    if (dex >= 19 && dex <= 20) return 3;
    if (dex >= 21 && dex <= 23) return 4;
    if (dex >= 24 && dex <= 25) return 5;
    return 0;
}

/* Return the attack or damage adjustment for a character's strength score. */
int8_t map_strength_modifier(const struct character *member,
                             enum strength_modifier_kind kind)
{
    /* Compute the suffixed strength value even when adjustments are disabled. */
    uint8_t score = map_strength_with_suffix(member);
    if (!member->use_strength_adjustment)
        return 0;

    if (kind == STR_MOD_ATTACK) {
        if (score >= 1 && score <= 3) return -3;
        if (score >= 4 && score <= 5) return -2;
        if (score >= 6 && score <= 7) return -1;
        if (score >= 17 && score <= 19) return 1;
        if (score >= 20 && score <= 22) return 2;
        if (score >= 23 && score <= 25) return 3;
        if (score >= 26 && score <= 27) return 4;
        if (score >= 28 && score <= 30) return (int8_t)(score - 23);
        return 0;
    }

    if (score >= 1 && score <= 2) return -2;
    if (score >= 3 && score <= 5) return -1;
    if (score == 16) return 1;
    if (score >= 17 && score <= 19) return (int8_t)(score - 16);
    if (score >= 20 && score <= 29) return (int8_t)(score - 17);
    if (score == 30) return 14;
    return 0;
}

/* Sum the weapon's own modifier with any qualifying secondary readied item. */
static int8_t sum_weapon_item_modifiers(const struct character *member,
                                        const struct item *weapon,
                                        uint8_t flags)
{
    int8_t total = weapon->modifier;
    if ((flags & WEAPON_FLAG_OFFHAND_SLOT_12) != 0 && member->readied[12] != NULL)
        total = (int8_t)(total + member->readied[12]->modifier);
    if ((flags & WEAPON_FLAG_OFFHAND_SLOT_11) != 0 && member->readied[11] != NULL)
        total = (int8_t)(total + member->readied[11]->modifier);
    return total;
}

/* Check whether race 2 receives the extra attack-rating bonus for this weapon. */
static bool qualifies_for_racial_weapon_bonus(const struct character *member,
                                              uint8_t item_type)
{
    if (member->race != RACE_ELF)
        return false;
    return (item_type >= ITEM_TYPE_SWORD_MIN && item_type <= ITEM_TYPE_SWORD_MAX) ||
           item_type == ITEM_TYPE_BOW_B ||
           item_type == ITEM_TYPE_BOW_A;
}

/* Update a character's working attack rating and primary damage from slot zero. */
void update_attack_and_damage_from_weapon(struct character *member)
{
    const struct item *weapon = member->readied[SLOT_WEAPON];
    if (weapon == NULL)
        return;

    uint8_t item_type = weapon->type;
    const struct item_type_entry *info = &item_type_table[item_type];
    uint8_t flags = info->flags;

    member->attack_rating = member->base_attack_rating;
    if ((flags & WEAPON_FLAG_ADD_DEXTERITY) != 0)
        member->attack_rating = (uint8_t)(member->attack_rating +
                                          map_dexterity_modifier(member, DEX_MOD_COMBAT));

    member->attacks[0].modifier = (int8_t)info->damage_modifier;
    if ((flags & WEAPON_FLAG_ADD_STRENGTH) != 0) {
        member->attack_rating = (uint8_t)(member->attack_rating +
                                          map_strength_modifier(member, STR_MOD_ATTACK));
        member->attacks[0].modifier = (int8_t)(member->attacks[0].modifier +
                                               map_strength_modifier(member, STR_MOD_DAMAGE));
    }

    int8_t adjustment = sum_weapon_item_modifiers(member, weapon, flags);
    member->attacks[0].modifier = (int8_t)(member->attacks[0].modifier + adjustment);

    /* Only the attack rating receives the racial weapon bonus. */
    if (qualifies_for_racial_weapon_bonus(member, item_type))
        adjustment = (int8_t)(adjustment + 1);
    member->attack_rating = (uint8_t)(member->attack_rating + adjustment);

    member->attacks[0].dice = info->damage_dice;
    member->attacks[0].sides = info->damage_sides;
}
