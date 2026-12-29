#include "../common/runtime.h"



#include <string.h>

enum {
    TIME_COLUMN_COUNT = 7,
    LAST_TIME_COLUMN = 6,
    REST_BORROW_CEILING = 5,
    MINUTES_PER_HOUR = 60,
    MINUTES_PER_TEN = 10,
    REST_MINUTE_INCREMENT = 5,
    REST_YEAR_CAP = 99,
    REST_HEAL_THRESHOLD = 288,
    REST_DISPLAY_INTERVAL = 5,
    REST_FIELD_FIRST = 2,
    REST_FIELD_LAST = 4,
    REST_COL_ONES_MINUTE = 1,
    REST_COL_FOLD_SOURCE = 5,
    REST_MSG_COL = 1,
    REST_MSG_ROW = 19,
    SPELL_SCRATCH_SIZE = 12,
    PERCENT_DIE_SIDES = 100,
    UI_FG = 13,
    UI_BG = 10,
    UI_BORDER = 15,
    PROMPT_COLOR = 15,
    KEY_YES = 'Y',
    KEY_REST_START = 'R',
    KEY_YEAR = 'Y',
    KEY_HOUR = 'H',
    KEY_MINUTE = 'M',
    KEY_INCREASE = 'I',
    KEY_DECREASE = 'D',
    KEY_ENTER = '\r',
    KEY_ARROW_UP = 'H',
    KEY_ARROW_DOWN = 'P',
    KEY_ARROW_LEFT = 'K',
    KEY_ARROW_RIGHT = 'M',
    KEY_IGNORE = 'X'
};

/* Return whether any of the four rest duration columns (indices 1..4) is nonzero. */
static bool any_rest_duration_left(void)
{
    for (int i = 4; i >= 1; i--) {
        if (rest_time_columns[i] != 0)
            return true;
    }
    return false;
}

/* Seed the rest timer from the highest pending spell/scribe delay in the party and run rest. */
void seed_rest_time_from_party(struct game_state *game, bool *interrupted)
{
    uint16_t max_delay = 0;

    for (struct character *member = game->party.members; member; member = member->next) {
        uint16_t delay = compute_pending_study_time(member);
        if (delay > max_delay)
            max_delay = delay;
    }

    rest_time_columns[3] = max_delay / MINUTES_PER_HOUR;
    uint16_t remaining = (uint16_t)(max_delay - rest_time_columns[3] * MINUTES_PER_HOUR);
    rest_time_columns[2] = remaining / MINUTES_PER_TEN;
    rest_time_columns[1] = max_delay % MINUTES_PER_TEN;

    *interrupted = run_party_rest_ticks(game);
    memset(rest_time_columns, 0, sizeof(rest_time_columns));
    display_status_line();
}

/* Propagate threshold carries through seven time columns, aging party members on the final carry. */
void propagate_time_carries(uint16_t columns[7], struct party *party)
{
    for (int index = 0; index <= LAST_TIME_COLUMN; index++) {
        if (columns[index] < time_column_thresholds[index])
            continue;

        if (index == LAST_TIME_COLUMN) {
            for (struct character *member = party->members; member; member = member->next)
                member->age++;
        } else {
            columns[index + 1]++;
            columns[index] = (uint16_t)(columns[index] - time_column_thresholds[index]);
        }
    }
}

/* Normalize the rest-time columns and fold overflow into column four, capping it at 99. */
void normalize_rest_time(void)
{
    propagate_time_carries(rest_time_columns, &current_game.party);

    if (rest_time_columns[REST_COL_FOLD_SOURCE] != 0) {
        uint16_t folded = (uint16_t)(rest_time_columns[REST_FIELD_LAST] +
                                     time_column_thresholds[REST_FIELD_LAST] * rest_time_columns[REST_COL_FOLD_SOURCE]);
        rest_time_columns[REST_FIELD_LAST] = folded;
        rest_time_columns[REST_COL_FOLD_SOURCE] = 0;
        if (rest_time_columns[REST_FIELD_LAST] > REST_YEAR_CAP)
            rest_time_columns[REST_FIELD_LAST] = REST_YEAR_CAP;
    }
}

