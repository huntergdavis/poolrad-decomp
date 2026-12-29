#include "../common/runtime.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>




enum {
    VIEW_MODE_3D = 1,
    VIEW_MODE_TILE_FIRST = 2,
    VIEW_MODE_TILE_LAST = 4,
    TILE_MAP_MAX_X = MAP_SIZE - 1,
    TILE_MAP_MAX_Y = 35,
    STEP_COUNTER_LIMIT = 255,
    FULL_TURN = 8,
    KEY_PROMPT_ATTR_A = 13,
    KEY_PROMPT_ATTR_B = 10,
    KEY_PROMPT_ATTR_C = 15,
    MESSAGE_COLOR_WARNING = 14,
    MESSAGE_AREA_LEFT = 1,
    MESSAGE_AREA_TOP = 17,
    MESSAGE_AREA_RIGHT = 38,
    MESSAGE_AREA_BOTTOM = 22,
    TIME_COLUMN_3D_STEP = 1,
    TIME_COLUMN_3D_STEP_ALT = 2,
    TIME_COLUMN_SEARCH = 2,
    TIME_COLUMN_TILE_STEP = 3,
    TIME_STEPS_SEARCH = 1,
    TIME_STEPS_TILE_MOVE = 12,
    FLAG_SEARCH_ACTIVE = 2,
    LOADED_PICTURE_EMPTY = 0xFF
};

/* Wrap one coordinate to the opposite edge of the 16x16 map. */
static int8_t wrap_map_edge(int value)
{
    if (value < 0)
        return MAP_SIZE - 1;
    if (value > MAP_SIZE - 1)
        return 0;
    return (int8_t)value;
}

/* Prompt to change disks or save and quit when the target area file is missing. */
void prompt_area_transition(struct game_state *game, const char *area_name)
{
    enum { AREA_NAME_LIMIT = 40, AREA_PROMPT_LIMIT = 40 };
    char local_name[AREA_NAME_LIMIT + 1];
    char prompt[AREA_PROMPT_LIMIT + 1];
    uint8_t extended = 0;

    /* Copy at most 40 bytes before probing, matching OVL_006F_22D5 string[40]. */
    size_t name_len = 0;
    while (name_len < AREA_NAME_LIMIT && area_name[name_len] != '\0')
        name_len++;
    memcpy(local_name, area_name, name_len);
    local_name[name_len] = '\0';

    if (probe_file_exists(local_name))
        return;

    /* OVL_006F_22D5 formats resource_file with width 0 into string[1]: first decimal digit. */
    unsigned first_digit = game->resource_file;
    while (first_digit >= 10u)
        first_digit /= 10u;

    snprintf(prompt, sizeof prompt, "%s%c",
             game_text(TEXT_AREA_DISK_PROMPT), (char)('0' + first_digit));
    uint8_t key = run_prompted_key_menu_with_wrapping_highlight(
        game_text(TEXT_AREA_TRANSITION_KEYS), prompt,
        KEY_PROMPT_ATTR_A, KEY_PROMPT_ATTR_B, KEY_PROMPT_ATTR_C,
        false, false, &extended);

    if (extended || key != 'S')
        return;

    struct party *party = &game->party;
    /* OVL_006F_22D5 subtracts modulo 256, then tests signed byte < 0 (-> 15) and > 15 (-> 0). */
    uint8_t prev_x = (uint8_t)((uint8_t)party->x - (uint8_t)step_delta_x[party->facing]);
    uint8_t prev_y = (uint8_t)((uint8_t)party->y - (uint8_t)step_delta_y[party->facing]);
    if (prev_x >= 128u)
        party->x = MAP_SIZE - 1;
    else if (prev_x > MAP_SIZE - 1)
        party->x = 0;
    else
        party->x = (int8_t)prev_x;
    if (prev_y >= 128u)
        party->y = MAP_SIZE - 1;
    else if (prev_y > MAP_SIZE - 1)
        party->y = 0;
    else
        party->y = (int8_t)prev_y;

    restore_resource_file();
    save_game_to_selected_slot();
    restore_sound_and_video_then_quit();
}

