#include "../common/runtime.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>









enum {
    CLOUD_TILE = 0x1E,
    OVERLAY_TILE = 0x1F,
    CLOUD_DIRECTION_COUNT = 4,
    CLOUD_EFFECT_ID = 0x28,
    COUGH_EFFECT_ID = 0x1E,
    NAUSEA_EFFECT_ID = 0x1F,
    FIREBALL_ALT_SPELL_ID = 0x40,
    FIREBALL_RADIUS = 2,
    FIREBALL_DAMAGE_FLAGS = 9,
    LIGHTNING_DAMAGE_FLAGS = 0x0C,
    LIGHTNING_SAVE_CATEGORY = 4,
    IMPASSABLE_TERRAIN = 0xFF,
    CLOUD_ARMOR_THRESHOLD = 0x34,
    CLOUD_ARMOR_FLOOR = 0x32,
    CLOUD_MESSAGE_COLOR = 10,
    AREA_SPELL_DISPLAY_TILE = 8,
    LIGHTNING_SPRITE_SLOT = 0x13,
    LIGHTNING_FLIGHT_SPRITE_KIND = 4,
    LIGHTNING_FLIGHT_SPEED = 50,
    LIGHTNING_BOLT_LENGTH = 8,
    WAND_LIGHTNING_LENGTH = 3,
    WAND_LIGHTNING_DAMAGE = 20,
    SHORT_RAY_MAX_DISTANCE = 8,
    SHORT_RAY_STEP_PENALTY = 8,
    CLOUD_BLOCKING_EFFECT_32 = 0x20,  /* meaning not known yet */
    CLOUD_BLOCKING_EFFECT_111 = 0x6F, /* meaning not known yet */
    CLOUD_BLOCKING_EFFECT_125 = 0x7D  /* meaning not known yet */
};

/* Handle Stinking Cloud state expiry/recovery on a target character. */
void stinking_cloud_target_state_callback(uint8_t mode, struct effect *node,
                                          struct character *target, uint8_t effect_id)
{
    (void)mode;
    (void)node;
    (void)effect_id;

    if (target->combat->item_commands != 0) {
        show_character_message(target, game_text(TEXT_STINKING_CLOUD_RECOVERS),
                                      CLOUD_MESSAGE_COLOR, 1);
    }

    target->combat->item_commands = 0;
    target->combat->count_spells = 0;

    rebuild_equipment_and_derived_fields(target);
    if (target->alternate_armor_rating <= CLOUD_ARMOR_THRESHOLD)
        target->alternate_armor_rating = CLOUD_ARMOR_FLOOR;
    else
        target->alternate_armor_rating = (uint8_t)(target->alternate_armor_rating - 2);
    target->armor_rating = target->alternate_armor_rating;

    if (target == current_game.party.active)
        draw_combatant_status_box(target);
}

/* Find the column of a cloud cell in the given direction. */
static int16_t cloud_offset_x(uint8_t origin_x, uint8_t dir)
{
    return (int16_t)((int8_t)origin_x + (int8_t)direction_dx[dir]);
}

/* Find the row of a cloud cell in the given direction. */
static int16_t cloud_offset_y(uint8_t origin_y, uint8_t dir)
{
    return (int16_t)((int8_t)origin_y + (int8_t)direction_dy[dir]);
}

/* Add a cloud, counting the caster's existing clouds except for the last in the list. */
static struct map_object *append_cloud_node(uint8_t *owned_count_out)
{
    struct map_object *node = calloc(1, sizeof(*node));
    uint8_t count = 0;

    if (map_object_list == NULL) {
        map_object_list = node;
    } else {
        struct map_object *tail = map_object_list;
        while (tail->next != NULL) {
            if (tail->key == current_game.party.active)
                count = (uint8_t)(count + 1);
            tail = tail->next;
        }
        tail->next = node;
    }

    *owned_count_out = count;
    return node;
}

/* Recover the terrain tile underneath an existing overlapping cloud cell. */
static uint8_t resolve_under_cloud_tile(const struct map_object *current,
                                        uint8_t cell_index, uint8_t tile)
{
    uint8_t dir = cell_delta_index[cell_index];
    int16_t tx = cloud_offset_x((uint8_t)aim_target_x, dir);
    int16_t ty = cloud_offset_y((uint8_t)aim_target_y, dir);

    for (const struct map_object *scan = map_object_list; scan != NULL; scan = scan->next) {
        if (scan == current)
            continue;
        for (uint8_t i = 0; i < CLOUD_DIRECTION_COUNT; ++i) {
            if (scan->cell_used[i] == 0)
                continue;
            uint8_t scan_dir = cell_delta_index[i];
            int16_t sx = cloud_offset_x(scan->x, scan_dir);
            int16_t sy = cloud_offset_y(scan->y, scan_dir);
            if (sx == tx && sy == ty && scan->saved_terrain[i] != CLOUD_TILE)
                tile = scan->saved_terrain[i];
        }
    }
    return tile;
}

