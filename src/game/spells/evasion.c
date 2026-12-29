#include "../common/runtime.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>








enum {
    EFFECT_KEY_VETO_CHECK = 0x18, /* meaning not known yet */
    MIRROR_IMAGE_EFFECT_ID = 0x1C,
    EVASION_PENALTY = 4,
    EVASION_MESSAGE_COLOR = 10,
    ITEM_NAME_PART_COUNT = 3,
    EVASION_ITEM_MODIFIER_INDEX = 2,
    EVASION_ITEM_CODE_SPECIAL_A = 0x98, /* item identity not known yet */
    EVASION_ITEM_MODIFIER_FC = 0xFC,    /* item identity not known yet */
    EVASION_ITEM_CODE_SPECIAL_B = 0x76  /* item identity not known yet */
};

/* Veto the target if the required effect is absent, and always subtract 4 from the modified check roll. */
void set_veto_on_missing_effect_18(void)
{
    struct effect *cursor = NULL;
    if (!effect_list_find(current_game.party.active, EFFECT_KEY_VETO_CHECK, &cursor))
        target_vetoed = 1;
    modified_check_roll = (int8_t)((uint8_t)modified_check_roll - EVASION_PENALTY);
}

/* Consume one Mirror Image when an attack misses an image instead of the caster. */
void mirror_image_counter_callback(struct character *target, struct effect *node)
{
    uint8_t roll = roll_dice(1, (uint8_t)(node->parameter + 1), &poolrad_random_seed);
    if (roll <= 1)
        return;
    if (current_game.current_spell == 0 || spell_area_effect_active != 0)
        return;

    current_game.pending_damage = 0;
    current_game.pending_effect = 0;
    show_character_message(target, game_text(TEXT_MIRROR_IMAGE_DESTROYED),
                                  EVASION_MESSAGE_COLOR, 1);
    node->parameter = (uint8_t)(node->parameter - 1);
    if (node->parameter == 0)
        effect_list_remove(target, MIRROR_IMAGE_EFFECT_ID, NULL);
}

/* Veto targeting and force the check roll to -1 when the character's turn rank is positive. */
void blink_target_veto_callback(const struct character *character)
{
    if (character->combat->turn_rank > 0) {
        target_vetoed = 1;
        modified_check_roll = -1;
    }
}

/* Set target veto and subtract 4 from the modified check roll. */
void target_veto_and_check_penalty(void)
{
    target_vetoed = 1;
    modified_check_roll = (int8_t)((uint8_t)modified_check_roll - EVASION_PENALTY);
}

/* Scan the target's inventory for readied items that veto targeting. */
void linked_inventory_target_veto_scan(const struct character *character)
{
    struct character *target = character->combat->target;
    effect_target_character = target;

    for (const struct item *item = target->inventory;
         item != NULL && target_vetoed == 0;
         item = item->next) {
        if (item->readied == 0)
            continue;

        for (uint8_t i = 0; i < ITEM_NAME_PART_COUNT; ++i) {
            uint8_t code = item->name_parts[i];
            if ((code == EVASION_ITEM_CODE_SPECIAL_A &&
                 (uint8_t)item->name_parts[EVASION_ITEM_MODIFIER_INDEX] == EVASION_ITEM_MODIFIER_FC) ||
                code == EVASION_ITEM_CODE_SPECIAL_B) {
                target_vetoed = 1;
            }
        }
    }
}

/* Cast Mirror Image, creating 1d4 images for the caster. */
void cast_mirror_image(void)
{
    uint8_t images = roll_dice(1, 4, &poolrad_random_seed);
    apply_spell_to_target_list(current_game.current_spell, images, 0, 0, 0,
                               game_text(TEXT_MIRROR_IMAGE_CREATED));
}
