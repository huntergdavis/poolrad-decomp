#include "../common/runtime.h"


#include <assert.h>
#include <stddef.h>
#include <string.h>

enum {
    ANY_DIRECTION = 8,
    DIRECTION_ALL_BYTE = 0xFF,
    SHAPE_CELL_COUNT = 4,
    MAX_CANDIDATES = 72
};

/* Return true if candidate right should be placed before candidate left. */
static bool should_swap_candidates(const struct combat_candidate *left,
                                   const struct combat_candidate *right)
{
    if (right->distance < left->distance)
        return true;
    if (right->distance != left->distance)
        return false;
    if (right->direction >= left->direction)
        return false;

    return (right->direction % 2) <= (left->direction % 2);
}

/* Sort the one-based combat candidate list by distance, then direction parity. */
void sort_combat_candidates(void)
{
    uint8_t count = combat_candidate_count;
    if (count <= 1)
        return;

    for (uint8_t i = 1; i < count; i++) {
        for (uint8_t j = (uint8_t)(i + 1); j <= count; j++) {
            if (should_swap_candidates(&combat_candidates[i], &combat_candidates[j])) {
                struct combat_candidate tmp = combat_candidates[i];
                combat_candidates[i] = combat_candidates[j];
                combat_candidates[j] = tmp;
            }
        }
    }
}

/* Check a grid line against tile heights and range, writing back endpoint or step count. */
bool trace_grid_line(const struct grid *grid, int8_t start_x, int8_t start_y,
                     int8_t *end_x, int8_t *end_y, uint16_t *range_and_steps)
{
    uint16_t max_steps = (uint16_t)(*range_and_steps * 2u + 1u);

    struct line_record grid_line;
    initialize_line_record_from_endpoints(&grid_line, start_x, start_y, *end_x, *end_y);

    int origin_height = tile_info_table[grid->terrain[start_y][start_x]].origin_height;
    int span = grid_line.x_span > grid_line.y_span ? grid_line.x_span : grid_line.y_span;

    /* Both endpoints of the height line use the origin's height, matching the original. */
    struct line_record height_line;
    initialize_line_record_from_endpoints(&height_line, 0, origin_height, span, origin_height);

    for (;;) {
        bool blocked = false;
        if (grid->selecting_target == 0) {
            uint8_t tile = grid->terrain[grid_line.current_y][grid_line.current_x];
            if ((int)tile_info_table[tile].blocking_height > height_line.current_y)
                blocked = true;
        }

        if (blocked || (uint16_t)grid_line.weighted_steps > max_steps) {
            *end_x = (int8_t)grid_line.current_x;
            *end_y = (int8_t)grid_line.current_y;
            *range_and_steps = (uint16_t)grid_line.weighted_steps;
            return false;
        }

        advance_line_record(&height_line);
        if (advance_line_record(&grid_line) == 0) {
            *range_and_steps = (uint16_t)grid_line.weighted_steps;
            return true;
        }
    }
}

/* Test whether (target_x, target_y) lies within the octant pair for direction around (cx, cy). */
static bool in_vertical_octant(int8_t cx, int8_t cy, int8_t tx, int8_t ty,
                               bool right, bool up)
{
    if (right && tx < cx)
        return false;
    if (!right && tx > cx)
        return false;

    int x_diff = (up == right) ? (cx - tx) : (tx - cx);
    int boundary_y = cy + x_diff;
    return up ? (ty <= boundary_y) : (ty >= boundary_y);
}

static bool in_horizontal_octant(int8_t cx, int8_t cy, int8_t tx, int8_t ty,
                                 bool right, bool up)
{
    int y_diff = (up == right) ? (cy - ty) : (ty - cy);
    int boundary_x = cx + y_diff;
    if (right && tx < boundary_x)
        return false;
    if (!right && tx > boundary_x)
        return false;

    return up ? (ty <= cy) : (ty >= cy);
}

