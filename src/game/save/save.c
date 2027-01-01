#include "../common/runtime.h"


#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    DISK_PROMPT_ATTR = 14,
    DIR_ACCESS_DENIED_OK = 5,

    NAME_LIMIT = 40,
    SHORT_BASE_LIMIT = 8,
    MAX_SAVE_SLOTS_IN_HEADER = 8,
    SAVE_FIRST_LETTER = 'A',
    SAVE_LAST_LETTER = 'J',
    SLOT_LIST_LIMIT = 20,

    MENU_BG_ATTR = 13,
    MENU_FG_ATTR = 10,
    MENU_BORDER_ATTR = 15,
    STATUS_ROW = 24,
    STATUS_TEXT_ATTR = 10,

    WORLD_BUF_0_SIZE = 2048,
    WORLD_BUF_1_SIZE = 2048,
    WORLD_BUF_2_SIZE = 1024,
    SCRIPT_BUF_SIZE = 7680,
    PARTY_BLOCK_SIZE = 5,

    ROSTER_PARTY_MARKER_CHAR = '*',
    MODE_ALLOW_ENTER_SAVE = 2,
    WALL_PAIR_FIRST = 1,
    WALL_PAIR_LAST = 3,
    FALLBACK_PICTURE_SLOT = 11,
    CHARACTER_RECORD_SIZE = 285,
    ITEM_RECORD_SIZE = 63,
    EFFECT_RECORD_SIZE = 9
};

