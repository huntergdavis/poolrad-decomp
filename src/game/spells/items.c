#include "../common/runtime.h"



enum {
    MODE_COMBAT = 5,
    INVENTORY_LIMIT = 16,
    HAMMER_NAME_PART_ONE = 0x14,
    HAMMER_NAME_PART_TWO = 0xF3,
    HAMMER_MODIFIER = 1,
    HAMMER_READY_EFFECT = 0x89,
    ITEM_EFFECT_DURATION = 12,
    ALIGNMENT_MASK = 0x0F,
    HIGH_NIBBLE_SHIFT = 4,
    ALIGNMENT_DAMAGE_FLAG = 8,
    MIN_HEAVY_ITEM_STRENGTH = 19,
    MAX_SPELL_ID = 56,
    ALT_SPELL_ID_OFFSET = 23,
    ITEM_EFFECT_SUPPRESSED = 0x80,
    NOTICE_COLOR = 10,
    NOTICE_DELAY = 1,
    ITEM_USE_COMBAT_COL = 0,
    ITEM_USE_COMBAT_NAME_COL = 5,
    ITEM_USE_COMBAT_ROW = 23,
    ITEM_USE_CAMP_COL = 1,
    ITEM_USE_CAMP_ROW = 22,
    SPELL_LIST_MODE_ITEM = 2,
    SPELL_LIST_FILTER_DEFAULT = 1
};

/* Find an existing Spiritual Hammer item in a character's inventory. */
static struct item *find_spiritual_hammer(struct character *member)
{
    for (struct item *item = member->inventory; item != NULL; item = item->next) {
        if (item->type == ITEM_SPIRITUAL_HAMMER_BASE &&
            item->name_parts[2] == HAMMER_NAME_PART_TWO) {
            return item;
        }
    }
    return NULL;
}

/* Remove an existing Spiritual Hammer item or add one to the character's inventory. */
void handle_spiritual_hammer_item(struct character *member, bool removing)
{
    struct item *existing = find_spiritual_hammer(member);
    if (removing && existing != NULL)
        remove_item_from_character(member, existing);

    if (!removing && existing == NULL && member->inventory_count < INVENTORY_LIMIT) {
        struct item hammer = {0};
        hammer.type = ITEM_SPIRITUAL_HAMMER_BASE;
        hammer.name_parts[1] = HAMMER_NAME_PART_ONE;
        hammer.name_parts[2] = HAMMER_NAME_PART_TWO;
        hammer.modifier = HAMMER_MODIFIER;
        hammer.effects[1] = EFFECT_SLOT_SPIRITUAL_HAMMER;
        hammer.effects[2] = HAMMER_READY_EFFECT;
        append_copied_item_to_character(member, &hammer);
        show_character_message(member, game_text(TEXT_SPIRITUAL_HAMMER_CREATED),
                                      NOTICE_COLOR, NOTICE_DELAY);
    }

    rebuild_equipment_and_derived_fields(member);
}

/* Remove or apply and dispatch the effect referenced by an item's spell byte. */
void toggle_item_linked_effect(struct character *member, const struct item *item,
                               bool removing)
{
    uint8_t effect_id = item->effects[1];
    if (removing) {
        effect_list_remove(member, effect_id, NULL);
        return;
    }

    effect_list_append(member, effect_id, 0, ITEM_EFFECT_DURATION, 0);
    effect_dispatch(effect_id, member, NULL, false);
}

/* Clear an item's readied state and deal alignment-mismatch damage when appropriate. */
void check_item_alignment_mismatch(struct game_state *game, struct character *member,
                                   struct item *item, uint8_t mode)
{
    if (mode != 0)
        return;
    if ((item->effects[1] & ALIGNMENT_MASK) == (uint8_t)member->alignment)
        return;

    item->readied = 0;
    uint8_t damage = (uint8_t)(item->effects[1] >> HIGH_NIBBLE_SHIFT);
    game->damage_flags = ALIGNMENT_DAMAGE_FLAG;
    if (game->mode == MODE_COMBAT)
        draw_combat_view_layout();
    apply_effect_scaled_damage(&current_game, member, damage, 0, 0);
    character_view_redraw_pending = 1;
}

