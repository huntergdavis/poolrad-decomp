#include "../common/runtime.h"



#include <string.h>

enum {
    GAME_MODE_CAMP = 2,
    KEY_SAVE = 'S',
    KEY_VIEW = 'V',
    KEY_MAGIC = 'M',
    KEY_REST = 'R',
    KEY_ALTER = 'A',
    KEY_ORDER = 'O',
    KEY_DROP = 'D',
    KEY_SPEED = 'S',
    KEY_ICON = 'I',
    KEY_PREFERENCES = 'P',
    KEY_FASTER = 'F',
    KEY_SLOWER = 'S',
    KEY_ARROW_UP = 'H',
    KEY_ARROW_DOWN = 'P',
    KEY_YES = 'Y',
    SPEED_MIN = 0,
    SPEED_MAX = 9,
    UI_FG = 13,
    UI_BG = 10,
    UI_BORDER = 15,
    PROMPT_FG = 14,
    MENU_OPTION_CAPACITY = 41,
    SPEED_NUMBER_BUF_SIZE = 16,
    SPEED_LINE_BUF_SIZE = 128,
    STATUS_LIST_LEFT = 17,
    STATUS_LIST_TOP = 1,
    STATUS_LIST_RIGHT = 38,
    STATUS_LIST_BOTTOM = 11,
    CAMP_MSG_LEFT = 1,
    CAMP_MSG_TOP = 17,
    CAMP_MSG_RIGHT = 38,
    CAMP_MSG_BOTTOM = 22,
    CAMP_MSG_COL = 1,
    CAMP_MSG_ROW = 18
};

/* Run the camp script entry, open the camp menu, and run the follow-up entry if the camp menu requested it. */
void run_camp_script(struct game_state *game)
{
    bool follow_up = false;

    run_ecl_interpreter_loop(vm_for_game(game), game->encounter.entries.camp);
    run_camp_menu(game, &follow_up);
    if (follow_up) {
        redraw_screen_for_game_mode();
        run_ecl_interpreter_loop(vm_for_game(game), game->encounter.entries.after_camp);
    }
    refresh_selected_exploration_view();
    camp_script_active = 0;
}

/* Confirm dropping the active member or quitting if they are the only party member. */
void confirm_drop_or_exit(struct game_state *game)
{
    struct character *active = game->party.active;
    bool is_only_member = (active == game->party.members && !active->next);

    if (is_only_member) {
        if (prompt_yes_no(game_text(TEXT_CAMP_DROP_LAST_PROMPT), PROMPT_FG, UI_BG, UI_BORDER) != KEY_YES)
            return;
        unlink_and_release_active_member(game, false, true);
        restore_sound_and_video_then_quit();
        return;
    }

    show_character_message(active, game_text(TEXT_CAMP_DROP_NOTICE), UI_BG, 0);
    if (prompt_yes_no(game_text(TEXT_CAMP_DROP_CONFIRM), PROMPT_FG, UI_BG, UI_BORDER) != KEY_YES) {
        show_character_message(active, game_text(TEXT_CAMP_DROP_CANCELLED), UI_BG, 1);
        return;
    }

    /* Select message text by active_in_combat; exact NPC/PC wording is bound via game_text. */
    const char *done_msg = (active->active_in_combat != 0)
        ? game_text(TEXT_CAMP_DROP_NPC_DONE)
        : game_text(TEXT_CAMP_DROP_PC_DONE);
    show_character_message(active, done_msg, UI_BG, 1);
    unlink_and_release_active_member(game, false, true);
    clear_display_rectangle(STATUS_LIST_LEFT, STATUS_LIST_TOP, STATUS_LIST_RIGHT, STATUS_LIST_BOTTOM, CLEAR_LAYER_WINDOW);
    draw_party_status_list(game->party.active);
}

/* Append text to a bounded C string buffer. */
static void append_text(char *dst, size_t cap, const char *src)
{
    size_t used = strlen(dst);
    if (used + 1 >= cap)
        return;
    strncat(dst, src, cap - used - 1);
}

/* Draw the current game speed line and build the faster/slower/exit menu text. */
static void draw_speed_prompt(char menu[MENU_OPTION_CAPACITY])
{
    char number[SPEED_NUMBER_BUF_SIZE];
    char line[SPEED_LINE_BUF_SIZE];

    format_decimal(game_speed_setting, false, number, sizeof number);
    line[0] = '\0';
    append_text(line, sizeof(line), game_text(TEXT_CAMP_SPEED_HEADER));
    append_text(line, sizeof(line), number);
    append_text(line, sizeof(line), game_text(TEXT_CAMP_SPEED_SUFFIX));
    print_text_at(CAMP_MSG_COL, CAMP_MSG_ROW, UI_BG, line);

    menu[0] = '\0';
    if (game_speed_setting > SPEED_MIN)
        append_text(menu, MENU_OPTION_CAPACITY, game_text(TEXT_CAMP_SPEED_FASTER));
    if (game_speed_setting < SPEED_MAX)
        append_text(menu, MENU_OPTION_CAPACITY, game_text(TEXT_CAMP_SPEED_SLOWER));
    append_text(menu, MENU_OPTION_CAPACITY, game_text(TEXT_CAMP_SPEED_EXIT));
}

/* Apply one key press to the game speed setting. */
static void apply_speed_key(char key, bool extended)
{
    if (extended) {
        if (key == KEY_ARROW_DOWN && game_speed_setting > SPEED_MIN)
            game_speed_setting--;
        else if (key == KEY_ARROW_UP && game_speed_setting < SPEED_MAX)
            game_speed_setting++;
        return;
    }

    /* Plain 'F'/'S' in the original adjust speed without clamping to 0..9. */
    if (key == KEY_FASTER)
        game_speed_setting--;
    else if (key == KEY_SLOWER)
        game_speed_setting++;
}

