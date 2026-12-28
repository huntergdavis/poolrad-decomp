#include "map_fields.h"
#include "map_services.h"
#include "map_text.h"
#include "party/party.h"
#include "spells/spells_b.h"

enum {
    FIRST_PERSON = 1, FIRST_TILE_VIEW = 2, LAST_TILE_VIEW = 4,
    LAST_COLUMN = MAP_SIZE - 1, LAST_ROW = TILE_ROWS - 1,
    STEP_LIMIT = 255, EMPTY_PORTRAIT = 255,
    CLOCK_STEP = 1, CLOCK_SEARCH = 2, CLOCK_TILE = 3, TILE_TICKS = 12,
    SEARCH_TOGGLE = 1, SEARCH_REQUEST = 2,
    WARNING_ATTRIBUTE = 14, WATER_NOTICE_LIMIT = 35,
    FIRST_TILE_PICTURE_SLOT = 9, TILE_PAIRS = 3,
    TURN_RIGHT = 2, TURN_BACK = 4, TURN_LEFT = 6, COMPASS_POINTS = 8,
    COORDINATE_BYTE_RANGE = UINT8_MAX + 1,
    MESSAGE_LEFT = 1, MESSAGE_TOP = 17, MESSAGE_RIGHT = 38, MESSAGE_BOTTOM = 22
};

enum menu_kind { TRANSITION_MENU, EXPLORATION_MENU, OBSTACLE_MENU };

/* Read a choice from the transition, exploration, or obstacle menu. */
static bool read_menu(struct map_input *input, enum menu_kind kind,
                      struct map_bytes prompt, struct map_bytes choices)
{
    uint8_t key;
    uint8_t *decision = kind == TRANSITION_MENU ? NULL : &input->decision;
    /* The reader can update the current input even without returning a choice. */
    if (!map_read_menu(prompt, choices, 13, 10, 15, kind == EXPLORATION_MENU, 0,
                       &input->extended, &input->key, decision, &key))
        return false;
    input->key = key;
    return true;
}

/* Present one short warning without treating its bytes as a format string. */
static bool warn_player(enum text_id id)
{
    struct map_bytes message;
    if (!map_text(id, &message))
        return false;
    if (id == TEXT_CANNOT_ENTER_WATER && message.length > WATER_NOTICE_LIMIT)
        return false;
    struct map_line line = {0};
    append_to_line(&line, message);
    return map_timed_message(line_bytes(&line), WARNING_ATTRIBUTE);
}

/* Decode a coordinate after reducing the calculation to one byte. */
static int signed_coordinate(int value)
{
    uint8_t low = (uint8_t)value;
    return low <= INT8_MAX ? (int)low : (int)low - COORDINATE_BYTE_RANGE;
}

/* A wrapped step lands on the opposite edge, not a modulo position. */
static int8_t wrap_map_edge(int value)
{
    if (value < 0)
        return MAP_SIZE - 1;
    if (value >= MAP_SIZE)
        return 0;
    return (int8_t)value;
}

/* Undo a step before saving, reducing each difference before edge tests. */
static bool back_up_party(struct party *party)
{
    int dx, dy;
    if (!map_delta(party->facing, &dx, &dy))
        return false;
    party->x = wrap_map_edge(signed_coordinate(party->x - dx));
    party->y = wrap_map_edge(signed_coordinate(party->y - dy));
    return true;
}

/* Check the short area filename and offer a transition only on a miss. */
bool prompt_area_transition(struct game_state *game, struct map_bytes area_name,
                            struct map_input *input)
{
    if (!area_name.bytes)
        return false;
    struct map_line path = {0};
    append_to_line(&path, area_name);
    bool exists;
    if (!map_probe_file(line_bytes(&path), &exists))
        return false;
    if (exists)
        return true;

    /* The composed disk string is the choices argument, not the prompt. */
    struct map_bytes prefix, prompt;
    if (!map_text(TEXT_AREA_DISK_PROMPT, &prefix))
        return false;
    struct map_line choices = {0};
    append_to_line(&choices, prefix);
    append_file_number(&choices, game->resource_file);
    if (!map_text(TEXT_AREA_TRANSITION_KEYS, &prompt) ||
        !read_menu(input, TRANSITION_MENU, prompt, line_bytes(&choices)))
        return false;
    if (input->extended || input->key != 'S')
        return true;

    if (!back_up_party(&game->party) || !map_restore_resource_file(game) ||
        !map_save_selected_game(game))
        return false;
    map_restore_and_quit();
    return false;
}

/* Read the side ahead only when the wall selector has a defined result. */
static bool refresh_wall(struct game_state *game)
{
    struct party *party = &game->party;
    if (!cardinal_side(party->facing))
        return false;
    party->facing_wall = (uint8_t)map_wall(&game->map, party->x, party->y, party->facing);
    return true;
}

