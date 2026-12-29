#include "device.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    VIRTUAL_HEAP_BYTES = 163840u
};

/* --- Heap and runtime helpers --- */

/* Allocate a zeroed block of raw bytes from the host heap. */
void *runtime_alloc_raw(uint16_t size)
{
    size_t n = size ? size : 1;
    g_dev.heap_used_bytes += (uint32_t)n;
    return calloc(1, n);
}

/* Free a block allocated with runtime_alloc_raw. */
void runtime_free_raw(void *ptr, uint16_t size)
{
    if (ptr) {
        free(ptr);
        if (g_dev.heap_used_bytes >= size)
            g_dev.heap_used_bytes -= size;
        else
            g_dev.heap_used_bytes = 0;
    }
}

/* Report simulated available DOS heap bytes. */
uint32_t runtime_available_memory(void)
{
    return (g_dev.heap_size_bytes > g_dev.heap_used_bytes)
        ? (g_dev.heap_size_bytes - g_dev.heap_used_bytes)
        : 0;
}

/* Report current configured DOS heap size. */
uint32_t runtime_heap_size(void)
{
    return g_dev.heap_size_bytes ? g_dev.heap_size_bytes : VIRTUAL_HEAP_BYTES;
}

/* Update the simulated DOS heap ceiling. */
void runtime_set_heap_size(uint32_t size)
{
    g_dev.heap_size_bytes = size > VIRTUAL_HEAP_BYTES ? size : VIRTUAL_HEAP_BYTES;
}

/* Enable DOS file sharing (no-op on modern PC OSes). */
void runtime_enable_file_sharing(void)
{
}

/* Seed the Turbo Pascal compatible PRNG from the platform clock. */
void runtime_randomize(void)
{
    pr_clock clk = { 12, 0, 0, 0 };
    if (g_dev.plat && g_dev.plat->time && g_dev.plat->time->local_time)
        g_dev.plat->time->local_time(g_dev.plat->time->user, &clk);
    g_dev.rng_state = ((uint32_t)clk.hour << 24) ^
                      ((uint32_t)clk.minute << 16) ^
                      ((uint32_t)clk.second << 8) ^
                      ((uint32_t)clk.hundredths) ^ 0x9E3779B9u;
    extern uint32_t poolrad_random_seed;
    poolrad_random_seed = g_dev.rng_state;
}

/* Return a pseudo-random integer in 0..limit-1 using the Turbo Pascal LCG. */
uint16_t random_below_word(uint16_t limit)
{
    if (limit == 0)
        return 0;
    g_dev.rng_state = g_dev.rng_state * 134775813u + 1u;
    uint32_t hi = g_dev.rng_state >> 16;
    return (uint16_t)(hi % limit);
}

/* Display-layer alias for random_below_word. */
uint16_t random_below(uint16_t limit)
{
    return random_below_word(limit);
}

/* Copy a simulated DOS command-line argument (1-based). */
void runtime_command_arg(int index, char *out, size_t out_size)
{
    if (!out || out_size == 0)
        return;
    out[0] = '\0';
    if (index == 1 && g_dev.opts.arg1[0]) {
        snprintf(out, out_size, "%s", g_dev.opts.arg1);
    }
}

/* Terminate the program after saving any requested dump image. */
void platform_exit_program(int exit_code)
{
    dev_video_present();
    if (g_dev.opts.dump_path[0]) {
        const char *ext = strrchr(g_dev.opts.dump_path, '.');
        if (ext && (strcmp(ext, ".png") == 0 || strcmp(ext, ".PNG") == 0))
            dev_write_png(g_dev.opts.dump_path);
        else
            dev_write_ppm(g_dev.opts.dump_path);
    }
    exit(exit_code);
}

/* Display-layer alias for quitting the game cleanly. */
void quit_game(void)
{
    platform_exit_program(0);
}

/* Display-layer console message helper. */
void report_console_line(const char *text)
{
    extern void console_write_line(const char *message);
    console_write_line(text);
}

/* --- Display memory & list helpers --- */

/* Allocate a bitmap struct with inline pixel storage space. */
struct bitmap *allocate_bitmap_buffer(size_t size)
{
    struct bitmap *bmp = calloc(1, sizeof(*bmp));
    if (!bmp)
        return NULL;
    bmp->pixels = calloc(1, size ? size : 1);
    if (!bmp->pixels) {
        free(bmp);
        return NULL;
    }
    g_dev.heap_used_bytes += (uint32_t)(sizeof(*bmp) + size);
    return bmp;
}