/* Take one cardinal step, wrapping at the edge, then refresh both map readings. */
void step_party_and_refresh_geo_cache(struct game_state *game)
{
    struct party *party = &game->party;
    const int last = MAP_SIZE - 1;

    switch (party->facing) {
    case NORTH:
        party->y = party->y > 0 ? party->y - 1 : last;
        break;
    case EAST:
        party->x = party->x < last ? party->x + 1 : 0;
        break;
    case SOUTH:
        party->y = party->y < last ? party->y + 1 : 0;
        break;
    case WEST:
        party->x = party->x > 0 ? party->x - 1 : last;
        break;
    }

    /* Even when the party stays put, both readings change with the map. */
    party->cell = (uint8_t)map_special(&game->map, party->x, party->y);
    party->facing_wall = (uint8_t)map_wall(&game->map, party->x, party->y,
                                           (enum direction)party->facing);
}

/* Correct only a coordinate whose proposed step would leave the map. */
static bool correct_edge(int8_t *position, int proposed)
{
    /* The boundary check sees the full sum, before a signed coordinate wraps. */
    if (*position == INT8_MAX && proposed == INT8_MIN)
        proposed = INT8_MAX + 1;
    if (*position == INT8_MIN && proposed == INT8_MAX)
        proposed = INT8_MIN - 1;

    if (proposed < 0)
        *position = 0;
    else if (proposed >= MAP_SIZE)
        *position = MAP_SIZE - 1;
    else
        return false;
    return true;
}

/* Before moving forward, record whether either map edge stopped a step. */
void preflight_up_grid_boundary(struct game_state *game)
{
    struct party *party = &game->party;
    /* Meaning not known yet: nonzero when a map edge stopped the step. */
    uint16_t *at_edge = &game->encounter.variables.unknown_d[1];
    *at_edge = 0;
    if (!map_door_state(&game->map, party->x, party->y, (enum direction)party->facing))
        return;

    int x, y;
    if (!square_beyond(party, &x, &y))
        return;

    bool corrected_x = correct_edge(&party->x, x);
    bool corrected_y = correct_edge(&party->y, y);
    *at_edge = corrected_x || corrected_y;
}

/* Advance the party one wrapped square, refresh cached map data, and tick time. */
void commit_wrapped_party_step(struct game_state *game)
{
    struct party *party = &game->party;

    dispatch_sound_command(step_sound_command);
    party->x = wrap_map_edge((int8_t)(party->x + step_delta_x[party->facing]));
    party->y = wrap_map_edge((int8_t)(party->y + step_delta_y[party->facing]));

    party->facing_wall = (uint8_t)map_wall(&game->map, party->x, party->y,
                                           (enum direction)party->facing);

    game->bash_menu_enabled = 1;
    pick_menu_enabled = 1;
    knock_menu_enabled = 1;

    party->cell = (uint8_t)map_special(&game->map, party->x, party->y);

    /* Bit 0 of variables.unknown_b[8] selects calendar column 2 instead of 1 (still 1 step); meaning not known yet. */
    uint8_t time_column = (game->encounter.variables.unknown_b[8] & 1u)
        ? TIME_COLUMN_3D_STEP_ALT : TIME_COLUMN_3D_STEP;
    advance_calendar_time_column_in_steps(time_column, 1);
}

/* Return true if the overland tile prevents movement entirely. */
static bool is_blocked_tile(uint8_t tile)
{
    if (tile == 0x4E || tile == 0xBC || tile == 0xF5)
        return true;
    if (tile >= 0x7E && tile <= 0x80)
        return true;
    if (tile >= 0x82 && tile <= 0x84)
        return true;
    if (tile >= 0xA8 && tile <= 0xAC)
        return true;
    if (tile >= 0xAE && tile <= 0xB3)
        return true;
    if (tile >= 0xDD && tile <= 0xDE)
        return true;
    if (tile >= 0xE1 && tile <= 0xE9)
        return true;
    return false;
}

/* Return true if the overland tile is water. */
static bool is_water_tile(uint8_t tile)
{
    return (tile >= 0x66 && tile <= 0x6C) || tile == 0x72;
}

/* Clamp a signed byte value to [low, high]. */
static int8_t clamp_byte(int8_t value, int8_t low, int8_t high)
{
    if (value < low)
        return low;
    if (value > high)
        return high;
    return value;
}

