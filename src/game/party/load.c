#include "../common/runtime.h"


enum {
    BASE_ENCUMBRANCE_LIMIT = 1500,
    MAX_INVENTORY_SLOTS = 15,
    STRENGTH_HIGH_BAND_START = 17,
    STRENGTH_TIER_2_START = 22,
    STRENGTH_TIER_3_START = 28,
    MOVEMENT_LIGHT_MAX = 512,
    MOVEMENT_MEDIUM_MAX = 768,
    MOVEMENT_HEAVY_MAX = 1024,
    MOVEMENT_MEDIUM = 9,
    MOVEMENT_HEAVY = 6,
    MOVEMENT_OVERLOADED = 3
};

/* Compute the signed strength encumbrance adjustment from the character's mapped strength index. */
uint16_t strength_encumbrance_adjustment(const struct character *character)
{
    uint8_t score = map_strength_with_suffix(character);

    if (score >= 1 && score <= 3)
        return (uint16_t)(int16_t)(-350);
    if (score >= 4 && score <= 5)
        return (uint16_t)(int16_t)(-250);
    if (score >= 6 && score <= 7)
        return (uint16_t)(int16_t)(-150);
    if (score >= 12 && score <= 13)
        return 100;
    if (score >= 14 && score <= 15)
        return 200;
    if (score == 16)
        return 350;
    if (score >= 17 && score <= 21)
        return (uint16_t)(500 + (uint16_t)(score - STRENGTH_HIGH_BAND_START) * 250);
    if (score >= 22 && score <= 26)
        return (uint16_t)(2000 + (uint16_t)(score - STRENGTH_TIER_2_START) * 1000);
    if (score == 27)
        return 7500;
    if (score >= 28 && score <= 30)
        return (uint16_t)(9000 + (uint16_t)(score - STRENGTH_TIER_3_START) * 3000);
    return 0;
}

/* Return the character's carrying capacity limit (1500 plus strength adjustment). */
uint16_t strength_encumbrance_limit(const struct character *character)
{
    return (uint16_t)(strength_encumbrance_adjustment(character) + BASE_ENCUMBRANCE_LIMIT);
}

/* Add or subtract a wrapping 16-bit amount on the character's encumbrance total. */
uint16_t adjust_character_encumbrance(struct character *character, uint16_t amount, bool subtract)
{
    uint16_t updated = subtract
        ? (uint16_t)(character->encumbrance - amount)
        : (uint16_t)(character->encumbrance + amount);

    character->encumbrance = updated;
    return updated;
}

/* Check whether adding amount exceeds the character's load limit and output remaining room when over. */
bool check_encumbrance_limit(const struct character *character, uint16_t amount, uint16_t *remaining_out)
{
    uint16_t limit = strength_encumbrance_limit(character);
    uint16_t proposed = (uint16_t)(character->encumbrance + amount);

    if (proposed > limit) {
        uint16_t current_limit = strength_encumbrance_limit(character);
        *remaining_out = (uint16_t)(current_limit - character->encumbrance);
        return true;
    }

    *remaining_out = 0;
    return false;
}

/* Rebuild the character and return whether adding this item exceeds slot or encumbrance limits. */
bool item_exceeds_capacity(struct character *character, const struct item *item)
{
    rebuild_equipment_and_derived_fields(character);

    bool over_capacity = character->inventory_count > MAX_INVENTORY_SLOTS;

    uint16_t contribution = item->unit_encumbrance;
    if (item->stack_count != 0)
        contribution = (uint16_t)(contribution * item->stack_count);

    /* The original sign-extends the 16-bit limit but zero-extends the wrapped 16-bit sum. */
    int32_t signed_limit = (int16_t)strength_encumbrance_limit(character);
    int32_t wrapped_sum = (uint16_t)(character->encumbrance + contribution);
    if (wrapped_sum > signed_limit)
        over_capacity = true;

    return over_capacity;
}

/* Choose a movement rate cap from the adjusted encumbrance difference. */
static uint8_t capped_movement_for_load(const struct character *character, int16_t adjusted_load)
{
    if (adjusted_load >= 0 && adjusted_load <= MOVEMENT_LIGHT_MAX)
        return character->movement_rate;
    if (adjusted_load >= MOVEMENT_LIGHT_MAX + 1 && adjusted_load <= MOVEMENT_MEDIUM_MAX)
        return MOVEMENT_MEDIUM;
    if (adjusted_load >= MOVEMENT_MEDIUM_MAX + 1 && adjusted_load <= MOVEMENT_HEAVY_MAX)
        return MOVEMENT_HEAVY;
    return MOVEMENT_OVERLOADED;
}

/* Cap the character's movement rate based on encumbrance minus strength adjustment. */
void cap_movement_rate_by_encumbrance(struct character *character)
{
    int32_t adjustment = (int16_t)strength_encumbrance_adjustment(character);
    /* Truncate the difference to a signed 16-bit word before clamping negative values to zero. */
    int16_t difference = (int16_t)((uint32_t)character->encumbrance - (uint32_t)adjustment);

    if (difference < 0)
        difference = 0;

    uint8_t candidate = capped_movement_for_load(character, difference);
    if (candidate < character->movement_rate)
        character->movement_rate = candidate;
}
