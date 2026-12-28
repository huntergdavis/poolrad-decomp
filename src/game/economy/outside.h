#ifndef POOLRAD_ECONOMY_OUTSIDE_H
#define POOLRAD_ECONOMY_OUTSIDE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "poolrad/model/character.h"
#include "poolrad/model/effect.h"
#include "poolrad/model/game_state.h"
#include "poolrad/model/item.h"

struct post_combat_state;

/* Generic menu-list node used by the interactive list picker. */
struct menu_entry {
    char label[41];
    struct menu_entry *next;
};

/* Shared data owned by other areas. */
extern const int32_t coin_weights[5];
extern const char *const coin_names[7];
extern const uint8_t disease_effect_ids[6];

extern bool pool_has_currency_flag;
extern bool loot_found_flag;
extern bool alternate_treasure_path_flag;
extern bool glyph_delay_enabled;
extern bool spell_removal_mode_flag;
extern bool end_text_flag;
extern uint8_t party_share_divisor_adjustment;
extern uint8_t text_cursor_x;
extern uint8_t text_cursor_y;
extern struct character *trade_target_character;
extern struct character *spell_target_character;
extern struct item *shop_or_loot_list;
extern struct item *loot_stop_marker;
extern uint32_t battle_outcome_param;
extern struct item formatted_item_display;

/* --- Shared / party / character functions --- */

/* Return the character's strength-based encumbrance limit. */
uint16_t compute_strength_based_encumbrance_limit(const struct character *member);

/* Subtract added weight from the character's current encumbrance. */
void subtract_from_character_encumbrance(struct character *member, uint16_t weight);

/* Add weight to the character's current encumbrance. */
void add_to_character_encumbrance(struct character *member, uint16_t weight);

/* Return true if adding weight exceeds the encumbrance limit, writing remaining capacity. */
bool check_encumbrance_limit_and_output_remainder(const struct character *member,
                                                  uint16_t added_weight,
                                                  uint16_t *remaining);

/* Return true if adding this item would exceed the recipient's carrying capacity. */
bool test_item_contribution_against_record_capacity(const struct character *recipient,
                                                    const struct item *item);

/* Append a copy of the given item to the active character's inventory; return nonzero on failure. */
uint8_t append_item_copy_to_active_inventory(struct item *item);

/* Append a copy of an item to a character's inventory list. */
void append_copied_character_sidecar_node(struct character *recipient, const struct item *item);

/* Unlink and free an item from a character's inventory list. */
void unlink_and_release_character_sidecar_node(struct character *owner, struct item *item);

/* Rebuild equipment slots and derived stats after inventory or item changes. */
void rebuild_equipment_slots_and_derived_character_fields(struct character *member);

/* Let the user pick another party member, wrapping around the party list. */
void select_party_member_with_wrapping_pointer_navigation(const char *prompt, struct character **selected,
                                                          bool allow_cancel);

/* Update the active party member according to a previous/next selection key. */
void select_active_party_member(uint8_t key);

/* Open the character view screen, setting not_selectable if the mode prevents selection. */
void dispatch_character_view_menu(uint8_t *not_selectable);

/* Pool and clear eligible party members' currency into the shared party pool. */
void pool_and_clear_eligible_party_resources(void);

/* Distribute currency from the shared party pool back to eligible party members. */
void distribute_pool_to_party(void);

/* Write flags reporting whether the party pool has coins and whether the loot list has items. */
void write_pool_and_item_list_presence_flags(bool *has_money, bool *has_items);

/* Run the loot picker dialog and write the selected item and result key. */
void show_loot_picker_and_write_selection(struct item **selected, uint8_t *result_key);

/* Take the selected item from the post-combat loot list. */
void take_selected_loot_item(void);

/* Process post-combat party state, status updates, and conditional awards. */
void process_post_combat_party_state_and_conditional_awards(void);

/* Count combat records and run cleanup or sidecar release. */
void count_combat_records_and_dispatch_removal_or_sidecar_release(void);

/* Subtract party shares from the shared treasure pool. */
void subtract_party_shares_from_pool(void);

/* Display the battle outcome screen with the given summary parameter. */
void display_battle_outcome(uint32_t summary_param);

/* --- Spells, effects, and dice --- */

/* Roll count dice with the given number of sides and return the sum. */
uint8_t roll_dice(int count, int sides);

/* Return a uniformly distributed integer in 0..limit-1. */
uint32_t random_below(uint32_t limit);

/* Find an effect node with the given number on a character; return NULL if absent. */
struct effect *effect_list_find(const struct character *member, uint8_t effect_number);

