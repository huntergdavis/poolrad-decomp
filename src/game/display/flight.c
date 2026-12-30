#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum {
    PROJ_SPRITE_HEIGHT = 24,
    PROJ_SPRITE_WIDTH = 3,
    MAX_PATH_STEPS = 148,
    SPRITE_SLOT_MIN = 1,
    SPRITE_SLOT_MAX = 3,
    SPRITE_CELL_STEP = 3,
    SPRITE_WINDOW_MAX = 18,
    DIRECTION_NONE = 8
};

/* Return -1, 0, or +1 for the sign of value. */
int16_t signed_word_sign(int16_t value)
{
    if (value < 0)
        return -1;
    if (value > 0)
        return 1;
    return 0;
}

static int16_t line_word_difference(int16_t end, int16_t start)
{
    uint16_t bits = (uint16_t)((int32_t)end - start);
    return bits <= INT16_MAX ? (int16_t)bits : (int16_t)((int32_t)bits - INT32_C(65536));
}

/* Initialize a Bresenham line-stepping record from its start and end coordinates. */
void init_line_record(struct line_record *line)
{
    int16_t dx = line_word_difference(line->end_x, line->start_x);
    int16_t dy = line_word_difference(line->end_y, line->start_y);
    line->weighted_steps = 0;
    /* The absolute value of the minimum signed word stays 0x8000. */
    line->x_span = dx == INT16_MIN ? dx : (int16_t)abs(dx);
    line->y_span = dy == INT16_MIN ? dy : (int16_t)abs(dy);
    line->x_step = (int8_t)signed_word_sign(dx);
    line->y_step = (int8_t)signed_word_sign(dy);
    line->current_x = line->start_x;
    line->current_y = line->start_y;

    int16_t major = (line->x_span > line->y_span) ? line->x_span : line->y_span;
    int16_t minor = (line->x_span > line->y_span) ? line->y_span : line->x_span;
    line->decision = (int16_t)(2 * minor - major);
    line->diagonal_inc = (int16_t)(2 * (minor - major));
    line->straight_inc = (int16_t)(2 * minor);
}

/* Advance a line record by one step, store its direction code, and return true if it moved. */
bool advance_line_record(struct line_record *line)
{
    int8_t dx = 0;
    int8_t dy = 0;
    bool moved = false;

    if (line->x_span > line->y_span) {
        if (line->current_x != line->end_x) {
            dx = line->x_step;
            if (line->decision >= 0) {
                dy = line->y_step;
                line->current_y = (int16_t)(line->current_y + line->y_step);
                line->decision = (int16_t)(line->decision + line->diagonal_inc);
                line->weighted_steps = (uint8_t)(line->weighted_steps + 3u);
            } else {
                line->decision = (int16_t)(line->decision + line->straight_inc);
                line->weighted_steps = (uint8_t)(line->weighted_steps + 2u);
            }
            line->current_x = (int16_t)(line->current_x + line->x_step);
            moved = true;
        }
    } else {
        if (line->current_y != line->end_y) {
            dy = line->y_step;
            if (line->decision >= 0) {
                dx = line->x_step;
                line->current_x = (int16_t)(line->current_x + line->x_step);
                line->decision = (int16_t)(line->decision + line->diagonal_inc);
                line->weighted_steps = (uint8_t)(line->weighted_steps + 3u);
            } else {
                line->decision = (int16_t)(line->decision + line->straight_inc);
                line->weighted_steps = (uint8_t)(line->weighted_steps + 2u);
            }
            line->current_y = (int16_t)(line->current_y + line->y_step);
            moved = true;
        }
    }

    line->direction = step_direction_table[(dy + 1) * 3 + (dx + 1)];
    return moved;
}