/* Recover the terrain tile underneath an overlay terrain entry. */
static uint8_t resolve_under_overlay_tile(uint8_t cell_index, uint8_t tile)
{
    uint8_t dir = cell_delta_index[cell_index];
    int16_t tx = cloud_offset_x((uint8_t)aim_target_x, dir);
    int16_t ty = cloud_offset_y((uint8_t)aim_target_y, dir);

    for (uint8_t i = 0; i < combat_marker_count; ++i) {
        if ((int8_t)combat_markers[i + 1].x == tx &&
            (int8_t)combat_markers[i + 1].y == ty) {
            tile = combat_markers[i + 1].saved_terrain;
        }
    }
    return tile;
}

/* Create a four-cell Stinking Cloud at the spell origin and expose occupants to it. */
void cast_stinking_cloud(void)
{
    spell_area_effect_active = 1;
    uint8_t level = select_spell_caster_level(current_game.current_spell);
    uint8_t owned_count = 0;
    struct map_object *node = append_cloud_node(&owned_count);
    uint8_t packed_param = (uint8_t)((owned_count << 4) + level);

    effect_list_append(current_game.party.active, CLOUD_EFFECT_ID, level, packed_param, 1);

    node->key = current_game.party.active;
    node->type = owned_count;
    node->x = (uint8_t)aim_target_x;
    node->y = (uint8_t)aim_target_y;

    uint8_t slot_ids[CLOUD_DIRECTION_COUNT] = { 0 };
    for (uint8_t i = 0; i < CLOUD_DIRECTION_COUNT; ++i) {
        uint8_t dir = cell_delta_index[i];
        int16_t x = cloud_offset_x((uint8_t)aim_target_x, dir);
        int16_t y = cloud_offset_y((uint8_t)aim_target_y, dir);
        uint8_t tile = 0;

        read_bounded_combat_map_and_slot_cell_bytes(x, y, &slot_ids[i], &tile);
        node->cell_used[i] = (tile > 0 && tile_info_table[tile].movement_cost < IMPASSABLE_TERRAIN) ? 1 : 0;

        if (tile == CLOUD_TILE)
            tile = resolve_under_cloud_tile(node, i, tile);
        else if (tile == OVERLAY_TILE)
            tile = resolve_under_overlay_tile(i, tile);

        node->saved_terrain[i] = tile;
        if (node->cell_used[i] != 0)
            current_game.battlefield->terrain[y][x] = CLOUD_TILE;
    }

    show_character_message(current_game.party.active, game_text(TEXT_STINKING_CLOUD_CAST),
                                  CLOUD_MESSAGE_COLOR, 0);
    redraw_combat_viewport((uint8_t)aim_target_x, (uint8_t)aim_target_y, 0xFF, AREA_SPELL_DISPLAY_TILE);
    delay_by_calibration();
    clear_mode_text_rectangle();

    for (uint8_t i = 0; i < CLOUD_DIRECTION_COUNT; ++i) {
        if (slot_ids[i] > 0)
            apply_cough_or_nausea_effect_after_save(combat_slots[slot_ids[i]].actor);
    }
}

/* Cast Fireball (or the alternate 1d3*2+1 variant) over the target square's radius. */
void cast_fireball(void)
{
    spell_area_effect_active = 1;
    uint8_t dice_count = (current_game.current_spell == FIREBALL_ALT_SPELL_ID)
        ? (uint8_t)(roll_dice(1, 3, &poolrad_random_seed) * 2 + 1)
        : select_spell_caster_level(current_game.current_spell);

    if ((&current_game.encounter)->area.picture_mode == 0) {
        build_and_sort_combat_candidates(current_game.battlefield, 
            (uint8_t)aim_target_x, (uint8_t)aim_target_y, FIREBALL_RADIUS, 0xFF, 1);
        for (uint8_t i = 1; i <= combat_candidate_count; ++i)
            spell_target_list[i] = combat_slots[combat_candidates[i].slot].actor;
        spell_target_count = combat_candidate_count;
    }

    redraw_combat_viewport((uint8_t)aim_target_x, (uint8_t)aim_target_y, 0, AREA_SPELL_DISPLAY_TILE);
    uint8_t damage = latch_dice_count_and_roll(dice_count, 6);
    apply_spell_to_target_list(current_game.current_spell, 0, 0, damage, FIREBALL_DAMAGE_FLAGS, "");
}

