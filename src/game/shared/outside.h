#ifndef POOLRAD_SHARED_OUTSIDE_H
#define POOLRAD_SHARED_OUTSIDE_H

#include <stdbool.h>
#include <stdint.h>

struct character;
struct game_state;

/* --- External state owned by other areas --- */

/* Print-return tracking bytes updated by ecl_print_return (meanings not fully known yet). */
extern uint8_t ecl_print_pending_flag;
extern uint8_t ecl_print_return_flag;
extern uint8_t ecl_print_return_count;

/* Gameplay loop runtime flags and latches (meanings not fully known yet). */
extern uint8_t ecl_repeat_cycle_flag;
extern uint8_t gameplay_flag_a;
extern uint8_t gameplay_flag_b;
extern uint8_t initial_redraw_pending;
extern uint8_t gameplay_flag_c;
extern uint8_t gameplay_flag_d;
extern struct character *gameplay_active_member_copy;
extern uint8_t skip_initial_ecl_load;
extern uint8_t exit_gameplay_loop;
extern uint8_t current_map_id;
extern uint8_t saved_search_bit;
extern uint8_t script_picture_request;
extern uint8_t post_step_flag;
extern uint16_t step_sound_command;

/* Indexed table read by is_item_table_byte_in_range (meaning not known yet). */
extern const uint8_t item_extra_table[];

/* --- External routines from other areas --- */

/* Load the numbered ECL script block payload into the script buffer. */
void load_ecl_block_payload_into_script_buffer(uint8_t block_id);

/* Initialize the ECL script state before running entries. */
void initialize_ecl_script_state(void);

/* Run the ECL script interpreter starting at the given entry point. */
void run_ecl_interpreter_loop(uint16_t entry_point);

/* Repeat the ECL entry cycle until the repeat flag clears. */
void run_ecl_entry_cycle_until_repeat_flag_clears(void);

/* Run the camp script entry and any conditional follow-up. */
void run_camp_script_entry_and_conditional_followup(struct game_state *game);

/* Redraw the screen appropriate for the current game mode. */
void redraw_screen_for_game_mode(void);

/* Refresh the active exploration view (3D or overland map). */
void refresh_selected_exploration_view(void);

/* Read and dispatch exploration input keys and return the last key read. */
uint8_t dispatch_exploration_map_keys(struct game_state *game);

/* Attempt movement or handle an obstacle on the current map. */
void dispatch_map_move_and_obstacle(struct game_state *game);

/* Dispatch a sound or device command. */
void dispatch_device_command(uint16_t command);

/* Free a runtime heap block whose size is rounded up to a multiple of eight bytes. */
void free_aligned_block(void **ptr, uint16_t size);

#endif /* POOLRAD_SHARED_OUTSIDE_H */
