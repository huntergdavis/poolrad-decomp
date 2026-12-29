#include "../common/runtime.h"


#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum {
    CELL_ROWS = 8,
    DIRTY_TOP_ROW = 8,
    PLANE_COUNT = 4,
    DRAW_FLAG_MASK = 1,
    DRAW_FLAG_SAVE_BG = 4,
    GROUP_MASK_SPAN = 4,
    PORTRAIT_Y_OFFSET = 5
};

/* Scale a width-unit count to bytes for the given display layout. */
static uint16_t units_to_bytes(uint16_t units, enum display_layout layout)
{
    uint16_t bytes = (uint16_t)(units << 1);
    if (layout != LAYOUT_TWO_BYTE_UNITS)
        bytes = (uint16_t)(bytes << 1);
    return bytes;
}

/* Mark one destination row dirty and extend its minimum/maximum byte bounds. */
static void mark_dirty_start(uint16_t dest_row, uint16_t dest_offset, uint16_t left_coord)
{
    dirty_row_flags[dest_row] = 1;
    if ((uint16_t)dirty_row_start[dest_row] > dest_offset) {
        dirty_row_left[dest_row] = left_coord;
        dirty_row_start[dest_row] = dest_offset;
    }
}

/* Extend a dirty row's inclusive ending byte offset after drawing a span. */
static void mark_dirty_end(uint16_t dest_row, uint16_t end_offset)
{
    if (end_offset > dirty_row_end[dest_row])
        dirty_row_end[dest_row] = end_offset;
}

/* Blend a masked row span into dst, advancing source, destination, and optional shared mask offsets. */
static void blend_masked_span(const struct bitmap *src, struct bitmap *dst, uint16_t span_bytes,
                              bool shared_mask, uint16_t *src_off, uint16_t *dst_off,
                              uint16_t *mask_off, uint8_t *mask_run_left)
{
    /* Original entry test compares only the low byte of span_bytes as signed. */
    int8_t byte_limit = (int8_t)(span_bytes & 0xFFu);
    for (int8_t i = 1; i <= byte_limit; i++) {
        uint16_t active_mask = shared_mask ? *mask_off : *src_off;
        uint8_t mask = src->mask[active_mask];
        dst->pixels[*dst_off] = (uint8_t)((dst->pixels[*dst_off] & mask) | src->pixels[*src_off]);

        (*src_off)++;
        if (shared_mask) {
            (*mask_run_left)--;
            if (*mask_run_left == 0) {
                *mask_run_left = GROUP_MASK_SPAN;
                (*mask_off)++;
            }
        }
        (*dst_off)++;
    }
}

/* Draw a bitmap directly to video storage, or composite it onto the offscreen buffer at (x-1, y-1). */
void draw_bitmap(const struct bitmap *bmp, int16_t x, int16_t y, uint8_t mode)
{
    if (!bmp)
        return;

    if (mode != 0) {
        composite_sprite(offscreen_bitmap, bmp, 1, 0, (int16_t)(y - 1), (int16_t)(x - 1));
        flush_dirty_spans();
    } else {
        blit_bitmap_to_screen(bmp, x, y);
    }
}

/* Draw a bitmap directly at byte coordinates (x, y), optionally shifted down by five row groups. */
void draw_bitmap_at(const struct bitmap *bmp, uint8_t x, uint8_t y, bool offset_y)
{
    int16_t draw_y = offset_y ? (int16_t)(y + PORTRAIT_Y_OFFSET) : (int16_t)y;
    draw_bitmap(bmp, x, draw_y, 0);
}