/* Draw one bitmap slot from a three-slot sprite record onto the offscreen buffer and flush. */
void draw_sprite_record_slot(struct bitmap *const slots[3], uint8_t slot)
{
    if (slot < SPRITE_SLOT_MIN || slot > SPRITE_SLOT_MAX) {
        restore_video_mode();
        report_console_line(game_text(TEXT_INVALID_SPRITE_SLOT));
        quit_game();
        return;
    }

    struct bitmap *sprite = slots[slot - 1];
    if (!sprite)
        return;

    composite_sprite(offscreen_bitmap, sprite, 1, 0,
                     (int16_t)(sprite->anchor_y + 2),
                     (int16_t)(sprite->anchor_x + 2));
    flush_dirty_spans();
}

/* Copy (or horizontally mirror) a picture-pair bitmap into one frame slot of the projectile sprite. */
void copy_bitmap_to_sprite_slot(uint8_t row, uint8_t half, uint8_t slot, bool mirrored)
{
    if (!combat_bitmap_handle)
        return;

    uint16_t pixel_bytes = combat_bitmap_handle->frame_bytes;
    uint16_t mask_bytes = (display_layout_mode == LAYOUT_FOUR_BYTE_GROUPS)
                        ? (uint16_t)(pixel_bytes >> 2)
                        : pixel_bytes;
    struct bitmap *src = (half == 0) ? picture_pair_table[row].primary
                                     : picture_pair_table[row].secondary;
    if (!src)
        return;

    if (mirrored) {
        struct bitmap *temp = NULL;
        create_bitmap(&temp, PROJ_SPRITE_HEIGHT, PROJ_SPRITE_WIDTH, 1, 1);
        if (!temp)
            return;
        mirror_bitmap(src, temp);
        memcpy(&combat_bitmap_handle->pixels[slot * pixel_bytes], temp->pixels, pixel_bytes);
        if (temp->mask && combat_bitmap_handle->mask)
            memcpy(&combat_bitmap_handle->mask[slot * mask_bytes], temp->mask, mask_bytes);
        release_bitmap(&temp);
        return;
    }

    memcpy(&combat_bitmap_handle->pixels[slot * pixel_bytes], src->pixels, pixel_bytes);
    if (src->mask && combat_bitmap_handle->mask)
        memcpy(&combat_bitmap_handle->mask[slot * mask_bytes], src->mask, mask_bytes);
}

/* Populate the four animation frames of the projectile sprite from one picture-pair row. */
void populate_projectile_sprites(uint8_t row)
{
    copy_bitmap_to_sprite_slot(row, 0, 0, false);
    copy_bitmap_to_sprite_slot(row, 0, 1, true);
    copy_bitmap_to_sprite_slot(row, 1, 2, true);
    copy_bitmap_to_sprite_slot(row, 1, 3, false);
}

/* Draw the sprite at (px, py) with optional delay and restore the saved background. */
static void draw_and_restore_flight_sprite(int8_t px, int8_t py, uint8_t frame, uint8_t delay_ms)
{
    composite_sprite(offscreen_bitmap, combat_bitmap_handle, 5, frame, py, px);
    flush_dirty_spans();
    delay_milliseconds(delay_ms);
    composite_sprite(offscreen_bitmap, aux_background_bitmap, 0, 0, py, px);
}

/* Return true when (map_x, map_y) lies inside the active combat viewport. */
static bool point_in_combat_view(int8_t map_x, int8_t map_y)
{
    const struct grid *grid = game_state_ptr->battlefield;
    return is_viewport_cell_in_range((int8_t)(map_x - grid->view_x),
                                      (int8_t)(map_y - grid->view_y));
}

/* Trace the step directions from (src_x, src_y) to (dst_x, dst_y) in sub-cell steps. */
static uint8_t trace_flight_directions(int8_t src_x, int8_t src_y, int8_t dst_x, int8_t dst_y,
                                       uint8_t dirs[MAX_PATH_STEPS])
{
    struct line_record line;
    memset(dirs, DIRECTION_NONE, MAX_PATH_STEPS);
    memset(&line, 0, sizeof(line));
    line.start_x = (int16_t)(src_x * SPRITE_CELL_STEP);
    line.start_y = (int16_t)(src_y * SPRITE_CELL_STEP);
    line.end_x = (int16_t)(dst_x * SPRITE_CELL_STEP);
    line.end_y = (int16_t)(dst_y * SPRITE_CELL_STEP);
    init_line_record(&line);

    uint8_t count = 0;
    bool stop = false;
    while (!stop && count < MAX_PATH_STEPS) {
        stop = !advance_line_record(&line);
        dirs[count++] = line.direction;
    }
    return count;
}

