/* Script commands and the text printer share one cursor. Runs the real PRINT, PRINT CLEAR,
 * PRINT RETURN, EXIT and vertical menu with the real printer and records where each glyph and the
 * menu appear. Only the letters of PRINT and PRINT CLEAR wait; those of the menu do not. The unused
 * cursor and delay fields of struct ecl_vm hold other values throughout.
 * Also: script start, COMBAT and EXIT clear the picture state and keep the chosen pictures. */
#include "encounters/script.c" /* for its static PRINT RETURN handler */

enum { UNUSED_X = 77, UNUSED_Y = 88, UNUSED_DELAY = 99, PRINT = 0x11, PRINT_CLEAR = 0x12 };

struct game_state current_game;
uint8_t text_cursor_x = 1, text_cursor_y = 17, glyph_delay_enabled, delay_scale;
enum display_layout display_layout_mode = LAYOUT_TWO_BYTE_UNITS;
static uint8_t font[64 * 8];
uint8_t *font_bitmap_buffer = font;
const uint8_t glyph_mode_zero_color_remap[16];
const uint16_t glyph_mode_zero_color_words[16], two_bit_group_masks[8];
const uint8_t plane_bit_masks[4];

static struct ecl_vm vm;
static struct menu_node options[2];
static char seen[2000];
static int menu_row, last_row, waits, failed;

/* One entry "row:column" per glyph, from the writes of the real glyph drawing. */
void video_write_cga_glyph_word(uint8_t bank, uint16_t row, uint16_t col, uint16_t word)
{
    (void)word;
    if (bank == 0 && row % 4 == 0) {
        size_t n = strlen(seen);
        last_row = row / 4;
        snprintf(seen + n, sizeof seen - n, "%d:%d ", last_row, col / 2);
    }
}
bool font_bitmap_loaded(void) { return true; }
char uppercase_char(char ch) { return ch >= 'a' && ch <= 'z' ? (char)(ch - 32) : ch; }
bool is_wrap_break_char(char ch) { return ch == ' '; }
const char *game_text(enum text_id id) { (void)id; return ""; }
void clear_display_rectangle(uint8_t l, uint8_t t, uint8_t r, uint8_t b, enum clear_layer layer)
{ (void)l; (void)t; (void)r; (void)b; (void)layer; }
void load_tagged_ecl_operands(struct ecl_vm *machine, uint8_t count) { (void)machine; (void)count; }
uint16_t read_tagged_ecl_operand_value(struct ecl_vm *machine, uint8_t slot) { (void)machine; (void)slot; return 2; }
uint16_t ecl_pack_word(uint8_t low, uint8_t high) { return (uint16_t)(high << 8 | low); }
void store_classified_ecl_value(struct ecl_vm *machine, uint16_t address, uint16_t value)
{ (void)machine; (void)address; (void)value; }
struct menu_node *allocate_menu_list(uint16_t count) { (void)count; options[0].next = &options[1]; return options; }
void release_menu_list_nodes(struct menu_node **head) { *head = NULL; }
uint8_t pick_menu_list_with_tildes(const char *prompt, const char *options, uint8_t attr_a, uint8_t attr_b, uint8_t attr_c, uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, struct menu_node *head, uint8_t flag, bool *dirty, uint16_t *selected_index, struct menu_node **selected_node)
{ (void)prompt; (void)options; (void)attr_a; (void)attr_b; (void)attr_c; (void)x1; (void)x2; (void)y2; (void)head; (void)flag; (void)dirty; (void)selected_index; (void)selected_node; menu_row = y1; return 0; }

void run_treasure_or_show_end_text(struct game_state *game, int32_t pool[COIN_KIND_COUNT], struct item **loot_list)
{ (void)game; (void)pool; (void)loot_list; }
void redraw_screen_for_game_mode(void)
{  }

