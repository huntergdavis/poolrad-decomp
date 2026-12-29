#include "../common/runtime.h"


#include <assert.h>
#include <stddef.h>
#include <string.h>

enum {
    MODE_COMBAT = 5,
    MAX_MARKERS = 8,
    TERRAIN_CORPSE_KEEP = 0x1E,
    TERRAIN_CORPSE_FALLBACK = 0x1F,
    TERRAIN_BLOCKED = 0,
    TERRAIN_DEFAULT_CLEAR = 0x17,
    SHAPE_CELL_COUNT = 4,
    VIEWPORT_CENTER_OFFSET = 3,
    VIEWPORT_DRAW_A = 3,
    VIEWPORT_DRAW_B = 8,
    CELL_PIXEL_SIZE = 3
};

/* Read one cell offset pair for a combatant shape; return false if unused. */
bool read_shape_cell_offset(uint8_t shape, uint8_t pair_index, int8_t *dx, int8_t *dy)
{
    if (shape == 0)
        return false;

    assert(pair_index < SHAPE_CELL_COUNT);
    *dx = shape_offsets[shape][pair_index].dx;
    *dy = shape_offsets[shape][pair_index].dy;
    return *dx >= 0;
}

/* Clear the occupancy plane and rebuild it from active combatant shapes. */
void rebuild_combat_occupancy(struct grid *grid)
{
    memset(grid->occupants, 0, sizeof(grid->occupants));

    uint8_t count = grid->slot_count;
    for (uint8_t slot = 1; slot <= count; slot++) {
        uint8_t shape = combat_slots[slot].shape;
        if (shape == 0)
            continue;

        for (uint8_t cell = 0; cell < SHAPE_CELL_COUNT; cell++) {
            int8_t dx = 0;
            int8_t dy = 0;
            if (!read_shape_cell_offset(shape, cell, &dx, &dy))
                continue;

            int x = (int)combat_slots[slot].x + (int)dx;
            int y = (int)combat_slots[slot].y + (int)dy;
            assert(x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT);
            grid->occupants[y][x] = slot;
        }

        combat_slot_rel_x[slot] = (int8_t)(combat_slots[slot].x - grid->view_x);
        combat_slot_rel_y[slot] = (int8_t)(combat_slots[slot].y - grid->view_y);
    }
}

/* Read terrain and occupant bytes at a grid coordinate, or zero if outside. */
void read_combat_cell(const struct grid *grid, int8_t x, int8_t y,
                      uint8_t *terrain_out, uint8_t *occupant_out)
{
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT) {
        *terrain_out = 0;
        *occupant_out = 0;
        return;
    }

    *occupant_out = grid->occupants[y][x];
    *terrain_out = grid->terrain[y][x];
}

/* Return the one-based slot index holding actor, or zero if not found. */
uint8_t find_combat_slot_index(const struct grid *grid, const struct character *actor)
{
    /* The original increments from 0 and wraps a byte when slot_count is 0. */
    assert(grid->slot_count > 0 || actor == NULL);
    for (uint8_t slot = 1; slot <= grid->slot_count; slot++) {
        if (combat_slots[slot].actor == actor)
            return slot;
    }
    return 0;
}

/* Read x, y, or shape for actor's slot, falling back to grid miss fields. */
uint8_t read_combat_slot_field(const struct grid *grid, const struct character *actor,
                               enum combat_slot_field field)
{
    uint8_t slot = find_combat_slot_index(grid, actor);
    if (slot == 0) {
        switch (field) {
        case SLOT_FIELD_X:
            return (uint8_t)grid->miss_x;
        case SLOT_FIELD_Y:
            return (uint8_t)grid->miss_y;
        case SLOT_FIELD_SHAPE:
            return grid->slot_count;
        }
    }

    switch (field) {
    case SLOT_FIELD_X:
        return (uint8_t)combat_slots[slot].x;
    case SLOT_FIELD_Y:
        return (uint8_t)combat_slots[slot].y;
    case SLOT_FIELD_SHAPE:
        return combat_slots[slot].shape;
    }
    return 0;
}