/* Attempt one step on the overland tile map if the destination tile is passable. */
void try_tile_map_step(struct game_state *game)
{
    const struct party *party = &game->party;
    /* Area unknown_a[195] and [196] hold the overland position; meaning not fully confirmed. */
    int8_t next_x = (int8_t)(game->encounter.area.unknown_a[195] + step_delta_x[party->facing]);
    int8_t next_y = (int8_t)(game->encounter.area.unknown_a[196] + step_delta_y[party->facing]);

    next_x = clamp_byte(next_x, 0, TILE_MAP_MAX_X);
    next_y = clamp_byte(next_y, 0, TILE_MAP_MAX_Y);

    int8_t column = (int8_t)(next_x + tile_column_offset[game->unknown_a]);
    /* The original did not check whether the mode-adjusted column stays within the table. */
    assert(column >= 0 && column < OVERLAND_MAP_WIDTH);
    assert(next_y >= 0 && next_y < OVERLAND_MAP_HEIGHT);

    uint8_t tile = overland_tile_map[next_y][column];
    if (is_blocked_tile(tile))
        return;

    bool water = is_water_tile(tile);
    /* Area unknown_h[130] allows entering water when nonzero; meaning not known yet. */
    if (water && game->encounter.area.unknown_h[130] == 0) {
        display_timed_message(game_text(TEXT_CANNOT_ENTER_WATER), MESSAGE_COLOR_WARNING);
        return;
    }

    game->encounter.area.unknown_a[195] = (uint16_t)(int16_t)next_x;
    game->encounter.area.unknown_a[196] = (uint16_t)(int16_t)next_y;
    advance_calendar_time_column_in_steps(TIME_COLUMN_TILE_STEP, TIME_STEPS_TILE_MOVE);
}

/* Toggle bit 0 of encounter.variables.unknown_b[8] (meaning not known yet). */
static void toggle_search_mode_bit(struct game_state *game)
{
    game->encounter.variables.unknown_b[8] ^= 1u;
}

/* Enable bit 1 of variables.unknown_b[8], tick time, and jump to the search script entry. */
static void trigger_search_action(struct game_state *game, bool *done)
{
    game->encounter.variables.unknown_b[8] |= FLAG_SEARCH_ACTIVE;
    advance_calendar_time_column_in_steps(TIME_COLUMN_SEARCH, TIME_STEPS_SEARCH);
    game->encounter.next_instruction = game->encounter.entries.search;
    *done = true;
}

/* Rotate the party facing by delta eighths, optionally play turn sound, and redraw. */
static void rotate_party_facing(struct game_state *game, int delta, bool play_sound)
{
    struct party *party = &game->party;
    party->facing = (uint8_t)((party->facing + delta) % FULL_TURN);
    if (play_sound)
        dispatch_sound_command(step_sound_command);

    party->facing_wall = (uint8_t)map_wall(&game->map, party->x, party->y,
                                           (enum direction)party->facing);
    draw_directional_wall_view(party->x, party->y, party->facing);
}

/* Handle a non-extended key in 3D map exploration mode. */
static void handle_3d_normal_key(struct game_state *game, uint8_t key, bool *done)
{
    struct party *party = &game->party;
    bool view_flag = 0;

    switch (key) {
    case 'A':
        /* Area unknown_c[8] disables the area-map fallback when nonzero. */
        if (game->encounter.area.unknown_c[8] == 0) {
            map_fallback_flag = map_fallback_flag == 0 ? 1 : 0;
            draw_directional_wall_view(party->x, party->y, party->facing);
        } else {
            display_timed_message(game_text(TEXT_AREA_MAP_UNAVAILABLE), MESSAGE_COLOR_WARNING);
        }
        break;
    case 'C':
        if (party->active->condition == CONDITION_UP)
            select_and_dispatch_memorized_spell();
        break;
    case 'V':
        dispatch_character_view_menu(game, &view_flag);
        break;
    case 'E':
        *done = true;
        break;
    case 'S':
        toggle_search_mode_bit(game);
        break;
    case 'L':
        trigger_search_action(game, done);
        break;
    }
}

/* Handle an extended arrow or party-selection key in 3D map exploration mode. */
static void handle_3d_extended_key(struct game_state *game, uint8_t key, bool *done)
{
    switch (key) {
    case 'H':
        preflight_up_grid_boundary(game);
        *done = true;
        break;
    case 'P':
        rotate_party_facing(game, 4, false);
        break;
    case 'K':
        rotate_party_facing(game, 6, true);
        break;
    case 'M':
        rotate_party_facing(game, 2, true);
        break;
    default:
        select_active_party_member(&game->party, key);
        draw_party_status_list(game->party.active);
        break;
    }
}

