#ifndef POOLRAD_PLATFORM_OUTSIDE_H
#define POOLRAD_PLATFORM_OUTSIDE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Opaque handle for an untyped binary file (Pascal FileRec). */
struct binary_file {
    void *handle;
};

/* Opaque handle for a text file (Pascal TextRec). */
struct text_file {
    void *handle;
};

/* Opaque bitmap object handle used by the display layer. */
struct bitmap_object {
    void *data;
    uint16_t width;
    uint16_t height;
    uint8_t flags;
    uint8_t mode;
};

/* Opaque video register packet passed to BIOS video calls. */
struct video_regs {
    uint8_t al;
    uint8_t ah;
    uint8_t bl;
    uint8_t bh;
    uint16_t cx;
    uint8_t dl;
    uint8_t dh;
};

/* Saved interrupt handler vector (opaque host handle). */
typedef void (*interrupt_handler)(void);

/* One entry in the startup code-word challenge table. */
struct codeword_entry {
    char answer[16];
    uint8_t page_digit_1;
    uint8_t page_digit_2;
    uint8_t line_digit_1;
    uint8_t line_digit_2;   /* 255 means only a single line digit is shown. */
    char word_label[16];
};

/* --- Shared data owned outside the platform area --- */


extern struct video_regs bios_video_regs;
extern uint8_t previous_video_mode;
extern uint8_t current_video_mode;
extern uint8_t screen_clear_mode;
extern uint8_t active_video_page;
extern uint8_t secondary_video_page;
extern uint16_t video_page_base;
extern const uint8_t cga_attribute_map[256];

extern uint8_t sound_mode;
extern uint8_t saved_sound_mode;
extern uint16_t sound_active_state;
extern uint16_t startup_sound_command;

extern uint8_t resource_file_number;
extern uint8_t saved_resource_file_number;
extern uint8_t disk_prompt_mode;
extern char active_drive_letter;
extern const char disk_prompt_table[][30];
extern char archive_base_path[256];
extern char saved_archive_base_path[41];
extern char save_directory_path[256];
extern void *archive_decode_buffer;
extern uint16_t last_io_error;

extern uint8_t delay_calibration;
extern uint8_t debug_hotkey_flag;
extern uint8_t glyph_delay_enabled;
extern uint8_t music_enabled;
extern uint8_t picture_enabled;
extern uint8_t fast_mode_flag;
extern uint8_t game_mode_flag;
extern uint8_t allow_heap_save_flag;
extern uint8_t save_succeeded_flag;
extern uint8_t title_gate_enabled;
extern uint8_t startup_config_choice;
extern uint8_t startup_check_status;
extern uint16_t startup_hardware_error;
extern uint16_t startup_heap_limit_a;
extern uint16_t startup_heap_limit_b;
extern uint16_t startup_backup_heap_a;
extern uint16_t startup_backup_heap_b;
extern uint16_t startup_loop_index;
extern uint8_t startup_data_loaded;
extern uint8_t startup_data_header[2064];
extern uint16_t startup_data_bytes_read;
extern struct binary_file startup_data_file;
extern struct binary_file startup_check_file;
extern struct text_file startup_config_file;
extern char startup_message_buffer[256];
extern uint8_t startup_flag_byte;
extern uint8_t script_box_cleared;
extern uint8_t has_script_picture_request;
extern uint8_t message_area_cleared;
extern uint16_t game_clock_seed;
extern uint8_t default_party_x;
extern uint8_t default_party_y;
extern uint8_t default_party_facing;
extern uint8_t bash_menu_flags[3];
extern uint16_t loaded_wall_pairs[4][2];
extern uint16_t loaded_area_slots[3][2];
extern void *window_buffer_0;
extern void *window_buffer_1;
extern void *window_buffer_2;
extern void *script_buffer;
extern void *startup_scratch_0;
extern void *startup_scratch_1;
extern void *startup_scratch_2;
extern struct bitmap_object startup_bitmap_0;
extern struct bitmap_object startup_bitmap_1;
extern struct bitmap_object startup_bitmap_2;
extern struct bitmap_object startup_picture_pair_a;
extern struct bitmap_object startup_picture_pair_b;
extern uint8_t startup_table_a[168];
extern uint8_t startup_table_b[336];
extern uint8_t startup_table_c[336];
extern uint8_t startup_table_d[336];
extern uint16_t cga_row_bases[200];
extern uint16_t ega_row_offsets[200];
extern uint16_t tandy_row_bases[200];
extern uint8_t startup_zero_a[20];
extern uint8_t startup_zero_b[8];
extern uint8_t startup_zero_c[208];
extern uint8_t startup_zero_d[66];
extern uint8_t startup_zero_e[5];
extern uint16_t startup_word_a;
extern uint16_t startup_word_b;
extern uint16_t startup_word_c;
extern uint16_t startup_word_d;
extern uint16_t startup_word_e;
extern uint16_t startup_word_f;
extern uint16_t startup_word_g;
extern uint16_t startup_word_h;
extern uint16_t startup_word_i;
extern uint16_t startup_word_j;
extern uint16_t startup_word_k;
extern uint16_t startup_word_l;
extern uint16_t startup_word_m;
extern uint16_t startup_word_n;
extern uint8_t startup_byte_a;
extern uint8_t startup_byte_b;
extern uint8_t startup_byte_c;
extern uint8_t startup_byte_d;
extern uint8_t startup_byte_e;
extern uint8_t startup_byte_f;
extern uint8_t startup_byte_g;
extern uint8_t startup_byte_h;
extern uint8_t startup_byte_i;
extern uint8_t startup_byte_j;
extern uint8_t startup_byte_k;
extern uint8_t startup_byte_l;
extern uint8_t startup_byte_m;
extern uint8_t startup_byte_n;
extern uint8_t startup_byte_o;
extern uint8_t startup_byte_p;
extern void *party_active_member;
extern void *party_head_member;
extern int (*installed_heap_error_hook)(uint16_t size);
extern const struct codeword_entry codeword_table[];

