#include "../common/runtime.h"



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    MAX_PARTY_MEMBERS = 6,
    MAX_TOTAL_ROSTER = 8,
    MAX_PARTY_SLOTS = 8,
    NPC_MORALE_HIGH_BIT = 128,
    NPC_SLOT_UNASSIGNED = 255,
    NPC_CLASS_SLOT_COUNT = 7,
    NPC_CLASS_PORTRAIT_ROLL_SIDES = 5,
    NPC_PORTRAIT_ROLL_SIDES = 8,
    NPC_UNKNOWN_D_RANGE = 256,
    MENU_CREATE = 0,
    MENU_DROP = 1,
    MENU_MODIFY = 2,
    MENU_TRAIN = 3,
    MENU_VIEW = 4,
    MENU_ADD = 5,
    MENU_REMOVE = 6,
    MENU_LOAD = 7,
    MENU_SAVE = 8,
    MENU_BEGIN = 9,
    MENU_EXIT = 10,
    MAIN_MENU_ENTRY_COUNT = 11,
    MAIN_MENU_ROW_START = 12,
    MAIN_MENU_HOTKEY_COL = 2,
    MAIN_MENU_LABEL_COL = 3,
    SCREEN_LEFT = 1,
    SCREEN_TOP = 1,
    SCREEN_RIGHT = 38,
    SCREEN_BOTTOM = 22,
    ROSTER_LIST_TOP = 2,
    DROP_LINE_BUF_SIZE = 64,
    GAME_RESOURCE_PARTY = 3,
    GAME_MODE_AFTER_MAIN_MENU = 4,  /* Exact name for mode 4 not established in party headers. */
    KEY_ENTER = '\r',
    KEY_YES = 'Y',
    UI_FG = 13,
    UI_BG = 10,
    UI_BORDER = 15,
    PROMPT_COLOR = 14
};

/* Free a character's combat state, inventory, effects, and the character record itself. */
void free_character(struct character *character)
{
    if (!character)
        return;

    free(character->combat);

    struct item *item = character->inventory;
    while (item) {
        struct item *next = item->next;
        free(item);
        item = next;
    }

    struct effect *effect = character->effects;
    while (effect) {
        struct effect *next = effect->next;
        free(effect);
        effect = next;
    }

    free(character);
}

/* Refresh the main party management screen and menu enable flags. */
static void refresh_main_party_screen(const struct game_state *game)
{
    draw_frame_with_caption(SCREEN_LEFT, SCREEN_TOP, SCREEN_RIGHT, SCREEN_BOTTOM, 0, 0, "");
    bool has_active = (game->party.active != NULL);
    /* 006C:0161 reads the guild word from DS:49D6 + 0550. */
    const uint16_t guild_training_class_mask = game->encounter.variables.unknown_a[0x550 / 2];

    if (has_active)
        draw_party_status_list(game->party.active);

    /* Enable or disable party commands based on whether a member is active. */
    main_party_menu_entries[MENU_DROP].enabled = has_active ? 1 : 0;
    main_party_menu_entries[MENU_MODIFY].enabled = has_active ? 1 : 0;
    main_party_menu_entries[MENU_TRAIN].enabled = (has_active && (guild_training_class_mask != 0 || free_training_enabled != 0)) ? 1 : 0;
    main_party_menu_entries[MENU_VIEW].enabled = has_active ? 1 : 0;
    main_party_menu_entries[MENU_REMOVE].enabled = has_active ? 1 : 0;
    main_party_menu_entries[MENU_LOAD].enabled = has_active ? 0 : 1;
    main_party_menu_entries[MENU_SAVE].enabled = has_active ? 1 : 0;
    main_party_menu_entries[MENU_BEGIN].enabled = has_active ? 1 : 0;

    uint8_t row = 0;
    for (int i = 0; i < MAIN_MENU_ENTRY_COUNT; i++) {
        if (!main_party_menu_entries[i].enabled)
            continue;
        const char *label = main_party_menu_entries[i].label;
        char hotkey[2] = {label[0], 0};
        print_text_at(MAIN_MENU_HOTKEY_COL, (uint8_t)(row + MAIN_MENU_ROW_START), UI_BORDER, hotkey);
        print_text_at(MAIN_MENU_LABEL_COL, (uint8_t)(row + MAIN_MENU_ROW_START), UI_BG, label + 1);
        row++;
    }
}