/* Run the exploration key loop for the 3D first-person map view. */
static uint8_t run_3d_key_loop(struct game_state *game)
{
    bool done = false;
    uint8_t key = 0;

    while (!done) {
        uint8_t extended = 0;
        key = run_prompted_key_menu_with_wrapping_highlight(
            game_text(TEXT_EXPLORE_PROMPT), game_text(TEXT_EXPLORE_3D_MENU),
            KEY_PROMPT_ATTR_A, KEY_PROMPT_ATTR_B, KEY_PROMPT_ATTR_C,
            true, false, &extended);

        if (!extended)
            handle_3d_normal_key(game, key, &done);
        else
            handle_3d_extended_key(game, key, &done);

        display_status_line();
    }
    return key;
}

/* Handle a non-extended key in overland tile map exploration mode. */
static void handle_tile_normal_key(struct game_state *game, uint8_t key, bool *done)
{
    bool view_flag = 0;

    switch (key) {
    case 'C':
        /* Unlike 3D mode, overland mode does not check whether the active member is up. */
        select_and_dispatch_memorized_spell();
        break;
    case 'V':
        dispatch_character_view_menu(game, &view_flag);
        break;
    case 'E':
        *done = true;
        break;
    case 'S':
        toggle_search_mode_bit(game);
        break;
    case 'L':
        trigger_search_action(game, done);
        break;
    }
}

/* Handle an extended arrow or party-selection key in overland tile map mode. */
static void handle_tile_extended_key(struct game_state *game, uint8_t key, bool *done)
{
    *done = true;
    switch (key) {
    case 'H':
        game->party.facing = NORTH;
        break;
    case 'M':
        game->party.facing = EAST;
        break;
    case 'P':
        game->party.facing = SOUTH;
        break;
    case 'K':
        game->party.facing = WEST;
        break;
    default:
        select_active_party_member(&game->party, key);
        draw_party_status_list(game->party.active);
        *done = false;
        break;
    }
}

/* Run the exploration key loop for the overland tile map view. */
static uint8_t run_tile_key_loop(struct game_state *game)
{
    if (current_vm.prev_exploration_mode < VIEW_MODE_TILE_FIRST) {
        load_picture_pair(game_text(TEXT_TILE_MAP_PICTURES), 0, 9);
        load_picture_pair(game_text(TEXT_TILE_MAP_PICTURES), 1, 10);
        load_picture_pair(game_text(TEXT_TILE_MAP_PICTURES), 2, 11);
        enter_map_mode_and_redraw();
    }

    bool done = false;
    uint8_t key = 0;
    while (!done) {
        uint8_t extended = 0;
        key = run_prompted_key_menu_with_wrapping_highlight(
            game_text(TEXT_EXPLORE_PROMPT), game_text(TEXT_EXPLORE_TILE_MENU),
            KEY_PROMPT_ATTR_A, KEY_PROMPT_ATTR_B, KEY_PROMPT_ATTR_C,
            true, false, &extended);

        if (!extended)
            handle_tile_normal_key(game, key, &done);
        else
            handle_tile_extended_key(game, key, &done);

        display_status_line();
    }
    return key;
}

/* Read and dispatch exploration input keys for either the 3D or overland map view. */
uint8_t dispatch_exploration_map_keys(struct game_state *game)
{
    uint8_t key = 0;

    /* Reset the step/search counter before accepting input. */
    game->encounter.variables.unknown_b[7] = 0;

    if (game->unknown_a == VIEW_MODE_3D)
        key = run_3d_key_loop(game);
    else if (game->unknown_a >= VIEW_MODE_TILE_FIRST && game->unknown_a <= VIEW_MODE_TILE_LAST)
        key = run_tile_key_loop(game);

    current_vm.prev_exploration_mode = game->unknown_a;
    if (!current_vm.message_area_cleared) {
        clear_display_rectangle(MESSAGE_AREA_LEFT, MESSAGE_AREA_TOP,
                                     MESSAGE_AREA_RIGHT, MESSAGE_AREA_BOTTOM, CLEAR_LAYER_FRAME);
        current_vm.message_area_cleared = 1;
    }
    return key;
}

