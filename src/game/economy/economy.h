#ifndef POOLRAD_ECONOMY_H
#define POOLRAD_ECONOMY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "poolrad/model/character.h"
#include "poolrad/model/game_state.h"
#include "poolrad/model/item.h"

/* Coin and valuable indices matching the fields in struct money and the party pool. */
enum coin_kind {
    COIN_COPPER = 0,
    COIN_SILVER = 1,
    COIN_ELECTRUM = 2,
    COIN_GOLD = 3,
    COIN_PLATINUM = 4,
    COIN_GEMS = 5,
    COIN_JEWELRY = 6,
    COIN_DENOMINATION_COUNT = 5,
    COIN_KIND_COUNT = 7
};

/* Post-combat state fields used by treasure collection and end-of-battle flow. */
struct post_combat_state {
    uint16_t unknown_a;          /* meaning not known yet */
    uint16_t skip_item_looting;  /* nonzero skips copying monster items into loot */
    uint16_t fixed_award_flag;   /* nonzero enables fixed award when alternate path is active */
    uint16_t share_divisor;      /* divisor base; subtracted by surviving share count */
    uint16_t unknown_b;          /* meaning not known yet */
    uint16_t unknown_c;          /* meaning not known yet */
    uint16_t unknown_d;          /* meaning not known yet */
};

/* --- money.c --- */

/* Scale all seven money and valuable counts in place, truncating each product to 16 bits. */
void scale_character_money(struct money *purse, double factor);

/* Subtract a gold-piece cost from a purse across denominations, making change from platinum down. */
void debit_money_and_make_change(struct money *purse, int32_t gold_cost);

/* Return the weighted gold value (plus 100 base units, divided by the gold weight) of a purse or pool. */
int32_t coins_gold_value(const struct money *purse, const int32_t pool[COIN_KIND_COUNT],
                         bool use_pool);

/* Clear copper through platinum and store gold_amount split into platinum and gold. */
void split_coins_to_platinum_and_gold(struct money *purse, int32_t pool[COIN_KIND_COUNT],
                                      uint16_t gold_amount, bool use_pool);

/* Return a pointer to the requested count inside a character's purse, or NULL if out of range. */
uint16_t *purse_slot(struct money *purse, enum coin_kind kind);

/* Return the requested count from a character's purse, or 0 if out of range. */
uint16_t purse_get(const struct money *purse, enum coin_kind kind);

/* --- pool.c --- */

/* Let the active character interactively trade coins or valuables to another party member. */
void trade_character_coins(struct game_state *game);