/* Damage the occupant of a battlefield square after a saving throw, reporting solid walls. */
void apply_square_damage_after_save(uint8_t x, uint8_t y, uint8_t damage,
                                    uint8_t save_category, bool *hit_wall)
{
    uint8_t slot_id = 0;
    uint8_t tile = 0;

    *hit_wall = false;
    read_bounded_combat_map_and_slot_cell_bytes(x, y, &slot_id, &tile);
    if (tile > 0 && tile_info_table[tile].movement_cost == IMPASSABLE_TERRAIN)
        *hit_wall = true;

    if (slot_id == 0)
        return;

    struct character *target = combat_slots[slot_id].actor;
    current_game.damage_flags = LIGHTNING_DAMAGE_FLAGS;
    uint8_t saved = roll_and_test_indexed_save_threshold(target, save_category, 0);
    apply_effect_scaled_damage(&current_game, target, damage, 2, saved);
    populate_projectile_sprites(LIGHTNING_SPRITE_SLOT);
    current_game.damage_flags = 0;
}

/* Initialize a ray segment continuing past the target point along the current direction. */
static void setup_ray_segment(struct line_record *ray, uint8_t src_x, uint8_t src_y,
                              int8_t dir_sign, uint8_t remaining)
{
    int16_t dx = (int16_t)((int8_t)(uint8_t)aim_target_x - (int8_t)src_x);
    int16_t dy = (int16_t)((int8_t)(uint8_t)aim_target_y - (int8_t)src_y);
    memset(ray, 0, sizeof(*ray));
    ray->start_x = (int8_t)(uint8_t)aim_target_x;
    ray->start_y = (int8_t)(uint8_t)aim_target_y;
    ray->end_x = (int16_t)(ray->start_x + dx * dir_sign * remaining);
    ray->end_y = (int16_t)(ray->start_y + dy * dir_sign * remaining);
    init_line_record(ray);
}

/* Advance the ray until the occupant changes, terrain stops it, or it runs out of steps. */
static void advance_area_ray(struct line_record *ray, uint8_t previous_slot, uint8_t remaining,
                             uint8_t *slot_out, uint8_t *tile_out)
{
    if (ray->start_x == ray->end_x && ray->start_y == ray->end_y)
        return;

    for (;;) {
        bool advanced = advance_line_record(ray);
        read_bounded_combat_map_and_slot_cell_bytes(
            (uint8_t)ray->current_x, (uint8_t)ray->current_y, slot_out, tile_out);
        if (!advanced)
            return;
        if (*slot_out > 0 && *slot_out != previous_slot)
            return;
        if (*tile_out == 0 || tile_info_table[*tile_out].movement_cost > 1)
            return;
        if (ray->weighted_steps >= remaining)
            return;
    }
}

/* Reverse the ray at a wall, optionally charging extra steps for a short ray. */
static void bounce_area_ray(struct line_record *ray, uint8_t src_x, uint8_t src_y,
                            int8_t *dir_sign, bool *charge_short_ray, uint8_t *previous_slot)
{
    struct line_record back;
    aim_target_x = (int8_t)ray->current_x;
    aim_target_y = (int8_t)ray->current_y;
    memset(&back, 0, sizeof(back));
    back.start_x = (int8_t)(uint8_t)aim_target_x;
    back.start_y = (int8_t)(uint8_t)aim_target_y;
    back.end_x = (int8_t)src_x;
    back.end_y = (int8_t)src_y;
    init_line_record(&back);
    while (advance_line_record(&back))
        ;

    if (*charge_short_ray && back.weighted_steps <= SHORT_RAY_MAX_DISTANCE)
        ray->weighted_steps = (uint8_t)(ray->weighted_steps + SHORT_RAY_STEP_PENALTY);

    *dir_sign = (int8_t)(-*dir_sign);
    *charge_short_ray = false;
    *previous_slot = 0;
}

