#include "runtime.h"
#include <stdlib.h>
#include <string.h>

/* 03E9:002A takes an unused final word; 03E9:0039 is the same pair draw
 * for the map cursor and ordinary combat sprites. */
void draw_map_window_tile(int8_t col, int8_t row, uint8_t tile, uint8_t flag)
{
    (void)flag;
    draw_offscreen_tile(tile, col, row);
}

void draw_combat_actor_sprite(int8_t col, int8_t row, uint8_t facing, uint8_t half, uint8_t tile)
{
    draw_picture_pair_bitmap(tile, half, facing, col, row);
}

void draw_map_marker_tile(int8_t col, int8_t row, uint8_t facing, uint8_t half, uint8_t tile)
{
    draw_combat_actor_sprite(col, row, facing, half, tile);
}

bool inventory_copy_accepted(struct party *party, const struct item *item)
{
    bool rejected;
    append_item_copy_to_active_inventory(party, item, &rejected);
    return !rejected;
}

bool has_effect_number(const struct character *member, uint8_t number)
{
    struct effect *found;
    return effect_list_find(member, number, &found);
}

void initialize_line_record_from_endpoints(struct line_record *line, int x, int y, int end_x, int end_y)
{
    line->start_x = x;
    line->start_y = y;
    line->end_x = end_x;
    line->end_y = end_y;
    init_line_record(line);
}

void advance_calendar_time_column_in_steps(uint8_t column, uint8_t count)
{
    advance_calendar_time(&current_game.party, column, count);
}

struct menu_node *allocate_menu_list(uint16_t count)
{
    struct menu_node *head = NULL;
    allocate_menu_nodes(&head, count);
    return head;
}

/* 0077:0EF8 uses the label/link prefix of each item. Project it without
 * aliasing incompatible native structs and return the actual selected item. */
uint8_t pick_inventory_entry(const char *menu, uint8_t fg, uint8_t bg, uint8_t border,
    uint8_t left, uint8_t top, uint8_t right, uint8_t bottom, struct item *items,
    uint8_t extra, bool *dirty, uint16_t *index, struct item **selected)
{
    size_t count = 0;
    *selected = NULL;
    for (struct item *p = items; p; p = p->next) ++count;
    if (!count) return 0;
    struct menu_node *nodes = calloc(count, sizeof *nodes);
    if (!nodes) return 0;
    size_t i = 0;
    for (struct item *p = items; p; p = p->next, ++i) {
        size_t len = p->display_text.length;
        if (len > sizeof p->display_text.text) len = sizeof p->display_text.text;
        memcpy(nodes[i].text, p->display_text.text, len);
        nodes[i].flags = p->unknown_a;
        nodes[i].next = p->next ? &nodes[i+1] : NULL;
    }
    struct menu_node *picked = NULL;
    uint8_t key = pick_linked_list_entry(game_text(TEXT_ITEM_MENU_TITLE), menu,
        fg, bg, border, left, top, right, bottom, nodes, extra, dirty, index, &picked);
    if (picked) {
        struct item *item = items;
        for (i = 0; i < count && picked != &nodes[i]; ++i) item = item->next;
        *selected = item;
    }
    free(nodes);
    return key;
}

void select_party_member_with_wrapping_pointer_navigation(const char *prompt,
    struct character **selected, bool allow_cancel)
{
    pick_party_member_with_navigation(&current_game, selected, prompt, allow_cancel);
}

bool roll_and_test_indexed_save_threshold(struct character *member, uint8_t save_index, uint8_t modifier)
{
    return roll_saving_throw(member, save_index, (int8_t)modifier, NULL);
}

void read_bounded_combat_map_and_slot_cell_bytes(int16_t x, int16_t y, uint8_t *slot, uint8_t *tile)
{
    read_combat_cell(current_game.battlefield, x, y, tile, slot);
}

bool resolve_aim_target_and_publish_coordinates(uint8_t spell_id, uint8_t auto_mode,
    uint8_t area_mode, struct character **out)
{
    struct aim_result result;
    bool ok = resolve_aim_target(&current_game, spell_id, auto_mode, area_mode != 0, &result);
    *out = result.target;
    return ok;
}

uint8_t read_map_wall(int16_t x, int16_t y, uint8_t dir)
{
    return map_wall(&current_game.map, x, y, dir);
}

uint8_t map_wall_nibble(uint8_t x, uint8_t y, uint8_t facing)
{
    return read_map_wall(x, y, facing);
}

uint8_t direction_between_actors(const struct character *a, const struct character *b)
{
    return find_first_direction_between(current_game.battlefield, a, b);
}

bool combat_actor_visible(const struct character *actor, uint8_t flag)
{
    return is_slot_in_viewport(current_game.battlefield, actor, flag != 0);
}

int8_t combat_actor_x(const struct character *actor)
{
    return (int8_t)read_combat_slot_field(current_game.battlefield, actor, SLOT_FIELD_X);
}

int8_t combat_actor_y(const struct character *actor)
{
    return (int8_t)read_combat_slot_field(current_game.battlefield, actor, SLOT_FIELD_Y);
}

/* 00BA:1FEB scales DS:604A/6092 indexed by 03E0:006B, not world x/y. */
uint8_t combatant_screen_col(const struct character *actor)
{
    return (uint8_t)combat_slot_rel_x[find_combat_slot_index(current_game.battlefield, actor)];
}

uint8_t combatant_screen_row(const struct character *actor)
{
    return (uint8_t)combat_slot_rel_y[find_combat_slot_index(current_game.battlefield, actor)];
}

int16_t combatant_grid_x(const struct character *actor) { return combat_actor_x(actor); }
int16_t combatant_grid_y(const struct character *actor) { return combat_actor_y(actor); }
int get_combatant_x(const struct character *actor) { return combat_actor_x(actor); }
int get_combatant_y(const struct character *actor) { return combat_actor_y(actor); }
int get_combatant_slot_hint(const struct character *actor)
{
    return read_combat_slot_field(current_game.battlefield, actor, SLOT_FIELD_SHAPE);
}

uint8_t roll_dice_sum(uint8_t count, uint8_t sides)
{
    return roll_dice(count, sides, &poolrad_random_seed);
}

uint8_t roll_d20_for_check(uint8_t count, uint8_t sides)
{
    return roll_dice(count, sides, &poolrad_random_seed);
}
