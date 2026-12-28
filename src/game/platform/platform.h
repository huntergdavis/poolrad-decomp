#ifndef POOLRAD_PLATFORM_H
#define POOLRAD_PLATFORM_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "outside.h"

/* Number of channels in each sound driver bank. */
#define SOUND_CHANNELS_PER_BANK 4

/* Number of general-purpose fields in a sound channel record. */
#define SOUND_CHANNEL_EXTRA_WORDS 5

/* State of one channel driven by the timer-interrupt sound engine. */
struct sound_channel {
    uint16_t ticks;
    uint16_t stream_pos;
    uint16_t pitch_base;
    uint16_t pitch_step;
    uint16_t output_pitch;
    uint16_t volume;
    uint16_t volume_step;
    uint16_t tick_multiplier;
    uint16_t unknown_10;            /* meaning not known yet */
    uint16_t index_bias;
    uint16_t second_ticks;
    uint16_t envelope_table;
    uint16_t envelope_pos;
    uint16_t envelope_countdown;
    uint16_t mod_table;
    uint16_t mod_pos;
    uint16_t mod_step;
    uint16_t mod_depth;
    uint16_t mod_limit;
    uint16_t extra[SOUND_CHANNEL_EXTRA_WORDS]; /* meaning not known yet */
};

/* Runtime state shared by channels.c and sound.c. */
struct sound_driver_state {
    uint8_t chain_divider;
    bool busy;
    uint8_t channels_left;
    uint16_t watchdog_countdown;
    uint16_t active_song;
    uint8_t channel_enabled[SOUND_CHANNELS_PER_BANK];
    uint8_t gate_enabled;
    uint16_t return_stream_pos;
    uint16_t speaker_selected_index;
    struct sound_channel speaker_channels[SOUND_CHANNELS_PER_BANK];
    struct sound_channel psg_channels[SOUND_CHANNELS_PER_BANK];
    interrupt_handler saved_timer_vector;
};

/* Global sound driver state instance. */
extern struct sound_driver_state sound_driver;

/* --- channels.c --- */

/* Advance all PC speaker channels and update the speaker timer and gate bits. */
void update_speaker_channels(void);

/* Advance all PSG channels and write their frequency and attenuation registers, or mute them. */
void update_psg_channels(void);

/* Tick one channel's pitch/volume slides, modulation, stream decoder, and envelope table. */
void tick_sound_channel(struct sound_channel *channel, bool use_psg);

/* Decode stream commands and note entries for one channel and store its next stream position. */
void decode_channel_stream(struct sound_channel *channel, bool use_psg);

/* Load up to four channel stream records for the given song from either the speaker or PSG table. */
void load_sound_streams(bool use_psg, uint16_t song_index);

/* --- sound.c --- */

/* Dispatch a sound command (silence, enable gate, stop streams, or start a song index). */
void dispatch_sound_command(uint16_t command);

/* Save the current sound mode and silence the driver when sound is enabled. */
void save_sound_mode_and_silence(void);

/* Change the driver active state, installing or restoring the timer interrupt as needed. */
void set_sound_active_state(uint16_t active_state);

/* Save the current timer interrupt vector, install the sound handler, and speed up the timer. */
void install_sound_timer(void);

/* Restore the original timer interrupt vector, reset the timer rate, and silence speaker and PSG. */
void restore_sound_timer_and_silence(void);

/* Run on each timer tick to handle the watchdog, update sound channels, and chain the old timer. */
void sound_timer_interrupt_handler(void);

/* Set the driver output gate byte (zero mutes output without stopping streams). */
void set_sound_gate(uint8_t enabled);

/* --- files.c --- */

/* Probe a data file by path, optionally prompting the user to insert a disk until found, and open it. */
bool open_data_file(const char *path, const char *prompt, bool suppress_prompt,
                    struct binary_file *file);

/* Check whether a file exists by attempting to open and close it. */
bool probe_file_exists(const char *path);

/* Expand literal and repeat runs from a packed archive block into the output buffer. */
void expand_packed_block(uint16_t packed_size, uint8_t *output, const uint8_t *packed);

