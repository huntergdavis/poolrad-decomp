#include "../common/runtime.h"
#include <assert.h>


enum {
    PROTECTION_ROLL_ADJUST = 2,
    DAMAGE_FLAG_COLD = 2,
    RESIST_COLD_SAVE_BONUS = 3
};

/* Check whether the target's alignment falls under the protection spell. */
static bool alignment_matches_protection(int8_t alignment, bool against_evil)
{
    /* Only the good and evil groupings are named here. */
    enum {
        GOOD_ALIGNMENT_1 = 0,
        GOOD_ALIGNMENT_2 = 3,
        GOOD_ALIGNMENT_3 = 6,
        EVIL_ALIGNMENT_1 = 2,
        EVIL_ALIGNMENT_2 = 5,
        EVIL_ALIGNMENT_3 = 8
    };

    if (against_evil)
        return alignment == EVIL_ALIGNMENT_1 || alignment == EVIL_ALIGNMENT_2 ||
               alignment == EVIL_ALIGNMENT_3;
    return alignment == GOOD_ALIGNMENT_1 || alignment == GOOD_ALIGNMENT_2 ||
           alignment == GOOD_ALIGNMENT_3;
}

/* Modify the saving and check rolls if Protection from Evil or Good applies. */
bool apply_protection_saving_modifier(struct saving_throw_state *roll,
                                      const struct character *target,
                                      bool against_evil)
{
    assert(roll != NULL);
    assert(target != NULL);

    if (!alignment_matches_protection(target->alignment, against_evil))
        return false;

    roll->saving_throw_roll = (uint8_t)(roll->saving_throw_roll + PROTECTION_ROLL_ADJUST);
    roll->modified_check_roll = (int8_t)((uint8_t)roll->modified_check_roll - PROTECTION_ROLL_ADJUST);
    return true;
}

/* Halve pending damage and add three to the saving roll when the cold damage flag is set. */
bool apply_resist_cold_damage_modifier(struct game_state *game,
                                       struct saving_throw_state *roll)
{
    assert(game != NULL);
    assert(roll != NULL);

    if ((game->damage_flags & DAMAGE_FLAG_COLD) == 0)
        return false;

    game->pending_damage = (uint8_t)(game->pending_damage >> 1);
    roll->saving_throw_roll = (uint8_t)(roll->saving_throw_roll + RESIST_COLD_SAVE_BONUS);
    return true;
}

/* Apply the same bonus or penalty to the saving and check rolls. */
void adjust_saving_and_check_rolls(struct saving_throw_state *roll, int8_t delta)
{
    assert(roll != NULL);

    roll->saving_throw_roll = (uint8_t)(roll->saving_throw_roll + (uint8_t)delta);
    roll->modified_check_roll = (int8_t)((uint8_t)roll->modified_check_roll + (uint8_t)delta);
}