/* Composite one frame of src into dst at row_group * 8, left_inset, marking dirty rows. */
void compose_bitmap_tile(struct bitmap *dst, const struct bitmap *src, uint8_t flags,
                         uint8_t frame_index, int16_t row_group, int16_t left_inset)
{
    if (!dst || !src)
        return;

    enum display_layout layout = (enum display_layout)display_layout_mode;
    if (layout != LAYOUT_TWO_BYTE_UNITS &&
        layout != LAYOUT_FOUR_BYTE_GROUPS &&
        layout != LAYOUT_FOUR_SEPARATE_BYTES)
        return;

    bool shared_mask = (layout == LAYOUT_FOUR_BYTE_GROUPS);
    bool use_mask = ((flags & DRAW_FLAG_MASK) != 0) && (src->mask != NULL);
    uint16_t dest_row = (uint16_t)(row_group << 3);
    uint16_t dest_offset = units_to_bytes((uint16_t)(dest_row * dst->width_units), layout);
    uint16_t row_bytes = units_to_bytes(src->width_units, layout);
    uint16_t left_skip = units_to_bytes((uint16_t)left_inset, layout);
    uint16_t right_skip = units_to_bytes((uint16_t)(dst->width_units - (left_inset + src->width_units)), layout);
    uint16_t left_coord = shared_mask ? (uint16_t)left_inset : left_skip;
    uint16_t src_offset = (uint16_t)(frame_index * src->frame_bytes);
    uint16_t mask_offset = shared_mask ? (uint16_t)(src_offset >> 2) : src_offset;
    uint8_t mask_run_left = GROUP_MASK_SPAN;

    for (uint16_t row = 0; row < src->height; row++) {
        dest_offset = (uint16_t)(dest_offset + left_skip);
        mark_dirty_start(dest_row, dest_offset, left_coord);

        if (use_mask) {
            blend_masked_span(src, dst, row_bytes, shared_mask,
                              &src_offset, &dest_offset, &mask_offset, &mask_run_left);
        } else {
            memcpy(&dst->pixels[dest_offset], &src->pixels[src_offset], row_bytes);
            src_offset = (uint16_t)(src_offset + row_bytes);
            dest_offset = (uint16_t)(dest_offset + row_bytes);
        }

        mark_dirty_end(dest_row, (uint16_t)(dest_offset - 1u));
        dest_offset = (uint16_t)(dest_offset + right_skip);
        dest_row++;
    }
}

struct sprite_clip {
    uint16_t src_left;
    uint16_t src_right;
    uint16_t dst_left;
    uint16_t dst_right;
    uint16_t src_offset;
    uint16_t dst_offset;
    uint16_t dest_row;
    uint16_t row_count;
};

/* Compute clipped source/destination bounds; return false if the sprite lies completely outside dst. */
static bool compute_sprite_clip(const struct bitmap *dst, const struct bitmap *src,
                                int16_t x, int16_t y, struct sprite_clip *clip)
{
    if (!clipping_enabled) {
        clip->src_left = 0;
        clip->src_right = 0;
        clip->src_offset = 0;
        clip->dest_row = (uint16_t)(y << 3);
        clip->dst_offset = (uint16_t)(clip->dest_row * dst->width_units);
        clip->dst_left = (uint16_t)x;
        clip->dst_right = (uint16_t)(dst->width_units - (x + src->width_units));
        clip->row_count = src->height;
        return true;
    }

    if (x < 0) {
        clip->src_left = (uint16_t)(-x);
        if (clip->src_left > src->width_units)
            return false;
        clip->dst_left = 0;
    } else {
        clip->src_left = 0;
        clip->dst_left = (uint16_t)x;
        if (clip->dst_left > dst->width_units)
            return false;
    }

    int32_t right_edge = (int32_t)x + (int32_t)src->width_units;
    if ((int32_t)dst->width_units >= right_edge) {
        clip->src_right = 0;
        clip->dst_right = (uint16_t)(dst->width_units - right_edge);
        if (clip->dst_right > dst->width_units)
            return false;
    } else {
        clip->src_right = (uint16_t)(right_edge - (int32_t)dst->width_units);
        if (clip->src_right > src->width_units)
            return false;
        clip->dst_right = 0;
    }

    if (y < 0) {
        int32_t skip_rows = (int32_t)(-y) * CELL_ROWS;
        clip->src_offset = (uint16_t)((int32_t)src->width_units * skip_rows);
        clip->dst_offset = 0;
        clip->dest_row = 0;
        if (skip_rows >= (int32_t)src->height)
            return false;
        clip->row_count = (uint16_t)(src->height - skip_rows);
    } else {
        int32_t start_row = (int32_t)y * CELL_ROWS;
        clip->src_offset = 0;
        clip->dest_row = (uint16_t)start_row;
        clip->dst_offset = (uint16_t)(clip->dest_row * dst->width_units);
        if ((int32_t)dst->height >= start_row + (int32_t)src->height) {
            clip->row_count = src->height;
        } else {
            if (start_row >= (int32_t)dst->height)
                return false;
            clip->row_count = (uint16_t)(dst->height - start_row);
        }
        if (clip->dst_offset >= dst->frame_bytes)
            return false;
    }

    return clip->row_count > 0 && clip->src_offset < src->frame_bytes;
}