/* Return true if target lies in the named directional region from origin. */
bool test_target_in_direction(int8_t origin_x, int8_t origin_y,
                              int8_t target_x, int8_t target_y, uint8_t direction)
{
    if (origin_x < 0 || origin_x >= GRID_WIDTH || origin_y < 0 || origin_y >= GRID_HEIGHT ||
        target_x < 0 || target_x >= GRID_WIDTH || target_y < 0 || target_y >= GRID_HEIGHT)
        return false;

    if (direction == DIRECTION_ALL_BYTE)
        direction = ANY_DIRECTION;

    assert(direction <= ANY_DIRECTION);
    int8_t cx = (int8_t)(origin_x + direction_dx[direction]);
    int8_t cy = (int8_t)(origin_y + direction_dy[direction]);

    if ((target_x == origin_x && target_y == origin_y) ||
        (target_x == cx && target_y == cy))
        return true;

    switch (direction) {
    case 0: return in_vertical_octant(cx, cy, target_x, target_y, true, true) ||
                   in_vertical_octant(cx, cy, target_x, target_y, false, true);
    case 1: return in_vertical_octant(cx, cy, target_x, target_y, true, true) ||
                   in_horizontal_octant(cx, cy, target_x, target_y, true, true);
    case 2: return in_horizontal_octant(cx, cy, target_x, target_y, true, true) ||
                   in_horizontal_octant(cx, cy, target_x, target_y, true, false);
    case 3: return in_horizontal_octant(cx, cy, target_x, target_y, true, false) ||
                   in_vertical_octant(cx, cy, target_x, target_y, true, false);
    case 4: return in_vertical_octant(cx, cy, target_x, target_y, true, false) ||
                   in_vertical_octant(cx, cy, target_x, target_y, false, false);
    case 5: return in_vertical_octant(cx, cy, target_x, target_y, false, false) ||
                   in_horizontal_octant(cx, cy, target_x, target_y, false, false);
    case 6: return in_horizontal_octant(cx, cy, target_x, target_y, false, false) ||
                   in_horizontal_octant(cx, cy, target_x, target_y, false, true);
    case 7: return in_horizontal_octant(cx, cy, target_x, target_y, false, true) ||
                   in_vertical_octant(cx, cy, target_x, target_y, false, true);
    case ANY_DIRECTION:
        return true;
    default:
        return false;
    }
}

/* Fill arrays with the absolute cells of a combatant shape; invalid X is set to -1. */
static void collect_shape_points(uint8_t shape, int8_t base_x, int8_t base_y,
                                 int8_t xs[SHAPE_CELL_COUNT], int8_t ys[SHAPE_CELL_COUNT])
{
    for (uint8_t i = 0; i < SHAPE_CELL_COUNT; i++) {
        int8_t dx = 0;
        int8_t dy = 0;
        if (read_shape_cell_offset(shape, i, &dx, &dy)) {
            xs[i] = (int8_t)(base_x + dx);
            ys[i] = (int8_t)(base_y + dy);
        } else {
            xs[i] = -1;
        }
    }
}

/* Choose a direction mode for the best origin-to-target cell pair. */
static uint8_t resolve_candidate_direction(uint8_t mode, int8_t ox, int8_t oy,
                                           int8_t sx, int8_t sy)
{
    if (mode < ANY_DIRECTION)
        return mode;

    uint8_t dir = 0;
    for (;;) {
        if (test_target_in_direction(ox, oy, sx, sy, dir))
            return dir;
        dir = (uint8_t)(dir + 1);
        assert(dir != 0);
    }
}