/* Free a bitmap struct and its pixel buffer. */
void free_bitmap_buffer(struct bitmap *ptr, size_t size)
{
    if (!ptr)
        return;
    free(ptr->pixels);
    free(ptr);
    size_t total = sizeof(*ptr) + size;
    if (g_dev.heap_used_bytes >= total)
        g_dev.heap_used_bytes -= (uint32_t)total;
    else
        g_dev.heap_used_bytes = 0;
}

/* Allocate size uninitialized bytes. */
uint8_t *allocate_bytes(size_t size)
{
    g_dev.heap_used_bytes += (uint32_t)size;
    return malloc(size ? size : 1);
}

/* Allocate size zero-initialized bytes. */
uint8_t *allocate_zeroed_bytes(size_t size)
{
    g_dev.heap_used_bytes += (uint32_t)size;
    return calloc(1, size ? size : 1);
}

/* Free a byte allocation. */
void free_bytes(void *ptr, size_t size)
{
    if (!ptr)
        return;
    free(ptr);
    if (g_dev.heap_used_bytes >= size)
        g_dev.heap_used_bytes -= (uint32_t)size;
    else
        g_dev.heap_used_bytes = 0;
}

/* Allocate one menu linked-list node. */
struct menu_node *allocate_single_menu_node(void)
{
    return calloc(1, sizeof(struct menu_node));
}