/* Copy at most limit characters from src into dst and null-terminate. */
static void copy_capped(char *dst, size_t dst_size, const char *src, size_t limit)
{
    size_t max_len = (limit < dst_size - 1) ? limit : (dst_size - 1);
    size_t len = strlen(src);
    if (len > max_len) {
        len = max_len;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

/* Convert a length-prefixed short_text character name into a C string. */
static void short_text_to_cstr(const struct short_text *src, char *dst, size_t dst_size)
{
    size_t len = src->length;
    if (len > sizeof(src->text)) {
        len = sizeof(src->text);
    }
    if (len >= dst_size) {
        len = dst_size - 1;
    }
    memcpy(dst, src->text, len);
    dst[len] = '\0';
}

/* Convert a length-prefixed character_file entry into a C string. */
static void char_file_to_cstr(const struct character_file *src, char *dst, size_t dst_size)
{
    size_t len = src->length;
    if (len > sizeof(src->name)) {
        len = sizeof(src->name);
    }
    if (len >= dst_size) {
        len = dst_size - 1;
    }
    memcpy(dst, src->name, len);
    dst[len] = '\0';
}

/* Copy a C string into a length-prefixed character_file entry. */
static void cstr_to_char_file(const char *src, struct character_file *dst)
{
    size_t len = strlen(src);
    if (len > sizeof(dst->name)) {
        len = sizeof(dst->name);
    }
    dst->length = (uint8_t)len;
    memcpy(dst->name, src, len);
}

/* Display a drive-letter disk error prompt on the status line and wait for a key. */
static void show_drive_error_prompt(const char *prefix, const char *suffix)
{
    char message[256];
    snprintf(message, sizeof(message), "%s%c%s",
             prefix, save_drive_letter, suffix);
    prompt_on_status_line(DISK_PROMPT_ATTR, message);
}

/* Build a sanitized uppercase filename stem from a name and optional suffix. */
static void build_sanitized_stem(const char *name, const char *suffix, char *out, size_t out_size)
{
    char stripped[256];
    char clean[256];

    remove_matching_slices(name, suffix, stripped, sizeof(stripped));
    clean_and_uppercase_name(stripped, clean, sizeof(clean));
    copy_capped(out, out_size, clean, NAME_LIMIT);
}

/* Erase a file with the given base path and suffix if it currently exists. */
static bool erase_if_exists(const char *base_path, const char *suffix)
{
    char path[320];
    struct binary_file file;

    snprintf(path, sizeof(path), "%s%s", base_path, suffix);
    if (!probe_file_exists(path)) {
        return false;
    }
    file_assign(&file, path);
    file_erase(&file);
    return true;
}

/* Return true if the given character name matches any member in the live party. */
static bool is_name_in_party(const char *name)
{
    char member_name[32];
    for (const struct character *m = current_game.party.members; m != NULL; m = m->next) {
        short_text_to_cstr(&m->name, member_name, sizeof(member_name));
        if (strcmp(member_name, name) == 0) {
            return true;
        }
    }
    return false;
}

/* Return the path for a saved-game slot file ("<dir><prefix><letter><ext>"). */
static void build_save_slot_path(char letter, char *out, size_t out_size)
{
    snprintf(out, out_size, "%s%s%c%s",
             save_directory_path,
             game_text(TEXT_SAVE_FILE_PREFIX),
             letter,
             game_text(TEXT_SAVE_FILE_EXT));
}

/* Open a character sidecar file for writing and serialize every item in the list. */
static void write_item_sidecar(const struct character *member, const char *base_path)
{
    if (member->inventory == NULL) {
        return;
    }

    char path[320];
    struct binary_file file;
    snprintf(path, sizeof(path), "%s%s", base_path, game_text(TEXT_CHAR_ITEMS_EXT));
    file_assign(&file, path);
    file_rewrite(&file, 1);

    for (const struct item *item = member->inventory; item != NULL; item = item->next) {
        file_write_item(&file, item);
    }
    file_close(&file);
}

/* Open a character sidecar file for writing and serialize every effect in the list. */
static void write_effect_sidecar(const struct character *member, const char *base_path)
{
    if (member->effects == NULL) {
        return;
    }

    char path[320];
    struct binary_file file;
    snprintf(path, sizeof(path), "%s%s", base_path, game_text(TEXT_CHAR_EFFECTS_EXT));
    file_assign(&file, path);
    file_rewrite(&file, 1);

    for (const struct effect *eff = member->effects; eff != NULL; eff = eff->next) {
        file_write_effect(&file, eff);
    }
    file_close(&file);
}

/* Load a character's inventory item list from its sidecar file, if present. */
static void load_item_sidecar(const char *base_path, const char *prompt, struct character *member)
{
    char path[320];
    struct binary_file file;
    uint16_t bytes_read = 0;

    snprintf(path, sizeof(path), "%s%s", base_path, game_text(TEXT_CHAR_ITEMS_EXT));
    if (!probe_file_exists(path)) {
        return;
    }

    struct item *node = (struct item *)runtime_alloc_raw(sizeof(struct item));
    member->inventory = node;
    (void)open_data_file(path, prompt, false, &file);

    for (;;) {
        file_read_item(&file, node, &bytes_read);
        if (bytes_read != ITEM_RECORD_SIZE) {
            struct item **link = &member->inventory;
            while (*link != node) link = &(*link)->next;
            *link = NULL;
            runtime_free_raw(node, sizeof *node);
            break;
        }
        node->next = NULL;
        if (!file_eof(&file)) {
            struct item *next = (struct item *)runtime_alloc_raw(sizeof(struct item));
            node->next = next;
            node = next;
        }
        if (file_eof(&file)) {
            break;
        }
    }
    file_close(&file);
}

/* Load a character's active effect list from its sidecar file, if present. */
static void load_effect_sidecar(const char *base_path, const char *prompt, struct character *member)
{
    char path[320];
    struct binary_file file;
    uint16_t bytes_read = 0;

    snprintf(path, sizeof(path), "%s%s", base_path, game_text(TEXT_CHAR_EFFECTS_EXT));
    if (!probe_file_exists(path)) {
        return;
    }

    struct effect *node = (struct effect *)runtime_alloc_raw(sizeof(struct effect));
    member->effects = node;
    (void)open_data_file(path, prompt, false, &file);

    for (;;) {
        file_read_effect(&file, node, &bytes_read);
        if (bytes_read != EFFECT_RECORD_SIZE) {
            struct effect **link = &member->effects;
            while (*link != node) link = &(*link)->next;
            *link = NULL;
            runtime_free_raw(node, sizeof *node);
            break;
        }
        node->next = NULL;
        if (!file_eof(&file)) {
            struct effect *next = (struct effect *)runtime_alloc_raw(sizeof(struct effect));
            node->next = next;
            node = next;
        }
        if (file_eof(&file)) {
            break;
        }
    }
    file_close(&file);
}

/* Build the base filename and register a new character in the roster file. */
static void prepare_new_character_path(const struct character *member, char *base_out,
                                       size_t base_out_size, char *ext_out, size_t ext_out_size)
{
    struct menu_node *roster = NULL;
    struct menu_node *tail = NULL;
    char member_name[32];
    char stem[NAME_LIMIT + 1];

    read_roster_names_and_mark_party(&roster);
    for (tail = roster; tail != NULL && tail->next != NULL; tail = tail->next) {
    }

    struct menu_node *entry = (struct menu_node *)runtime_alloc_raw(sizeof(*entry));
    memset(entry, 0, sizeof(*entry));
    short_text_to_cstr(&member->name, member_name, sizeof(member_name));
    copy_capped(entry->text, sizeof(entry->text), member_name, NAME_LIMIT);

    if (tail != NULL) {
        tail->next = entry;
    } else {
        roster = entry;
    }

    write_roster_text_file(roster);
    release_menu_list_nodes(&roster);

    copy_capped(ext_out, ext_out_size, game_text(TEXT_CHAR_EXT_NEW), 4);
    build_sanitized_stem(member_name, game_text(TEXT_CHAR_NAME_SUFFIX), stem, sizeof(stem));
    snprintf(base_out, base_out_size, "%s%s", save_directory_path, stem);
}

/* Serialize the 5-byte live party position block into the provided byte buffer. */
static void pack_party_block(uint8_t out[PARTY_BLOCK_SIZE])
{
    out[0] = (uint8_t)current_game.party.x;
    out[1] = (uint8_t)current_game.party.y;
    out[2] = current_game.party.facing;
    out[3] = current_game.party.facing_wall;
    out[4] = current_game.party.cell;
}

/* Restore the 5-byte live party position block from the provided byte buffer. */
static void unpack_party_block(const uint8_t in[PARTY_BLOCK_SIZE])
{
    current_game.party.x = (int8_t)in[0];
    current_game.party.y = (int8_t)in[1];
    current_game.party.facing = in[2];
    current_game.party.facing_wall = in[3];
    current_game.party.cell = in[4];
}

/* Show the available save slots A..J and return the chosen letter, or '\0' on cancel. */
static char prompt_restore_slot(void)
{
    char available[SLOT_LIST_LIMIT + 1];
    char slot_path[320];
    char letter = '\0';
    uint8_t cancelled = 0;

    available[0] = '\0';
    for (char ch = SAVE_FIRST_LETTER; ch <= SAVE_LAST_LETTER; ch++) {
        build_save_slot_path(ch, slot_path, sizeof(slot_path));
        if (probe_file_exists(slot_path)) {
            char next[64];
            snprintf(next, sizeof(next), "%s%c%s",
                     available, ch, game_text(TEXT_SAVE_SLOT_SEPARATOR));
            copy_capped(available, sizeof(available), next, SLOT_LIST_LIMIT);
        }
    }

    if (available[0] == '\0') {
        return '\0';
    }

    for (;;) {
        letter = run_prompted_key_menu_with_wrapping_highlight(
            game_text(TEXT_LOAD_GAME_MENU_TITLE),
            available, MENU_BG_ATTR, MENU_FG_ATTR, MENU_BORDER_ATTR, 0, 0, &cancelled);

        if (letter >= SAVE_FIRST_LETTER && letter <= SAVE_LAST_LETTER) {
            build_save_slot_path(letter, slot_path, sizeof(slot_path));
            if (probe_file_exists(slot_path)) {
                return letter;
            }
        }
        if (letter == '\0') {
            return '\0';
        }
    }
}

/* Restore the saved party character records listed in the world save header. */
static void load_saved_party_members(void)
{
    uint8_t count = current_game.saved_character_count;
    assert(count <= MAX_SAVE_SLOTS_IN_HEADER);
    if (count > MAX_SAVE_SLOTS_IN_HEADER) {
        count = MAX_SAVE_SLOTS_IN_HEADER;
    }

    for (uint8_t i = 0; i < count; i++) {
        char raw_name[NAME_LIMIT + 1];
        char stem[NAME_LIMIT + 1];
        char path[320];

        char_file_to_cstr(&current_game.character_files[i], raw_name, sizeof(raw_name));
        build_sanitized_stem(raw_name, game_text(TEXT_CHAR_NAME_SUFFIX), stem, sizeof(stem));
        snprintf(path, sizeof(path), "%s%s%s",
                 save_directory_path, stem, game_text(TEXT_RESTORE_CHAR_EXT));

        if (probe_file_exists(path)) {
            struct character *member =
                (struct character *)runtime_alloc_raw(sizeof(struct character));
            load_character_items_and_effects(stem, member, true, true);
            append_character_to_party(&current_game, member);
            check_save_directory();
        }
    }
}

/* Restore skips orphan sidecars; save checks them even without a main file. */
static void erase_member_sidecars(const struct character *m, bool restoring)
{
    char member_name[32];
    char stem[NAME_LIMIT + 1];
    char base_path[320];

    short_text_to_cstr(&m->name, member_name, sizeof(member_name));
    build_sanitized_stem(member_name, game_text(TEXT_CHAR_NAME_SUFFIX), stem, sizeof(stem));
    snprintf(base_path, sizeof(base_path), "%s%s", save_directory_path, stem);

    if (!erase_if_exists(base_path, game_text(TEXT_SIDECAR_EXT_MAIN)) && restoring)
        return;
    erase_if_exists(base_path, game_text(TEXT_SIDECAR_EXT_ITEMS));
    erase_if_exists(base_path, game_text(TEXT_SIDECAR_EXT_EFFECTS));
}

/* Refresh character portraits, restore map geometry or wall sets, and trigger saved animations. */
static void finalize_restored_world(const struct saved_world_header *header)
{
    for (struct character *m = current_game.party.members; m != NULL; m = m->next) {
        current_game.party.active = m;
        build_active_character_picture(true);
    }
    current_game.party.active = current_game.party.members;

    current_game.resource_file = header->saved_resource_file;
    if (current_game.unknown_a < 2) {
        load_3d_map_geometry(&current_game, header->map_id);
    }

    if (current_game.unknown_a > 1) {
        load_picture_pair(game_text(TEXT_RESTORE_FALLBACK_PICTURE),
                                    FALLBACK_PICTURE_SLOT, 0);
    } else {
        for (int i = WALL_PAIR_FIRST; i <= WALL_PAIR_LAST; i++) {
            loaded_wall_pairs[i][0] = (uint16_t)header->wall_pairs[i][0];
            loaded_wall_pairs[i][1] = (uint16_t)header->wall_pairs[i][1];
            if (header->wall_pairs[i][0] >= 0) {
                load_wall_set((uint8_t)header->wall_pairs[i][0],
                                         (uint8_t)header->wall_pairs[i][1]);
            }
        }
    }

    if (header->anim_trigger != 0) {
        render_position_table_animation(0);
    }
    return_without_key_poll();
    clear_status_row();
}

/* Read the roster text file into a linked list and mark characters currently in the party. */
void read_roster_names_and_mark_party(struct menu_node **head)
{
    char path[320];
    struct text_file file;
    struct menu_node *tail = NULL;

    *head = NULL;
    check_save_directory();

    snprintf(path, sizeof(path), "%s%s", save_directory_path, game_text(TEXT_ROSTER_FILENAME));
    if (!probe_file_exists(path)) {
        return;
    }

    text_assign(&file, path);
    text_reset(&file);

    while (!text_eof(&file)) {
        struct menu_node *entry = (struct menu_node *)runtime_alloc_raw(sizeof(*entry));
        memset(entry, 0, sizeof(*entry));

        if (*head == NULL) {
            *head = entry;
        } else {
            tail->next = entry;
        }
        tail = entry;

        text_read_line(&file, entry->text, NAME_LIMIT + 1);
        text_skip_line(&file);

        if (is_name_in_party(entry->text)) {
            char marked[NAME_LIMIT + 1];
            snprintf(marked, sizeof(marked), "%s%s",
                     game_text(TEXT_ROSTER_PARTY_MARKER), entry->text);
            copy_capped(entry->text, sizeof(entry->text), marked, NAME_LIMIT);
        }
    }

    text_close(&file);
}

/* Write all non-party roster entry names to the roster text file. */
void write_roster_text_file(struct menu_node *head)
{
    char path[320];
    struct text_file file;
    uint16_t err = 0;

    check_save_directory();
    do {
        snprintf(path, sizeof(path), "%s%s", save_directory_path, game_text(TEXT_ROSTER_FILENAME));
        text_assign(&file, path);
        text_rewrite(&file);
        err = file_io_result();
        if (err != 0) {
            show_drive_error_prompt(game_text(TEXT_ROSTER_WRITE_ERROR_PREFIX), game_text(TEXT_ROSTER_WRITE_ERROR_SUFFIX));
        }
    } while (err != 0);

    for (const struct menu_node *node = head; node != NULL; node = node->next) {
        if (node->text[0] != ROSTER_PARTY_MARKER_CHAR) {
            text_write_line(&file, node->text);
        }
    }
    text_close(&file);
}

/* Verify the save directory is accessible, prompting until access succeeds or is denied. */
void check_save_directory(void)
{
    char dir_path[256];
    uint16_t err = 0;

    do {
        size_t len = strlen(save_directory_path);
        if (len > 0) {
            len--;
        }
        copy_capped(dir_path, sizeof(dir_path), save_directory_path, len);
        dos_change_directory(dir_path);
        err = file_io_result();

        if (err != 0 && err != DIR_ACCESS_DENIED_OK) {
            show_drive_error_prompt(game_text(TEXT_SAVE_DIR_ERROR_PREFIX), game_text(TEXT_SAVE_DIR_ERROR_SUFFIX));
        }
    } while (err != 0 && err != DIR_ACCESS_DENIED_OK);
}

/* Write a character record and its optional item and effect sidecar files. */
void write_character_files(struct character *member, const char *file_base)
{
    char short_base[SHORT_BASE_LIMIT + 1];
    char base_path[320];
    char ext[8];
    char main_path[336];
    struct binary_file file;
    uint16_t err = 0;

    copy_capped(short_base, sizeof(short_base), file_base, SHORT_BASE_LIMIT);
    if (short_base[0] == '\0') {
        prepare_new_character_path(member, base_path, sizeof(base_path), ext, sizeof(ext));
    } else {
        check_save_directory();
        copy_capped(ext, sizeof(ext), game_text(TEXT_CHAR_EXT_SAVED), 4);
        snprintf(base_path, sizeof(base_path), "%s%s", save_directory_path, short_base);
    }

    do {
        snprintf(main_path, sizeof(main_path), "%s%s", base_path, ext);
        file_assign(&file, main_path);
        file_rewrite(&file, 1);
        err = file_io_result();
        if (err != 0) {
            show_drive_error_prompt(game_text(TEXT_CHAR_WRITE_ERROR_PREFIX), game_text(TEXT_CHAR_WRITE_ERROR_SUFFIX));
        }
    } while (err != 0);

    file_write_character(&file, member);
    file_close(&file);

    erase_if_exists(base_path, game_text(TEXT_CHAR_ITEMS_EXT));
    write_item_sidecar(member, base_path);
    erase_if_exists(base_path, game_text(TEXT_CHAR_EFFECTS_EXT));
    write_effect_sidecar(member, base_path);
}

/* Load a character record and its optional item and effect linked lists from disk. */
void load_character_items_and_effects(const char *name, struct character *member,
                                      bool from_save_dir, bool use_save_ext)
{
    char base_path[520];
    char prompt[256];
    char ext[8];
    char main_path[540];
    struct binary_file file;
    uint16_t bytes_read = 0;

    if (from_save_dir) {
        char clean[256];
        clean_and_uppercase_name(name, clean, sizeof(clean));
        snprintf(base_path, sizeof(base_path), "%s%s", save_directory_path, clean);
        snprintf(prompt, sizeof(prompt), "%s%c%s",
                 game_text(TEXT_CHAR_LOAD_PROMPT_PREFIX),
                 save_drive_letter,
                 game_text(TEXT_PROMPT_COLON_SUFFIX));
    } else {
        copy_capped(base_path, sizeof(base_path), name, 255);
        snprintf(prompt, sizeof(prompt), "%s%c%s",
                 disk_prompt_table[current_game.resource_file],
                 active_drive_letter,
                 game_text(TEXT_PROMPT_COLON_SUFFIX));
    }

    copy_capped(ext, sizeof(ext),
                use_save_ext ? game_text(TEXT_CHAR_EXT_SAVED) : game_text(TEXT_CHAR_EXT_NEW), 4);
    snprintf(main_path, sizeof(main_path), "%s%s", base_path, ext);

    (void)open_data_file(main_path, prompt, false, &file);
    file_read_character(&file, member, &bytes_read);
    file_close(&file);
    if (bytes_read != CHARACTER_RECORD_SIZE) {
        *member = (struct character){0};
        file_io_check();
        return;
    }

    member->next = NULL;
    member->inventory = NULL;
    member->effects = NULL;
    member->combat = NULL;

    load_item_sidecar(base_path, prompt, member);
    load_effect_sidecar(base_path, prompt, member);
    return_without_key_poll();
}

/* Prompt for a saved game slot and restore world state, party members, and display assets. */
void restore_selected_saved_game(void)
{
    struct binary_file file;
    struct saved_world_header header = {0};
    char slot_path[320];
    char prompt[256];
    uint8_t party_block[PARTY_BLOCK_SIZE];
    uint16_t bytes_read = 0;

    check_save_directory();
    char slot = prompt_restore_slot();
    if (slot == '\0') {
        return;
    }

    build_save_slot_path(slot, slot_path, sizeof(slot_path));
    snprintf(prompt, sizeof(prompt), "%s%s",
             game_text(TEXT_LOAD_GAME_PROMPT_PREFIX), save_directory_path);
    (void)open_data_file(slot_path, prompt, true, &file);

    clear_status_row();
    print_text_at(0, STATUS_ROW, STATUS_TEXT_ATTR, game_text(TEXT_LOADING_GAME_BANNER));

    file_block_read(&file, &current_game.resource_file, 1, &bytes_read);
    file_block_read(&file, window_buffer_0, WORLD_BUF_0_SIZE, &bytes_read);
    file_block_read(&file, window_buffer_1, WORLD_BUF_1_SIZE, &bytes_read);
    file_block_read(&file, window_buffer_2, WORLD_BUF_2_SIZE, &bytes_read);
    file_block_read(&file, current_game.encounter.script, SCRIPT_BUF_SIZE, &bytes_read);
    file_block_read(&file, party_block, PARTY_BLOCK_SIZE, &bytes_read);
    unpack_party_block(party_block);
    file_block_read(&file, &current_game.unknown_a, 1, &bytes_read);
    file_block_read(&file, &current_game.mode, 1, &bytes_read);
    file_block_read(&file, &current_game.saved_character_count, 1, &bytes_read);
    file_block_read(&file, current_game.character_files,
                    sizeof(current_game.character_files), &bytes_read);
    file_close(&file);

    read_saved_world_header(window_buffer_0, window_buffer_1, &header);
    restore_world_words(&current_game, window_buffer_0, window_buffer_1);
    current_game.map.id = (uint8_t)current_game.encounter.area.map_number;
    current_game.party.size = 0; /* 006F:1602 relinks the saved roster below. */

    picture_enabled = header.picture_enabled;
    music_enabled = header.music_enabled;
    delay_calibration = header.delay_calibration;
    header.script_pending_word = 0;
    write_saved_world_header(window_buffer_0, window_buffer_1, &header);

    load_saved_party_members();
    for (const struct character *m = current_game.party.members; m; m = m->next)
        erase_member_sidecars(m, true);
    finalize_restored_world(&header);
}

/* Prompt for a save slot and write world state, party roster, and character files. */
void save_game_to_selected_slot(void)
{
    struct binary_file file;
    struct saved_world_header header = {0};
    char slot_path[320];
    uint8_t party_block[PARTY_BLOCK_SIZE];
    char slot = '\0';
    uint8_t cancelled = 0;
    uint16_t err = 0;

    do {
        slot = run_prompted_key_menu_with_wrapping_highlight(
            game_text(TEXT_SAVE_SLOT_PROMPT), game_text(TEXT_SAVE_GAME_MENU_TITLE),
            MENU_BG_ATTR, MENU_FG_ATTR, MENU_BORDER_ATTR,
            0, (current_game.mode == MODE_ALLOW_ENTER_SAVE) ? 1 : 0, &cancelled);
    } while (slot != '\0' && (slot < SAVE_FIRST_LETTER || slot > SAVE_LAST_LETTER));

    if (slot == '\0') {
        return;
    }

    check_save_directory();
    do {
        build_save_slot_path(slot, slot_path, sizeof(slot_path));
        file_assign(&file, slot_path);
        file_rewrite(&file, 1);
        err = file_io_result();
        if (err != 0) {
            show_drive_error_prompt(game_text(TEXT_SAVE_WRITE_ERROR_PREFIX), game_text(TEXT_SAVE_WRITE_ERROR_SUFFIX));
        }
    } while (err != 0);

    clear_status_row();
    print_text_at(0, STATUS_ROW, STATUS_TEXT_ATTR, game_text(TEXT_SAVING_GAME_BANNER));

    store_world_words(&current_game, window_buffer_0, window_buffer_1);
    read_saved_world_header(window_buffer_0, window_buffer_1, &header);
    for (int i = WALL_PAIR_FIRST; i <= WALL_PAIR_LAST; i++) {
        header.wall_pairs[i][0] = (int16_t)loaded_wall_pairs[i][0];
        header.wall_pairs[i][1] = (int16_t)loaded_wall_pairs[i][1];
    }
    header.delay_calibration = delay_calibration;
    header.music_enabled = music_enabled;
    header.picture_enabled = picture_enabled;
    header.saved_resource_file = current_game.resource_file;
    write_saved_world_header(window_buffer_0, window_buffer_1, &header);

    file_block_write(&file, &current_game.resource_file, 1);
    file_block_write(&file, window_buffer_0, WORLD_BUF_0_SIZE);
    file_block_write(&file, window_buffer_1, WORLD_BUF_1_SIZE);
    file_block_write(&file, window_buffer_2, WORLD_BUF_2_SIZE);
    file_block_write(&file, current_game.encounter.script, SCRIPT_BUF_SIZE);
    pack_party_block(party_block);
    file_block_write(&file, party_block, PARTY_BLOCK_SIZE);
    file_block_write(&file, &current_game.unknown_a, 1);
    file_block_write(&file, &current_game.mode, 1);

    uint8_t count = 0;
    for (const struct character *m = current_game.party.members; m != NULL; m = m->next) {
        assert(count < MAX_SAVE_SLOTS_IN_HEADER);
        if (count >= MAX_SAVE_SLOTS_IN_HEADER) {
            break;
        }
        char entry_name[NAME_LIMIT + 1];
        snprintf(entry_name, sizeof(entry_name), "%s%c%u",
                 game_text(TEXT_SAVE_CHAR_FILE_PREFIX), slot, (unsigned)(count + 1u));
        cstr_to_char_file(entry_name, &current_game.character_files[count]);
        count++;
    }
    current_game.saved_character_count = count;

    file_block_write(&file, &current_game.saved_character_count, 1);
    file_block_write(&file, current_game.character_files, sizeof(current_game.character_files));
    file_close(&file);

    uint8_t idx = 0;
    for (struct character *m = current_game.party.members; m != NULL; m = m->next) {
        idx++;
        char char_base[SHORT_BASE_LIMIT + 1];
        snprintf(char_base, sizeof(char_base), "%s%c%u",
                 game_text(TEXT_SAVE_CHAR_FILE_PREFIX), slot, (unsigned)idx);
        write_character_files(m, char_base);
        erase_member_sidecars(m, false);
    }

    save_succeeded_flag = 1;
    clear_status_row();
}