/* Composite sprite rows into dst with optional clipping, masking, and background snapshot saving. */
void composite_sprite(struct bitmap *dst, const struct bitmap *src, uint8_t flags,
                      uint8_t frame_index, int16_t y, int16_t x)
{
    if (!dst || !src)
        return;

    enum display_layout layout = (enum display_layout)display_layout_mode;
    if (layout != LAYOUT_TWO_BYTE_UNITS &&
        layout != LAYOUT_FOUR_BYTE_GROUPS &&
        layout != LAYOUT_FOUR_SEPARATE_BYTES)
        return;

    struct sprite_clip clip;
    if (!compute_sprite_clip(dst, src, x, y, &clip))
        return;

    bool shared_mask = (layout == LAYOUT_FOUR_BYTE_GROUPS);
    bool use_mask = ((flags & DRAW_FLAG_MASK) != 0) && (src->mask != NULL);
    bool save_aux = ((flags & DRAW_FLAG_SAVE_BG) != 0) && (aux_background_bitmap != NULL);

    uint16_t left_coord = shared_mask ? clip.dst_left : units_to_bytes(clip.dst_left, layout);
    uint16_t span_bytes = units_to_bytes((uint16_t)(src->width_units - clip.src_left - clip.src_right), layout);
    uint16_t src_left = units_to_bytes(clip.src_left, layout);
    uint16_t src_right = units_to_bytes(clip.src_right, layout);
    uint16_t dst_left = units_to_bytes(clip.dst_left, layout);
    uint16_t dst_right = units_to_bytes(clip.dst_right, layout);
    uint16_t aux_offset = units_to_bytes(clip.src_offset, layout);
    uint16_t src_offset = (uint16_t)(aux_offset + frame_index * src->frame_bytes);
    uint16_t dst_offset = units_to_bytes(clip.dst_offset, layout);
    uint16_t mask_offset = (uint16_t)(src_offset >> 2);
    uint16_t mask_left = (uint16_t)(src_left >> 2);
    uint16_t mask_right = (uint16_t)(src_right >> 2);
    uint8_t mask_run_left = GROUP_MASK_SPAN;
    uint16_t dest_row = clip.dest_row;

    for (uint16_t row = 0; row < clip.row_count; row++) {
        dirty_row_flags[dest_row] = 1;
        src_offset = (uint16_t)(src_offset + src_left);
        if (shared_mask)
            mask_offset = (uint16_t)(mask_offset + mask_left);
        aux_offset = (uint16_t)(aux_offset + src_left);
        dst_offset = (uint16_t)(dst_offset + dst_left);

        mark_dirty_start(dest_row, dst_offset, left_coord);
        if (save_aux)
            memcpy(&aux_background_bitmap->pixels[aux_offset], &dst->pixels[dst_offset], span_bytes);
        aux_offset = (uint16_t)(aux_offset + span_bytes);

        if (use_mask) {
            blend_masked_span(src, dst, span_bytes, shared_mask,
                              &src_offset, &dst_offset, &mask_offset, &mask_run_left);
        } else {
            memcpy(&dst->pixels[dst_offset], &src->pixels[src_offset], span_bytes);
            src_offset = (uint16_t)(src_offset + span_bytes);
            dst_offset = (uint16_t)(dst_offset + span_bytes);
        }

        mark_dirty_end(dest_row, (uint16_t)(dst_offset - 1u));
        src_offset = (uint16_t)(src_offset + src_right);
        if (shared_mask)
            mask_offset = (uint16_t)(mask_offset + mask_right);
        aux_offset = (uint16_t)(aux_offset + src_right);
        dst_offset = (uint16_t)(dst_offset + dst_right);
        dest_row++;
    }
}

