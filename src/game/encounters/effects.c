#include "../common/runtime.h"



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    TREASURE_MODE_RANDOM_BASE = 128,
    TREASURE_MODE_NONE = 255,
    PACKED_ITEM_SIZE = 63,
    DAMAGE_FLAG_WHOLE_PARTY = 0x40,
    DAMAGE_FLAG_HAS_SAVE = 0x80,
    DAMAGE_FLAG_NO_SAVE = 0x20,
    DAMAGE_SAVE_MOD_MASK = 0x1F,
    DAMAGE_SAVE_INDEX_MASK = 0x07,
    DAMAGE_FLAG_ACTIVE_ONLY = 0x80,
    TEXT_WIN_LEFT = 1,
    TEXT_WIN_TOP = 17,
    TEXT_WIN_RIGHT = 38,
    TEXT_WIN_BOTTOM = 22,
    TEXT_COLOR_WHITE = 15,
    TEXT_COLOR_GREEN = 10,
    CONDITION_DEAD_SKIP = 6,
    ALL_DEAD_PAUSE_MS = 3000
};

/* Prepend an item copy to the VM's treasure item list. */
static void prepend_treasure_item(struct ecl_vm *vm, const struct item *source)
{
    struct item *node = malloc(sizeof *node);
    if (!node)
        return;
    *node = *source;
    node->next = vm->treasure_items;
    vm->treasure_items = node;
}

/* Field positions within a packed 63-byte item record inside archive files. */
enum packed_item_layout {
    PACKED_ITEM_NAME_LEN = 0,
    PACKED_ITEM_NAME_TEXT = 1,
    PACKED_ITEM_NAME_MAX = 40,
    PACKED_ITEM_TYPE = 46,
    PACKED_ITEM_NAME_PARTS = 47,
    PACKED_ITEM_MODIFIER = 50,
    PACKED_ITEM_SAVE_MOD = 51,
    PACKED_ITEM_READIED = 52,
    PACKED_ITEM_SUPPRESSION = 53,
    PACKED_ITEM_CURSE = 54,
    PACKED_ITEM_WEIGHT_LO = 55,
    PACKED_ITEM_WEIGHT_HI = 56,
    PACKED_ITEM_STACK = 57,
    PACKED_ITEM_VALUE_LO = 58,
    PACKED_ITEM_VALUE_HI = 59,
    PACKED_ITEM_EFFECTS = 60
};

/* Decode one packed archive item record into a host item struct. */
static void decode_packed_item(struct item *out, const uint8_t *raw)
{
    decode_item_record(raw, PACKED_ITEM_SIZE, out);
    if (out->display_text.length > PACKED_ITEM_NAME_MAX)
        out->display_text.length = PACKED_ITEM_NAME_MAX;
}

/* Load a fixed list of treasure items from the treasure archive block. */
static void load_fixed_treasure_items(struct ecl_vm *vm, uint8_t block_id)
{
    char archive[256];
    uint8_t *data = NULL;
    uint16_t size = 0;

    snprintf(archive, sizeof archive, "%s%u%s",
             game_text(TEXT_TREASURE_ITEM_ARCHIVE_PREFIX), (unsigned)vm->game->resource_file,
             game_text(TEXT_TREASURE_ITEM_ARCHIVE_FILE_EXT));
    load_numbered_dax_block(archive, "", block_id, &size, &data);
    if (size == 0 || !data) {
        prompt_on_status_line(TEXT_COLOR_WHITE, game_text(TEXT_TREASURE_ITEM_FILE_MISSING));
        restore_sound_and_video_then_quit();
        return;
    }

    for (uint16_t offset = 0; (uint32_t)offset + PACKED_ITEM_SIZE <= size;
         offset = (uint16_t)(offset + PACKED_ITEM_SIZE)) {
        struct item item;
        decode_packed_item(&item, data + offset);
        prepend_treasure_item(vm, &item);
    }

    free(data);
}

