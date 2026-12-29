#include "../common/runtime.h"


#include <stddef.h>
#include <string.h>

enum {
    MODE_COMBAT = 5,
    PLACEMENT_WIDTH = 11,
    PLACEMENT_HEIGHT = 6,
    PLACEMENT_PASSES = 4,
    ORIGIN_OFFSET_X = 22,
    ORIGIN_OFFSET_Y = 10,
    TERRAIN_CORPSE_FALLBACK = 0x1F,
    SHAPE_MASK_PLACEMENT = 0x7F,
    SHAPE_MASK_POPULATE = 0x07,
    MAX_RING_STEPS_AFTER_FIRST = 11,
    BLOCKED_WEIGHT = 0xFF,
    STATE_START_RING = 1,
    STATE_FIRST_SIDE = 2,
    STATE_SECOND_SIDE = 3,
    MAX_COMBAT_SLOT_CLEAR = 255
};

/* Return true if both signed coordinates lie outside the 11 by 6 placement grid. */
bool both_axes_outside_placement(int8_t x, int8_t y)
{
    bool x_outside = (x < 0 || x >= PLACEMENT_WIDTH);
    bool y_outside = (y < 0 || y >= PLACEMENT_HEIGHT);
    return x_outside && y_outside;
}

/* Try to claim one cell in the placement grid for a combatant slot. */
bool claim_placement_cell(struct grid *grid, uint8_t slot, int8_t cell_x, int8_t cell_y,
                          int8_t origin_x, int8_t origin_y, uint8_t pass)
{
    if (cell_x < 0 || cell_y < 0 || cell_x >= PLACEMENT_WIDTH || cell_y >= PLACEMENT_HEIGHT)
        return false;

    uint8_t side = placement_active_side;
    if (!placement_availability[side][pass][cell_y][cell_x])
        return false;

    combat_slots[slot].x = (int8_t)(cell_x + 6 * origin_x + 5 * origin_y + ORIGIN_OFFSET_X);
    combat_slots[slot].y = (int8_t)(cell_y + 5 * origin_y + ORIGIN_OFFSET_Y);

    uint8_t occupant = 0;
    uint8_t best_terrain = 0;
    scan_slot_shape_step(grid, combat_slots[slot].actor, 8, &occupant, &best_terrain);

    if (occupant != 0 || best_terrain == 0 ||
        tile_info_table[best_terrain].movement_cost == BLOCKED_WEIGHT) {
        return false;
    }

    placement_availability[side][pass][cell_y][cell_x] = 0;
    return true;
}

/* Ring search cursor state used while placing one combatant. */
struct ring_search {
    bool first_ring;
    bool exhausted;
    bool found;
    bool outside;
    uint8_t state;
    uint8_t direction;
    uint8_t facing;
    uint8_t ring;
    uint8_t pass;
    uint8_t step_length;
    uint8_t step_count;
    int8_t base_x;
    int8_t base_y;
    int8_t pos_x;
    int8_t pos_y;
    int8_t origin_x;
    int8_t origin_y;
};

/* Return the step vector for a quadrant offset from the current search direction. */
static void step_vector(uint8_t direction, int turns, int8_t *dx, int8_t *dy)
{
    uint8_t facing = placement_quadrant_facings[(direction + turns) % 4];
    *dx = direction_dx[facing];
    *dy = direction_dy[facing];
}

/* Advance the ring walk cursor by one step along its current side. */
static void advance_ring_cursor(struct ring_search *s)
{
    uint8_t side = placement_active_side;
    uint8_t row = placement_facing_rows[side];
    s->direction = (uint8_t)(placement_pass_directions[row][s->pass] >> 1);

    if (s->state == STATE_START_RING) {
        int8_t dx = 0;
        int8_t dy = 0;
        step_vector(s->direction, 2, &dx, &dy);
        int table_row = (s->pass > 0) ? 1 : 0;
        s->base_x = (int8_t)(placement_base_x[table_row][s->direction] + s->ring * dx);
        s->base_y = (int8_t)(placement_base_y[table_row][s->direction] + s->ring * dy);
        s->pos_x = s->base_x;
        s->pos_y = s->base_y;
        s->step_length = 1;
        s->state = STATE_FIRST_SIDE;
        s->step_count = 1;
        return;
    }

    if (s->state != STATE_FIRST_SIDE && s->state != STATE_SECOND_SIDE)
        return;

    bool first_side = (s->state == STATE_FIRST_SIDE);
    int8_t dx = 0;
    int8_t dy = 0;
    step_vector(s->direction, first_side ? 1 : 3, &dx, &dy);
    s->pos_x = (int8_t)(s->base_x + s->step_length * dx);
    s->pos_y = (int8_t)(s->base_y + s->step_length * dy);
    s->state = first_side ? STATE_SECOND_SIDE : STATE_FIRST_SIDE;
    if (!first_side)
        s->step_length = (uint8_t)(s->step_length + 1);
    s->step_count = (uint8_t)(s->step_count + 1);
}

