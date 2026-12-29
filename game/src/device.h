#ifndef POOLRAD_DEVICE_H
#define POOLRAD_DEVICE_H

#include <stdbool.h>
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

#include "poolrad/platform.h"

/* Do not include both platform/outside.h and display/outside.h together;
 * keep device.h free of colliding area declarations. */
#include "poolrad/model/character.h"
#include "poolrad/model/combatant.h"
#include "poolrad/model/effect.h"
#include "poolrad/model/encounter.h"
#include "poolrad/model/game_state.h"
#include "poolrad/model/grid.h"
#include "poolrad/model/item.h"
#include "poolrad/model/map.h"
#include "poolrad/model/party.h"

/* Shared opaque handles matching platform/outside.h. */
struct binary_file { void *handle; };
struct text_file { void *handle; };
struct bitmap_object {
    void *data;
    uint16_t width;
    uint16_t height;
    uint8_t flags;
    uint8_t mode;
};
struct video_regs {
    uint8_t al, ah, bl, bh;
    uint16_t cx;
    uint8_t dl, dh;
};
typedef void (*interrupt_handler)(void);
struct codeword_entry {
    char answer[16];
    uint8_t page_digit_1;
    uint8_t page_digit_2;
    uint8_t line_digit_1;
    uint8_t line_digit_2;
    char word_label[16];
};

/* Display structs matching display/display.h and display/outside.h. */
enum display_layout {
    LAYOUT_TWO_BYTE_UNITS = 0,
    LAYOUT_FOUR_BYTE_GROUPS = 1,
    LAYOUT_FOUR_SEPARATE_BYTES = 2
};
enum { DIRTY_ROW_COUNT = 25, BITMAP_HEADER_BYTES = 17, PALETTE_MAP_SIZE = 16 };
struct bitmap {
    uint16_t height;
    uint16_t width_units;
    uint8_t frame_count;
    uint16_t frame_bytes;
    int16_t anchor_x;
    int16_t anchor_y;
    uint8_t header[BITMAP_HEADER_BYTES];
    uint8_t *pixels;
    uint8_t *mask;
};
struct menu_node {
    char text[41];
    uint8_t flags;
    struct menu_node *next;
};
struct picture_pair {
    struct bitmap *primary;
    struct bitmap *secondary;
};
struct palette_command {
    uint8_t mode;
    uint8_t count;
    uint8_t value;
    uint8_t index;
};
struct map_overlay_entry {
    int16_t x;
    int16_t y;
    uint8_t tile_id;
};

/* External globals & cross-area entry points used by the device layer. */
extern enum display_layout display_layout_mode;
extern uint8_t active_ega_page;
extern uint8_t current_video_mode;
extern uint8_t screen_clear_mode;
extern uint8_t sound_mode;
extern uint16_t startup_sound_command;
extern uint8_t text_cursor_x;
extern uint8_t text_cursor_y;
extern uint8_t *font_bitmap_buffer;
extern char cached_picture_name[9];

extern void initialize_startup_config(void);
extern void enter_main_program(void);
extern void clear_video_screen(void);
extern void delay_by_calibration(void);
extern void dispatch_sound_command(uint16_t command);
extern void load_numbered_dax_block(const char *base_path, const char *extension, uint8_t block_id,
                                    uint16_t *output_size, uint8_t **output_buffer);
extern void fill_ega_cell_rect(int8_t left, int8_t top, int8_t right, int8_t bottom, uint8_t page, uint8_t color);
extern void set_ega_draw_page(uint8_t page);
extern void load_font(void);
extern void clear_status_row(void);
extern void print_text_at(uint8_t col, uint8_t row, uint8_t color, const char *text);
extern void render_repeated_glyph(uint8_t x, uint8_t y, uint8_t color, uint8_t repeats, uint8_t ch, uint8_t transform);
extern void show_status_prompt_and_clear(uint8_t color, const char *message);
extern void prompt_on_status_line(uint8_t color, const char *prompt);
extern void draw_frame_with_caption(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom,
                                    uint8_t corner_style, uint8_t caption_color, const char *caption);
extern void create_bitmap(struct bitmap **slot, uint16_t height, uint16_t width_units, uint8_t frame_count, uint8_t flags);
extern void release_bitmap(struct bitmap **slot);
extern void load_bitmap_from_archive(struct bitmap **slot, uint8_t match_color, uint8_t create_flags, uint8_t archive_id, const char *entry_name);
extern void blit_bitmap_to_screen(const struct bitmap *bmp, int16_t col, int16_t row_group);
extern void update_palette_register(uint8_t color_index, uint8_t target_value);
extern void load_symbol_set(uint8_t slot, uint8_t disk_id);
extern void load_picture_pair(const char *name, uint8_t slot, uint8_t base_id);
extern void store_view_parameters(uint8_t sky, uint8_t horizon_top, uint8_t horizon_bottom, uint8_t ground);
extern uint8_t run_key_menu(const char *prompt, const char *options, uint8_t other_color,
                            uint8_t selected_color, uint8_t prompt_color, uint8_t allow_enter,
                            uint8_t extended_flag, uint8_t anim_flag, bool *out_extended);
