#include "../common/runtime.h"



#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {
    KEY_HOME = 'G',
    KEY_END = 'O',
    KEY_EXIT = 'E',
    MENU_FG = 13,
    MENU_BG = 10,
    MENU_BORDER = 15,
    MENU_TEXT_CAP = 41,
    GAME_MODE_CAMP = 2,
    GAME_MODE_ALLOW_ARROW = 6  /* Exact name for mode 6 not established in party headers. */
};

/* Return the zero-based index of wanted in the party list, or the list length if absent. */
uint8_t find_party_member_index(const struct party *party, const struct character *wanted)
{
    uint8_t index = 0;

    for (const struct character *member = party->members; member; member = member->next) {
        if (member == wanted)
            break;
        index++;
    }
    return index;
}

/* Find the member immediately before target in the party list, or NULL if absent or at head. */
static struct character *find_predecessor(const struct party *party, const struct character *target)
{
    if (!party->members || party->members == target)
        return NULL;

    struct character *current = party->members;
    while (current->next && current->next != target)
        current = current->next;
    return current->next == target ? current : NULL;
}

/* Find the last member in a non-empty party list. */
static struct character *find_tail(struct character *head)
{
    while (head->next)
        head = head->next;
    return head;
}

/* Move the active party member one position toward the head, wrapping head to tail. */
static void move_member_toward_head(struct party *party)
{
    struct character *active = party->active;
    struct character *successor = active->next;

    if (party->members == active) {
        struct character *tail = find_tail(party->members);
        if (successor)
            party->members = successor;
        tail->next = active;
        active->next = NULL;
        return;
    }

    struct character *current = find_predecessor(party, active);
    if (!current)
        return;
    struct character *previous = find_predecessor(party, current);

    current->next = successor;
    active->next = current;
    if (current == party->members || !previous)
        party->members = active;
    else
        previous->next = active;
}

/* Move the active party member one position toward the tail, wrapping tail to head. */
static void move_member_toward_tail(struct party *party)
{
    struct character *active = party->active;
    struct character *successor = active->next;
    struct character *previous = find_predecessor(party, active);

    if (!successor) {
        if (!previous)
            return;
        active->next = party->members;
        party->members = active;
        previous->next = NULL;
        return;
    }

    active->next = successor->next;
    if (party->members == active)
        party->members = successor;
    if (previous)
        previous->next = successor;
    successor->next = active;
}

/* Move the active party member one position toward the head or tail, wrapping around the ends. */
void move_active_party_member(struct party *party, bool toward_head)
{
    if (!party || !party->members || !party->active)
        return;

    if (toward_head)
        move_member_toward_head(party);
    else
        move_member_toward_tail(party);
}

/* Run the party order menu to select members and move them up or down the marching order. */
void run_party_order_menu(struct party *party)
{
    bool moving_mode = false;
    char key = ' ';

    /* Exit when the key belongs to the Pascal stop set. */
    while (!party_set_contains(key, msg_order_exit_keys)) {
        bool extended = false;
        key = run_party_prompted_menu(game_text(TEXT_ORDER_TITLE),
                           game_text(moving_mode ? TEXT_PARTY_ORDER_PLACE_OPTIONS : TEXT_PARTY_ORDER_SELECT_OPTIONS),
                           MENU_FG, MENU_BG, MENU_BORDER, true, true, &extended);

        if (extended) {
            if (!moving_mode)
                select_active_party_member(party, key);
            else if (key == KEY_HOME)
                move_active_party_member(party, true);
            else if (key == KEY_END)
                move_active_party_member(party, false);
            draw_party_status_list(party->active);
            continue;
        }

        if (!party_set_contains(key, msg_order_ignore_keys))
            continue;

        moving_mode = !moving_mode;
        if (moving_mode)
            show_character_message(party->active, game_text(TEXT_ORDER_MOVING_HINT), MENU_BG, 0);
        else
            clear_mode_text_rectangle();
    }
}

/* Move the active selection backward (KEY_HOME) or forward (KEY_END), or back to the head. */
struct character *select_active_party_member(struct party *party, char key)
{
    struct character *chosen = party->members;

    if (chosen) {
        if (key == KEY_HOME) {
            if (chosen == party->active) {
                chosen = find_tail(chosen);
            } else {
                struct character *previous = find_predecessor(party, party->active);
                if (previous)
                    chosen = previous;
                else
                    chosen = NULL;
            }
        } else if (key == KEY_END) {
            if (party->active && party->active->next)
                chosen = party->active->next;
        }
    }

    party->active = chosen;
    return chosen;
}

/* Step the picker selection backward or forward with wrapping. */
static struct character *step_picker_selection(const struct party *party,
                                               struct character *current,
                                               char key)
{
    if (key == KEY_END)
        return (current && current->next) ? current->next : party->members;

    if (key != KEY_HOME)
        return current;

    if (current == party->members)
        return find_tail(party->members);

    struct character *previous = find_predecessor(party, current);
    return previous ? previous : current;
}

/* Let the player browse and select a party member with wrapping navigation keys. */
void pick_party_member_with_navigation(const struct game_state *game,
                                       struct character **selection,
                                       const char *prompt,
                                       bool allow_exit_prompt)
{
    const struct party *party = &game->party;
    char prompt_buf[MENU_TEXT_CAP];
    char exit_buf[MENU_TEXT_CAP];
    char key = ' ';

    snprintf(prompt_buf, sizeof prompt_buf, "%.39s ", prompt);
    snprintf(exit_buf, sizeof exit_buf, "%s%s", game_text(TEXT_PICK_PARTY_SELECT_OPTION),
             allow_exit_prompt ? game_text(TEXT_PICKER_EXIT_PROMPT) : "");

    /* Exit when the key belongs to the Pascal stop set. */
    while (!party_set_contains(key, msg_picker_nav_keys)) {
        draw_party_status_list(*selection);
        bool allow_arrow = (game->mode == GAME_MODE_CAMP || game->mode == GAME_MODE_ALLOW_ARROW);

        bool selected = false;
        key = run_party_prompted_menu(prompt_buf, exit_buf,
                           MENU_FG, MENU_BG, MENU_BORDER, true, allow_arrow, &selected);

        struct character *current = *selection;
        if (!selected) {
            if (key == KEY_EXIT || key == '\0')
                current = NULL;
        } else {
            current = step_picker_selection(party, current, key);
        }
        *selection = current;
    }
}