/* Pick a random item type id using the original nested percentile tables. */
static uint8_t pick_random_item_type(void)
{
    uint8_t main_roll = roll_dice(1, 100, &poolrad_random_seed);
    if (main_roll >= 1 && main_roll <= 60) {
        uint8_t sub_roll = roll_dice(1, 100, &poolrad_random_seed);
        if ((sub_roll >= 1 && sub_roll <= 47) || (sub_roll >= 50 && sub_roll <= 59))
            return (sub_roll == 45) ? 59 : sub_roll;
        if (sub_roll >= 60 && sub_roll <= 90) {
            uint8_t weapon_roll = roll_dice(1, 10, &poolrad_random_seed);
            if (weapon_roll <= 4) return 36;
            if (weapon_roll <= 7) return 35;
            if (weapon_roll == 8) return 34;
            if (weapon_roll == 9) return 37;
            return 38;
        }
        if (sub_roll >= 91 && sub_roll <= 94) return 73;
        if (sub_roll >= 95 && sub_roll <= 97) return 93;
        if (sub_roll >= 98 && sub_roll <= 100) return 77;
        /* Sub-rolls 48 and 49 leave item_id uninitialized in the original; return 0 safely. */
        return 0;
    }

    if (main_roll >= 61 && main_roll <= 85) return 61;
    /* Original checks 86..92 before 91..98, shadowing 91 and 92. */
    if (main_roll >= 86 && main_roll <= 92) return 62;
    if (main_roll >= 91 && main_roll <= 98) {
        uint8_t misc_roll = roll_dice(1, 16, &poolrad_random_seed);
        if (misc_roll <= 7) return 71;
        if (misc_roll <= 9) return 70;
        if (misc_roll == 10) return 84;
        if (misc_roll <= 12) return 78;
        if (misc_roll <= 14) return 79;
        if (misc_roll == 15) return 92;
        return 67;
    }
    if (main_roll >= 99 && main_roll <= 100) return 69;
    return 0;
}

/* Generate count random treasure items and format every item in the treasure list. */
static void generate_random_treasure_items(struct ecl_vm *vm, uint8_t count)
{
    for (uint8_t i = 0; i < count; ++i) {
        struct item item;
        uint8_t type = pick_random_item_type();
        initialize_item_record(&item, type);
        prepend_treasure_item(vm, &item);
    }

    for (struct item *cur = vm->treasure_items; cur; cur = cur->next)
        format_item_display_line(vm->game->party.active, cur, 0, 0, 0, 0);
}

/* Populate the seven treasure totals and load fixed or randomly generated loot items. */
void ecl_populate_treasure_totals_and_items(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 8);
    for (int i = 0; i < 7; ++i)
        vm->treasure_totals[i] = (int32_t)read_tagged_ecl_operand_value(vm, (uint8_t)(i + 1));

    uint8_t mode = (uint8_t)read_tagged_ecl_operand_value(vm, 8);
    if (mode < TREASURE_MODE_RANDOM_BASE)
        load_fixed_treasure_items(vm, mode);
    else if (mode != TREASURE_MODE_NONE)
        generate_random_treasure_items(vm, (uint8_t)(mode - TREASURE_MODE_RANDOM_BASE));
}

/* Scale money and roll inventory loss for either the whole party or the active character. */
void ecl_apply_coin_and_item_loss(struct ecl_vm *vm)
{
    struct party *party = &vm->game->party;
    load_tagged_ecl_operands(vm, 3);

    bool whole_party = (uint8_t)read_tagged_ecl_operand_value(vm, 1) != 0;
    uint8_t loss_percent = (uint8_t)read_tagged_ecl_operand_value(vm, 2);
    double keep_factor = (double)(100 - (int)loss_percent) / 100.0;
    /* The original re-reads operand 2 instead of operand 3 for the item loss chance. */
    uint8_t item_loss_chance = (uint8_t)read_tagged_ecl_operand_value(vm, 2);

    if (!whole_party) {
        scale_character_money(&party->active->money, keep_factor);
        roll_inventory_loss(party->active, item_loss_chance);
        return;
    }

    for (struct character *member = party->members; member; member = member->next) {
        scale_character_money(&member->money, keep_factor);
        roll_inventory_loss(member, item_loss_chance);
    }
}