extern void edit_bottom_row_text(char *out, size_t out_size, const char *prompt, uint8_t color, uint8_t max_len);
extern void dispatch_main_party_menu(struct game_state *game);
extern void install_spell_handlers(void);
extern void install_effect_handlers(void);
extern void console_write_line(const char *message);
extern bool font_bitmap_loaded(void);
extern void platform_exit_program(int exit_code);
extern void read_key_with_hotkeys(void);
extern void runtime_randomize(void);
extern uint8_t read_key(void);

enum {
    DEV_SCREEN_WIDTH = 320,
    DEV_SCREEN_HEIGHT = 200,
    DEV_ROW_BYTES_EGA = 40,
    DEV_PLANE_COUNT = 4,
    DEV_PAGE_COUNT = 2,
    DEV_PLANE_BYTES = 8000,
    DEV_PALETTE_SIZE = 16,
    DEV_KEY_QUEUE_SIZE = 64,
    DEV_PATH_MAX = 512,
    DEV_ARG_MAX = 256,
    DEV_AUDIO_RATE = 48000,
    DEV_AUDIO_CHUNK = 256,
    DEV_PIT_CLOCK_HZ = 1193182,
    DEV_DEFAULT_PIT_DIVISOR = 65535
};

enum dev_video_mode {
    DEV_MODE_CGA = 4,
    DEV_MODE_TANDY = 9,
    DEV_MODE_EGA = 13
};

struct dev_key_event {
    uint8_t byte;
};

struct dev_audio_state {
    uint16_t pit_channel2_divisor;
    uint8_t pit_channel2_latch;
    bool pit_channel2_expect_high;
    uint8_t speaker_port;
    uint32_t speaker_phase;

    uint8_t psg_latch_reg;
    uint16_t psg_tone[3];
    uint8_t psg_noise;
    uint8_t psg_atten[4];
    uint32_t psg_phase[4];
    uint16_t psg_lfsr;

    uint8_t pit_channel0_latch;
    bool pit_channel0_expect_high;
    uint16_t pit_channel0_divisor;
    uint32_t timer_accum_us;
};

struct dev_pointer_state {
    int32_t x;
    int32_t y;
    uint32_t buttons;
    bool active;
};

struct dev_options {
    char game_dir[DEV_PATH_MAX];
    char save_dir[DEV_PATH_MAX];
    char dump_path[DEV_PATH_MAX];
    char milestone_dir[DEV_PATH_MAX];
    uint32_t max_ticks;
    bool headless;
    bool stop_at_max_ticks;
    bool skip_title;
    char arg1[DEV_ARG_MAX];
};

struct dev_state {
    const pr_plat *plat;
    struct dev_options opts;

    /* Video state: two EGA pages of four bitplanes, plus CGA and Tandy banks. */
    uint8_t ega_planes[DEV_PAGE_COUNT][DEV_PLANE_COUNT][DEV_PLANE_BYTES];
    uint8_t cga_banks[2][DEV_PLANE_BYTES];
    uint8_t tandy_banks[4][DEV_PLANE_BYTES];
    uint8_t ega_palette[DEV_PALETTE_SIZE];
    uint8_t display_page;
    uint8_t draw_page;
    uint8_t ega_write_mode;
    bool frame_dirty;
    uint8_t indexed_frame[DEV_SCREEN_WIDTH * DEV_SCREEN_HEIGHT];
    pr_rgb rgb_palette[DEV_PALETTE_SIZE];
    uint32_t presented_frames;

    /* Input state. */
    uint8_t key_queue[DEV_KEY_QUEUE_SIZE];
    uint32_t key_head;
    uint32_t key_tail;
    uint32_t key_count;
    struct dev_pointer_state pointer;
    bool quit_requested;

    /* Time and interrupt state. */
    uint32_t start_ms;
    uint32_t virtual_ticks;
    uint32_t last_pump_ms;
    interrupt_handler irq_vectors[256];
    bool in_timer_irq;

    /* Audio / PIT / PSG state. */
    struct dev_audio_state audio;

    /* PRNG and heap accounting. */
    uint32_t rng_state;
    uint32_t heap_size_bytes;
    uint32_t heap_used_bytes;

    /* File I/O state. */
    uint16_t io_error;
    bool tables_loaded;

    /* Milestone tracking. */
    bool dumped_title;
    bool dumped_credits;
    bool dumped_menu;
    bool reached_stop;
    int exit_code;
};

extern struct dev_state g_dev;

/* Device lifecycle */
bool dev_init(const pr_plat *plat, const struct dev_options *opts);
void dev_shutdown(void);
void dev_log(unsigned level, const char *message);
FILE *dev_open_output(const char *path);

/* Video */
void dev_video_reset(void);
void dev_video_compose(void);
void dev_video_present(void);
int dev_write_ppm(const char *path);
int dev_write_png(const char *path);
void dev_on_milestone(const char *name);

/* Input & Time */
void dev_enqueue_key(uint8_t byte);
void dev_enqueue_pr_event(const pr_event *ev);
void dev_pump_events(void);
void dev_advance_ms(uint32_t delta_ms);
void dev_tick_check_limit(void);

/* Sound */
void dev_audio_reset(void);
uint8_t dev_port_read(uint16_t port);
void dev_port_write(uint16_t port, uint8_t value);
void dev_audio_render_for_ms(uint32_t elapsed_ms);

/* Files & Tables */
bool dev_resolve_case_insensitive_path(const char *dir, const char *dos_path,
                                       char *out, size_t out_size);
int dev_load_tables_from_start_exe(const char *start_exe_path);

#endif /* POOLRAD_DEVICE_H */
