#ifndef POOLRAD_UNIFIED_PLATFORM_H
#define POOLRAD_UNIFIED_PLATFORM_H
#include "../common/types.h"
void update_speaker_channels(void);
void update_psg_channels(void);
void tick_sound_channel(struct sound_channel *channel, bool use_psg);
void decode_channel_stream(struct sound_channel *channel, bool use_psg);
void load_sound_streams(bool use_psg, uint16_t song_index);
bool open_data_file(const char *path, const char *prompt, bool suppress_prompt, struct binary_file *file);
bool probe_file_exists(const char *path);
void expand_packed_block(uint16_t packed_size, uint8_t *output, const uint8_t *packed);
bool open_archive_pair(const char *base_path, const char *extension, uint16_t *header_size, struct binary_file *data_file, struct binary_file *dir_file);
void close_archive_pair(struct binary_file *data_file, struct binary_file *dir_file);
void load_numbered_dax_block(const char *base_path, const char *extension, uint8_t block_id, uint16_t *output_size, uint8_t **output_buffer);
void save_and_set_resource_file(uint8_t file_number);
void restore_resource_file(void);
uint8_t read_key_with_hotkeys(void);
void return_without_key_poll(void);
void consume_pending_key(void);
void wait_for_key_or_timeout(uint16_t seconds);
uint32_t read_dos_clock_hundredths(void);
void delay_by_calibration(void);
uint32_t read_driver_time_of_day(void);
void wait_driver_clock_interval(uint16_t hundredths);
void enter_main_program(void);
int heap_error_hook(uint16_t requested_size);
void install_heap_error_hook(void);
void free_aligned_block(void **ptr, uint16_t size);
void allocate_aligned_block(void **ptr, uint16_t size);
void restore_sound_and_video_then_quit(void);
void dispatch_sound_command(uint16_t command);
void save_sound_mode_and_silence(void);
void set_sound_active_state(uint16_t active_state);
void install_sound_timer(void);
void restore_sound_timer_and_silence(void);
void sound_timer_interrupt_handler(void);
void set_sound_gate(uint8_t enabled);
void initialize_startup_config(void);
void check_required_overlay_file(void);
void initialize_startup_windows_and_assets(void);
void gate_title_screen_palette(void);
void prompt_startup_code_word(void);
void set_video_mode(uint8_t mode);
void restore_video_mode(void);
void select_video_page(uint8_t page);
void clear_video_screen(void);
void write_character_run(uint8_t column, uint8_t row, uint8_t attr, uint8_t count, uint8_t ch);
void write_message_across_columns(uint8_t column, uint8_t row, uint8_t attr, const char *message);
#endif