/* Open an archive file twice (data and directory handles), read its header word, and seek past it. */
bool open_archive_pair(const char *base_path, const char *extension,
                       uint16_t *header_size, struct binary_file *data_file,
                       struct binary_file *dir_file);

/* Close an archive's data handle and directory handle, checking I/O status after each close. */
void close_archive_pair(struct binary_file *data_file, struct binary_file *dir_file);

/* Find and decompress a numbered block from an archive into a newly allocated buffer. */
void load_numbered_dax_block(const char *base_path, const char *extension, uint8_t block_id,
                             uint16_t *output_size, uint8_t **output_buffer);

/* Save the active resource file selector and switch to a new selector value. */
void save_and_set_resource_file(uint8_t file_number);

/* Restore the previously saved resource file selector. */
void restore_resource_file(void);

/* --- input.c --- */

/* Read a key, handling sound toggle and debug hotkeys, then drain extra queued keys. */
uint8_t read_key_with_hotkeys(void);

/* No-op stub retained where callers used to poll the keyboard. */
void return_without_key_poll(void);

/* If a key is waiting in the keyboard buffer, read and discard it through hotkey handling. */
void consume_pending_key(void);

/* Poll until the given number of seconds elapses or a key becomes available. */
void wait_for_key_or_timeout(uint16_t seconds);

/* Read the DOS time of day as hundredths of a second since midnight. */
uint32_t read_dos_clock_hundredths(void);

/* Pause for 225 times the delay calibration byte in milliseconds. */
void delay_by_calibration(void);

/* Read the sound driver's time of day as hundredths of a second since midnight. */
uint32_t read_driver_time_of_day(void);

/* Busy-wait until the driver time of day advances by the given number of hundredths of a second. */
void wait_driver_clock_interval(uint16_t hundredths);

/* --- runtime.c --- */

/* Program entry point: initialize display/assets, check startup prompt, run menus/game, and exit. */
void enter_main_program(void);

/* Handle a heap allocation failure, optionally prompting to save the game before quitting. */
int heap_error_hook(uint16_t requested_size);

/* Install the heap error hook callback. */
void install_heap_error_hook(void);

/* Free a runtime heap block whose size is rounded up to a multiple of eight bytes. */
void free_aligned_block(void **ptr, uint16_t size);

/* Allocate a runtime heap block whose size is rounded up to a multiple of eight bytes. */
void allocate_aligned_block(void **ptr, uint16_t size);

/* Restore sound and video modes and terminate the program with exit code zero. */
void restore_sound_and_video_then_quit(void);

/* --- startup.c --- */

/* Check startup files, load configuration, select video/sound modes, and verify available memory. */
void initialize_startup_config(void);

/* Repeatedly check for the required overlay file, prompting for a keypress between retries. */
void check_required_overlay_file(void);

/* Allocate startup buffers, build display row tables, initialize bitmaps, and load initial data. */
void initialize_startup_windows_and_assets(void);

/* Display the title screen bitmap and optionally animate its palette while waiting for a key. */
void gate_title_screen_palette(void);

/* Draw the startup code-word challenge box and read the player's answer. */
void prompt_startup_code_word(void);

/* --- video.c --- */

/* Remember the current video mode and switch BIOS video output to the requested mode. */
void set_video_mode(uint8_t mode);

/* Restore the previously saved video mode. */
void restore_video_mode(void);

/* Select the active BIOS video page and update the cached video page base. */
void select_video_page(uint8_t page);

/* Clear video screen memory using the method selected by the current screen clear mode. */
void clear_video_screen(void);

/* Write a repeated character run with attribute at column/row across the selected video pages. */
void write_character_run(uint8_t column, uint8_t row, uint8_t attr, uint8_t count, uint8_t ch);

/* Write a string one character per column starting at column/row with the given attribute. */
void write_message_across_columns(uint8_t column, uint8_t row, uint8_t attr, const char *message);

#endif /* POOLRAD_PLATFORM_H */