/* Probe an adjacent map square from the party position for placement pass switching. */
static bool probe_party_neighbor(const struct game_state *game, uint8_t index, uint8_t *facing_out)
{
    uint8_t side = placement_active_side;
    uint8_t row = placement_facing_rows[side];
    *facing_out = placement_probe_facings[row][index];

    if (current_game.unknown_a > 1)
        return false;

    int8_t cell_x = (int8_t)(game->party.x + placement_map_origin_x[side]);
    int8_t cell_y = (int8_t)(game->party.y + placement_map_origin_y[side]);
    return lookup_shared_side_code(game, cell_x, cell_y, (enum direction)*facing_out) == 1;
}

/* Advance to the next placement ring when a side finishes or leaves one axis. */
static void maybe_advance_ring(const struct game_state *game, struct ring_search *s)
{
    if (s->state <= STATE_START_RING)
        return;

    bool one_axis_out = s->outside && !both_axes_outside_placement(s->pos_x, s->pos_y);
    uint8_t side = placement_active_side;
    bool limit_hit = s->first_ring
        ? (s->step_count >= placement_step_limits[side])
        : (s->step_count > MAX_RING_STEPS_AFTER_FIRST);

    if (!one_axis_out && !limit_hit)
        return;

    s->ring = (uint8_t)(s->ring + 1);
    if (side == 0 && (placement_facing_rows[0] & 1) != 0 && s->pass == 0 && s->ring == 1) {
        bool missed = false;
        for (uint8_t i = 1; i <= 3; i++) {
            uint8_t facing = 0;
            if (!probe_party_neighbor(game, i, &facing))
                missed = true;
        }
        if (missed)
            s->ring = (uint8_t)(s->ring + 1);
    }

    s->state = STATE_START_RING;
    s->first_ring = false;
}

/* Switch to the next placement pass when both coordinates leave the 11 by 6 grid. */
static void maybe_advance_pass(const struct game_state *game, struct ring_search *s)
{
    if (!s->outside || !both_axes_outside_placement(s->pos_x, s->pos_y))
        return;

    s->found = false;
    s->state = 0;
    while (s->pass < 3 && s->state != STATE_START_RING) {
        s->pass = (uint8_t)(s->pass + 1);
        uint8_t facing = 0;
        if (probe_party_neighbor(game, s->pass, &facing))
            continue;

        uint8_t side = placement_active_side;
        s->origin_x = (int8_t)(placement_map_origin_x[side] + direction_dx[facing]);
        s->origin_y = (int8_t)(placement_map_origin_y[side] + direction_dy[facing]);
        s->ring = 0;
        s->state = STATE_START_RING;
    }

    if (s->state != STATE_START_RING)
        s->exhausted = true;
}

/* Search expanding rings across placement passes for a valid cell for slot. */
bool search_placement_rings(const struct game_state *game, uint8_t slot)
{
    uint8_t side = placement_active_side;
    struct ring_search s = {
        .first_ring = true,
        .state = STATE_START_RING,
        .origin_x = placement_map_origin_x[side],
        .origin_y = placement_map_origin_y[side]
    };

    do {
        advance_ring_cursor(&s);
        s.outside = (s.pos_x < 0 || s.pos_y < 0 ||
                     s.pos_x >= PLACEMENT_WIDTH || s.pos_y >= PLACEMENT_HEIGHT);
        maybe_advance_ring(game, &s);
        maybe_advance_pass(game, &s);
        if (!s.outside) {
            s.found = claim_placement_cell(game->battlefield, slot, s.pos_x, s.pos_y,
                                           s.origin_x, s.origin_y, s.pass);
        }
    } while (!s.found && !s.exhausted);

    return !s.exhausted;
}

/* Initialize the placement availability tables for both sides from the party facing. */
static void init_placement_tables(const struct game_state *game)
{
    placement_map_origin_x[0] = 0;
    placement_map_origin_y[0] = 0;
    placement_facing_rows[0] = (uint8_t)(game->party.facing >> 1);

    int16_t approach = (int16_t)game->encounter.variables.approach_remaining;
    placement_map_origin_x[1] = (int8_t)(direction_dx[game->party.facing] * approach);
    placement_map_origin_y[1] = (int8_t)(direction_dy[game->party.facing] * approach);
    placement_facing_rows[1] = (uint8_t)(((game->party.facing + 4) % 8) >> 1);

    for (uint8_t side = 0; side <= 1; side++)
        placement_step_limits[side] = (uint8_t)((side_active_character_count[side] + 1) >> 1);

    for (uint8_t side = 0; side <= 1; side++) {
        for (uint8_t pass = 0; pass < PLACEMENT_PASSES; pass++) {
            uint8_t row = (pass == 1) ? 4 : placement_facing_rows[side];
            for (int y = 0; y < PLACEMENT_HEIGHT; y++) {
                for (int x = 0; x < PLACEMENT_WIDTH; x++) {
                    int8_t lo = placement_x_bounds[row][y][0];
                    int8_t hi = placement_x_bounds[row][y][1];
                    placement_availability[side][pass][y][x] = (x >= lo && x <= hi) ? 1 : 0;
                }
            }
        }
    }
}

