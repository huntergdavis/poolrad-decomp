#include "../common/runtime.h"



#include <stddef.h>

enum {
    OP_PRINT = 17,
    SENTINEL_CLEAR_PICTURE = 255,
    PIC_BOX_MIN = 3,
    PIC_BOX_MAX = 13,
    TEXT_WIN_LEFT = 1,
    TEXT_WIN_TOP = 17,
    TEXT_WIN_RIGHT = 38,
    TEXT_WIN_BOTTOM = 22,
    TEXT_COLOR_GREEN = 10,
    TEXT_COLOR_WHITE = 15,
    CLEAR_BOX_MIN = 1,
    CLEAR_BOX_MAX = 15,
    GLYPH_CURSOR_WRAP_Y = 13,
    GLYPH_RESET_X = 2,
    GLYPH_RESET_Y = 5,
    MODE_NORMAL = 1
};

/* Draw the picture selected by operand 1, or clear the displayed picture when the operand is 255. */
void ecl_handle_picture_request_or_clear(struct ecl_vm *vm)
{
    struct encounter *encounter = &vm->game->encounter;
    load_tagged_ecl_operands(vm, 1);
    uint8_t selector = (uint8_t)read_tagged_ecl_operand_value(vm, 1);

    if (encounter->area.picture_mode == 0 && selector != SENTINEL_CLEAR_PICTURE) {
        draw_frame_with_caption(
            PIC_BOX_MIN, PIC_BOX_MIN, PIC_BOX_MAX, PIC_BOX_MAX,
            0, TEXT_COLOR_WHITE, "");
    }

    if (selector != SENTINEL_CLEAR_PICTURE) {
        vm->pic_state[1] = 1;
        vm->picture_request_active = 1;
        if (encounter->variables.picture_slot == SENTINEL_CLEAR_PICTURE) {
            load_picture_bitmap_set(game_text(TEXT_ECL_PICTURE_ARCHIVE), selector, 0, &picture_scratch);
            draw_bitmap(picture_scratch.slots[0], PIC_BOX_MIN, PIC_BOX_MIN, 1);
        } else {
            load_and_draw_ecl_picture_by_selectors(
                vm, (uint8_t)encounter->variables.picture_slot, selector);
        }
        return;
    }

    bool view_active = (vm->prev_exploration_mode > MODE_NORMAL) ||
                       (vm->game->unknown_a == MODE_NORMAL);
    if (view_active && (vm->picture_request_active || vm->sprite_dirty)) {
        refresh_selected_exploration_view();
        vm->picture_request_active = 0;
        vm->sprite_dirty = 0;
        vm->picture_loaded = 1;
    }
    vm->pic_state[0] = 0;
    vm->pic_state[1] = 0;
}

/* Format a numeric operand or read a string operand and print it, optionally clearing the text window. */
void ecl_print_operand_with_optional_window_clear(struct ecl_vm *vm)
{
    struct encounter *encounter = &vm->game->encounter;
    load_tagged_ecl_operands(vm, 1);
    vm->message_area_cleared = 0;
    vm->glyph_delay_enabled = 1;

    if (vm->operand_tags[1] < ECL_TAG_INLINE_STRING) {
        uint16_t value = read_tagged_ecl_operand_value(vm, 1);
        format_decimal(value, false, vm->strings[1], sizeof vm->strings[1]);
    }

    if (encounter->command == OP_PRINT) {
        print_wrapped_text(
            TEXT_WIN_LEFT, TEXT_WIN_TOP, TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM,
            TEXT_COLOR_GREEN, 0, vm->strings[1]);
    } else {
        vm->text_cursor_y = TEXT_WIN_TOP;
        vm->text_cursor_x = TEXT_WIN_LEFT;
        print_wrapped_text(
            TEXT_WIN_LEFT, TEXT_WIN_TOP, TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM,
            TEXT_COLOR_GREEN, 1, vm->strings[1]);
    }

    vm->glyph_delay_enabled = 0;
}

/* Advance the script PC and run the calibrated display delay. */
void advance_ecl_pc_and_request_delay(struct ecl_vm *vm)
{
    vm->game->encounter.next_instruction++;
    delay_by_calibration();
}

/* Advance the script PC and clear the active sprite picture if one is marked dirty. */
void handle_ecl_sprite_off_request(struct ecl_vm *vm)
{
    vm->game->encounter.next_instruction++;
    if (!vm->sprite_dirty)
        return;

    refresh_selected_exploration_view();
    vm->sprite_dirty = 0;
    vm->picture_request_active = 0;
}