/* Trace a spell ray from the target square, reversing direction at walls. */
void trace_and_apply_line_area_effect(uint8_t length, uint8_t damage,
                                      uint8_t save_category, bool charge_short_ray)
{
    uint8_t previous_slot = 0;
    uint8_t terrain_tile = 0;
    int8_t dir_sign = 1;

    populate_projectile_sprites(LIGHTNING_SPRITE_SLOT);
    read_bounded_combat_map_and_slot_cell_bytes(
        (uint8_t)aim_target_x, (uint8_t)aim_target_y, &previous_slot, &terrain_tile);

    uint8_t src_x = (uint8_t)get_combatant_x(current_game.party.active);
    uint8_t src_y = (uint8_t)get_combatant_y(current_game.party.active);
    if (src_x == (uint8_t)aim_target_x && src_y == (uint8_t)aim_target_y)
        return;

    uint8_t remaining = (uint8_t)(length * 2);
    spell_area_effect_active = 1;

    while (remaining > 0) {
        struct line_record ray;
        setup_ray_segment(&ray, src_x, src_y, dir_sign, remaining);

        for (;;) {
            uint8_t prev_x = (uint8_t)ray.current_x;
            uint8_t prev_y = (uint8_t)ray.current_y;
            uint8_t next_slot = 0;
            bool hit_wall = false;

            advance_area_ray(&ray, previous_slot, remaining, &next_slot, &terrain_tile);
            previous_slot = next_slot;
            if (terrain_tile == 0)
                remaining = 0;

            animate_projectile_flight(
                prev_x, prev_y, (uint8_t)ray.current_x, (uint8_t)ray.current_y,
                LIGHTNING_FLIGHT_SPRITE_KIND, LIGHTNING_FLIGHT_SPEED);
            apply_square_damage_after_save(
                (uint8_t)ray.current_x, (uint8_t)ray.current_y, damage, save_category, &hit_wall);

            if (hit_wall)
                bounce_area_ray(&ray, src_x, src_y, &dir_sign, &charge_short_ray,
                                &previous_slot);

            remaining = (ray.weighted_steps < remaining)
                ? (uint8_t)(remaining - ray.weighted_steps)
                : 0;
            if (hit_wall || remaining == 0)
                break;
        }
    }

    spell_area_effect_active = 0;
}

/* Strike the target square with Lightning Bolt, then send the bolt onward. */
void cast_lightning_bolt(void)
{
    uint8_t level = select_spell_caster_level(current_game.current_spell);
    uint8_t damage = roll_dice(level, 6, &poolrad_random_seed);
    bool hit_wall = false;

    apply_square_damage_after_save(
        (uint8_t)aim_target_x, (uint8_t)aim_target_y, damage, LIGHTNING_SAVE_CATEGORY, &hit_wall);
    trace_and_apply_line_area_effect(LIGHTNING_BOLT_LENGTH, damage, LIGHTNING_SAVE_CATEGORY, true);
}

/* Strike the target square with wand lightning, then send a weaker bolt onward. */
void cast_wand_lightning_effect(void)
{
    uint8_t damage = (uint8_t)(roll_dice(1, 6, &poolrad_random_seed) + WAND_LIGHTNING_DAMAGE);
    bool hit_wall = false;

    apply_square_damage_after_save(
        (uint8_t)aim_target_x, (uint8_t)aim_target_y, damage, LIGHTNING_SAVE_CATEGORY, &hit_wall);
    trace_and_apply_line_area_effect(WAND_LIGHTNING_LENGTH, WAND_LIGHTNING_DAMAGE,
                                     LIGHTNING_SAVE_CATEGORY, false);
}

/* Apply coughing or nausea if an active combatant stands in a Stinking Cloud and lacks immunity. */
void apply_cough_or_nausea_effect_after_save(struct character *target)
{
    static const uint8_t blocking_effects[] = {
        COUGH_EFFECT_ID, NAUSEA_EFFECT_ID, CLOUD_BLOCKING_EFFECT_32,
        CLOUD_BLOCKING_EFFECT_111, CLOUD_BLOCKING_EFFECT_125
    };
    uint8_t out_slot = 0;
    uint8_t tile = 0;

    if (target->active_in_combat == 0)
        return;

    scan_slot_shape_step(current_game.battlefield, target, 8, &out_slot, &tile);
    if (tile != CLOUD_TILE)
        return;

    struct effect *found = NULL;
    for (size_t i = 0; i < sizeof(blocking_effects) / sizeof(blocking_effects[0]); ++i) {
        if (effect_list_find(target, blocking_effects[i], &found))
            return;
    }

    uint8_t saved = roll_and_test_indexed_save_threshold(target, 0, 0);
    if (saved != 0) {
        attach_effect_with_replacement(
            target, COUGH_EFFECT_ID, 1, 0xFF, 0, false, saved != 0,
            game_text(TEXT_CLOUD_COUGHS));
        effect_dispatch(COUGH_EFFECT_ID, target, found, 0);
    } else {
        uint16_t duration = (uint16_t)(roll_dice(1, 4, &poolrad_random_seed) + 1);
        attach_effect_with_replacement(
            target, NAUSEA_EFFECT_ID, duration, 0xFF, 0, false, saved != 0,
            game_text(TEXT_CLOUD_NAUSEATED));
        effect_dispatch(NAUSEA_EFFECT_ID, target, found, 0);
    }
}