/* Recenter the combat camera if either endpoint is off-screen before launching a projectile. */
static bool setup_flight_camera(int8_t src_x, int8_t src_y, int8_t dst_x, int8_t dst_y,
                                int8_t *cam_x, int8_t *cam_y)
{
    const struct grid *grid = game_state_ptr->battlefield;
    int8_t dx = (int8_t)(dst_x - src_x);
    int8_t dy = (int8_t)(dst_y - src_y);
    bool done;

    if (point_in_combat_view(src_x, src_y) && point_in_combat_view(dst_x, dst_y)) {
        done = true;
        *cam_x = (int8_t)(grid->view_x + 3);
        *cam_y = (int8_t)(grid->view_y + 3);
    } else if (abs(dx) <= 6 && abs(dy) <= 6) {
        done = true;
        *cam_x = (int8_t)(src_x + dx / 2);
        *cam_y = (int8_t)(src_y + dy / 2);
    } else {
        done = false;
        *cam_x = (int8_t)(grid->view_x + 3);
        *cam_y = (int8_t)(grid->view_y + 3);
    }

    redraw_combat_viewport(*cam_x, *cam_y, 0xFF, DIRECTION_NONE);
    return done;
}

/* Animate a projectile sprite along the traced path from (src_x, src_y) to (dst_x, dst_y). */
void animate_projectile_flight(int8_t src_x, int8_t src_y, int8_t dst_x, int8_t dst_y,
                               uint8_t frame_count, uint8_t delay_ms)
{
    uint8_t dirs[MAX_PATH_STEPS];
    uint8_t path_len = trace_flight_directions(src_x, src_y, dst_x, dst_y, dirs);
    if (path_len < 2)
        return;

    int8_t cam_x = 0;
    int8_t cam_y = 0;
    bool done = setup_flight_camera(src_x, src_y, dst_x, dst_y, &cam_x, &cam_y);
    uint8_t idx = 0;
    uint8_t frame = 0;
    int8_t acc_x = 0;
    int8_t acc_y = 0;
    const struct grid *grid = game_state_ptr->battlefield;

    for (;;) {
        int8_t px = (int8_t)((src_x - grid->view_x) * SPRITE_CELL_STEP + acc_x);
        int8_t py = (int8_t)((src_y - grid->view_y) * SPRITE_CELL_STEP + acc_y);
        int8_t orig_x = src_x;
        int8_t orig_y = src_y;
        bool off_screen = false;

        while (!off_screen && idx < path_len) {
            bool draw = (delay_ms > 0) || (px % 3 == 0) || (py % 3 == 0);
            if (draw) {
                draw_and_restore_flight_sprite(px, py, frame, delay_ms);
                frame++;
                if (frame >= frame_count)
                    frame = 0;
            }

            idx++;
            if (idx >= path_len)
                break;

            uint8_t dir = dirs[idx];
            int8_t sx = direction_step_x[dir];
            int8_t sy = direction_step_y[dir];
            px = (int8_t)(px + sx);
            py = (int8_t)(py + sy);

            if (px < 0 || px > SPRITE_WINDOW_MAX || py < 0 || py > SPRITE_WINDOW_MAX) {
                off_screen = true;
            } else {
                acc_x = (int8_t)(acc_x + sx);
                acc_y = (int8_t)(acc_y + sy);
                if (abs(acc_x) == 3) {
                    int8_t s = (int8_t)signed_word_sign(acc_x);
                    src_x = (int8_t)(src_x + s);
                    cam_x = (int8_t)(cam_x + s);
                    acc_x = 0;
                }
                if (abs(acc_y) == 3) {
                    int8_t s = (int8_t)signed_word_sign(acc_y);
                    src_y = (int8_t)(src_y + s);
                    cam_y = (int8_t)(cam_y + s);
                    acc_y = 0;
                }
            }
        }

        if (idx < path_len) {
            int8_t dx = (int8_t)signed_word_sign((int16_t)(src_x - orig_x));
            int8_t dy = (int8_t)signed_word_sign((int16_t)(src_y - orig_y));
            if (dx != 0) {
                if (src_x >= grid->view_x + 6)
                    cam_x = (int8_t)(src_x + 3);
                else if (src_x <= grid->view_x)
                    cam_x = (int8_t)(src_x - 3);
            }
            if (dy != 0) {
                if (src_y >= grid->view_y + 6)
                    cam_y = (int8_t)(src_y + 3);
                else if (src_y <= grid->view_y)
                    cam_y = (int8_t)(src_y - 3);
            }
            redraw_combat_viewport(cam_x, cam_y, 0xFF, DIRECTION_NONE);
        } else {
            done = true;
            if (!point_in_combat_view(dst_x, dst_y))
                redraw_combat_viewport(dst_x, dst_y, 3, DIRECTION_NONE);

            px = (int8_t)((dst_x - grid->view_x) * SPRITE_CELL_STEP);
            py = (int8_t)((dst_y - grid->view_y) * SPRITE_CELL_STEP);
            composite_sprite(offscreen_bitmap, combat_bitmap_handle, 5, frame, py, px);
            if (delay_ms > 0) {
                flush_dirty_spans();
                delay_milliseconds(delay_ms);
                composite_sprite(offscreen_bitmap, aux_background_bitmap, 0, 0, py, px);
            }
        }

        if (done)
            break;
    }

    flush_dirty_spans();
}

