#ifndef POOLRAD_SAVE_H
#define POOLRAD_SAVE_H

#include <stdbool.h>

#include "outside.h"

/* Read the roster text file into a linked list and mark characters currently in the party. */
void read_roster_names_and_mark_party(struct roster_entry **head);

/* Write all non-party roster entry names to the roster text file. */
void write_roster_text_file(struct roster_entry *head);

/* Verify the save directory is accessible, prompting until access succeeds or is denied. */
void check_save_directory(void);

/* Write a character record and its optional item and effect sidecar files. */
void write_character_files(struct character *member, const char *file_base);

/* Load a character record and its optional item and effect linked lists from disk. */
void load_character_items_and_effects(const char *name, struct character *member,
                                      bool from_save_dir, bool use_save_ext);

/* Prompt for a saved game slot and restore world state, party members, and display assets. */
void restore_selected_saved_game(void);

/* Prompt for a save slot and write world state, party roster, and character files. */
void save_game_to_selected_slot(void);

#endif /* POOLRAD_SAVE_H */