/* Clear an item's readied state and display a warning when Strength is below 19. */
void check_item_strength_requirement(const struct character *member, struct item *item,
                                     uint8_t mode)
{
    if (mode != 0 || member->abilities.strength >= MIN_HEAVY_ITEM_STRENGTH)
        return;

    item->readied = 0;
    show_timed_status_message(game_text(TEXT_ITEM_TOO_HEAVY_FOR_STRENGTH));
}

/* Remove the Spiritual Hammer effect when the removal flag is nonzero. */
void remove_spiritual_hammer_effect(struct character *member, bool removing)
{
    if (removing)
        effect_list_remove(member, EFFECT_SLOT_SPIRITUAL_HAMMER, NULL);
}

/* Show the item-use announcement before dispatching an item spell. */
static void show_item_use_text(const struct game_state *game, struct item *item,
                               uint8_t *spell_id)
{
    if (*spell_id > MAX_SPELL_ID)
        *spell_id = (uint8_t)(*spell_id - ALT_SPELL_ID_OFFSET);

    show_character_message(game->party.active, game_text(TEXT_ITEM_USE_PREFIX),
                                  NOTICE_COLOR, 0);
    if (game->mode == MODE_COMBAT) {
        print_text_at(ITEM_USE_COMBAT_COL, ITEM_USE_COMBAT_ROW, NOTICE_COLOR,
                               game_text(TEXT_ITEM_USE_COMBAT_LABEL));
        format_item_display_line(game->party.active, item, ITEM_USE_COMBAT_NAME_COL,
                             ITEM_USE_COMBAT_ROW, 0, 1);
    } else {
        format_item_display_line(game->party.active, item, ITEM_USE_CAMP_COL,
                             ITEM_USE_CAMP_ROW, 0, 1);
    }

    delay_by_calibration();
    clear_mode_text_rectangle();
}

/* Consume a spell slot, stack entry, or charge after an item spell succeeds. */
static void consume_used_item(const struct game_state *game, struct item *item,
                              uint8_t spell_id)
{
    if (is_item_table_byte_in_range(item)) {
        clear_last_matching_item_spell_slot(game->party.active, item, spell_id);
        return;
    }

    if (item->effects[0] == 0)
        return;

    if (item->stack_count > 1) {
        item->stack_count = (uint8_t)(item->stack_count - 1);
        return;
    }

    item->effects[0] = (uint8_t)(item->effects[0] - 1);
    if (item->effects[0] == 0)
        remove_item_from_character(game->party.active, item);
}

/* Dispatch an item's spell effect and consume a charge or stack when it succeeds. */
void dispatch_item_spell_and_consume(struct game_state *game, struct item *item,
                                     bool *ended_turn)
{
    int16_t slot = -1;
    bool confirm = false;
    uint8_t spell_id = 0;

    spell_level_override_flag = 0;

    if (is_item_table_byte_in_range(item)) {
        current_spell_item = item;
        spell_id = show_spell_list_and_select(SPELL_LIST_MODE_ITEM, SPELL_LIST_FILTER_DEFAULT,
                                              &slot, &confirm);
    } else if (item->effects[1] > 0 && item->effects[2] < ITEM_EFFECT_SUPPRESSED) {
        spell_level_override_flag = 1;
        spell_id = item->effects[1];
    }

    if (spell_id == 0) {
        *ended_turn = false;
        return;
    }

    if (game->mode == MODE_COMBAT && game->party.active->active_in_combat == 0)
        draw_combat_view_layout();

    if (spell_level_override_flag != 0)
        show_item_use_text(game, item, &spell_id);

    spell_level_override_flag = 1;
    dispatch_selected_spell(spell_id, game->party.active->active_in_combat != 0, 0, ended_turn);
    spell_level_override_flag = 0;

    if (game->mode == MODE_COMBAT && spell_table[spell_id].usable_in_combat != 0)
        *ended_turn = reset_combat_turn_state(game->party.active);

    if (*ended_turn)
        consume_used_item(game, item, spell_id);
}

/* Cast Spiritual Hammer and immediately dispatch its creation effect. */
void spell_spiritual_hammer(const struct game_state *game)
{
    apply_spell_to_target_list(game->current_spell, 0, 1, 0, 0, game_text(TEXT_SPIRITUAL_HAMMER_EMPTY));
    effect_dispatch(EFFECT_SLOT_SPIRITUAL_HAMMER, spell_target_list[1], NULL, false);
}