/* Select the projectile sprite for an item, launch sound, and animate its flight from source to target. */
void draw_projectile_flight(const struct character *source, const struct character *target,
                            const struct item *weapon)
{
    uint8_t dir = direction_between_actors(source, target);
    uint8_t base_row = 13;
    uint8_t frame_count = 1;
    uint8_t delay_ms = 10;
    uint8_t kind = weapon->type;

    if (kind == 9 || kind == 21 || kind == 28 || kind == 31 || kind == 73) {
        if ((dir & 1u) != 0) {
            if (dir == 3 || dir == 5)
                copy_bitmap_to_sprite_slot((uint8_t)(base_row + 1), 1, 0, dir == 5);
            else
                copy_bitmap_to_sprite_slot((uint8_t)(base_row + 1), 0, 0, dir == 7);
        } else {
            copy_bitmap_to_sprite_slot((uint8_t)(base_row + dir % 4),
                                       (uint8_t)(dir / 4), 0, false);
        }
    } else if (kind == 2 || kind == 7 || kind == 20) {
        populate_projectile_sprites((uint8_t)(base_row + 3));
        frame_count = 4;
        delay_ms = 50;
    } else if (kind == 85 || kind == 86) {
        populate_projectile_sprites((uint8_t)(base_row + 4));
        frame_count = 4;
        delay_ms = 50;
    } else {
        if (kind == 47)
            base_row++;
        copy_bitmap_to_sprite_slot((uint8_t)(base_row + 7), 0, 0, false);
        copy_bitmap_to_sprite_slot((uint8_t)(base_row + 7), 1, 1, false);
        frame_count = 2;
        delay_ms = 20;
    }

    sound_effect_stop(0);
    play_sound_effect(sound_missile_id);
    animate_projectile_flight(combat_actor_x(source), combat_actor_y(source),
                              combat_actor_x(target), combat_actor_y(target),
                              frame_count, delay_ms);
    play_sound_effect(sound_impact_id);
    sound_effect_stop(10);
}
