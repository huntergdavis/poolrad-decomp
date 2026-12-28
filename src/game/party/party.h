#ifndef POOLRAD_PARTY_AREA_H
#define POOLRAD_PARTY_AREA_H

#include <stdbool.h>
#include <stdint.h>

#include "poolrad/model/character.h"
#include "poolrad/model/combatant.h"
#include "poolrad/model/effect.h"
#include "poolrad/model/encounter.h"
#include "poolrad/model/game_state.h"
#include "poolrad/model/grid.h"
#include "poolrad/model/item.h"
#include "poolrad/model/party.h"

/* camp.c */
/* Run the camp script entry, open the camp menu, and run the follow-up entry if the script requested it. */
void run_camp_script(struct game_state *game);
/* Confirm dropping the active member or quitting if they are the only party member. */
void confirm_drop_or_exit(struct game_state *game);
/* Let the player adjust the game speed setting until they exit the speed menu. */
void prompt_game_speed(void);
/* Run the camp Alter menu for marching order, dropping, speed, icons and preferences. */
void run_camp_alter_menu(struct game_state *game);
/* Enter camp mode, run the camp command loop, and restore the previous game mode on exit. */
void run_camp_menu(struct game_state *game, bool *done);

/* character.c */
/* Map strength (splitting 18 by exceptional strength and shifting 19..25 by five) to a table index. */
uint8_t map_strength_with_suffix(const struct character *character);
/* Run interactive character creation, adding the finished character to the roster. */
void create_character(struct game_state *game);
/* Edit the active character's abilities and hit points if they have no experience yet. */
void run_stat_editor(struct game_state *game);
/* Check eligibility and train all qualifying classes of the active character. */
void train_eligible_classes(struct game_state *game);
/* Cycle the active character's icon head and body selections until kept. */
void cycle_character_icon(struct party *party);
/* Run the interactive character icon color, weapon, size and palette editor. */
void run_icon_editor(struct game_state *game);
/* Run the character View menu for items, spells, trading and dropping wealth. */
void dispatch_character_view_menu(struct game_state *game, bool *done);

/* checks.c */
/* Find the minimum and maximum movement rates across the party after haste and slow effects. */
void bound_party_movement_rates(const struct party *party, uint8_t *min_out, uint8_t *max_out);
/* Pick the party member with the highest combat turn rank, breaking ties with a 1d100 roll. */
struct character *pick_member_by_turn_rank_and_roll(const struct party *party);
/* Publish the active party's total current-to-maximum HP ratio rounded down to a multiple of five percent. */
void publish_party_hp_percentage(const struct party *party);
/* Return the highest halved movement value among active party members on the opposite combat side from reference. */
uint8_t find_max_halved_movement_on_side(const struct party *party, const struct character *reference);
/* Return whether any party member has a positive level in the indexed class slot. */
bool has_positive_class_level(const struct party *party, int8_t class_index);
/* Count party members whose NPC morale byte is zero or the pool-eligible marker value. */
uint8_t count_pool_eligible_members(const struct party *party);
/* Return whether a character is on combat side zero. */
bool is_character_on_side_zero(const struct character *character);
/* Count active party members per combat side into the side-count globals. */
void count_active_characters_by_side(const struct party *party);

/* equipment.c */
/* Toggle whether an item is readied by the active character, enforcing hands, slots and class mask. */
void toggle_item_readied(struct game_state *game, struct item *item);
/* Update a character's movement rate when the given item occupies the armor slot. */
void set_movement_rate_from_armor(const struct item *item, struct character *character);
/* Apply a readied item's armor and saving-throw contributions to the running rebuild terms. */
void apply_item_armor_and_save_modifiers(bool *suppress_slot_nine, uint8_t terms[5], const struct item *item, struct character *character);
/* Rebuild a character's readied slots, inventory count, encumbrance, armor, attacks and sweep limit. */
void rebuild_equipment_and_derived_fields(struct character *character);
/* Initialize a fresh item record from its type code, random rolls and the item table. */
void initialize_item_record(struct item *item, uint8_t type);

/* inventory.c */
/* Copy an item onto the end of the active character's inventory if capacity allows. */
void append_item_copy_to_active_inventory(struct party *party, const struct item *item, bool *rejected);
/* Roll for losing each item in a character's inventory with cumulative reductions for heavier items. */
void roll_inventory_loss(struct character *character, uint8_t loss_chance);
/* In combat, pick and use an eligible readied item for the given character if allowed. */
bool select_and_use_eligible_item(struct character *character);
/* Check whether an item can be removed, prompting if it carries high-bit spell effects. */
bool gate_item_removal_with_spell_loss_prompt(struct party *party, const struct item *item);
/* Run the active character's inventory command menu loop. */
void run_item_commands_menu(struct game_state *game, bool *done);
/* Split a stack of two or more items into two linked nodes with the new copy unequipped. */
void split_inventory_stack(struct item *source);
/* Merge matching stacks in the character's inventory into target, up to 255 per stack. */
void join_matching_inventory_stacks(struct character *owner, struct item *target);
/* Offer to identify an item for 200 coins, clearing its name suppression mask on success. */
void offer_paid_item_identification(struct party *party, struct item *item, bool *identified);