/* Search every party member's inventory for item type operand 1 and set the equal/unequal flags. */
void find_ecl_item_in_party_and_set_compare_flags(struct ecl_vm *vm)
{
    struct encounter *encounter = &vm->game->encounter;
    load_tagged_ecl_operands(vm, 1);
    uint8_t wanted_type = (uint8_t)read_tagged_ecl_operand_value(vm, 1);

    ecl_clear_comparisons(encounter);
    encounter->comparison.unequal = 1;

    bool found = false;
    for (const struct character *member = vm->game->party.members;
         member && !found; member = member->next) {
        for (const struct item *item = member->inventory;
             item && !found; item = item->next) {
            if (item->type == wanted_type) {
                encounter->comparison.equal = 1;
                encounter->comparison.unequal = 0;
                found = true;
            }
        }
    }
}

/* Return the 1-based party member at target_index, clamping to the end of the list. */
static struct character *party_member_at_one_based(struct character *head, uint8_t target_index)
{
    struct character *cur = head;
    for (uint8_t i = 2; i <= target_index && cur; ++i)
        cur = cur->next;
    return cur;
}

/* Apply damage with an optional saving throw to every member or a single target. */
static void apply_saving_throw_damage(struct ecl_vm *vm, uint8_t flags1, uint8_t flags5,
                                      uint16_t amount, bool whole_party, uint8_t random_target)
{
    struct party *party = &vm->game->party;
    uint8_t save_mod = (uint8_t)(flags1 & DAMAGE_SAVE_MOD_MASK);
    uint8_t save_index = (uint8_t)(flags5 & DAMAGE_SAVE_INDEX_MASK);

    if (whole_party) {
        bool ignore_save = (flags1 & DAMAGE_FLAG_NO_SAVE) != 0;
        for (struct character *member = party->members; member; member = member->next) {
            if (ignore_save || !roll_and_test_indexed_save_threshold(member, save_index, save_mod))
                show_ecl_damage_notice_and_forward_amount(vm, member, amount);
        }
        return;
    }

    if ((flags5 & DAMAGE_FLAG_ACTIVE_ONLY) != 0) {
        bool failed = (save_index == 0) ||
                      !roll_and_test_indexed_save_threshold(party->active,
                                                            (uint8_t)(save_index - 1), save_mod);
        if (failed)
            show_ecl_damage_notice_and_forward_amount(vm, party->active, amount);
        return;
    }

    struct character *target = party_member_at_one_based(party->members, random_target);
    if (target && !roll_and_test_indexed_save_threshold(target, save_index, save_mod))
        show_ecl_damage_notice_and_forward_amount(vm, target, amount);
}

/* Check whether the entire party is inactive and show the defeat notice if so. */
static void report_if_party_defeated(struct ecl_vm *vm)
{
    struct game_state *game = vm->game;
    bool all_inactive = true;
    for (const struct character *member = game->party.members; member; member = member->next) {
        if (member->active_in_combat != 0)
            all_inactive = false;
    }

    if (!all_inactive)
        return;

    game->encounter.interrupted = 1;
    draw_frame_with_caption(1, 1, TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM,
                                              0, TEXT_COLOR_WHITE, game_text(TEXT_DEFEAT_TITLE));
    vm->text_cursor_x = 2;
    vm->text_cursor_y = 2;
    print_wrapped_text(1, 1, TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM,
                                 TEXT_COLOR_GREEN, 1, game_text(TEXT_ECL_PARTY_DEFEATED));
    delay_milliseconds(ALL_DEAD_PAUSE_MS);
}

