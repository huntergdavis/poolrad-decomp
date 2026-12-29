#include "../common/runtime.h"
#include <assert.h>
#include <ctype.h>



enum {
    MODE_NO_REDRAW = 3,
    MODE_DEFAULT = 4,
    MAP_SPECIAL_FIRST = 25,
    MAP_SPECIAL_LAST = 27,
    ITEM_RANGE_LOW = 10,
    ITEM_RANGE_HIGH = 14,
    MENU_NODE_RECORD_SIZE = 46
};

/* Set up exploration and suppress the opening redraw on certain maps. */
static void init_gameplay_state(struct game_state *game)
{
    /* Meaning of the four gameplay flags not known yet. */
    current_vm.pic_cache_dirty = 0;
    current_vm.pic_pending_clear = 0;
    current_vm.refresh_pending = 0;
    current_vm.files_loaded = 0;
    current_vm.wall_loaded = 1;
    game->mode = MODE_DEFAULT;
    current_vm.reload_script = 0;

    game->map.id = (uint8_t)(game->encounter.area.map_number & 255u);
    if (game->map.id >= MAP_SPECIAL_FIRST && game->map.id <= MAP_SPECIAL_LAST &&
        game->encounter.area.picture_mode == 0) {
        game->mode = MODE_NO_REDRAW;
    }
}

/* Load the initial ECL script, run its start entry, and draw the opening view. */
static void run_gameplay_setup(struct game_state *game)
{
    if (!current_vm.preserve_vars_on_init)
        load_ecl_block_payload_into_script_buffer(vm_for_game(game), game->map.id);

    initialize_ecl_script_state(vm_for_game(game));
    run_ecl_interpreter_loop(vm_for_game(game), game->encounter.entries.initial);

    if (game->mode != MODE_NO_REDRAW) {
        if (current_vm.wall_loaded == 1) {
            redraw_screen_for_game_mode();
            current_vm.wall_loaded = 0;
        }
        refresh_selected_exploration_view();
    }

    game->encounter.area.map_number = game->map.id;
}

/* Read the next exploration key and remember the active party member. */
static uint8_t poll_exploration_keys(struct game_state *game)
{
    uint8_t key = dispatch_exploration_map_keys(game);
    current_vm.saved_refresh_char = game->party.active;
    return key;
}

/* Check for the camp key, ignoring case. */
static bool is_camp_key(uint8_t key)
{
    return toupper(key) == 'E';
}

/* Handle camp and script-triggered search entries before moving. */
static void run_search_and_camp_loop(struct game_state *game, uint8_t *key)
{
    while (!game->encounter.interrupted) {
        /* Meaning of variables.unknown_b[8] not fully known yet. */
        uint16_t flags = game->encounter.variables.unknown_b[8];
        if (flags <= 1 && !is_camp_key(*key))
            return;

        if (is_camp_key(*key)) {
            run_camp_script(game);
        } else {
            uint8_t search_bit = (uint8_t)(flags & 1u);
            game->encounter.variables.unknown_b[8] = 1;

            refresh_selected_exploration_view();
            run_ecl_interpreter_loop(vm_for_game(game), game->encounter.entries.search);
            if (current_vm.reload_script)
                run_ecl_entry_cycle_until_repeat_flag_clears(vm_for_game(game));

            game->encounter.variables.unknown_b[8] = search_bit;
        }

        if (!game->encounter.interrupted)
            *key = poll_exploration_keys(game);
    }
}

/* Check whether the coordinates match; a negative party coordinate never matches. */
static bool area_coordinate_matches_party(uint16_t area_coord, int8_t party_coord)
{
    return (uint32_t)area_coord == (uint32_t)(int32_t)party_coord;
}

/* Run the turn's script entry, commit movement, play step sound if moved, and run search. */
static void run_post_key_step(struct game_state *game)
{
    if (!game->encounter.interrupted)
        run_ecl_interpreter_loop(vm_for_game(game), game->encounter.entries.run);

    if (current_vm.reload_script) {
        run_ecl_entry_cycle_until_repeat_flag_clears(vm_for_game(game));
        return;
    }

    if (game->encounter.interrupted)
        return;

    game->encounter.area.party_x = game->party.x;
    game->encounter.area.party_y = game->party.y;

    dispatch_map_move_and_obstacle(game);
    refresh_selected_exploration_view();

    if (!area_coordinate_matches_party((uint16_t)game->encounter.area.party_x, game->party.x) ||
        !area_coordinate_matches_party((uint16_t)game->encounter.area.party_y, game->party.y)) {
        dispatch_sound_command(step_sound_command);
    }

    current_vm.picture_request_active = 0;
    current_vm.picture_loaded = 1;
    run_ecl_interpreter_loop(vm_for_game(game), game->encounter.entries.search);

    if (current_vm.reload_script)
        run_ecl_entry_cycle_until_repeat_flag_clears(vm_for_game(game));
}

/* Run the main exploration gameplay loop until exit is requested. */
void run_gameplay_loop(struct game_state *game)
{
    assert(game != NULL);

    init_gameplay_state(game);
    run_gameplay_setup(game);

    /* The opening script may request exit, but the first key is still read. */
    do {
        uint8_t key = poll_exploration_keys(game);
        game->encounter.area.map_number = game->map.id;
        run_search_and_camp_loop(game, &key);
        run_post_key_step(game);
    } while (!game->encounter.interrupted);

    game->encounter.interrupted = 0;
}