/* Step forward, then update the square's special feature before the facing wall. */
bool step_party_and_refresh_geo_cache(struct game_state *game)
{
    struct party *party = &game->party;
    const int last = MAP_SIZE - 1;
    switch (party->facing) {
    case NORTH: party->y = party->y > 0 ? party->y - 1 : last; break;
    case EAST:  party->x = party->x < last ? party->x + 1 : 0; break;
    case SOUTH: party->y = party->y < last ? party->y + 1 : 0; break;
    case WEST:  party->x = party->x > 0 ? party->x - 1 : last; break;
    default: return false;
    }
    party->cell = (uint8_t)map_special(&game->map, party->x, party->y);
    return refresh_wall(game);
}

/* Correct the current position only when the full proposed sum is outside. */
static bool correct_edge(int8_t *position, int proposed)
{
    if (proposed < 0)
        *position = 0;
    else if (proposed >= MAP_SIZE)
        *position = MAP_SIZE - 1;
    else
        return false;
    return true;
}

/* Any nonzero door reading enables both boundary tests, even a locked door. */
bool preflight_up_grid_boundary(struct game_state *game)
{
    struct party *party = &game->party;
    *forward_edge(game) = 0;
    if (!cardinal_side(party->facing))
        return false;
    if (!map_door_state(&game->map, party->x, party->y, party->facing))
        return true;

    int dx, dy;
    if (!map_delta(party->facing, &dx, &dy))
        return false;
    bool x_edge = correct_edge(&party->x, party->x + dx);
    bool y_edge = correct_edge(&party->y, party->y + dy);
    *forward_edge(game) = x_edge || y_edge;
    return true;
}

/* Move the party forward, restore door options, and advance the calendar. */
bool commit_wrapped_party_step(struct map_play *play)
{
    struct game_state *game = play->game;
    struct party *party = &game->party;
    if (!map_dispatch_device(play->step_and_turn_command))
        return false;
    int x, y;
    if (!cardinal_side(party->facing) || !square_beyond(party, &x, &y))
        return false;
    party->x = wrap_map_edge(x);
    party->y = wrap_map_edge(y);
    if (!refresh_wall(game))
        return false;

    game->bash_menu_enabled = 1;
    play->pick_enabled = 1;
    play->knock_enabled = 1;
    party->cell = (uint8_t)map_special(&game->map, party->x, party->y);
    uint8_t clock_column = (*search_flags(game) & SEARCH_TOGGLE) ? CLOCK_SEARCH : CLOCK_STEP;
    return map_advance_calendar(party, clock_column, 1);
}

/* Classify the stored tile numbers without interpreting their pictures. */
static bool blocked_tile(uint8_t tile)
{
    static const struct { uint8_t first, last; } blocked[] = {
        {78, 78}, {126, 128}, {130, 132}, {168, 172}, {174, 179},
        {188, 188}, {221, 222}, {225, 233}, {245, 245}
    };
    for (size_t i = 0; i < sizeof blocked / sizeof blocked[0]; ++i) {
        if (tile >= blocked[i].first && tile <= blocked[i].last)
            return true;
    }
    return false;
}

/* Water has a separate permission check and notice. */
static bool water_tile(uint8_t tile)
{
    return (tile >= 102 && tile <= 108) || tile == 114;
}

/* Overland movement clamps the signed low byte instead of wrapping at edges. */
static int tile_coordinate(uint16_t position, int delta, int last)
{
    int next = signed_coordinate((int)(uint8_t)position + delta);
    if (next < 0)
        return 0;
    return next > last ? last : next;
}

/* Read the overland tile at the column adjusted for the current view. */
static bool read_tile(const struct tile_map_view *tiles, uint8_t view,
                      int x, int y, uint8_t *tile)
{
    if (!tiles->column_shifts || view >= tiles->shift_count)
        return false;
    int column = signed_coordinate(x + tiles->column_shifts[view]);
    if (!tiles->rows || y < 0 || y >= TILE_ROWS || (size_t)y >= tiles->row_count ||
        column < 0 || column >= TILE_COLUMNS)
        return false;
    *tile = tiles->rows[y][column];
    return true;
}

/* A denied step completes without a move or a clock tick; a missing tile does not. */
bool try_tile_map_step(struct map_play *play)
{
    struct game_state *game = play->game;
    int dx, dy;
    if (!map_delta(game->party.facing, &dx, &dy))
        return false;
    int x = tile_coordinate(*overland_x(game), dx, LAST_COLUMN);
    int y = tile_coordinate(*overland_y(game), dy, LAST_ROW);
    uint8_t tile;
    if (!read_tile(&play->tiles, map_view(game), x, y, &tile))
        return false;
    if (blocked_tile(tile))
        return true;
    if (water_tile(tile) && !water_step_allowed(game))
        return warn_player(TEXT_CANNOT_ENTER_WATER);

    *overland_x(game) = (uint16_t)x;
    *overland_y(game) = (uint16_t)y;
    return map_advance_calendar(&game->party, CLOCK_TILE, TILE_TICKS);
}