/* Apply scripted single-target, random-target, or whole-party damage with saving throws and defeat check. */
void ecl_damage(struct ecl_vm *vm)
{
    struct party *party = &vm->game->party;
    struct character *saved_active = party->active;

    load_tagged_ecl_operands(vm, 5);
    uint8_t flags1 = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    uint8_t dice = (uint8_t)read_tagged_ecl_operand_value(vm, 2);
    uint8_t sides = (uint8_t)read_tagged_ecl_operand_value(vm, 3);
    uint8_t bonus = (uint8_t)read_tagged_ecl_operand_value(vm, 4);
    uint8_t flags5 = (uint8_t)read_tagged_ecl_operand_value(vm, 5);

    uint16_t amount = (uint16_t)(roll_dice(dice, sides, &poolrad_random_seed) + bonus);
    bool whole_party = (flags1 & DAMAGE_FLAG_WHOLE_PARTY) != 0;
    uint8_t random_target = whole_party ? 0 : roll_dice(1, (int)party->size, &poolrad_random_seed);

    if ((flags1 & DAMAGE_FLAG_HAS_SAVE) != 0) {
        apply_saving_throw_damage(vm, flags1, flags5, amount, whole_party, random_target);
    } else {
        for (uint8_t hit = 0; hit < flags1; ++hit) {
            uint8_t target_index = roll_dice(1, (int)party->size, &poolrad_random_seed);
            struct character *target = party_member_at_one_based(party->members, target_index);
            if (target && test_roll_against_armor(target, flags5))
                show_ecl_damage_notice_and_forward_amount(vm, target, amount);
            amount = (uint16_t)(roll_dice(dice, sides, &poolrad_random_seed) + bonus);
        }
    }

    report_if_party_defeated(vm);
    party->active = saved_active;
    prompt_on_status_line(TEXT_COLOR_WHITE, game_text(TEXT_ECL_DAMAGE_CONTINUE));
}

/* Read a calendar column advance operand and advance the game clock by one step. */
void read_ecl_slot_and_dispatch_clock_advance(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 1);
    uint8_t column = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    advance_calendar_time_column_in_steps(column, 1);
}

/* Print the damage or fall message for a character, apply the damage, and redraw the party list. */
void show_ecl_damage_notice_and_forward_amount(struct ecl_vm *vm, struct character *actor,
                                               uint16_t amount)
{
    if (!actor || actor->condition == CONDITION_DEAD_SKIP)
        return;

    char name[16];
    size_t name_len = actor->name.length;
    if (name_len > 15)
        name_len = 15;
    memcpy(name, actor->name.text, name_len);
    name[name_len] = '\0';

    char message[ECL_STRING_CAPACITY + 1];
    if ((uint16_t)(actor->current_hp + 10u) < amount) {
        snprintf(message, sizeof message, "%s%s%s",
                 game_text(TEXT_ECL_DAMAGE_INDENT), name, game_text(TEXT_ECL_MEMBER_DIES));
    } else {
        snprintf(message, sizeof message, "%s%s%s%u%s",
                 game_text(TEXT_ECL_DAMAGE_INDENT), name, game_text(TEXT_ECL_MEMBER_HIT), (unsigned)amount, game_text(TEXT_ECL_DAMAGE_POINTS));
    }

    uint8_t clear_box = 0;
    if (vm->text_cursor_y > TEXT_WIN_BOTTOM) {
        vm->text_cursor_y = TEXT_WIN_TOP;
        clear_box = 1;
        prompt_on_status_line(TEXT_COLOR_WHITE, game_text(TEXT_ECL_DAMAGE_MORE));
    }

    vm->text_cursor_x = TEXT_WIN_RIGHT;
    print_wrapped_text(TEXT_WIN_LEFT, TEXT_WIN_TOP, TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM,
                                 TEXT_COLOR_WHITE, clear_box, message);
    apply_character_damage(&current_game, actor, (uint8_t)amount);

    /* Original passes (17, 1, 38, 15) to clear the upper right panel. */
    clear_display_rectangle(17, 1, 38, 15, CLEAR_LAYER_WINDOW);
    draw_party_status_list(vm->game->party.active);
}