/* Let the player adjust the game speed setting until they exit the speed menu. */
void prompt_game_speed(void)
{
    char menu[MENU_OPTION_CAPACITY];
    char key;

    do {
        draw_speed_prompt(menu);
        bool extended = false;
        key = run_party_prompted_menu(game_text(TEXT_CAMP_SPEED_PROMPT), menu, UI_FG, UI_BG, UI_BORDER, true, true, &extended);
        apply_speed_key(key, extended);
        /* Exit when the key belongs to the Pascal stop set. */
    } while (!party_set_contains(key, msg_camp_speed_stop_keys));

    clear_mode_text_rectangle();
}

/* Run the preferences submenu for toggling the two preference bytes. */
static void run_preferences_submenu(void)
{
    char menu[MENU_OPTION_CAPACITY];
    char key;

    do {
        /* DS:49F6 monsters; DS:49F5 portraits, saved in bit 1 of area +1FE. */
        menu[0] = '\0';
        append_text(menu, sizeof(menu), music_enabled ? game_text(TEXT_CAMP_PREF_MAGIC_ON) : game_text(TEXT_CAMP_PREF_MAGIC_OFF));
        append_text(menu, sizeof(menu), picture_enabled ? game_text(TEXT_CAMP_PREF_PIC_ON) : game_text(TEXT_CAMP_PREF_PIC_OFF));
        append_text(menu, sizeof(menu), game_text(TEXT_CAMP_PREF_EXIT));

        bool extended = false;
        key = run_party_prompted_menu(game_text(TEXT_CAMP_PREF_PROMPT), menu, UI_FG, UI_BG, UI_BORDER, false, true, &extended);
        if (key == KEY_MAGIC)
            music_enabled = !music_enabled;
        else if (key == KEY_PREFERENCES)
            picture_enabled = !picture_enabled;
        /* Exit when the key belongs to the Pascal stop set. */
    } while (!party_set_contains(key, msg_camp_alter_exit_keys));
}

/* Run the camp Alter menu for marching order, dropping, speed, icons and preferences. */
void run_camp_alter_menu(struct game_state *game)
{
    char key = ' ';

    while (!party_set_contains(key, msg_camp_alter_exit_keys)) {
        bool extended = false;
        key = run_party_prompted_menu(game_text(TEXT_CAMP_ALTER_TITLE), game_text(TEXT_CAMP_ALTER_OPTIONS),
                                      UI_FG, UI_BG, UI_BORDER, true, true, &extended);

        if (extended) {
            select_active_party_member(&game->party, key);
            draw_party_status_list(game->party.active);
            continue;
        }

        switch (key) {
        case KEY_ORDER:
            run_party_order_menu(&game->party);
            break;
        case KEY_DROP:
            confirm_drop_or_exit(game);
            break;
        case KEY_SPEED:
            prompt_game_speed();
            break;
        case KEY_ICON:
            run_icon_editor(game);
            redraw_screen_for_game_mode();
            break;
        case KEY_PREFERENCES:
            run_preferences_submenu();
            break;
        default:
            break;
        }
    }
}

/* Dispatch one non-extended command key from the main camp menu. */
static void dispatch_camp_command(struct game_state *game, char key, bool *done)
{
    switch (key) {
    case KEY_SAVE:
        save_game_to_selected_slot();
        if (prompt_yes_no(game_text(TEXT_CAMP_SAVE_PROMPT), PROMPT_FG, UI_BG, UI_BORDER) == KEY_YES)
            restore_sound_and_video_then_quit();
        break;
    case KEY_VIEW: {
        bool view_done = false;
        dispatch_character_view_menu(game, &view_done);
        break;
    }
    case KEY_MAGIC:
        run_camp_magic_command_menu(game, done);
        break;
    case KEY_REST:
        seed_rest_time_from_party(game, done);
        break;
    case KEY_ALTER:
        run_camp_alter_menu(game);
        break;
    default:
        break;
    }
}

/* Enter camp mode, run the camp command loop, and restore the previous game mode on exit. */
void run_camp_menu(struct game_state *game, bool *done)
{
    uint8_t saved_mode = game->mode;
    game->mode = GAME_MODE_CAMP;

    rest_heal_counter = 0;
    memset(rest_time_columns, 0, sizeof(rest_time_columns));

    redraw_screen_for_game_mode();
    clear_display_rectangle(CAMP_MSG_LEFT, CAMP_MSG_TOP, CAMP_MSG_RIGHT, CAMP_MSG_BOTTOM, CLEAR_LAYER_WINDOW);
    print_text_at(CAMP_MSG_COL, CAMP_MSG_ROW, UI_BG, game_text(TEXT_CAMP_TITLE));
    clear_party_pending_study_state(game);

    *done = false;
    char key = ' ';

    /* Exit when the key belongs to the Pascal stop set. */
    while (!*done && !party_set_contains(key, msg_camp_exit_keys)) {
        bool extended = false;
        key = run_party_prompted_menu(game_text(TEXT_CAMP_MENU_PROMPT), game_text(TEXT_CAMP_MENU_OPTIONS),
                                      UI_FG, UI_BG, UI_BORDER, true, true, &extended);

        if (extended) {
            select_active_party_member(&game->party, key);
            draw_party_status_list(game->party.active);
            continue;
        }

        dispatch_camp_command(game, key, done);
    }

    clear_party_pending_study_state(game);
    selected_spell_target = NULL;
    game->mode = saved_mode;
    display_status_line();
    clear_mode_text_rectangle();
    clear_status_row();
}
