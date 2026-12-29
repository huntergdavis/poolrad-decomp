#ifndef POOLRAD_UNIFIED_SHARED_H
#define POOLRAD_UNIFIED_SHARED_H
#include "../common/types.h"
void ecl_print_return(struct encounter *encounter);
uint16_t ecl_operand_word(uint8_t low, uint8_t high);
uint8_t ecl_remap_text_code(uint8_t code);
uint8_t ecl_classify_address_window(uint16_t address);
void ecl_compare_strings(struct script_comparison *comparison, const char *first, size_t first_len, const char *second, size_t second_len);
void ecl_compare_words(struct script_comparison *comparison, uint16_t first, uint16_t second);
bool apply_protection_saving_modifier(struct saving_throw_state *roll, const struct character *target, bool against_evil);
bool apply_resist_cold_damage_modifier(struct game_state *game, struct saving_throw_state *roll);
void adjust_saving_and_check_rolls(struct saving_throw_state *roll, int8_t delta);
void run_gameplay_loop(struct game_state *game);
bool is_item_table_byte_in_range(const struct item *item);
uint8_t roll_dice(uint8_t count, uint8_t sides, uint32_t *random_seed);
struct menu_node *get_menu_node_by_index(struct menu_node *head, uint16_t index);
void release_menu_list_nodes(struct menu_node **head);
bool decode_character_record(const uint8_t *data, size_t size, struct character *out);
bool encode_character_record(const struct character *in, uint8_t *data, size_t size);
bool decode_item_record(const uint8_t *data, size_t size, struct item *out);
bool encode_item_record(const struct item *in, uint8_t *data, size_t size);
bool decode_effect_record(const uint8_t *data, size_t size, struct effect *out);
bool encode_effect_record(const struct effect *in, uint8_t *data, size_t size);
#endif
