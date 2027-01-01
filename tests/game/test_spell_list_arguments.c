/* show_spell_list_and_select must use its first argument for the list and title and its
 * second for the picker. Runs the real function from src/game/display/camp.c; everything
 * it calls is a recorder. The table has all five unequal pairs its callers pass and one of
 * their three equal pairs. An equal pair cannot tell the two arguments apart, so on its
 * own it would prove nothing. */
#include "common/runtime.h"
#include "display/display.h"
#include "spells/spells.h"

#include <stdio.h>
#include <string.h>

static struct game_state state;
struct game_state *game_state_ptr = &state;
static int list_kind, picker_mode;
static enum text_id title;

bool build_spell_choice_list_for_mode(uint8_t kind) { list_kind = kind; return true; }
uint8_t run_spell_choice_selector(int16_t *slot, uint8_t mode) { *slot = 4; picker_mode = mode; return 33; }
const char *game_text(enum text_id id)
{
    if (id >= TEXT_SPELL_LIST_KIND_0 && id <= TEXT_SPELL_LIST_KIND_6)
        title = id;
    return "";
}
void copy_bounded_string(char *dst, size_t size, const char *src) { snprintf(dst, size, "%s", src); }
void append_bounded_string(char *dst, size_t size, const char *src) { (void)dst; (void)size; (void)src; }
void draw_frame_with_caption(uint8_t l, uint8_t t, uint8_t r, uint8_t b, uint8_t s, uint8_t c, const char *text)
{ (void)l; (void)t; (void)r; (void)b; (void)s; (void)c; (void)text; }
void print_character_name(const struct character *who, uint8_t col, uint8_t row, uint8_t suffix)
{ (void)who; (void)col; (void)row; (void)suffix; }
void print_text_at(uint8_t col, uint8_t row, uint8_t color, const char *text)
{ (void)col; (void)row; (void)color; (void)text; }

int main(void)
{
    /* cast, memorize, use a scroll, confirm memorize, confirm scribe, scribe */
    static const uint8_t pairs[][2] = { {0, 1}, {1, 2}, {2, 1}, {5, 0}, {6, 0}, {3, 3} };
    static struct character active;
    int failed = 0;

    state.party.active = &active;
    for (size_t i = 0; i < sizeof pairs / sizeof pairs[0]; i++) {
        int16_t slot = -1;
        bool has_spells = false;
        list_kind = picker_mode = -1;
        uint8_t picked = show_spell_list_and_select(pairs[i][0], pairs[i][1], &slot, &has_spells);
        if (list_kind != pairs[i][0] || title != TEXT_SPELL_LIST_KIND_0 + pairs[i][0] ||
            picker_mode != pairs[i][1] || picked != 33 || slot != 4 || !has_spells) {
            printf("call (%d, %d): list %d, title %d, picker %d\n", pairs[i][0], pairs[i][1],
                   list_kind, (int)title - (int)TEXT_SPELL_LIST_KIND_0, picker_mode);
            failed = 1;
        }
    }
    return failed;
}
