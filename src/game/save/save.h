#ifndef POOLRAD_UNIFIED_SAVE_H
#define POOLRAD_UNIFIED_SAVE_H
#include "../common/types.h"
void read_roster_names_and_mark_party(struct menu_node **head);
void write_roster_text_file(struct menu_node *head);
void check_save_directory(void);
void write_character_files(struct character *member, const char *file_base);
void load_character_items_and_effects(const char *name, struct character *member, bool from_save_dir, bool use_save_ext);
void restore_selected_saved_game(void);
void save_game_to_selected_slot(void);
#endif
