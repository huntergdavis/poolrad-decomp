#ifndef POOLRAD_SHARED_AREA_H
#define POOLRAD_SHARED_AREA_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "poolrad/model/character.h"
#include "poolrad/model/encounter.h"
#include "poolrad/model/game_state.h"
#include "poolrad/model/item.h"

/* Runtime saving-throw roll values modified by spell effects. */
struct saving_throw_state {
    uint8_t saving_throw_roll;
    int8_t modified_check_roll;
};

/* Generic menu-list node used by UI list pickers. */
struct menu_node {
    char text[41];
    uint8_t flags;
    struct menu_node *next;
};

/* --- ecl.c --- */

/* Advance the script cursor after a print-return step and update the print counters. */
void ecl_print_return(struct encounter *encounter);

/* Combine a low and high operand byte into an unsigned 16-bit word. */
uint16_t ecl_operand_word(uint8_t low, uint8_t high);

/* Shift packed ECL text codes 0 through 31 into the printable ASCII range. */
uint8_t ecl_remap_text_code(uint8_t code);

/* Classify a script variable address into one of four windows, or 4 if outside all four. */
uint8_t ecl_classify_address_window(uint16_t address);

/* Compare two strings as unsigned Pascal bytes and record all six comparison flags. */
void ecl_compare_strings(struct script_comparison *comparison,
                         const char *first, size_t first_len,
                         const char *second, size_t second_len);

/* Compare two unsigned 16-bit values and record all six comparison flags. */
void ecl_compare_words(struct script_comparison *comparison, uint16_t first, uint16_t second);

/* --- saves.c --- */

/* Apply Protection from Evil (against_evil true) or Good modifiers when target alignment matches. */
bool apply_protection_saving_modifier(struct saving_throw_state *roll,
                                      const struct character *target,
                                      bool against_evil);

/* Halve pending damage and add three to the saving roll when the cold damage flag is set. */
bool apply_resist_cold_damage_modifier(struct game_state *game,
                                       struct saving_throw_state *roll);

/* Add delta to both the saving-throw roll and the modified check roll. */
void adjust_saving_and_check_rolls(struct saving_throw_state *roll, int8_t delta);

/* --- shared.c --- */

/* True for normal exit; false stops at an interrupted Map call, preserving
 * effects already performed and leaving the exit request untouched. */
bool run_gameplay_loop(struct game_state *game);

/* Return true if the item's indexed table byte is between 11 and 13 inclusive. */
bool is_item_table_byte_in_range(const struct item *item);

/* Roll count dice of the given sides using the provided random seed and return the wrapped sum. */
uint8_t roll_dice(uint8_t count, uint8_t sides, uint32_t *random_seed);

/* Return the zero-based indexed node in a menu list, or NULL if the list ends first. */
struct menu_node *get_menu_node_by_index(struct menu_node *head, uint16_t index);

/* Consume an acyclic list of individually malloc-allocated native nodes.
 * The caller's head cell is not written; replace it before using it again. */
void release_menu_list_nodes(struct menu_node **head);

#endif /* POOLRAD_SHARED_AREA_H */