/* Handle the main menu exit prompt, saving unsaved party members if confirmed. */
static void handle_main_menu_exit(const struct game_state *game)
{
    if (prompt_yes_no(game_text(TEXT_MAIN_MENU_QUIT_PROMPT), PROMPT_COLOR, UI_BG, UI_BORDER) != KEY_YES)
        return;

    while (save_dirty_or_quit_guard == 0 && game->party.members != NULL)
        save_game_to_selected_slot();
    restore_sound_and_video_then_quit();
}

/* Dispatch party, roster, save/load, and exit keys from the main party menu. */
static bool dispatch_main_menu_party_key(struct game_state *game, char key)
{
    switch (key) {
    case 'A':
        if (main_party_menu_entries[MENU_ADD].enabled)
            add_saved_character_to_party(game);
        break;
    case 'R':
        if (main_party_menu_entries[MENU_REMOVE].enabled && game->party.active) {
            write_character_files(game->party.active, "");
            unlink_and_release_active_member(game, false, true);
        }
        break;
    case 'L':
        if (main_party_menu_entries[MENU_LOAD].enabled) {
            restore_selected_saved_game();
            if (game->mode != 0) {
                current_vm.preserve_vars_on_init = 1;
                return true;
            }
        }
        break;
    case 'S':
        if (main_party_menu_entries[MENU_SAVE].enabled && game->party.members)
            save_game_to_selected_slot();
        break;
    case 'B':
        if (main_party_menu_entries[MENU_BEGIN].enabled && game->party.members) {
            game->mode = GAME_MODE_AFTER_MAIN_MENU;
            clear_status_row();
            return true;
        }
        break;
    case 'E':
        if (main_party_menu_entries[MENU_EXIT].enabled)
            handle_main_menu_exit(game);
        break;
    case 'J': {
        char arg[256];
        runtime_command_arg(1, arg, sizeof arg);
        if (strcmp(arg, game_text(TEXT_MAIN_MENU_FREE_TRAIN_CODE)) != 0) break;
        free_training_enabled = 1;
        show_timed_status_message(game_text(TEXT_MAIN_MENU_FREE_TRAIN_ENABLED));
    }
        break;
    default:
        break;
    }
    return false;
}

/* Dispatch one non-extended key from the main party menu. */
static bool dispatch_main_menu_key(struct game_state *game, char key)
{
    switch (key) {
    case 'C':
        if (main_party_menu_entries[MENU_CREATE].enabled)
            create_character(game);
        return false;
    case 'D':
        if (main_party_menu_entries[MENU_DROP].enabled)
            drop_active_character(game);
        return false;
    case 'M':
        if (main_party_menu_entries[MENU_MODIFY].enabled)
            run_stat_editor(game);
        return false;
    case 'T':
        if (main_party_menu_entries[MENU_TRAIN].enabled)
            train_eligible_classes(game);
        return false;
    case 'V':
        if (main_party_menu_entries[MENU_VIEW].enabled) {
            bool done = false;
            dispatch_character_view_menu(game, &done);
        }
        return false;
    default:
        return dispatch_main_menu_party_key(game, key);
    }
}

/* Run the main character creation and party management menu loop. */
void dispatch_main_party_menu(struct game_state *game)
{
    game->resource_file = GAME_RESOURCE_PARTY;
    free_training_enabled = 0;
    game->mode = 0;

    bool redraw = true;
    for (;;) {
        if (redraw) {
            refresh_main_party_screen(game);
            redraw = false;
        }

        bool extended = false;
        char key = run_party_prompted_menu(game_text(TEXT_MAIN_MENU_TITLE), main_party_menu_options, UI_FG, 0, 0, true, false, &extended);
        clear_status_row();

        if (extended) {
            if (party_set_contains(key, msg_main_menu_nav_keys)) {
                select_active_party_member(&game->party, key);
                draw_party_status_list(game->party.active);
            }
            continue;
        }

        if (!party_set_contains(key, msg_main_menu_keep_dirty_keys))
            save_dirty_or_quit_guard = 0;

        if (dispatch_main_menu_key(game, key))
            return;
        redraw = true;
    }
}