/* Transfer a bitmap directly to video storage at row_group * 8 and column col. */
void blit_bitmap_to_screen(const struct bitmap *bmp, int16_t col, int16_t row_group)
{
    if (!bmp)
        return;

    enum display_layout layout = (enum display_layout)display_layout_mode;
    uint16_t first_row = (uint16_t)(row_group << 3);
    int16_t last_row = (int16_t)(first_row + bmp->height - 1u);

    if (layout == LAYOUT_TWO_BYTE_UNITS || layout == LAYOUT_FOUR_SEPARATE_BYTES) {
        uint16_t row_bytes = units_to_bytes(bmp->width_units, layout);
        uint16_t col_byte = units_to_bytes((uint16_t)col, layout);
        uint16_t src_off = 0;

        for (int16_t row = (int16_t)first_row; row <= last_row; row++) {
            video_write_packed_row(layout, (uint16_t)row, col_byte, &bmp->pixels[src_off], row_bytes);
            src_off = (uint16_t)(src_off + row_bytes);
        }
        return;
    }

    if (layout == LAYOUT_FOUR_BYTE_GROUPS) {
        int16_t last_col = (int16_t)(col + bmp->width_units - 1u);
        uint16_t src_off = 0;

        video_begin_planar_write();
        for (int16_t row = (int16_t)first_row; row <= last_row; row++) {
            for (int16_t x = col; x <= last_col; x++) {
                for (uint8_t plane = 0; plane < PLANE_COUNT; plane++) {
                    video_write_planar_byte(plane, (uint16_t)row, x, bmp->pixels[src_off]);
                    src_off++;
                }
            }
        }
        video_end_planar_write();
    }
}

/* Flush all marked dirty spans from the offscreen bitmap to video storage and clear the dirty tables. */
void flush_dirty_spans(void)
{
    enum display_layout layout = (enum display_layout)display_layout_mode;

    if (offscreen_bitmap) {
        if (layout == LAYOUT_TWO_BYTE_UNITS || layout == LAYOUT_FOUR_SEPARATE_BYTES) {
            uint16_t margin = (layout == LAYOUT_FOUR_SEPARATE_BYTES) ? 4u : 2u;
            for (uint16_t row = 0; row < DIRTY_ROW_COUNT; row++) {
                if (!dirty_row_flags[row])
                    continue;
                uint16_t start = dirty_row_start[row];
                uint16_t count = (uint16_t)(dirty_row_end[row] - start + 1u);
                uint16_t dest_col = (uint16_t)(dirty_row_left[row] + margin);
                video_write_packed_row(layout, (uint16_t)(row + DIRTY_TOP_ROW), dest_col,
                                       &offscreen_bitmap->pixels[start], count);
            }
        } else if (layout == LAYOUT_FOUR_BYTE_GROUPS) {
            video_flush_planar_dirty_rows(offscreen_bitmap, DIRTY_ROW_COUNT, DIRTY_TOP_ROW,
                                          dirty_row_flags, dirty_row_left,
                                          dirty_row_start, dirty_row_end);
        }
    }

    for (uint16_t row = 0; row < DIRTY_ROW_COUNT; row++) {
        dirty_row_flags[row] = 0;
        dirty_row_start[row] = 0xFFFFu;
        dirty_row_end[row] = 0;
    }
}