/* Let the active character interactively drop coins or valuables, pooling them when mode allows. */
void drop_character_coins(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* Add platinum to the active character, sending any amount over the encumbrance limit to the pool. */
void credit_platinum_and_pool_excess(struct character *member, int32_t pool[COIN_KIND_COUNT],
                                     uint16_t amount);

/* Transfer currency between two characters if the destination's encumbrance limit permits it. */
void transfer_currency_between_characters(struct character **destination,
                                          struct character **source,
                                          uint16_t amount, enum coin_kind kind);

/* Subtract currency from a character, adding it to the party pool in shop/temple or treasure mode. */
void drop_character_currency(struct game_state *game, struct character *member,
                             int32_t pool[COIN_KIND_COUNT], uint16_t amount,
                             enum coin_kind kind);

/* Move up to the requested currency amount from the party pool to a character if load allows. */
void transfer_pooled_currency_to_character(struct character *member,
                                           int32_t pool[COIN_KIND_COUNT],
                                           uint16_t amount, enum coin_kind kind);

/* Parse a leading coin-type label, copy its canonical name to output, and report the coin kind. */
enum coin_kind parse_coin_type_label(const char *input, char *output, size_t output_size,
                                     enum coin_kind previous_kind);

/* Run the interactive menu allowing the active character to take currency from the party pool. */
void take_selected_pooled_currency(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* --- shop.c --- */

/* Format shop item prices into labels and let the player pick an item from the shop list. */
void select_shop_item(struct item *items, struct item **selected, uint16_t *selected_cost,
                      uint8_t *result_key);

/* Repeatedly let the player buy items from the shop list, paying from the active purse or pool. */
void run_shop_purchase_loop(struct game_state *game, struct item *shop_items,
                            int32_t pool[COIN_KIND_COUNT]);

/* Run the top-level shop menu loop for buying, viewing, taking, pooling, sharing, appraising, and exiting. */
void run_shop_menu(struct game_state *game, struct item *shop_items,
                   int32_t pool[COIN_KIND_COUNT]);

/* Let the active character trade an item to another chosen party member if load allows. */
void trade_character_item(struct game_state *game, struct item *item);

/* Offer half an item's base value, confirm the sale, remove the item, and credit platinum and gold. */
void sell_character_item(struct game_state *game, struct item *item,
                         int32_t pool[COIN_KIND_COUNT]);

/* --- temple.c --- */

/* Display a cure-related status message for the active character and ask whether to proceed anyway. */
uint8_t confirm_temple_cure(struct character *member, const char *status_message);

/* Quote a temple service price, confirm payment, charge the purse or pool, and announce the cure. */
uint8_t pay_for_temple_cure(struct game_state *game, int32_t pool[COIN_KIND_COUNT],
                            const char *service_name, uint16_t cost_gold);

/* Offer one of three tiered wound-healing services and apply the rolled hit points on payment. */
void offer_wound_treatment(struct game_state *game, int32_t pool[COIN_KIND_COUNT], int tier);

/* Offer Raise Dead at the temple, removing death effects and lowering constitution and maximum HP. */
void temple_raise_dead(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* Run the ten-entry temple healing service picker loop for the active character. */
void run_temple_service_picker(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* Run the top-level temple menu loop for healing, viewing, taking, pooling, sharing, appraising, and exiting. */
void run_temple_menu(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* Offer Cure Blindness at the temple and remove the blindness effect on payment. */
void temple_cure_blindness(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* Offer Cure Disease at the temple and remove all known disease effects on payment. */
void temple_cure_disease(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* Offer Neutralize Poison at the temple and remove the three poison-related effects on payment. */
void temple_neutralize_poison(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* Offer Remove Curse at the temple and run the curse-removal spell effect on payment. */
void temple_remove_curse(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* Offer Stone to Flesh at the temple and restore a petrified character to 1 HP on payment. */
void temple_stone_to_flesh(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* --- treasure.c --- */

/* Collect money and items from defeated enemies into the pool and loot list, computing the share value. */
uint32_t collect_post_combat_treasure(struct game_state *game,
                                      const struct post_combat_state *battle,
                                      int32_t pool[COIN_KIND_COUNT],
                                      struct item **loot_list);

/* Run the treasure Take submenu for choosing between pooled money and looted items. */
void run_treasure_take_menu(struct game_state *game, int32_t pool[COIN_KIND_COUNT],
                            bool *has_money, bool *has_items);

/* Run the top-level post-combat treasure menu loop for looting, dividing, detecting magic, and exiting. */
void run_treasure_menu(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);

/* Run post-combat processing and either open the treasure menu or show the battle-end screen. */
void run_treasure_or_show_end_text(struct game_state *game, struct post_combat_state *battle,
                                   int32_t pool[COIN_KIND_COUNT], struct item **loot_list);

/* Roll one d20 and return 1 for 1-14, 2 for 15-19, or 3 otherwise (20 on a d20). */
uint8_t roll_treasure_band(void);

/* Run the interactive gem and jewelry appraisal loop allowing the character to keep or sell each. */
void appraise_gems_and_jewelry(struct game_state *game, int32_t pool[COIN_KIND_COUNT],
                               bool *had_valuables);

#endif