/* Confirm dropping the active character from the party and remove them if confirmed. */
void drop_active_character(struct game_state *game)
{
    struct character *active = game->party.active;
    if (!active)
        return;

    char line[DROP_LINE_BUF_SIZE];
    const char *name = (const char *)active->name.text;
    int name_length = active->name.length;
    snprintf(line, sizeof line, "%s%.*s%s", game_text(TEXT_DROP_PREFIX),
             name_length, name, game_text(TEXT_DROP_SUFFIX));
    if (prompt_yes_no(line, PROMPT_COLOR, UI_BG, UI_BORDER) == KEY_YES &&
        prompt_yes_no(game_text(TEXT_DROP_CONFIRM), PROMPT_COLOR, UI_BG, UI_BORDER) == KEY_YES) {
        /* Select message text by active_in_combat; exact NPC/PC wording is bound via game_text. */
        if (active->active_in_combat == 0)
            snprintf(line, sizeof line, "%s%.*s%s", game_text(TEXT_DROP_NPC_PREFIX),
                     name_length, name, game_text(TEXT_DROP_NPC_SUFFIX));
        else
            snprintf(line, sizeof line, "%.*s%s", name_length, name, game_text(TEXT_DROP_PC_SUFFIX));
        show_timed_status_message(line);
        unlink_and_release_active_member(game, false, true);
        return;
    }

    snprintf(line, sizeof line, "%.*s%s", name_length, name, game_text(TEXT_DROP_CANCELLED_SUFFIX));
    show_timed_status_message(line);
}

/* Check whether candidate is already in the party and count non-NPC members. */
static bool can_add_loaded_character(const struct game_state *game,
                                     const struct character *candidate,
                                     uint8_t *pc_count)
{
    *pc_count = 0;

    for (const struct character *member = game->party.members; member; member = member->next) {
        if (member->name.length == candidate->name.length &&
            memcmp(member->name.text, candidate->name.text, candidate->name.length) == 0 &&
            member->unknown_d == candidate->unknown_d) {
            return false;
        }
        if (member->npc_morale < NPC_MORALE_HIGH_BIT)
            (*pc_count)++;
    }

    if (candidate->npc_morale < NPC_MORALE_HIGH_BIT)
        return *pc_count < MAX_PARTY_MEMBERS;
    return game->party.size < MAX_TOTAL_ROSTER;
}

/* Open the saved-character list and add chosen characters to the party within size limits. */
void add_saved_character_to_party(struct game_state *game)
{
    struct menu_node *roster = NULL;
    clear_display_rectangle(SCREEN_LEFT, SCREEN_TOP, SCREEN_RIGHT, SCREEN_BOTTOM, CLEAR_LAYER_WINDOW);
    read_roster_names_and_mark_party(&roster);
    if (!roster)
        return;

    uint16_t selected_index = 0;
    struct menu_node *selected = roster;
    bool dirty = true;
    uint8_t pc_count = 0;
    char key;

    do {
        key = (char)pick_linked_list_entry(game_text(TEXT_ADD_CHAR_TITLE), game_text(TEXT_ADD_CHAR_PROMPT), UI_FG, UI_BG, UI_BORDER,
                                           SCREEN_LEFT, ROSTER_LIST_TOP, SCREEN_RIGHT, SCREEN_BOTTOM,
                                           roster, 0, &dirty, &selected_index, &selected);

        /* Leading '*' marks roster entries already in the party. */
        if ((key == KEY_ENTER || key == 'A') && selected && selected->text[0] != '*') {
            struct character *candidate = (struct character *)malloc(sizeof(*candidate));
            if (!candidate)
                break;
            load_character_items_and_effects(selected->text, candidate, false, true);

            if (!game->party.members) {
                game->party.size = 0;
                append_character_to_party(game, candidate);
                build_active_character_picture(1);
            } else if (can_add_loaded_character(game, candidate, &pc_count)) {
                append_character_to_party(game, candidate);
                build_active_character_picture(1);
                if (candidate->npc_morale < NPC_MORALE_HIGH_BIT)
                    pc_count++;
            } else {
                free(candidate);
            }
        }
    } while (key != 'E' && key != '\0' && pc_count <= MAX_PARTY_MEMBERS - 1 && game->party.size <= MAX_TOTAL_ROSTER - 1);

    write_roster_text_file(roster);
    release_menu_nodes(&roster);
}

/* Unlink the active party member from the party list, free them, and update selection and size. */
void unlink_and_release_active_member(struct game_state *game, bool notify, bool keep_count)
{
    struct party *party = &game->party;
    if (!party->members)
        return;

    struct character *target = party->active;
    struct character *replacement = NULL;

    if (party->members == target) {
        if (notify)
            release_picture_pair(target->party_slot);
        party->members = target->next;
        replacement = target->next;
    } else {
        struct character *previous = party->members;
        while (previous->next && previous->next != target)
            previous = previous->next;
        if (!previous->next)
            return;
        if (notify)
            release_picture_pair(target->party_slot);
        previous->next = target->next;
        replacement = previous;
    }

    free_character(target);
    party->active = replacement;
    if (!keep_count)
        party->size--;
}