/* Remove the given node (or the first node matching effect_number when node is NULL). */
void effect_list_remove(struct character *member, uint8_t effect_number, struct effect *node);

/* Apply healing hit points to a character and return nonzero if healing took effect. */
uint8_t apply_healing(struct character *member, uint8_t amount, bool ignore_effect_flag);

/* Cast or dispatch the selected spell (used for Detect Magic in the treasure menu). */
void dispatch_selected_spell(uint8_t spell_id, bool automatic, uint8_t param, uint8_t *success);

/* Apply Remove Curse to the global spell target character. */
void remove_curse_spell_application(void);

/* --- Display, input, and menu helpers --- */

/* Format an item's display text for a character (or NULL for unowned loot/shop items). */
void format_item_display_line(const struct character *owner, struct item *item,
                              int opt_a, int opt_b, int opt_c, int opt_d);

/* Format an unsigned 16-bit value as a decimal string. */
void format_unsigned_word_as_decimal_string(uint16_t value, char *out, size_t out_size);

/* Redraw the screen appropriate for the current game mode. */
void redraw_screen_for_game_mode(void);

/* Draw the party status list highlighting the active character. */
void draw_party_status_list(struct character *active);

/* Display the active character's detailed sheet. */
void display_active_character_sheet(void);

/* Display all nonzero coin and valuable counts for the active character. */
void display_nonzero_active_character_wealth(void);

/* Show a character-prefixed status line message. */
void show_character_message_window(const struct character *member, const char *message,
                                   uint8_t flag_a, uint8_t flag_b);

/* Show a timed status-line message. */
void show_timed_status_line_message(const char *message);

/* Clear the mode-selected text rectangle. */
void clear_mode_selected_text_rectangle(void);

/* Clear a rectangular screen region in the text layer. */
void clear_display_rectangle_03f1(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);

/* Clear a rectangular screen region in the window layer. */
void clear_display_rectangle_0709(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);

/* Draw a bordered frame with an optional centered caption. */
void draw_frame_with_optional_centered_caption(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                                               uint8_t bg_attr, uint8_t fg_attr,
                                               const char *caption);

/* Print a text string at screen column x, row y with the given attribute. */
void print_pascal_string_at(uint8_t x, uint8_t y, uint8_t attr, const char *text);

/* Print wrapped text inside a screen rectangle with the given attributes. */
void print_wrapped_text_in_window(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                                  uint8_t fg_attr, uint8_t bg_attr, const char *text);

/* Prompt on the status line and wait for a key. */
void prompt_on_status_line_for_key(uint8_t key, const char *prompt);

/* Print a character's name and optional suffix at the given position. */
void print_node_text_with_optional_suffix(const struct character *member,
                                          uint8_t x, uint8_t y, uint8_t flag);

/* Let the user edit a numeric input line up to max_value and return the entered value. */
uint16_t edit_numeric_input_line(uint16_t max_value, const char *prompt, uint8_t width);

/* Ask a Yes/No question and return the pressed uppercase key ('Y' or 'N'). */
uint8_t prompt_yes_no(const char *prompt, uint8_t attr_a, uint8_t attr_b, uint8_t attr_c);

/* Run a single-key horizontal menu with wrapping highlight and return the selected key. */
uint8_t run_key_menu_with_wrapping_highlight(const char *options,
                                             uint8_t attr_a, uint8_t attr_b, uint8_t attr_c,
                                             uint8_t flag_a, uint8_t flag_b,
                                             uint8_t *cancelled);

uint8_t run_prompted_key_menu_with_wrapping_highlight(const char *prompt, const char *options,
    uint8_t attr_a, uint8_t attr_b, uint8_t attr_c, uint8_t flag_a, uint8_t flag_b,
    uint8_t *cancelled);

/* Prompt for a menu hotkey index and return the chosen option index. */
uint8_t prompt_for_menu_hotkey_index(const char *prompt, const char *options,
                                     uint8_t attr_a, uint8_t attr_b, uint8_t attr_c,
                                     uint8_t flag_a, uint8_t flag_b);

/* Allocate a linked list of count blank menu entries. */
struct menu_entry *allocate_menu_list(uint16_t count);

/* Run the interactive linked-list picker and return the chosen key. */
uint8_t pick_linked_list_entry(const char *prompt, const char *options, uint8_t attr_a, uint8_t attr_b, uint8_t attr_c,
                               uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                               struct menu_entry *head, uint8_t show_cursor,
                               uint8_t *allow_flag, uint16_t *selected_index,
                               struct menu_entry **selected_node);

/* Release all nodes in a linked menu list without clearing the caller's head pointer. */
void release_menu_list_nodes_without_clearing_head_cell(struct menu_entry **head);

#endif