/* Advance the script PC, clear the text box region, and mark the box cleared. */
void clear_ecl_text_box_and_mark_cleared(struct ecl_vm *vm)
{
    vm->game->encounter.next_instruction++;
    clear_display_rectangle(CLEAR_BOX_MIN, CLEAR_BOX_MIN, CLEAR_BOX_MAX, CLEAR_BOX_MAX, CLEAR_LAYER_WINDOW);
    vm->script_box_cleared = 1;
}

/* Draw a run of addressed glyphs from script word memory, stopping at incremented value 0 or 1. */
void draw_ecl_addressed_glyph_run(struct ecl_vm *vm)
{
    vm->pic_state[0] = 0;
    vm->pic_state[1] = 0;
    vm->picture_request_active = 0;

    load_tagged_ecl_operands(vm, 1);
    uint16_t base = ecl_pack_word(vm->operand_low[1], vm->operand_high[1]);

    if (vm->script_box_cleared && vm->text_cursor_y > GLYPH_CURSOR_WRAP_Y) {
        vm->text_cursor_y = GLYPH_RESET_Y;
        vm->text_cursor_x = GLYPH_RESET_X;
        vm->exit_box_redraw_pending = 1;
    }

    vm->glyph_box_active = 1;
    uint8_t index = 0;
    for (;;) {
        uint16_t word = load_ecl_word_by_address_class(vm, (uint16_t)(base + index));
        uint8_t glyph = (uint8_t)(word + 1u);
        if (glyph <= 1)
            break;

        render_repeated_glyph(
            vm->text_cursor_x, vm->text_cursor_y, TEXT_COLOR_WHITE, 1, glyph, 0);
        vm->text_cursor_x++;
        index++;
    }
    vm->text_cursor_y++;
}

/* Cache two portrait/picture selectors, refresh the cache slots, and draw the picture frame. */
void load_and_draw_ecl_picture_by_selectors(struct ecl_vm *vm, uint8_t sel_a, uint8_t sel_b)
{
    vm->picture_loaded = 0;
    picture_slot_a = sel_a;
    picture_slot_b = sel_b;
    refresh_portrait_cache_slots(sel_a, sel_b);
    draw_portrait_pair(PIC_BOX_MIN, PIC_BOX_MIN, 1);
}

/* Initialize the sprite overlay layer for state[0] before drawing the requested picture. */
static void prepare_sprite_layer(struct ecl_vm *vm, uint8_t state[2], uint8_t mode, uint8_t param_e)
{
    if (!state[0]) {
        if (map_fallback_flag) {
            map_fallback_flag = 0;
            refresh_selected_exploration_view();
        }
        load_picture_bitmap_set(game_text(TEXT_ECL_SPRITE_ARCHIVE), param_e, 1, &picture_scratch);
        state[0] = 1;
        vm->sprite_dirty = 1;
    }

    uint8_t slot = (vm->game->unknown_a == MODE_NORMAL) ? (uint8_t)(mode + 1) : 2;
    draw_sprite_record_slot(picture_scratch.slots, slot);
}

/* Load and draw an encounter picture or sprite gated by the two-byte state flags and mode. */
void load_ecl_picture_with_state_gates(struct ecl_vm *vm, uint8_t state[2],
                                       uint8_t mode, uint8_t param_c, uint8_t param_e)
{
    struct encounter_variables *vars = &vm->game->encounter.variables;

    if (!state[1] && state[0])
        refresh_selected_exploration_view();

    if (!state[1])
        prepare_sprite_layer(vm, state, mode, param_e);

    if (state[1] && (uint16_t)vm->pic_cache_slot == vars->picture_slot)
        return;
    if (mode != 0 || vm->game->unknown_a != MODE_NORMAL)
        return;
    /* DS:49F6 is the Monsters preference (legacy save field music_enabled).
       The separate Portraits preference at 49F5 only gates the sheet. */
    if (vm->in_encounter_menu && !music_enabled)
        return;

    vm->pic_cache_slot = (uint8_t)vars->picture_slot;
    vm->picture_request_active = 1;

    if (vars->picture_slot == SENTINEL_CLEAR_PICTURE) {
        load_picture_bitmap_set(game_text(TEXT_ECL_DEFAULT_PICTURE_ARCHIVE), param_c, 0, &picture_scratch);
        state[1] = 1;
        draw_bitmap(picture_scratch.slots[0], PIC_BOX_MIN, PIC_BOX_MIN, 1);
    } else {
        load_and_draw_ecl_picture_by_selectors(vm, (uint8_t)vars->picture_slot, param_c);
        state[1] = 1;
        vm->picture_loaded = 0;
    }
}