/* Scan a combatant's shifted shape cells for the heaviest terrain and another occupant. */
void scan_slot_shape_step(const struct grid *grid, const struct character *actor,
                          uint8_t direction, uint8_t *occupant_out, uint8_t *terrain_out)
{
    *occupant_out = 0;
    *terrain_out = TERRAIN_DEFAULT_CLEAR;
    uint8_t best_weight = 1;

    uint8_t slot = find_combat_slot_index(grid, actor);
    int8_t base_x = combat_slots[slot].x;
    int8_t base_y = combat_slots[slot].y;
    uint8_t shape = combat_slots[slot].shape;

    for (uint8_t cell = 0; cell < SHAPE_CELL_COUNT; cell++) {
        int8_t dx = 0;
        int8_t dy = 0;
        if (!read_shape_cell_offset(shape, cell, &dx, &dy))
            continue;

        int8_t cx = (int8_t)(base_x + dx + direction_dx[direction]);
        int8_t cy = (int8_t)(base_y + dy + direction_dy[direction]);
        uint8_t cell_terrain = 0;
        uint8_t cell_occupant = 0;
        read_combat_cell(grid, cx, cy, &cell_terrain, &cell_occupant);

        if (cell_occupant == slot)
            cell_occupant = 0;
        if (cell_occupant > 0)
            *occupant_out = cell_occupant;

        if (cell_terrain == TERRAIN_BLOCKED || *terrain_out == TERRAIN_BLOCKED) {
            *terrain_out = TERRAIN_BLOCKED;
        } else if (cell_terrain == TERRAIN_CORPSE_KEEP || *terrain_out == TERRAIN_CORPSE_KEEP) {
            *terrain_out = TERRAIN_CORPSE_KEEP;
        } else {
            uint8_t weight = tile_info_table[cell_terrain].movement_cost;
            if (weight >= best_weight) {
                best_weight = weight;
                *terrain_out = cell_terrain;
            }
        }
    }
}

/* Return true if no existing corpse marker references actor. */
static bool marker_slot_available(const struct character *actor)
{
    for (uint8_t i = 1; i <= MAX_MARKERS; i++) {
        /* The original reads active_marker_index on every loop step instead of i. */
        if (combat_markers[active_marker_index].actor == actor)
            return false;
    }
    return true;
}

/* Redraw the cells occupied by the slot being cleared. */
static void erase_slot_cells(uint8_t slot, uint8_t shape)
{
    for (uint8_t cell = 0; cell < SHAPE_CELL_COUNT; cell++) {
        int8_t dx = 0;
        int8_t dy = 0;
        if (!read_shape_cell_offset(shape, cell, &dx, &dy))
            continue;

        int px = (combat_slot_rel_x[slot] + dx) * CELL_PIXEL_SIZE;
        int py = (combat_slot_rel_y[slot] + dy) * CELL_PIXEL_SIZE;
        composite_sprite(offscreen_bitmap, picture_pair_table[24].primary,
                         5, 0, (int16_t)py, (int16_t)px);
    }
    flush_dirty_spans();
}

/* Save a terrain marker for a removed party combatant. */
static void record_corpse_marker(struct grid *grid, struct character *actor,
                                 int8_t x, int8_t y)
{
    if (actor->combat->beyond_party != 0)
        return;

    combat_marker_count = (uint8_t)(combat_marker_count + 1);
    uint8_t idx = combat_marker_count;
    uint8_t old_terrain = grid->terrain[y][x];
    combat_markers[idx].saved_terrain = old_terrain;
    if (old_terrain != TERRAIN_CORPSE_KEEP)
        grid->terrain[y][x] = TERRAIN_CORPSE_FALLBACK;

    combat_markers[idx].actor = actor;
    combat_markers[idx].x = x;
    combat_markers[idx].y = y;
}

/* Remove a combatant's shape from the battlefield, mark its tile if needed, and rebuild occupancy. */
void clear_combat_slot_and_rebuild(struct grid *grid, struct character *actor)
{
    set_sound_active_state(0);
    if (game_state_current->mode != MODE_COMBAT) {
        dispatch_sound_command(combat_clear_command);
        delay_by_calibration();
        set_sound_active_state(10);
        return;
    }

    if (!marker_slot_available(actor))
        return;

    uint8_t slot = find_combat_slot_index(grid, actor);
    int8_t base_x = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_X);
    int8_t base_y = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_Y);

    if (!is_slot_in_viewport(grid, actor, true))
        redraw_combat_viewport(base_x, base_y, VIEWPORT_DRAW_A, VIEWPORT_DRAW_B);

    redraw_combat_slot_cells(0, 0, slot);
    erase_slot_cells(slot, combat_slots[slot].shape);
    record_corpse_marker(grid, actor, base_x, base_y);

    dispatch_sound_command(combat_clear_command);
    delay_by_calibration();
    redraw_combat_slot_cells(0, 0, slot);

    combat_slots[slot].shape = 0;
    rebuild_combat_occupancy(grid);
    redraw_combat_viewport((int8_t)(grid->view_x + VIEWPORT_CENTER_OFFSET),
                           (int8_t)(grid->view_y + VIEWPORT_CENTER_OFFSET),
                           VIEWPORT_DRAW_A, VIEWPORT_DRAW_B);

    actor->combat->turn_rank = 0;
    actor->combat->movement_left = 0;
    actor->combat->pending_spell_index = 0;
    actor->combat->guarding = 0;

    set_sound_active_state(10);
}