/* Append one option label to a door menu buffer. */
static void append_menu_option(char *menu, size_t size, const char *option)
{
    size_t len = strlen(menu);
    if (len < size - 1)
        snprintf(menu + len, size - len, "%s", option);
}

/* Build the door action menu and return false if only Exit was added. */
static bool build_door_menu(const struct game_state *game, bool held_fast,
                            char *menu, size_t size)
{
    menu[0] = '\0';
    if (game->bash_menu_enabled)
        append_menu_option(menu, size, game_text(TEXT_DOOR_MENU_BASH));

    if (pick_menu_enabled &&
        has_positive_class_level(&game->party, LEVEL_THIEF))
        append_menu_option(menu, size, game_text(TEXT_DOOR_MENU_PICK));

    if (knock_menu_enabled) {
        /* Locked doors check for a memorized Knock spell; held-fast doors check class level. */
        bool can_knock = held_fast
            ? has_positive_class_level(&game->party, LEVEL_MAGIC_USER) != 0
            : find_member_with_memorized_spell(game->party.members, SPELL_KNOCK) != NULL;
        if (can_knock)
            append_menu_option(menu, size, game_text(TEXT_DOOR_MENU_KNOCK));
    }

    append_menu_option(menu, size, game_text(TEXT_DOOR_MENU_EXIT));
    return strcmp(menu, game_text(TEXT_DOOR_MENU_EXIT)) != 0;
}

/* Prompt for a locked or held-fast door action and return true if the door opened. */
static bool handle_blocked_door(struct game_state *game, bool held_fast)
{
    char menu[64];
    uint8_t extended = 0;

    if (!build_door_menu(game, held_fast, menu, sizeof menu)) {
        /* Odd original behavior: clears the door state bits to 0 when only Exit is offered. */
        clear_door_state(&game->map, game->party.x, game->party.y,
                         (enum direction)game->party.facing);
        return false;
    }

    uint8_t key = run_prompted_key_menu_with_wrapping_highlight(
        game_text(TEXT_DOOR_PROMPT), menu,
        KEY_PROMPT_ATTR_A, KEY_PROMPT_ATTR_B, KEY_PROMPT_ATTR_C,
        false, false, &extended);

    if (key == 'B')
        return bash_door(game);
    if (key == 'P') {
        if (held_fast) {
            pick_menu_enabled = 0;
            return false;
        }
        return try_pick_door(game, &pick_menu_enabled);
    }
    if (key == 'K')
        return consume_knock_spell(game->party.members);
    return false;
}

/* Handle one movement attempt in 3D map mode. */
static void move_in_3d_mode(struct game_state *game)
{
    uint16_t *counter = &game->encounter.variables.unknown_b[7];
    if (*counter >= STEP_COUNTER_LIMIT) {
        *counter = 0;
        return;
    }

    bool moved = false;
    enum door_state state = map_door_state(&game->map, game->party.x, game->party.y,
                                           (enum direction)game->party.facing);
    if (state == DOOR_OPEN)
        moved = true;
    else if (state == DOOR_LOCKED)
        moved = handle_blocked_door(game, false);
    else if (state == DOOR_HELD_FAST)
        moved = handle_blocked_door(game, true);

    if (moved)
        commit_wrapped_party_step(game);
    else
        dispatch_sound_command(blocked_sound_command);

    display_status_line();
}

/* Attempt movement or present door actions, then refresh display and release portraits. */
void dispatch_map_move_and_obstacle(struct game_state *game)
{
    if (game->unknown_a == VIEW_MODE_3D) {
        move_in_3d_mode(game);
    } else if (game->unknown_a >= VIEW_MODE_TILE_FIRST && game->unknown_a <= VIEW_MODE_TILE_LAST) {
        uint16_t *counter = &game->encounter.variables.unknown_b[7];
        if (*counter < STEP_COUNTER_LIMIT) {
            try_tile_map_step(game);
            display_status_line();
        } else {
            *counter = 0;
        }
    }

    release_bitmap_set_and_reset_state(&picture_scratch);
    release_bitmap(&cached_portrait_head_bmp);
    release_bitmap(&cached_portrait_class_bmp);
    cached_portrait_head_id = LOADED_PICTURE_EMPTY;
    cached_portrait_class_id = LOADED_PICTURE_EMPTY;
}