/* Draw a solid clipped pattern rectangle into a bitmap and mark affected dirty rows. */
void draw_clipped_pattern(struct bitmap *dst, const uint8_t pattern[8], uint8_t color,
                          uint16_t width, uint16_t height, int16_t x, int16_t y)
{
    if (!dst)
        return;

    int16_t skip_top = (y < 0) ? (int16_t)(-y) : 0;
    int16_t start_y = (y < 0) ? 0 : y;
    int32_t bottom_edge = (int32_t)height + (int32_t)y;
    int16_t skip_bottom = ((int32_t)dst->width_units < bottom_edge)
                        ? (int16_t)(bottom_edge - (int32_t)dst->width_units) : 0;
    int16_t row_gap = (skip_bottom > 0) ? 0 : (int16_t)((int32_t)dst->width_units - bottom_edge);

    uint16_t dest_row;
    uint16_t dst_off;
    int16_t span_cols;
    if (x < 0) {
        dest_row = 0;
        dst_off = 0;
        span_cols = (int16_t)((int32_t)width - (int32_t)(-x));
    } else {
        dest_row = (uint16_t)x;
        dst_off = (uint16_t)(dest_row * dst->width_units);
        if ((int32_t)dst->height < (int32_t)width + (int32_t)x)
            span_cols = (int16_t)((int32_t)dst->height - 1 - (int32_t)x);
        else
            span_cols = (int16_t)(width - 1u);
    }

    if (span_cols < 0)
        return;

    enum display_layout layout = (enum display_layout)display_layout_mode;
    int16_t run_units = (int16_t)(height - skip_top - skip_bottom);

    if (layout == LAYOUT_TWO_BYTE_UNITS || layout == LAYOUT_FOUR_SEPARATE_BYTES) {
        uint16_t left_bytes = units_to_bytes((uint16_t)start_y, layout);
        uint16_t gap_bytes = units_to_bytes((uint16_t)row_gap, layout);
        uint16_t run_bytes = units_to_bytes((uint16_t)run_units, layout);
        uint16_t left_coord = (layout == LAYOUT_TWO_BYTE_UNITS) ? left_bytes : (uint16_t)(start_y << 2);
        uint8_t fill_byte = (layout == LAYOUT_TWO_BYTE_UNITS)
                          ? mode_zero_fill_colors[read_packed_nibble(pattern, color)]
                          : mode_two_fill_colors[color];

        dst_off = units_to_bytes(dst_off, layout);
        for (int16_t col = 0; col <= span_cols; col++) {
            dst_off = (uint16_t)(dst_off + left_bytes);
            mark_dirty_start(dest_row, dst_off, left_coord);
            memset(&dst->pixels[dst_off], fill_byte, run_bytes);
            dst_off = (uint16_t)(dst_off + run_bytes);
            mark_dirty_end(dest_row, (uint16_t)(dst_off - 1u));
            dst_off = (uint16_t)(dst_off + gap_bytes);
            dest_row++;
        }
        return;
    }

    if (layout == LAYOUT_FOUR_BYTE_GROUPS) {
        uint8_t group[PLANE_COUNT] = { 0, 0, 0, 0 };
        for (uint8_t p = 0; p < PLANE_COUNT; p++) {
            if ((plane_bit_masks[p] & color) != 0)
                group[p] = 0xFFu;
        }
        uint16_t left_bytes = (uint16_t)(start_y << 2);
        uint16_t gap_bytes = (uint16_t)(row_gap << 2);
        uint16_t left_coord = (uint16_t)start_y;
        int8_t unit_count = (int8_t)(run_units & 0xFFu);

        dst_off = (uint16_t)(dst_off << 2);
        for (int16_t col = 0; col <= span_cols; col++) {
            dst_off = (uint16_t)(dst_off + left_bytes);
            mark_dirty_start(dest_row, dst_off, left_coord);
            for (int8_t i = 1; i <= unit_count; i++) {
                memcpy(&dst->pixels[dst_off], group, PLANE_COUNT);
                dst_off = (uint16_t)(dst_off + PLANE_COUNT);
            }
            mark_dirty_end(dest_row, (uint16_t)(dst_off - 1u));
            dst_off = (uint16_t)(dst_off + gap_bytes);
            dest_row++;
        }
    }
}
