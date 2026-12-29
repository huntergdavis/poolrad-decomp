#ifndef POOLRAD_UNIFIED_ECONOMY_H
#define POOLRAD_UNIFIED_ECONOMY_H
#include "../common/types.h"
uint16_t *purse_slot(struct money *purse, enum coin_kind kind);
uint16_t purse_get(const struct money *purse, enum coin_kind kind);
void scale_character_money(struct money *purse, double factor);
void debit_money_and_make_change(struct money *purse, int32_t gold_cost);
int32_t coins_gold_value(const struct money *purse, const int32_t pool[COIN_KIND_COUNT], bool use_pool);
void split_coins_to_platinum_and_gold(struct money *purse, int32_t pool[COIN_KIND_COUNT], uint16_t gold_amount, bool use_pool);
void credit_platinum_and_pool_excess(struct character *member, int32_t pool[COIN_KIND_COUNT], uint16_t amount);
void transfer_currency_between_characters(struct character **destination, struct character **source, uint16_t amount, enum coin_kind kind);
void drop_character_currency(struct game_state *game, struct character *member, int32_t pool[COIN_KIND_COUNT], uint16_t amount, enum coin_kind kind);
void transfer_pooled_currency_to_character(struct character *member, int32_t pool[COIN_KIND_COUNT], uint16_t amount, enum coin_kind kind);
enum coin_kind parse_coin_type_label(const char *input, char *output, size_t output_size, enum coin_kind previous_kind);
void trade_character_coins(struct game_state *game);
void drop_character_coins(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
void take_selected_pooled_currency(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
void select_shop_item(struct item *items, struct item **selected, uint16_t *selected_cost, uint8_t *result_key);
void run_shop_purchase_loop(struct game_state *game, struct item *shop_items, int32_t pool[COIN_KIND_COUNT]);
void run_shop_menu(struct game_state *game, struct item *shop_items, int32_t pool[COIN_KIND_COUNT]);
void trade_character_item(struct game_state *game, struct item *item);
void sell_character_item(struct game_state *game, struct item *item, int32_t pool[COIN_KIND_COUNT]);
uint8_t confirm_temple_cure(struct character *member, const char *status_message);
uint8_t pay_for_temple_cure(struct game_state *game, int32_t pool[COIN_KIND_COUNT], const char *service_name, uint16_t cost_gold);
void offer_wound_treatment(struct game_state *game, int32_t pool[COIN_KIND_COUNT], int tier);
void temple_cure_blindness(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
void temple_cure_disease(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
void temple_neutralize_poison(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
void temple_raise_dead(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
void temple_remove_curse(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
void temple_stone_to_flesh(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
void run_temple_service_picker(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
void run_temple_menu(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
uint8_t roll_treasure_band(void);
uint32_t collect_post_combat_treasure(struct game_state *game, int32_t pool[COIN_KIND_COUNT], struct item **loot_list);
void run_treasure_take_menu(struct game_state *game, int32_t pool[COIN_KIND_COUNT], bool *has_money, bool *has_items);
void run_treasure_menu(struct game_state *game, int32_t pool[COIN_KIND_COUNT]);
void run_treasure_or_show_end_text(struct game_state *game, int32_t pool[COIN_KIND_COUNT], struct item **loot_list);
void appraise_gems_and_jewelry(struct game_state *game, int32_t pool[COIN_KIND_COUNT], bool *had_valuables);
#endif