/* Build and sort all visible combat slot candidates within range and direction mode. */
void build_and_sort_combat_candidates(const struct grid *grid, int8_t origin_x, int8_t origin_y,
                                      uint16_t radius, uint8_t direction_mode, uint8_t origin_shape)
{
    int8_t origin_xs[SHAPE_CELL_COUNT];
    int8_t origin_ys[SHAPE_CELL_COUNT];
    collect_shape_points(origin_shape, origin_x, origin_y, origin_xs, origin_ys);

    combat_candidate_count = 0;
    uint8_t last_slot = grid->slot_count;

    for (uint8_t slot = 1; slot <= last_slot; slot++) {
        uint8_t shape = combat_slots[slot].shape;
        if (shape == 0)
            continue;

        int8_t src_xs[SHAPE_CELL_COUNT];
        int8_t src_ys[SHAPE_CELL_COUNT];
        collect_shape_points(shape, combat_slots[slot].x, combat_slots[slot].y, src_xs, src_ys);

        bool found = false;
        uint16_t best_dist = 0xFF;
        uint8_t best_origin = 0;
        uint8_t best_source = 0;

        for (uint8_t s = 0; s < SHAPE_CELL_COUNT; s++) {
            if (src_xs[s] < 0)
                continue;
            for (uint8_t o = 0; o < SHAPE_CELL_COUNT; o++) {
                if (origin_xs[o] < 0)
                    continue;
                if (!test_target_in_direction(origin_xs[o], origin_ys[o],
                                              src_xs[s], src_ys[s], direction_mode))
                    continue;

                int8_t ex = src_xs[s];
                int8_t ey = src_ys[s];
                uint16_t dist = radius;
                if (!trace_grid_line(grid, origin_xs[o], origin_ys[o], &ex, &ey, &dist))
                    continue;

                found = true;
                if (dist < best_dist) {
                    best_dist = dist;
                    best_origin = o;
                    best_source = s;
                }
            }
        }

        if (found) {
            combat_candidate_count = (uint8_t)(combat_candidate_count + 1);
            uint8_t idx = combat_candidate_count;
            assert(idx <= MAX_CANDIDATES);
            combat_candidates[idx].slot = slot;
            combat_candidates[idx].distance = (uint8_t)best_dist;
            combat_candidates[idx].direction = resolve_candidate_direction(
                direction_mode,
                origin_xs[best_origin], origin_ys[best_origin],
                src_xs[best_source], src_ys[best_source]);
        }
    }

    sort_combat_candidates();
}

/* Filter candidates around actor to the opposite side and publish their slot IDs. */
uint8_t filter_candidates_by_side(const struct grid *grid, const struct character *actor,
                                  uint8_t radius)
{
    int8_t x = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_X);
    int8_t y = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_Y);
    uint8_t shape = read_combat_slot_field(grid, actor, SLOT_FIELD_SHAPE);
    build_and_sort_combat_candidates(grid, x, y, radius, DIRECTION_ALL_BYTE, shape);

    uint8_t kept = 0;
    uint8_t count = combat_candidate_count;

    for (uint8_t i = 1; i <= count; i++) {
        uint8_t wanted_side = is_character_on_side_zero(actor);
        const struct character *cand = combat_slots[combat_candidates[i].slot].actor;
        if (cand->combat_side == (int8_t)wanted_side) {
            kept = (uint8_t)(kept + 1);
            combat_candidates[kept] = combat_candidates[i];
        }
    }

    combat_candidate_count = kept;
    for (uint8_t i = 1; i <= kept; i++)
        filtered_slot_ids[i] = combat_candidates[i].slot;
    return kept;
}

/* Return the halved distance from actor to target, preserving the global candidate list. */
uint8_t read_halved_candidate_distance(const struct grid *grid,
                                       const struct character *actor,
                                       const struct character *target)
{
    struct combat_candidate saved[MAX_CANDIDATES + 1];
    memcpy(saved, combat_candidates, sizeof(saved));

    struct grid *mutable_grid = (struct grid *)grid;
    mutable_grid->selecting_target = 1;
    int8_t x = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_X);
    int8_t y = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_Y);
    uint8_t shape = read_combat_slot_field(grid, actor, SLOT_FIELD_SHAPE);
    build_and_sort_combat_candidates(grid, x, y, 0xFF, DIRECTION_ALL_BYTE, shape);
    mutable_grid->selecting_target = 0;

    uint8_t idx = 1;
    while (idx < combat_candidate_count && combat_slots[combat_candidates[idx].slot].actor != target)
        idx = (uint8_t)(idx + 1);

    uint8_t halved = (uint8_t)(combat_candidates[idx].distance / 2);
    memcpy(combat_candidates, saved, sizeof(saved));
    return halved;
}