/* Sound driver data owned outside channels.c/sound.c. */
extern const uint16_t sound_note_dividers[12];
extern const uint16_t speaker_song_streams[][4];
extern const uint16_t psg_song_streams[][4];
extern const uint8_t sound_stream_data[];

/* --- Low-level hardware / DOS / BIOS / runtime helpers --- */

uint8_t port_read_u8(uint16_t port);
void port_write_u8(uint16_t port, uint8_t value);
void bios_video_call(struct video_regs *regs);
void dos_get_time(uint16_t *hour, uint16_t *minute, uint16_t *second, uint16_t *hundredths);
interrupt_handler dos_get_interrupt_vector(uint8_t irq);
void dos_set_interrupt_vector(uint8_t irq, interrupt_handler handler);
void dos_chain_interrupt(interrupt_handler previous);
void dos_clear_screen_and_print_exit(const char *message, size_t len, uint8_t exit_code);
void platform_exit_program(int exit_code);

void *runtime_alloc_raw(uint16_t size);
void runtime_free_raw(void *ptr, uint16_t size);
uint32_t runtime_available_memory(void);
uint32_t runtime_heap_size(void);
void runtime_set_heap_size(uint32_t size);
void runtime_enable_file_sharing(void);
void runtime_randomize(void);
uint16_t random_below_word(uint16_t limit);
void runtime_command_arg(int index, char *out, size_t out_size);
void crt_delay_ms(uint16_t milliseconds);
bool crt_key_pressed(void);
uint8_t crt_read_key(void);

/* --- File I/O helpers (Pascal runtime equivalents) --- */

void file_assign(struct binary_file *file, const char *path);
bool file_reset(struct binary_file *file, uint16_t record_size);
void file_close(struct binary_file *file);
bool file_seek(struct binary_file *file, uint32_t position);
uint32_t file_pos(struct binary_file *file);
bool file_block_read(struct binary_file *file, void *buffer, uint16_t count, uint16_t *bytes_read);
uint16_t file_io_result(void);
void file_io_check(void);

void text_assign(struct text_file *file, const char *path);
void text_reset(struct text_file *file);
void text_close(struct text_file *file);
char text_read_char(struct text_file *file);
void text_read_line(struct text_file *file, char *out, size_t out_size);
void text_skip_line(struct text_file *file);
void text_write_line(const char *message);

/* --- Outside game routines called by platform --- */

void clear_video_plane(uint16_t plane_index, uint16_t byte_count, uint8_t fill_value);
void fill_ega_rectangle_on_page(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom,
                                uint8_t page, uint8_t color);
void set_ega_draw_page_base(uint8_t page);
void load_ega_font_block(void);
void clear_status_row_with_spaces(void);
void print_pascal_string_at(uint8_t col, uint8_t row, uint8_t attr, const char *text);
void show_status_prompt_wait_and_clear(uint8_t attr, const char *message);
void prompt_on_status_line_for_key(uint8_t attr, const char *prompt);
void draw_frame_with_optional_centered_caption(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom,
                                               uint8_t bg_attr, uint8_t fg_attr, const char *caption);
void render_repeated_glyph(uint8_t col, uint8_t row, uint8_t attr, uint8_t count,
                           uint8_t glyph, uint8_t mode);
void edit_bottom_row_text(char *out, size_t out_size, const char *prompt, uint8_t color, uint8_t max_len);
void construct_bitmap_object(uint16_t height, uint16_t width, uint8_t a, uint8_t b,
                             struct bitmap_object *out);
void load_bitmap_object_from_archive(const char *name, uint8_t slot, uint8_t a, uint8_t b,
                                     struct bitmap_object *out);
void release_bitmap_object(struct bitmap_object *obj);
void blit_bitmap_to_video(uint16_t x, uint16_t y, struct bitmap_object *obj);
void stage_and_dispatch_palette_register(uint8_t index, uint8_t color);
void load_8x8_symbol_set(uint8_t slot, uint8_t index);
void load_picture_pair_into_slot(const char *name, uint8_t slot, uint8_t kind);
void draw_title_credits(void);
void draw_title_animation_step(uint8_t step);
void install_spell_procedure_pointers(void);
void install_effect_dispatch_pointers(void);
void store_four_view_parameters(uint8_t a, uint8_t b, uint8_t c, uint8_t d);
void dispatch_main_party_menu(void);
void run_gameplay_loop(void);
void save_game_to_selected_slot(void);

#endif /* POOLRAD_PLATFORM_OUTSIDE_H */