/* The three pictures are requested only when arriving from a lower view. */
static bool enter_tile_view(struct map_play *play)
{
    if (play->previous_view >= FIRST_TILE_VIEW)
        return true;
    for (uint8_t base = 0; base < TILE_PAIRS; ++base) {
        struct map_bytes name;
        if (!map_text(TEXT_TILE_MAP_PICTURES, &name) ||
            !map_load_picture_pair(name, base, FIRST_TILE_PICTURE_SLOT + base))
            return false;
    }
    return map_redraw_tiles_and_party(play->game);
}

/* Switch the first-person display to or from the area view. */
static bool toggle_area_view(struct map_play *play)
{
    if (area_view_blocked(play->game))
        return warn_player(TEXT_AREA_MAP_UNAVAILABLE);
    play->area_view = !play->area_view;
    const struct party *party = &play->game->party;
    return map_draw_view(party->x, party->y, party->facing);
}

/* Update normal actions in the view selected when the input loop began. */
static bool normal_key(struct map_play *play, struct map_input *input, bool first_person)
{
    struct game_state *game = play->game;
    switch (input->key) {
    case 'A':
        return !first_person || toggle_area_view(play);
    case 'C':
        /* Tile view does not check the active member's condition. */
        if (first_person) {
            if (!game->party.active)
                return false;
            if (game->party.active->condition != CONDITION_UP)
                return true;
        }
        return map_cast_memorized_spell(game);
    case 'V':
        return map_view_character(game);
    case 'E':
        input->decision = 1;
        break;
    case 'S':
        *search_flags(game) ^= SEARCH_TOGGLE;
        break;
    case 'L':
        *search_flags(game) |= SEARCH_REQUEST;
        if (!map_advance_calendar(&game->party, CLOCK_SEARCH, 1))
            return false;
        game->encounter.next_instruction = game->encounter.entries.search;
        input->decision = 1;
        break;
    }
    return true;
}

/* Turn first, then issue the same command as a step unless turning back. */
static bool turn_party(struct map_play *play, int turn)
{
    struct party *party = &play->game->party;
    party->facing = (uint8_t)((party->facing + turn) % COMPASS_POINTS);
    if (turn != TURN_BACK && !map_dispatch_device(play->step_and_turn_command))
        return false;
    return refresh_wall(play->game) && map_draw_view(party->x, party->y, party->facing);
}

/* Extended keys not used for movement select a party member instead. */
static bool extended_key(struct map_play *play, struct map_input *input, bool first_person)
{
    struct game_state *game = play->game;
    if (first_person) {
        switch (input->key) {
        case 'H':
            if (!preflight_up_grid_boundary(game))
                return false;
            input->decision = 1;
            return true;
        case 'P': return turn_party(play, TURN_BACK);
        case 'K': return turn_party(play, TURN_LEFT);
        case 'M': return turn_party(play, TURN_RIGHT);
        }
    } else {
        input->decision = 1;
        switch (input->key) {
        case 'H': game->party.facing = NORTH; return true;
        case 'M': game->party.facing = EAST; return true;
        case 'P': game->party.facing = SOUTH; return true;
        case 'K': game->party.facing = WEST; return true;
        }
    }

    if (!map_select_member(game, input->key) || !map_draw_party(game->party.active))
        return false;
    if (!first_person)
        input->decision = 0;
    return true;
}

/* Reload the prompt and choices every iteration; show status even on exit. */
static bool explore(struct map_play *play, struct map_input *input, bool first_person)
{
    if (!first_person && !enter_tile_view(play))
        return false;
    input->decision = 0;
    do {
        struct map_bytes prompt, choices;
        enum text_id menu = first_person ? TEXT_EXPLORE_3D_MENU : TEXT_EXPLORE_TILE_MENU;
        if (!map_text(TEXT_EXPLORE_PROMPT, &prompt) || !map_text(menu, &choices) ||
            !read_menu(input, EXPLORATION_MENU, prompt, choices))
            return false;
        bool handled = input->extended ? extended_key(play, input, first_person)
                                       : normal_key(play, input, first_person);
        if (!handled || !map_display_status())
            return false;
    } while (!input->decision);
    return true;
}