/* Release an entire linked list of menu nodes. */
void release_menu_nodes(struct menu_node **head)
{
    if (!head)
        return;
    struct menu_node *cur = *head;
    while (cur) {
        struct menu_node *next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}

/* Return the zero-based index-th node in a menu list, or NULL if absent. */
struct menu_node *get_list_node_by_index(struct menu_node *head, uint16_t index)
{
    struct menu_node *cur = head;
    for (uint16_t i = 0; cur && i < index; i++)
        cur = cur->next;
    return cur;
}

/* Report available heap bytes to the display layer. */
uint32_t available_heap_bytes(void)
{
    return runtime_available_memory();
}

/* --- Display archive helpers --- */

/* Load a numbered DAX entry by base name and suffix using platform's loader. */
bool load_archive_entry(const char *name, const char *suffix, uint8_t id,
                        uint8_t **out_data, uint16_t *out_size)
{
    if (!out_data || !out_size)
        return false;
    *out_data = NULL;
    *out_size = 0;
    load_numbered_dax_block(name ? name : "", suffix ? suffix : "", id, out_size, out_data);
    return *out_data != NULL && *out_size > 0;
}

/* Load a numbered block from the currently cached picture archive name. */
bool load_archive_block(uint8_t id, uint16_t *out_size, uint8_t **out_data)
{
    return load_archive_entry(cached_picture_name, ".dax", id, out_data, out_size);
}

/* Post-load hook called after decoding a picture set. */
void finalize_picture_load(void)
{
    dev_pump_events();
}

/* --- Display string and character helpers --- */

/* Copy src into dst up to dst_size-1 bytes with NUL termination. */
void copy_bounded_string(char *dst, size_t dst_size, const char *src)
{
    if (!dst || dst_size == 0)
        return;
    if (!src) {
        dst[0] = '\0';
        return;
    }
    size_t len = strlen(src);
    if (len >= dst_size)
        len = dst_size - 1;
    memcpy(dst, src, len);
    dst[len] = '\0';
}

/* Append src onto dst within dst_size bytes. */
void append_bounded_string(char *dst, size_t dst_size, const char *src)
{
    if (!dst || dst_size == 0 || !src)
        return;
    size_t cur = strlen(dst);
    if (cur >= dst_size - 1)
        return;
    size_t avail = dst_size - 1 - cur;
    size_t len = strlen(src);
    if (len > avail)
        len = avail;
    memcpy(dst + cur, src, len);
    dst[cur + len] = '\0';
}

/* Copy a 1-based Pascal substring from src into dst. */
void copy_substring(const char *src, size_t start, size_t len, char *dst, size_t dst_size)
{
    if (!dst || dst_size == 0)
        return;
    dst[0] = '\0';
    if (!src)
        return;
    size_t slen = strlen(src);
    if (start < 1)
        start = 1;
    if (start > slen)
        return;
    size_t offset = start - 1;
    if (len > slen - offset)
        len = slen - offset;
    if (len >= dst_size)
        len = dst_size - 1;
    memcpy(dst, src + offset, len);
    dst[len] = '\0';
}

/* Delete a 1-based Pascal substring from str in place. */
void delete_substring(char *str, size_t start, size_t len)
{
    if (!str)
        return;
    size_t slen = strlen(str);
    if (start < 1 || start > slen)
        return;
    size_t offset = start - 1;
    if (len > slen - offset)
        len = slen - offset;
    memmove(str + offset, str + offset + len, slen - offset - len + 1);
}

/* Return string length. */
size_t string_length(const char *str)
{
    return str ? strlen(str) : 0;
}

/* Return true when two strings match byte-for-byte. */
bool strings_equal(const char *a, const char *b)
{
    if (!a || !b)
        return a == b;
    return strcmp(a, b) == 0;
}

/* Convert an ASCII lowercase letter to uppercase. */
char uppercase_char(char ch)
{
    return (char)toupper((unsigned char)ch);
}

/* Return true if ch is a member of a 32-byte Pascal bitset. */
bool char_in_set(char ch, const char *set)
{
    if (!set)
        return false;
    uint8_t b = (uint8_t)ch;
    return (((const uint8_t *)set)[b >> 3] & (uint8_t)(1u << (b & 7u))) != 0;
}

/* Return true if ch completes prompt_menu_hotkey_index (hotkey letter, space, Enter, or Esc). */
bool char_in_menu_exit_set(char ch)
{
    uint8_t u = (uint8_t)toupper((unsigned char)ch);
    return (u >= 'A' && u <= 'Z') || u == ' ' || u == '\r' || u == 0x1Bu;
}

/* Return true if ch is 'Y' or 'N' (case-insensitive). */
bool char_in_yes_no_set(char ch)
{
    char u = uppercase_char(ch);
    return u == 'Y' || u == 'N';
}

/* Return true if ch is an extended arrow/navigation scancode. */
bool is_extended_hotkey(char ch)
{
    uint8_t k = (uint8_t)ch;
    return k == 71 || k == 72 || k == 73 || k == 75 || k == 77 || k == 79 || k == 80 || k == 81;
}

/* Return true if ch is a printable key or menu control key. */
bool is_menu_accepted_key(char ch)
{
    uint8_t k = (uint8_t)ch;
    return (k >= 0x20 && k <= 0x7E) || k == '\r' || k == 0x1B;
}

/* Return true if ch is a word-wrap break character. */
bool is_wrap_break_char(char ch)
{
    return ch == ' ' || ch == '-' || ch == '/' || ch == '\n';
}

/* Format a signed 32-bit integer as decimal text. */
void format_signed_decimal(int32_t value, char *out, size_t out_size)
{
    if (out && out_size > 0)
        snprintf(out, out_size, "%ld", (long)value);
}

/* Format an unsigned 32-bit integer as decimal text. */
void format_unsigned_decimal(uint32_t value, char *out, size_t out_size)
{
    if (out && out_size > 0)
        snprintf(out, out_size, "%lu", (unsigned long)value);
}

/* --- Display helpers needed for startup, title, credits, and menus --- */

/* Return true once the 8x8 bitmap font has been loaded. */
bool font_bitmap_loaded(void)
{
    return font_bitmap_buffer != NULL;
}

/* Clear the screen storage for the active display layout. */
void clear_video_screen_storage_by_mode(void)
{
    clear_video_screen();
}

/* Clear the full display screen and present it. */
void clear_display_screen(void)
{
    clear_video_screen();
    dev_video_present();
}

/* Return true when a menu animation frame is pending. */
bool menu_animation_pending(void)
{
    return false;
}

/* Clear the pending menu animation flag. */
void clear_menu_animation_pending(void)
{
}

/* Return the millisecond delay for a menu animation step. */
uint32_t menu_animation_delay(uint8_t frame)
{
    (void)frame;
    return 100u;
}

/* Draw a repeated glyph across a prompt block rectangle. */
void draw_prompt_block_glyph(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom, uint8_t glyph)
{
    for (uint8_t row = top; row <= bottom; row++) {
        uint8_t width = (right >= left) ? (uint8_t)(right - left + 1) : 0;
        render_repeated_glyph(left, row, 15, width, glyph, 0);
    }
}

/* Print prompt text directly on the given character cell coordinate. */
void print_prompt_text_at(uint8_t col, uint8_t row, uint8_t color, const char *text)
{
    print_text_at(col, row, color, text);
}

/* Finish drawing the title credits screen: dump milestone and wait for a key. */
void finish_title_credits(uint8_t color)
{
    (void)color;
    if (!g_dev.dumped_credits) {
        g_dev.dumped_credits = true;
        dev_on_milestone("credits");
    }
    dev_video_present();
    uint8_t k = read_key();
    fprintf(stderr, "finish_title_credits got key 0x%02x (ticks=%u)\n", (unsigned)k, (unsigned)g_dev.virtual_ticks);
}