/* Advance the indexed calendar time column by count single steps and run effect countdowns. */
void advance_calendar_time(struct party *party, uint8_t column, uint8_t count)
{
    uint16_t local_columns[TIME_COLUMN_COUNT];

    for (int i = 0; i < TIME_COLUMN_COUNT; i++)
        local_columns[i] = calendar_time_columns[i];

    for (uint8_t step = 0; step < count; step++) {
        local_columns[column]++;
        propagate_time_carries(local_columns, party);
    }

    for (int i = 0; i < TIME_COLUMN_COUNT; i++)
        calendar_time_columns[i] = local_columns[i];

    count_down_party_effect_durations(column, count);
}

/* Subtract amount from a rest-time column, borrowing from higher columns or clearing to zero. */
void subtract_rest_time(uint8_t column, uint8_t amount)
{
    if (!any_rest_duration_left())
        return;

    while (amount > rest_time_columns[column]) {
        uint8_t source = (uint8_t)(column + 1);
        while (rest_time_columns[source] == 0 && source < REST_BORROW_CEILING)
            source++;

        if (source == REST_BORROW_CEILING) {
            memset(rest_time_columns, 0, sizeof(rest_time_columns));
            amount = 0;
        } else {
            for (uint8_t idx = source; idx >= (uint8_t)(column + 1); idx--) {
                rest_time_columns[idx]--;
                rest_time_columns[idx - 1] = (uint16_t)(rest_time_columns[idx - 1] + time_column_thresholds[idx - 1]);
            }
        }
    }

    rest_time_columns[column] = (uint16_t)(rest_time_columns[column] - amount);
    normalize_rest_time();
}

/* Translate arrow keys into rest menu action characters. */
static char translate_rest_arrow_key(char key, uint8_t *selected_field)
{
    if (key == KEY_ARROW_UP)
        return KEY_INCREASE;
    if (key == KEY_ARROW_DOWN)
        return KEY_DECREASE;

    if (key == KEY_ARROW_LEFT) {
        (*selected_field)++;
        if (*selected_field > REST_FIELD_LAST)
            *selected_field = REST_FIELD_FIRST;
    } else if (key == KEY_ARROW_RIGHT) {
        (*selected_field)--;
        if (*selected_field < REST_FIELD_FIRST)
            *selected_field = REST_FIELD_LAST;
    }
    return KEY_IGNORE;
}

/* Handle one translated rest menu key, returning true when resting is confirmed. */
static bool handle_rest_menu_key(char key, uint8_t *selected)
{
    switch (key) {
    case KEY_REST_START:
        return true;
    case KEY_YEAR:
        *selected = REST_FIELD_LAST;
        break;
    case KEY_HOUR:
        *selected = 3;
        break;
    case KEY_MINUTE:
        *selected = REST_FIELD_FIRST;
        break;
    case KEY_INCREASE:
        if (*selected == REST_FIELD_FIRST)
            rest_time_columns[REST_COL_ONES_MINUTE] = (uint16_t)(rest_time_columns[REST_COL_ONES_MINUTE] + REST_MINUTE_INCREMENT);
        else
            rest_time_columns[*selected]++;
        normalize_rest_time();
        break;
    case KEY_DECREASE:
        if (*selected == REST_FIELD_FIRST)
            subtract_rest_time(REST_COL_ONES_MINUTE, REST_MINUTE_INCREMENT);
        else
            subtract_rest_time(*selected, 1);
        normalize_rest_time();
        break;
    default:
        break;
    }
    return false;
}

/* Run the interactive rest duration menu and return whether resting should begin. */
bool dispatch_rest_menu(void)
{
    bool confirmed = false;
    uint8_t selected = REST_FIELD_FIRST;
    char key;

    do {
        draw_rest_time_with_highlight(selected);
        bool extended = false;
        key = run_party_prompted_menu(game_text(TEXT_REST_MENU_PROMPT), game_text(TEXT_REST_TITLE), UI_FG, UI_BG, UI_BORDER, true, false, &extended);
        if (extended)
            key = translate_rest_arrow_key(key, &selected);
        if (key == KEY_ENTER)
            key = KEY_REST_START;

        if (handle_rest_menu_key(key, &selected))
            confirmed = true;
        /* Exit when the key belongs to the Pascal stop set. */
    } while (!party_set_contains(key, msg_rest_exit_keys));

    return confirmed;
}