/* Handle exploration keys in active views and clear stale messages once. */
bool dispatch_exploration_map_keys(struct map_play *play, struct map_input *input)
{
    *movement_counter(play->game) = 0;
    uint8_t view = map_view(play->game);
    if (view >= FIRST_PERSON && view <= LAST_TILE_VIEW &&
        !explore(play, input, view == FIRST_PERSON))
        return false;

    play->previous_view = map_view(play->game);
    if (!play->message_area_cleared) {
        if (!map_clear_text(MESSAGE_LEFT, MESSAGE_TOP, MESSAGE_RIGHT, MESSAGE_BOTTOM))
            return false;
        play->message_area_cleared = 1;
    }
    return true;
}

/* Append one available door action to the menu. */
static bool offer(struct map_line *menu, enum text_id id)
{
    struct map_bytes label;
    if (!map_text(id, &label))
        return false;
    append_to_line(menu, label);
    return true;
}

/* Locked doors require a memorized spell; held-fast doors check a level. */
static bool can_offer_knock(const struct game_state *game, bool held_fast)
{
    if (held_fast)
        return has_positive_class_level(&game->party, LEVEL_MAGIC_USER);
    return find_party_member_with_spell(game, SPELL_KNOCK) != NULL;
}

/* Build the door menu and check whether its text is just the exit option. */
static bool build_door_menu(struct map_play *play, bool held_fast,
                            struct map_line *menu, bool *only_end)
{
    struct game_state *game = play->game;
    if (game->bash_menu_enabled && !offer(menu, TEXT_DOOR_MENU_BASH))
        return false;
    if (play->pick_enabled && has_positive_class_level(&game->party, LEVEL_THIEF) &&
        !offer(menu, TEXT_DOOR_MENU_PICK))
        return false;
    if (play->knock_enabled && can_offer_knock(game, held_fast) &&
        !offer(menu, TEXT_DOOR_MENU_KNOCK))
        return false;

    struct map_bytes end;
    if (!map_text(TEXT_DOOR_MENU_EXIT, &end))
        return false;
    append_to_line(menu, end);
    *only_end = menu->length == end.length && !memcmp(menu->bytes, end.bytes, end.length);
    return true;
}

/* Offer the party its available actions for a locked or held-fast door. */
static bool door_action(struct map_play *play, struct map_input *input, bool held_fast)
{
    struct game_state *game = play->game;
    struct map_line menu = {0};
    bool only_end;
    if (!build_door_menu(play, held_fast, &menu, &only_end))
        return false;
    if (only_end) {
        /* End alone clears the current side instead of opening it. */
        clear_door_state(&game->map, game->party.x, game->party.y, game->party.facing);
        return true;
    }

    struct map_bytes prompt;
    if (!map_text(TEXT_DOOR_PROMPT, &prompt) ||
        !read_menu(input, OBSTACLE_MENU, prompt, line_bytes(&menu)))
        return false;
    /* Interpret the choice regardless of whether it came from an extended key. */
    switch (input->key) {
    case 'B':
        input->decision = bash_door(game);
        break;
    case 'P':
        /* A held-fast door retires Pick without replacing the movement decision. */
        if (held_fast)
            play->pick_enabled = 0;
        else
            input->decision = try_pick_door(game, &play->pick_enabled);
        break;
    case 'K':
        input->decision = consume_knock_spell(game);
        break;
    }
    return true;
}

/* Resolve the live movement decision before committing or reporting a block. */
static bool move_in_3d(struct map_play *play, struct map_input *input)
{
    struct game_state *game = play->game;
    const struct party *party = &game->party;
    if (!cardinal_side(party->facing))
        return false;
    enum door_state state = map_door_state(&game->map, party->x, party->y, party->facing);
    if (state == DOOR_OPEN)
        input->decision = 1;
    else if (state == DOOR_LOCKED || state == DOOR_HELD_FAST) {
        if (!door_action(play, input, state == DOOR_HELD_FAST))
            return false;
    }
    if (input->decision)
        return commit_wrapped_party_step(play);
    return map_dispatch_device(play->blocked_command);
}

/* Resolve the party's move, then finish the display and release its portraits. */
bool dispatch_map_move_and_obstacle(struct map_play *play, struct map_input *input)
{
    input->decision = 0;
    uint8_t view = map_view(play->game);
    if (view >= FIRST_PERSON && view <= LAST_TILE_VIEW) {
        uint16_t *counter = movement_counter(play->game);
        if (*counter >= STEP_LIMIT) {
            *counter = 0;
        } else {
            bool complete = view == FIRST_PERSON ? move_in_3d(play, input)
                                                 : try_tile_map_step(play);
            if (!complete || !map_display_status())
                return false;
        }
    }

    if (!map_finish_bitmap_set() || !map_release_head_portrait() || !map_release_body_portrait())
        return false;
    /* Mark the portraits empty only after both releases succeed. */
    play->head_loaded = EMPTY_PORTRAIT;
    play->body_loaded = EMPTY_PORTRAIT;
    return true;
}
