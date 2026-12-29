#include "../common/runtime.h"


#include <stdbool.h>
#include <stdint.h>

enum {
    VIEW_TILE_COUNT = 7,
    VIEW_TILE_STEP = 3,
    VIEW_HALF_SIZE = 3,
    VIEW_MAX_CENTER_X = 46,
    VIEW_MAX_CENTER_Y = 21,
    VIEW_MIN_CENTER = 3,
    SHAPE_SUBCELL_COUNT = 4,
    DEFAULT_MARKER_TILE = 25,
    COMBAT_SPRITE_DIR_BASE = 8
};

/* Refresh screen-relative slot X/Y offset arrays from the live battlefield viewport origin. */
void refresh_combat_slot_offsets(void)
{
    const struct grid *grid = game_state_ptr->battlefield;
    uint8_t count = grid->slot_count;

    for (uint8_t slot = 1; slot <= count; slot++) {
        combat_slot_rel_x[slot] = (int8_t)(combat_slots[slot].x - grid->view_x);
        combat_slot_rel_y[slot] = (int8_t)(combat_slots[slot].y - grid->view_y);
    }
}

/* Draw the combat occupant sprite for slot if eligible. */
static void draw_slot_occupant(uint8_t slot)
{
    struct character *actor = combat_slots[slot].actor;
    if (!actor || !combat_actor_visible(actor, 0))
        return;

    uint8_t facing = actor->combat ? actor->combat->direction : 0;
    draw_combat_actor_sprite(combat_slot_rel_x[slot], combat_slot_rel_y[slot],
                             facing, 0, actor->party_slot);
}

/* Redraw all sub-cells of the active draw shape at (base_x, base_y) and any occupant there. */
void redraw_placed_shape(int8_t base_x, int8_t base_y)
{
    const struct grid *grid = game_state_ptr->battlefield;
    int8_t rel_x = (int8_t)(base_x - grid->view_x);
    int8_t rel_y = (int8_t)(base_y - grid->view_y);

    for (uint8_t part = 0; part < SHAPE_SUBCELL_COUNT; part++) {
        int8_t dx = 0;
        int8_t dy = 0;
        if (!read_shape_cell_offset(grid->draw_shape, part, &dx, &dy))
            continue;

        int8_t screen_x = (int8_t)(rel_x + dx);
        int8_t screen_y = (int8_t)(rel_y + dy);
        if (!is_viewport_cell_in_range(screen_x, screen_y))
            continue;

        int8_t map_x = (int8_t)(base_x + dx);
        int8_t map_y = (int8_t)(base_y + dy);
        uint8_t terrain = grid->terrain[map_y][map_x];
        draw_map_window_tile((int8_t)(screen_x * VIEW_TILE_STEP),
                             (int8_t)(screen_y * VIEW_TILE_STEP),
                             tile_info_table[terrain].property, 0);

        if (grid->show_marker)
            draw_combat_actor_sprite(screen_x, screen_y, 0, 0, DEFAULT_MARKER_TILE);
    }

    uint8_t slot = 0;
    uint8_t part_found = 0;
    read_bounded_combat_map_and_slot_cell_bytes(base_x, base_y, &slot, &part_found);
    if (slot != 0)
        draw_slot_occupant(slot);
}

/* Redraw the cell(s) covering (map_x, map_y) and then draw its occupant if visible. */
void redraw_combat_cell(int8_t map_x, int8_t map_y)
{
    const struct grid *grid = game_state_ptr->battlefield;
    int8_t rel_x = (int8_t)(map_x - grid->view_x);
    int8_t rel_y = (int8_t)(map_y - grid->view_y);

    redraw_combat_slot_cells(rel_x, rel_y, 0);

    uint8_t slot = 0;
    uint8_t part_found = 0;
    read_bounded_combat_map_and_slot_cell_bytes(map_x, map_y, &slot, &part_found);
    if (slot != 0)
        draw_slot_occupant(slot);
}

/* Redraw all terrain cells belonging to slot (or the single square at rel_x, rel_y if slot is 0). */
void redraw_combat_slot_cells(int8_t rel_x, int8_t rel_y, uint8_t slot)
{
    const struct grid *grid = game_state_ptr->battlefield;
    int8_t map_x;
    int8_t map_y;

    if (slot == 0) {
        map_x = (int8_t)(grid->view_x + rel_x);
        map_y = (int8_t)(grid->view_y + rel_y);
        uint8_t part_found = 0;
        read_bounded_combat_map_and_slot_cell_bytes(map_x, map_y, &slot, &part_found);
    }

    if (slot > 0) {
        rel_x = combat_slot_rel_x[slot];
        rel_y = combat_slot_rel_y[slot];
        map_x = (int8_t)(grid->view_x + rel_x);
        map_y = (int8_t)(grid->view_y + rel_y);
        uint8_t shape = combat_slots[slot].shape;

        for (uint8_t part = 0; part < SHAPE_SUBCELL_COUNT; part++) {
            int8_t dx = 0;
            int8_t dy = 0;
            if (!read_shape_cell_offset(shape, part, &dx, &dy))
                continue;

            int8_t sx = (int8_t)(rel_x + dx);
            int8_t sy = (int8_t)(rel_y + dy);
            if (!is_viewport_cell_in_range(sx, sy))
                continue;

            uint8_t terrain = grid->terrain[map_y + dy][map_x + dx];
            draw_map_window_tile((int8_t)(sx * VIEW_TILE_STEP),
                                 (int8_t)(sy * VIEW_TILE_STEP),
                                 tile_info_table[terrain].property, 0);
        }
        return;
    }

    if (!is_viewport_cell_in_range(rel_x, rel_y))
        return;

    uint8_t terrain = grid->terrain[map_y][map_x];
    draw_map_window_tile((int8_t)(rel_x * VIEW_TILE_STEP),
                         (int8_t)(rel_y * VIEW_TILE_STEP),
                         tile_info_table[terrain].property, 0);
}