/* Pick a class portrait index from the gender-indexed table for one NPC class. */
static uint8_t pick_npc_class_portrait(int8_t gender, int class_slot)
{
    uint8_t roll = roll_dice(1, NPC_CLASS_PORTRAIT_ROLL_SIDES, &poolrad_random_seed);
    const uint8_t *table = npc_class_portrait_table_default;

    if (class_slot == LEVEL_CLERIC)
        table = npc_class_portrait_table_0;
    else if (class_slot == LEVEL_MAGIC_USER)
        table = npc_class_portrait_table_5;
    else if (class_slot == LEVEL_THIEF)
        table = npc_class_portrait_table_6;

    return table[gender * NPC_CLASS_PORTRAIT_ROLL_SIDES + roll];
}

/* Allocate and initialize an NPC by id, pick portrait assets, and append them to the party. */
void add_npc_to_party(struct game_state *game, uint8_t npc_id)
{
    if (game->party.size >= MAX_TOTAL_ROSTER)
        return;

    struct character *npc = (struct character *)malloc(sizeof(*npc));
    if (!npc)
        return;

    load_monster_record_and_linked_data(vm_for_game(game), npc_id, npc);
    npc->unknown_d = (uint8_t)random_below(NPC_UNKNOWN_D_RANGE);

    int candidates[NPC_CLASS_SLOT_COUNT];
    int count = 0;
    for (int slot = 0; slot < NPC_CLASS_SLOT_COUNT; slot++) {
        if (npc->class_levels[slot] > 0)
            candidates[count++] = slot;
    }
    if (count == 0)
        candidates[count++] = LEVEL_FIGHTER;

    int chosen_slot = candidates[roll_dice(1, (uint8_t)count, &poolrad_random_seed) - 1];
    npc->class_portrait = pick_npc_class_portrait(npc->gender, chosen_slot);
    npc->portrait = npc_portrait_table[npc->gender * NPC_PORTRAIT_ROLL_SIDES + roll_dice(1, NPC_PORTRAIT_ROLL_SIDES, &poolrad_random_seed)];

    append_character_to_party(game, npc);
    build_active_character_picture(1);
}

/* Append a character to the party list, assign the first unused party slot, and update derived stats. */
void append_character_to_party(struct game_state *game, struct character *member)
{
    struct party *party = &game->party;
    member->party_slot = NPC_SLOT_UNASSIGNED;

    if (!party->members) {
        party->members = member;
        party->active = member;
    } else {
        struct character *tail = party->members;
        while (tail->next)
            tail = tail->next;
        tail->next = member;
    }

    bool used[MAX_PARTY_SLOTS] = {false};
    for (const struct character *cursor = party->members; cursor; cursor = cursor->next) {
        if (cursor->party_slot < MAX_PARTY_SLOTS)
            used[cursor->party_slot] = true;
    }

    party->active = member;
    uint8_t slot = 0;
    while (slot < MAX_PARTY_SLOTS && used[slot])
        slot++;
    member->party_slot = slot;

    party->size++;
    update_character_from_class_tables(member);
}

/* Unlink and free a specific item from a character's inventory, reporting null or missing targets. */
void remove_item_from_character(struct character *character, struct item *target)
{
    if (!target) {
        show_timed_status_message(game_text(TEXT_REMOVE_ITEM_NULL));
        return;
    }

    struct item *current = character->inventory;
    if (current == target) {
        character->inventory = target->next;
    } else {
        while (current && current->next != target)
            current = current->next;
        if (!current) {
            show_timed_status_message(game_text(TEXT_REMOVE_ITEM_MISSING));
            return;
        }
        current->next = target->next;
    }

    target->next = NULL;
    free(target);
}

/* Allocate a copy of an item, clear its link, and append it to the character's inventory. */
void append_copied_item_to_character(struct character *character, const struct item *source)
{
    struct item *copy = (struct item *)malloc(sizeof(*copy));
    if (!copy)
        return;

    memcpy(copy, source, sizeof(*copy));
    copy->next = NULL;

    if (!character->inventory) {
        character->inventory = copy;
        return;
    }

    struct item *tail = character->inventory;
    while (tail->next)
        tail = tail->next;
    tail->next = copy;
}