/* Increment the rest healing counter and heal the party when the threshold is reached. */
void run_party_heal_pass_if_due(struct party *party)
{
    rest_heal_counter++;
    if (rest_heal_counter < REST_HEAL_THRESHOLD)
        return;

    bool anyone_healed = false;
    for (struct character *member = party->members; member; member = member->next) {
        if (apply_healing(&current_game, member, 1, 0))
            anyone_healed = true;
    }

    draw_rest_time_with_highlight(0);
    print_text_at(REST_MSG_COL, REST_MSG_ROW, UI_BG, game_text(TEXT_REST_HEALED));
    if (anyone_healed)
        draw_party_status_list(party->active);
    delay_by_calibration();
    clear_mode_text_rectangle();
    rest_heal_counter = 0;
}

/* Check whether resting is interrupted when the interruption interval elapses. */
static bool check_rest_interruption(bool *interrupted)
{
    if (current_game.encounter.variables.unknown_c[0] == 0)
        return false;

    rest_interruption_counter++;
    if (rest_interruption_counter < current_game.encounter.variables.unknown_c[0])
        return false;

    rest_interruption_counter = 0;
    if (roll_dice(1, PERCENT_DIE_SIDES, &poolrad_random_seed) <= current_game.encounter.variables.unknown_c[1]) {
        clear_mode_text_rectangle();
        draw_rest_time_with_highlight(0);
        print_text_at(REST_MSG_COL, REST_MSG_ROW, PROMPT_COLOR, game_text(TEXT_REST_INTERRUPTED));
        delay_by_calibration();
        *interrupted = true;
        return true;
    }

    return false;
}

/* Run one tick of resting, returning true if resting should stop. */
static bool run_single_rest_tick(struct game_state *game, uint8_t *tick_count, uint8_t *study_ticks, bool *interrupted)
{
    struct party *party = &game->party;

    if (key_pressed()) {
        draw_rest_time_with_highlight(0);
        if (prompt_yes_no(game_text(TEXT_REST_STOP_PROMPT), UI_FG, UI_BG, UI_BORDER) == KEY_YES)
            return true;
        clear_status_row();
    }

    subtract_rest_time(REST_COL_ONES_MINUTE, REST_MINUTE_INCREMENT);
    (*tick_count)++;
    if (*tick_count >= REST_DISPLAY_INTERVAL) {
        draw_rest_time_with_highlight(0);
        *tick_count = 0;
    }

    advance_calendar_time(party, REST_COL_ONES_MINUTE, REST_MINUTE_INCREMENT);
    run_party_heal_pass_if_due(party);
    tick_party_study_delays(game);
    step_party_spell_countdowns(game, study_ticks);

    return check_rest_interruption(interrupted);
}

/* Run the party rest tick loop, handling manual stops and random interruptions. */
bool run_party_rest_ticks(struct game_state *game)
{
    uint8_t index = 0;
    for (struct character *member = game->party.members; member; member = member->next) {
        pending_study_counters[index + 1] = 0;
        index++;
    }

    memset(member_effect_active_flags, 1, sizeof(member_effect_active_flags));
    clear_display_rectangle(1, 17, 38, 22, CLEAR_LAYER_WINDOW);
    draw_rest_time_with_highlight(0);

    resting_active = 1;
    bool stopped = !dispatch_rest_menu();
    bool interrupted = false;
    uint8_t tick_count = 0, study_ticks = 0;

    while (!stopped && any_rest_duration_left())
        stopped = run_single_rest_tick(game, &tick_count, &study_ticks, &interrupted);

    clear_display_rectangle(1, 17, 38, 22, CLEAR_LAYER_WINDOW);
    resting_active = 0;
    return interrupted;
}
