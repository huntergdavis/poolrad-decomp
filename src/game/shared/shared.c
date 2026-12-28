#include <assert.h>
#include <ctype.h>
#include <stdlib.h>

#include "outside.h"
#include "shared.h"

enum {
    MODE_NO_REDRAW = 3,
    MODE_DEFAULT = 4,
    MAP_SPECIAL_FIRST = 25,
    MAP_SPECIAL_LAST = 27,
    ITEM_RANGE_LOW = 10,
    ITEM_RANGE_HIGH = 14
};

/* Set up exploration and suppress the opening redraw on certain maps. */
static void init_gameplay_state(struct game_state *game)
{
    /* Meaning of the four gameplay flags not known yet. */
    gameplay_flag_c = 0;
    gameplay_flag_d = 0;
    gameplay_flag_a = 0;
    gameplay_flag_b = 0;
    initial_redraw_pending = 1;
    game->mode = MODE_DEFAULT;
    ecl_repeat_cycle_flag = 0;

    /* Setup and the map readers share the same live gate. */
    game->map.id = (uint8_t)game->encounter.area.map_number;
    if (game->map.id >= MAP_SPECIAL_FIRST && game->map.id <= MAP_SPECIAL_LAST &&
        game->encounter.area.picture_mode == 0) {
        game->mode = MODE_NO_REDRAW;
    }
}

/* Load the initial ECL script, run its start entry, and draw the opening view. */
static void run_gameplay_setup(struct game_state *game)
{
    if (!skip_initial_ecl_load)
        load_ecl_block_payload_into_script_buffer(game->map.id);

    initialize_ecl_script_state();
    run_ecl_interpreter_loop(game->encounter.entries.initial);

    if (game->mode != MODE_NO_REDRAW) {
        if (initial_redraw_pending == 1) {
            redraw_screen_for_game_mode();
            initial_redraw_pending = 0;
        }
        refresh_selected_exploration_view();
    }

    game->encounter.area.map_number = game->map.id;
}

/* Remember the active party member only after a completed key read. */
static bool poll_exploration_keys(struct game_state *game, uint8_t *key)
{
    if (!gameplay_read_map_key(game, key))
        return false;
    gameplay_active_member_copy = game->party.active;
    return true;
}

/* Check for the camp key, ignoring case. */
static bool is_camp_key(uint8_t key)
{
    return toupper(key) == 'E';
}

/* Handle camp and script-triggered search entries before moving. */
static bool run_search_and_camp_loop(struct game_state *game, uint8_t key)
{
    while (!exit_gameplay_loop) {
        /* Meaning of variables.unknown_b[8] not fully known yet. */
        uint16_t flags = game->encounter.variables.unknown_b[8];
        if (flags <= 1 && !is_camp_key(key))
            return true;

        if (is_camp_key(key)) {
            run_camp_script_entry_and_conditional_followup(game);
        } else {
            saved_search_bit = (uint8_t)(flags & 1u);
            game->encounter.variables.unknown_b[8] = 1;

            refresh_selected_exploration_view();
            run_ecl_interpreter_loop(game->encounter.entries.search);
            if (ecl_repeat_cycle_flag)
                run_ecl_entry_cycle_until_repeat_flag_clears();

            game->encounter.variables.unknown_b[8] = saved_search_bit;
        }

        if (!exit_gameplay_loop && !poll_exploration_keys(game, &key))
            return false;
    }
    return true;
}

/* Check whether the coordinates match; a negative party coordinate never matches. */
static bool area_coordinate_matches_party(uint16_t area_coord, int8_t party_coord)
{
    return (uint32_t)area_coord == (uint32_t)(int32_t)party_coord;
}

/* Run the turn's script entry, commit movement, play step sound if moved, and run search. */
static bool run_post_key_step(struct game_state *game)
{
    if (!exit_gameplay_loop)
        run_ecl_interpreter_loop(game->encounter.entries.run);

    if (ecl_repeat_cycle_flag) {
        run_ecl_entry_cycle_until_repeat_flag_clears();
        return true;
    }

    if (exit_gameplay_loop)
        return true;

    game->encounter.area.party_x = game->party.x;
    game->encounter.area.party_y = game->party.y;

    if (!gameplay_move_on_map(game))
        return false;
    refresh_selected_exploration_view();

    if (!area_coordinate_matches_party((uint16_t)game->encounter.area.party_x, game->party.x) ||
        !area_coordinate_matches_party((uint16_t)game->encounter.area.party_y, game->party.y)) {
        dispatch_device_command(step_sound_command);
    }

    script_picture_request = 0;
    post_step_flag = 1;
    run_ecl_interpreter_loop(game->encounter.entries.search);

    if (ecl_repeat_cycle_flag)
        run_ecl_entry_cycle_until_repeat_flag_clears();
    return true;
}

/* Run exploration until a normal exit or an interrupted Map operation. */
bool run_gameplay_loop(struct game_state *game)
{
    assert(game != NULL);

    init_gameplay_state(game);
    run_gameplay_setup(game);

    /* The opening script may request exit, but the first key is still read. */
    do {
        uint8_t key;
        if (!poll_exploration_keys(game, &key))
            return false;
        game->encounter.area.map_number = game->map.id;
        if (!run_search_and_camp_loop(game, key) || !run_post_key_step(game))
            return false;
    } while (!exit_gameplay_loop);

    exit_gameplay_loop = 0;
    return true;
}

/* Return true if the item's indexed table byte is between 11 and 13 inclusive. */
bool is_item_table_byte_in_range(const struct item *item)
{
    if (!item)
        return false;

    /* Meaning of the table byte and range 11..13 not known yet. */
    uint8_t value = item_extra_table[item->type];
    return value > ITEM_RANGE_LOW && value < ITEM_RANGE_HIGH;
}

/* Roll dice using the supplied seed and return the total modulo 256. */
uint8_t roll_dice(uint8_t count, uint8_t sides, uint32_t *random_seed)
{
    const uint32_t lcg_multiplier = 134775813u;
    uint8_t sum = 0;

    if (count != 0)
        assert(random_seed != NULL);

    for (uint8_t i = 0; i < count; i++) {
        *random_seed = *random_seed * lcg_multiplier + 1u;
        /* A zero side count still advances the seed and contributes 1 to the sum. */
        uint16_t zero_based_roll = sides ? (uint16_t)((*random_seed >> 16) % sides) : 0;
        sum = (uint8_t)(sum + (uint8_t)(zero_based_roll + 1u));
    }
    return sum;
}

/* Return the zero-based indexed node in a menu list, or NULL if the list ends first. */
struct menu_node *get_menu_node_by_index(struct menu_node *head, uint16_t index)
{
    uint16_t visited = 0;
    struct menu_node *node = head;

    while (node && visited != index) {
        node = node->next;
        visited++;
    }

    return visited == index ? node : NULL;
}

/* Free every node in a menu list without clearing the caller's head pointer. */
void release_menu_list_nodes(struct menu_node **head)
{
    assert(head != NULL);

    struct menu_node *node = *head;
    while (node) {
        struct menu_node *finished_node = node;
        node = node->next;
        free(finished_node);
    }
}