/* load.c */
/* Rebuild the character and return whether adding this item exceeds slot or encumbrance limits. */
bool item_exceeds_capacity(struct character *character, const struct item *item);
/* Return the character's carrying capacity limit (1500 plus strength adjustment). */
uint16_t strength_encumbrance_limit(const struct character *character);
/* Add or subtract a wrapping 16-bit amount on the character's encumbrance total. */
uint16_t adjust_character_encumbrance(struct character *character, uint16_t amount, bool subtract);
/* Check whether adding amount exceeds the character's load limit and output remaining room when over. */
bool check_encumbrance_limit(const struct character *character, uint16_t amount, uint16_t *remaining_out);
/* Cap the character's movement rate based on encumbrance minus strength adjustment. */
void cap_movement_rate_by_encumbrance(struct character *character);
/* Compute the signed strength encumbrance adjustment from the character's strength score. */
uint16_t strength_encumbrance_adjustment(const struct character *character);

/* loot.c */
/* Add a class- and prime-requisite-adjusted experience award to each eligible party member. */
void award_experience_to_party(const struct party *party, int32_t base_award);
/* Let the player take items from the treasure list into the active character's inventory. */
void take_selected_loot_items(struct party *party);
/* Subtract hidden shares taken by eligible NPCs from the shared treasure pool and report them. */
void subtract_npc_shares_from_pool(const struct party *party);
/* Move all money and treasure from pool-eligible party members into the shared treasure pool. */
void pool_and_clear_eligible_party_money(struct party *party);
/* Divide the shared treasure pool among party members respecting encumbrance limits. */
void distribute_pool_to_party(struct party *party);
/* Report whether any money remains in the treasure pool or any items remain in the loot list. */
void check_loot_presence(bool *has_money, bool *has_items);

/* order.c */
/* Return the zero-based index of wanted in the party list, or the list length if absent. */
uint8_t find_party_member_index(const struct party *party, const struct character *wanted);
/* Move the active party member one position toward the head or tail, wrapping around the ends. */
void move_active_party_member(struct party *party, bool toward_head);
/* Run the party order menu to select members and move them up or down the marching order. */
void run_party_order_menu(struct party *party);
/* Move the active selection to the previous ('G') or next ('O') member, or back to the head. */
struct character *select_active_party_member(struct party *party, char key);
/* Let the player browse and select a party member with wrapping navigation keys. */
void pick_party_member_with_navigation(const struct game_state *game, struct character **selection, const char *prompt, bool allow_exit_prompt);

/* rest.c */
/* Seed the rest timer from the highest pending spell/scribe delay in the party and run rest. */
void seed_rest_time_from_party(struct game_state *game, bool *interrupted);
/* Propagate threshold carries through seven time columns, aging party members on the final carry. */
void propagate_time_carries(uint16_t columns[7], struct party *party);
/* Normalize the rest-time columns and fold overflow into column four, capping it at 99. */
void normalize_rest_time(void);
/* Advance the indexed calendar time column by count single steps and run effect countdowns. */
void advance_calendar_time(struct party *party, uint8_t column, uint8_t count);
/* Subtract amount from a rest-time column, borrowing from higher columns or clearing to zero. */
void subtract_rest_time(uint8_t column, uint8_t amount);
/* Run the interactive rest duration menu and return whether resting should begin. */
bool dispatch_rest_menu(void);
/* Increment the rest healing counter and heal the party when the threshold is reached. */
void run_party_heal_pass_if_due(struct party *party);
/* Run the party rest tick loop, handling manual stops and random interruptions. */
bool run_party_rest_ticks(struct game_state *game);

/* roster.c */
/* Free a character's combat state, inventory, effects, and the character record itself. */
void free_character(struct character *character);
/* Run the main character creation and party management menu loop. */
void dispatch_main_party_menu(struct game_state *game);
/* Confirm dropping the active character from the party and remove them if confirmed. */
void drop_active_character(struct game_state *game);
/* Open the saved-character list and add chosen characters to the party within size limits. */
void add_saved_character_to_party(struct game_state *game);
/* Unlink the active party member from the party list, free them, and update selection and size. */
void unlink_and_release_active_member(struct game_state *game, bool notify, bool keep_count);
/* Allocate and initialize an NPC by id, pick portrait assets, and append them to the party. */
void add_npc_to_party(struct game_state *game, uint8_t npc_id);
/* Append a character to the party list, assign the first unused party slot, and update derived stats. */
void append_character_to_party(struct game_state *game, struct character *member);
/* Unlink and free a specific item from a character's inventory, reporting null or missing targets. */
void remove_item_from_character(struct character *character, struct item *target);
/* Allocate a copy of an item, clear its link, and append it to the character's inventory. */
void append_copied_item_to_character(struct character *character, const struct item *source);

/* stats.c */
/* Sum a character's constitution HP bonus across all positive class levels. */
uint8_t constitution_hp_bonus(const struct character *character);
/* Compute the minimum allowed maximum HP from positive class levels and constitution bonus. */
uint8_t min_allowed_max_hp(const struct character *character);
/* Compute the maximum allowed maximum HP from weighted positive class levels and constitution bonus. */
uint8_t max_allowed_max_hp(const struct character *character);
/* Roll level-up hit dice for positive classes matching class_mask with a level-one minimum floor. */
uint8_t roll_level_up_hp(const struct character *character, uint8_t class_mask);
/* Rebuild base attack rating, highest level, attack rate, spell capacities, saves and thief skills. */
void update_character_from_class_tables(struct character *character);
/* Add bonus cleric spell slots to nonzero capacities based on wisdom thresholds. */
void apply_wisdom_bonus_spells(struct character *character);
/* Reset saving throws to 20 and lower each to the best value across positive class levels. */
void recompute_saving_throws(struct character *character);
/* Recompute thief skills from base level table, racial modifiers and dexterity adjustments. */
void recompute_thief_skills(struct character *character);

#endif