/* Shift one viewport center coordinate toward target within [min_center, max_center]. */
static void shift_viewport_axis(int8_t target, int8_t *center, int8_t min_bound,
                                int8_t max_bound, int8_t min_center, int8_t max_center)
{
    if (target < min_bound) {
        while (target < *center && *center > min_center)
            (*center)--;
    } else if (target > max_bound) {
        while (target > *center && *center < max_center)
            (*center)++;
    }
}

/* Draw the 7x7 terrain viewport for the updated center coordinates and refresh slot offsets. */
static void draw_combat_viewport_grid(int8_t center_x, int8_t center_y)
{
    struct grid *grid = game_state_ptr->battlefield;
    grid->view_x = (int8_t)(center_x - VIEW_HALF_SIZE);
    grid->view_y = (int8_t)(center_y - VIEW_HALF_SIZE);

    uint8_t screen_y = 0;
    int8_t map_y = grid->view_y;
    for (uint8_t row = 0; row < VIEW_TILE_COUNT; row++) {
        uint8_t screen_x = 0;
        int8_t map_x = grid->view_x;
        for (uint8_t col = 0; col < VIEW_TILE_COUNT; col++) {
            uint8_t terrain = grid->terrain[map_y][map_x];
            draw_map_window_tile((int8_t)screen_x, (int8_t)screen_y,
                                 tile_info_table[terrain].property, 1);
            screen_x = (uint8_t)(screen_x + VIEW_TILE_STEP);
            map_x++;
        }
        screen_y = (uint8_t)(screen_y + VIEW_TILE_STEP);
        map_y++;
    }

    refresh_combat_slot_offsets();
}

/* Recenter the combat viewport if (target_x, target_y) lies outside margin; return true if redrawn. */
bool recenter_combat_viewport(int8_t target_x, int8_t target_y, uint8_t margin)
{
    const struct grid *grid = game_state_ptr->battlefield;
    int8_t center_x = (int8_t)(grid->view_x + VIEW_HALF_SIZE);
    int8_t center_y = (int8_t)(grid->view_y + VIEW_HALF_SIZE);
    uint8_t effective_margin = (margin == 0xFFu) ? 0u : margin;

    int8_t min_x = (int8_t)(center_x - effective_margin);
    int8_t max_x = (int8_t)(center_x + effective_margin);
    int8_t min_y = (int8_t)(center_y - effective_margin);
    int8_t max_y = (int8_t)(center_y + effective_margin);

    bool inside = (margin != 0xFFu) &&
                  target_x >= min_x && target_x <= max_x &&
                  target_y >= min_y && target_y <= max_y;
    if (inside)
        return false;

    shift_viewport_axis(target_x, &center_x, min_x, max_x, VIEW_MIN_CENTER, VIEW_MAX_CENTER_X);
    shift_viewport_axis(target_y, &center_y, min_y, max_y, VIEW_MIN_CENTER, VIEW_MAX_CENTER_Y);
    draw_combat_viewport_grid(center_x, center_y);
    return true;
}

/* Recenter if needed, redraw all active combat slots, step to dir, redraw shape, and flush. */
void redraw_combat_viewport(int16_t map_x, int16_t map_y, uint8_t margin, uint8_t dir)
{
    struct grid *grid = game_state_ptr->battlefield;
    int8_t next_x = (int8_t)(map_x + direction_step_x[dir]);
    int8_t next_y = (int8_t)(map_y + direction_step_y[dir]);

    if (recenter_combat_viewport(next_x, next_y, margin)) {
        for (uint8_t slot = 1; slot <= grid->slot_count; slot++) {
            struct character *actor = combat_slots[slot].actor;
            if (!actor || !actor->active_in_combat || combat_slots[slot].shape == 0)
                continue;
            draw_slot_occupant(slot);
        }
    }

    redraw_combat_cell((int8_t)map_x, (int8_t)map_y);

    if (!is_viewport_cell_in_range((int8_t)(next_x - grid->view_x),
                                    (int8_t)(next_y - grid->view_y))) {
        if (next_x > GRID_WIDTH - 1)
            next_x = GRID_WIDTH - 1;
        if (next_x < 0)
            next_x = 0;
        if (next_y > GRID_HEIGHT - 1)
            next_y = GRID_HEIGHT - 1;
        if (next_y < 0)
            next_y = 0;
    }

    redraw_placed_shape(next_x, next_y);
    flush_dirty_spans();
}

/* Temporarily set the battlefield marker and draw shape for actor, then redraw its neighborhood. */
void redraw_combat_slot_shape(const struct character *actor, uint8_t margin, uint8_t show_marker)
{
    struct grid *grid = game_state_ptr->battlefield;
    /* 03C6:1298 receives a character, margin and independent marker flag. */
    grid->show_marker = show_marker;
    grid->draw_shape = read_combat_slot_field(grid, actor, SLOT_FIELD_SHAPE);
    redraw_combat_viewport(combat_actor_x(actor), combat_actor_y(actor),
                           margin, COMBAT_SPRITE_DIR_BASE);
    grid->show_marker = 0;
    grid->draw_shape = 1;
}