/* Save a corpse marker at a newly placed inactive member's tile. */
static void record_initial_marker(struct grid *grid, struct character *member,
                                  int8_t x, int8_t y)
{
    combat_marker_count = (uint8_t)(combat_marker_count + 1);
    uint8_t idx = combat_marker_count;
    combat_markers[idx].saved_terrain = grid->terrain[y][x];
    grid->terrain[y][x] = TERRAIN_CORPSE_FALLBACK;
    combat_markers[idx].actor = member;
    combat_markers[idx].x = x;
    combat_markers[idx].y = y;
}

/* Populate combatant slots for every member on the party list before battle begins. */
void populate_combatant_slots(struct game_state *game)
{
    struct grid *grid = game->battlefield;
    count_active_characters_by_side(&game->party);

    for (int i = 1; i <= MAX_COMBAT_SLOT_CLEAR; i++)
        combat_slots[i].shape = 0;
    rebuild_combat_occupancy(grid);
    init_placement_tables(game);

    uint8_t slot = 1;
    grid->slot_count = 1;
    struct character *prev = game->party.members;
    struct character *member = game->party.members;

    while (member != NULL) {
        consume_pending_key();
        combat_slots[slot].actor = member;
        placement_active_side = (uint8_t)member->combat_side;
        combat_slots[slot].number = slot;
        combat_slots[slot].shape = (uint8_t)(member->combat_shape_flags & SHAPE_MASK_POPULATE);

        if (search_placement_rings(game, slot)) {
            prev = member;
            if (member->active_in_combat == 0) {
                combat_slots[slot].shape = 0;
                if (!current_vm.force_combat_flag && member->combat->beyond_party == 0) {
                    record_initial_marker(grid, member,
                                          combat_slots[slot].x, combat_slots[slot].y);
                }
            }
            rebuild_combat_occupancy(grid);
            slot = (uint8_t)(slot + 1);
            grid->slot_count = (uint8_t)(grid->slot_count + 1);
        } else {
            combat_slots[slot].shape = 0;
            if (member->combat->beyond_party == 1) {
                combat_slots[slot].actor = NULL;
                game->party.active = member;
                unlink_and_release_active_member(game, false, true);
                member = prev;
            } else {
                prev = member;
                slot = (uint8_t)(slot + 1);
                grid->slot_count = (uint8_t)(grid->slot_count + 1);
            }
        }
        member = member->next;
    }

    if (prev != NULL)
        prev->next = NULL;
}

/* Restore any saved corpse markers matching actor, and mark destination if unoccupied. */
static void update_corpse_markers_for_move(struct grid *grid, struct character *actor,
                                           int8_t x, int8_t y, uint8_t *terrain_out)
{
    uint8_t count = combat_marker_count;
    for (uint8_t i = 1; i <= count; i++) {
        if (combat_markers[i].actor == actor) {
            if (combat_markers[i].saved_terrain != TERRAIN_CORPSE_FALLBACK)
                *terrain_out = combat_markers[i].saved_terrain;
            memset(&combat_markers[i], 0, sizeof(combat_markers[i]));
        }
    }

    bool found = false;
    count = combat_marker_count;
    for (uint8_t i = 1; i <= count; i++) {
        if (combat_markers[i].actor != NULL &&
            combat_markers[i].x == x && combat_markers[i].y == y) {
            found = true;
        }
    }

    if (!found)
        grid->terrain[y][x] = *terrain_out;
}

/* Place actor's shape at (x, y) if clear, update markers, and rebuild occupancy. */
bool try_place_combat_slot(struct grid *grid, struct character *actor,
                           int8_t x, int8_t y, bool update_markers)
{
    if (game_state_current->mode != MODE_COMBAT)
        return true;

    uint8_t slot = find_combat_slot_index(grid, actor);
    combat_slots[slot].shape = (uint8_t)(actor->combat_shape_flags & SHAPE_MASK_PLACEMENT);
    combat_slots[slot].x = x;
    combat_slots[slot].y = y;

    uint8_t occupant = 0;
    uint8_t best_terrain = 0;
    scan_slot_shape_step(grid, actor, 8, &occupant, &best_terrain);

    if (occupant != 0 || best_terrain == 0 ||
        tile_info_table[best_terrain].movement_cost == BLOCKED_WEIGHT) {
        combat_slots[slot].shape = 0;
        return false;
    }

    if (update_markers && actor->combat->beyond_party == 0)
        update_corpse_markers_for_move(grid, actor, x, y, &best_terrain);

    rebuild_combat_occupancy(grid);
    return true;
}