/* Not reached by these commands. */
void run_shop_menu(struct game_state *game, struct item *shop_items, int32_t pool[COIN_KIND_COUNT])
{ (void)game; (void)shop_items; (void)pool; abort(); }
void run_temple_menu(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{ (void)game; (void)pool; abort(); }
int probe_clear_steps(struct game_state *game, int8_t x, int8_t y, uint8_t facing)
{ (void)game; (void)x; (void)y; (void)facing; abort(); }
void run_battle_turn_loop(struct game_state *game)
{ (void)game; abort(); }
void load_tile_set_block(const char *entry_name, uint8_t start_index)
{ (void)entry_name; (void)start_index; abort(); }
void load_picture_pair(const char *name, uint8_t slot, uint8_t base_id)
{ (void)name; (void)slot; (void)base_id; abort(); }
void draw_frame_with_caption(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom, uint8_t corner_style, uint8_t caption_color, const char *caption)
{ (void)left; (void)top; (void)right; (void)bottom; (void)corner_style; (void)caption_color; (void)caption; abort(); }
void delay_milliseconds(uint32_t ms)
{ (void)ms; waits++; }
void format_decimal(uint32_t value, bool is_signed, char *out, size_t out_size)
{ (void)value; (void)is_signed; (void)out; (void)out_size; abort(); }
void poll_system_events(void)
{  abort(); }
void prompt_on_status_line(uint8_t color, const char *prompt)
{ (void)color; (void)prompt; abort(); }
void video_begin_planar_write(void)
{  abort(); }
void video_end_planar_write(void)
{  abort(); }
void video_write_ega_glyph_plane(uint8_t plane_mask, uint16_t page_offset, uint8_t value)
{ (void)plane_mask; (void)page_offset; (void)value; abort(); }
void video_write_tandy_glyph_byte(uint8_t bank, uint16_t row, uint16_t col, uint8_t byte)
{ (void)bank; (void)row; (void)col; (void)byte; abort(); }

static void run(uint8_t command, const char *text)
{
    seen[0] = '\0';
    waits = 0;
    vm.game->encounter.command = command;
    vm.operand_tags[1] = 0x80;
    strcpy(vm.strings[1], text);
    ecl_print_operand_with_optional_window_clear(&vm);
    if (waits != (int)strlen(text)) {
        printf("printing %s: %d waits\n", text, waits);
        failed = 1;
    }
}

static void expect(const char *what, const char *glyphs)
{
    if (strcmp(seen, glyphs) != 0) {
        printf("%s: glyphs at %s, expected %s\n", what, seen, glyphs);
        failed = 1;
    }
}

static void expect_picture_reset(const char *what, void (*command)(struct ecl_vm *))
{
    vm.pic_state[0] = 3;
    vm.pic_state[1] = 4;
    vm.approach_pic_a = 5;
    vm.approach_pic_b = 6;
    command(&vm);
    if (vm.pic_state[0] || vm.pic_state[1] || vm.approach_pic_a != 5 || vm.approach_pic_b != 6) {
        printf("%s: state %d %d, pictures %d %d, expected 0 0 and 5 6\n", what,
               vm.pic_state[0], vm.pic_state[1], vm.approach_pic_a, vm.approach_pic_b);
        failed = 1;
    }
}

int main(void)
{
    static const char *const questions[] = {
        "Attack?",
        "The guard blocks the way. What does the party do now?",
        "The guard blocks the way and will not move. He asks for the password. What does the party say to him now?"
    };
    vm.game = &current_game;
    vm.text_cursor_x = UNUSED_X;
    vm.text_cursor_y = UNUSED_Y;
    vm.glyph_delay_enabled = UNUSED_DELAY;

    run(PRINT_CLEAR, "AB");
    expect("PRINT CLEAR", "17:1 17:2 ");
    run(PRINT, "C");
    expect("PRINT goes on in the same row", "17:3 ");
    vm_print_return(&vm);
    run(PRINT, "D");
    expect("PRINT after PRINT RETURN", "18:1 ");

    for (int i = 0; i < 3; i++) {
        seen[0] = '\0';
        waits = 0;
        strcpy(vm.strings[1], questions[i]);
        ecl_run_vertical_menu_and_store_result(&vm);
        if (waits != 0) {
            printf("the letters of a menu question waited %d times after a script's text\n", waits);
            failed = 1;
        }
        if (last_row != 17 + i || menu_row != last_row + 1) {
            printf("menu starts in row %d under a question that ends in row %d\n", menu_row, last_row);
            failed = 1;
        }
    }
    ecl_exit(&vm);
    run(PRINT, "E");
    expect("PRINT after EXIT", "17:1 ");

    expect_picture_reset("script start", initialize_ecl_script_state);
    expect_picture_reset("COMBAT", ecl_enter_combat);
    expect_picture_reset("EXIT", ecl_exit);

    if (vm.text_cursor_x != UNUSED_X || vm.text_cursor_y != UNUSED_Y || vm.glyph_delay_enabled != UNUSED_DELAY) {
        printf("an unused cursor or delay field was written\n");
        failed = 1;
    }
    return failed;
}
