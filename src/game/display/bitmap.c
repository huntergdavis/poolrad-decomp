#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum {
    PACKED_BLOCK_BYTES = 4,
    LOW_NIBBLE_MASK = 0x0F,
    HIGH_NIBBLE_MASK = 0xF0,
    HIGH_BIT_MASK = 0x80,
    NIBBLE_SHIFT = 4,
    PLANE_COUNT = 4,
    MASK_FLAG_ENABLED = 1,
    BITMAP_NIBBLE_TABLE_BYTES = 8,
    ARCHIVE_HEADER_BYTES = 17
};

/* Read a little-endian 16-bit word from a raw archive byte buffer. */
static uint16_t read_le16(const uint8_t *src)
{
    return (uint16_t)((uint16_t)src[0] | ((uint16_t)src[1] << 8));
}

/* Return the number of bytes per frame for the current display layout. */
static uint16_t compute_frame_bytes(uint16_t height, uint16_t width_units)
{
    uint16_t frame_bytes = (uint16_t)((uint16_t)(height * width_units) << 1);
    if (display_layout_mode != LAYOUT_TWO_BYTE_UNITS)
        frame_bytes = (uint16_t)(frame_bytes << 1);
    return frame_bytes;
}

/* Allocate and initialize a bitmap object, optionally with a mask plane. */
void create_bitmap(struct bitmap **slot, uint16_t height, uint16_t width_units,
                   uint8_t frame_count, uint8_t flags)
{
    uint16_t frame_bytes = compute_frame_bytes(height, width_units);
    uint16_t pixel_bytes = (uint16_t)(frame_count * frame_bytes);
    struct bitmap *bmp = allocate_bitmap_buffer(pixel_bytes);

    *slot = bmp;
    if (!bmp)
        return;

    bmp->height = height;
    bmp->width_units = width_units;
    bmp->frame_count = frame_count;
    bmp->frame_bytes = frame_bytes;
    bmp->mask = NULL;

    if ((flags & MASK_FLAG_ENABLED) != 0) {
        uint16_t mask_bytes = (display_layout_mode == LAYOUT_FOUR_BYTE_GROUPS)
                            ? (uint16_t)(pixel_bytes >> 2)
                            : pixel_bytes;
        bmp->mask = allocate_zeroed_bytes(mask_bytes);
    }
}

/* Free a bitmap object and its optional mask plane, then clear the caller's slot. */
void release_bitmap(struct bitmap **slot)
{
    if (!slot || !*slot)
        return;

    struct bitmap *bmp = *slot;
    uint16_t pixel_bytes = (uint16_t)(bmp->frame_count * bmp->frame_bytes);

    if (bmp->mask) {
        uint16_t mask_bytes = (display_layout_mode == LAYOUT_FOUR_BYTE_GROUPS)
                            ? (uint16_t)(pixel_bytes >> 2)
                            : pixel_bytes;
        free_bytes(bmp->mask, mask_bytes);
    }

    free_bitmap_buffer(bmp, pixel_bytes);
    *slot = NULL;
}

/* Extract one nibble (0..7, high nibble first) from a four-byte packed block. */
static uint8_t block_nibble(const uint8_t block[PACKED_BLOCK_BYTES], uint8_t index)
{
    return read_packed_nibble(block, index);
}

/* Expand an eight-bit block match mask into two bytes of the mode-zero mask plane. */
static void expand_table_mask(struct bitmap *bmp, uint16_t *mask_offset, uint8_t block_mask)
{
    uint8_t bit = HIGH_BIT_MASK;

    for (int byte_pass = 0; byte_pass < 2; byte_pass++) {
        for (int word_index = 4; word_index <= 7; word_index++) {
            if ((block_mask & bit) != 0)
                bmp->mask[*mask_offset] = (uint8_t)(bmp->mask[*mask_offset] |
                                                    (uint8_t)two_bit_group_masks[word_index]);
            bit >>= 1;
        }
        (*mask_offset)++;
    }
}

/* Convert four packed nibbles into one output byte using the bitmap's header lookup table. */
static void decode_table_byte(struct bitmap *bmp, const uint8_t block[PACKED_BLOCK_BYTES],
                              uint8_t start_nibble, uint16_t *out_offset, uint16_t mask_index)
{
    for (uint8_t i = 0; i < 4; i++) {
        uint8_t nibble = block_nibble(block, (uint8_t)(start_nibble + i));
        uint8_t mapped = read_packed_nibble(bmp->header, nibble);
        uint8_t bits = table_mode_nibble_bits[mapped * 4 + i];
        bmp->pixels[*out_offset] = (uint8_t)(bmp->pixels[*out_offset] | bits);
    }

    if (bmp->mask)
        bmp->pixels[*out_offset] = (uint8_t)(bmp->pixels[*out_offset] &
                                             (uint8_t)~bmp->mask[mask_index]);
    (*out_offset)++;
}

/* Scatter eight packed nibbles across four planar bytes for mode-one layout. */
static void decode_planar_group(struct bitmap *bmp, const uint8_t block[PACKED_BLOCK_BYTES],
                                uint16_t *out_offset, uint16_t mask_index)
{
    uint8_t bit = HIGH_BIT_MASK;

    for (uint8_t i = 0; i < 8; i++) {
        uint8_t nibble = block_nibble(block, i);
        for (uint8_t plane = 0; plane < PLANE_COUNT; plane++) {
            if ((nibble & plane_bit_masks[plane]) != 0)
                bmp->pixels[*out_offset + plane] =
                    (uint8_t)(bmp->pixels[*out_offset + plane] | bit);
        }
        bit >>= 1;
    }

    if (bmp->mask) {
        uint8_t clear_mask = (uint8_t)~bmp->mask[mask_index];
        for (uint8_t plane = 0; plane < PLANE_COUNT; plane++)
            bmp->pixels[*out_offset + plane] =
                (uint8_t)(bmp->pixels[*out_offset + plane] & clear_mask);
    }

    *out_offset = (uint16_t)(*out_offset + PLANE_COUNT);
}

/* Convert one four-byte packed source block into bitmap pixels and optional mask bytes. */
static void decode_packed_block(struct bitmap *bmp, const uint8_t *src, uint16_t *src_offset,
                                uint16_t *out_offset, uint16_t *mask_offset,
                                uint8_t match_color, enum display_layout layout)
{
    uint8_t block[PACKED_BLOCK_BYTES];
    memcpy(block, &src[*src_offset], PACKED_BLOCK_BYTES);

    if (bmp->mask) {
        uint8_t block_mask = build_nibble_match_mask(block, match_color);
        if (layout == LAYOUT_TWO_BYTE_UNITS) {
            expand_table_mask(bmp, mask_offset, block_mask);
        } else {
            bmp->mask[*mask_offset] = block_mask;
            (*mask_offset)++;
        }
    }

    if (layout == LAYOUT_TWO_BYTE_UNITS) {
        decode_table_byte(bmp, block, 0, out_offset, (uint16_t)(*mask_offset - 2u));
        decode_table_byte(bmp, block, 4, out_offset, (uint16_t)(*mask_offset - 1u));
    } else {
        decode_planar_group(bmp, block, out_offset, (uint16_t)(*mask_offset - 1u));
    }

    *src_offset = (uint16_t)(*src_offset + PACKED_BLOCK_BYTES);
}

/* Copy one raw frame span for mode-two layout and build its per-byte nibble transparency mask. */
static void decode_copy_frame(struct bitmap *bmp, const uint8_t *src, uint16_t *src_offset,
                              uint16_t *out_offset, uint8_t match_color)
{
    memcpy(&bmp->pixels[*out_offset], &src[*src_offset], bmp->frame_bytes);

    if (bmp->mask) {
        uint16_t end = (uint16_t)(*out_offset + bmp->frame_bytes);
        for (uint16_t idx = *out_offset; idx < end; idx++) {
            uint8_t pixel = bmp->pixels[idx];
            if ((pixel >> NIBBLE_SHIFT) == match_color)
                bmp->mask[idx] = HIGH_NIBBLE_MASK;
            if ((pixel & LOW_NIBBLE_MASK) == match_color)
                bmp->mask[idx] = (uint8_t)(bmp->mask[idx] + LOW_NIBBLE_MASK);
            bmp->pixels[idx] = (uint8_t)(pixel & (uint8_t)~bmp->mask[idx]);
        }
    }

    *out_offset = (uint16_t)(*out_offset + bmp->frame_bytes);
    *src_offset = (uint16_t)(*src_offset + bmp->frame_bytes);
}

/* Decode raw archive pixel data into a constructed bitmap according to the active display layout. */
void decode_bitmap_data(struct bitmap *bmp, uint8_t match_color, const uint8_t *src_data,
                        uint16_t src_offset)
{
    if (!bmp || !src_data)
        return;

    enum display_layout layout = (enum display_layout)display_layout_mode;
    if (layout != LAYOUT_TWO_BYTE_UNITS &&
        layout != LAYOUT_FOUR_BYTE_GROUPS &&
        layout != LAYOUT_FOUR_SEPARATE_BYTES)
        return;

    uint16_t out_offset = 0;
    uint16_t mask_offset = 0;

    for (uint8_t pass = 0; pass < bmp->frame_count; pass++) {
        if (layout == LAYOUT_FOUR_SEPARATE_BYTES) {
            decode_copy_frame(bmp, src_data, &src_offset, &out_offset, match_color);
        } else {
            for (uint16_t row = 0; row < bmp->height; row++) {
                for (uint16_t col = 0; col < bmp->width_units; col++) {
                    decode_packed_block(bmp, src_data, &src_offset, &out_offset,
                                        &mask_offset, match_color, layout);
                }
            }
        }
    }
}

/* Load a bitmap object from an archive entry, replacing any existing object in *slot. */
void load_bitmap_from_archive(struct bitmap **slot, uint8_t match_color, uint8_t create_flags,
                              uint8_t archive_id, const char *entry_name)
{
    uint8_t *raw_data = NULL;
    uint16_t raw_size = 0;

    if (*slot)
        release_bitmap(slot);

    load_archive_entry(entry_name, game_text(TEXT_BITMAP_ARCHIVE_SUFFIX), archive_id, &raw_data, &raw_size);
    if (raw_size < ARCHIVE_HEADER_BYTES || !raw_data)
        return;

    uint16_t height = read_le16(&raw_data[0]);
    uint16_t width_units = read_le16(&raw_data[2]);
    uint16_t anchor_x = read_le16(&raw_data[4]);
    uint16_t anchor_y = read_le16(&raw_data[6]);
    uint8_t frame_count = raw_data[8];

    create_bitmap(slot, height, width_units, frame_count, create_flags);
    if (*slot) {
        (*slot)->anchor_x = (int16_t)anchor_x;
        (*slot)->anchor_y = (int16_t)anchor_y;
        /* Only the 8-byte nibble table is stored at archive offset 9. */
        memcpy((*slot)->header, &raw_data[9], BITMAP_NIBBLE_TABLE_BYTES);
        decode_bitmap_data(*slot, match_color, raw_data, ARCHIVE_HEADER_BYTES);
    }

    free_bytes(raw_data, raw_size);
    poll_system_events();
}

/* Return true when a color replacement should be written (always, or randomly one in four times). */
static bool should_replace_pixel(bool stochastic)
{
    return !stochastic || random_below(4) == 0;
}

/* Remap one color index across the selected frame range in mode-zero packed word layout. */
static void remap_mode_zero(const struct bitmap *src, struct bitmap *dst, uint16_t src_off,
                            uint8_t start_frame, uint8_t frame_count, uint8_t old_color,
                            uint8_t new_color, bool stochastic)
{
    uint16_t row_bytes = (uint16_t)(src->width_units << 1);
    uint16_t dst_off = 0;

    for (uint8_t f = 0; f < frame_count; f++) {
        current_frame_index = (uint8_t)(start_frame + f);
        for (uint16_t row = 0; row < dst->height; row++) {
            for (uint16_t col = 0; col < row_bytes; col++) {
                for (uint8_t p = 0; p < 4; p++) {
                    uint8_t old_bits = table_mode_nibble_bits[read_packed_nibble(dst->header, old_color) * 4 + p];
                    uint16_t mask = two_bit_group_masks[p + 4];
                    if ((src->pixels[src_off] & mask) == old_bits && should_replace_pixel(stochastic)) {
                        uint8_t new_bits = table_mode_nibble_bits[read_packed_nibble(dst->header, new_color) * 4 + p];
                        dst->pixels[dst_off] = (uint8_t)((dst->pixels[dst_off] & (uint8_t)~mask) | new_bits);
                    }
                }
                src_off++;
                dst_off++;
            }
        }
    }
}

/* Remap one color index across the selected frame range in mode-one planar layout. */
static void remap_mode_one(const struct bitmap *src, struct bitmap *dst, uint16_t src_off,
                           uint8_t start_frame, uint8_t frame_count, uint8_t old_color,
                           uint8_t new_color, bool stochastic)
{
    uint8_t expected[PLANE_COUNT];
    uint16_t dst_off = 0;

    for (uint8_t p = 0; p < PLANE_COUNT; p++)
        expected[p] = ((old_color & plane_bit_masks[p]) != 0) ? 0x00u : 0xFFu;

    for (uint8_t f = 0; f < frame_count; f++) {
        current_frame_index = (uint8_t)(start_frame + f);
        for (uint16_t row = 0; row < dst->height; row++) {
            for (uint16_t col = 0; col < dst->width_units; col++) {
                uint8_t match = stochastic
                              ? (uint8_t)(random_below(256) & random_below(256))
                              : 0xFFu;
                for (uint8_t p = 0; p < PLANE_COUNT; p++)
                    match = (uint8_t)(match & (src->pixels[src_off + p] ^ expected[p]));

                for (uint8_t p = 0; p < PLANE_COUNT; p++) {
                    if ((new_color & plane_bit_masks[p]) != 0)
                        dst->pixels[dst_off + p] = (uint8_t)(dst->pixels[dst_off + p] | match);
                    else
                        dst->pixels[dst_off + p] = (uint8_t)(dst->pixels[dst_off + p] & (uint8_t)~match);
                }
                src_off = (uint16_t)(src_off + PLANE_COUNT);
                dst_off = (uint16_t)(dst_off + PLANE_COUNT);
            }
        }
    }
}

/* Remap one color index across the selected frame range in mode-two nibble-pair layout. */
static void remap_mode_two(const struct bitmap *src, struct bitmap *dst, uint16_t src_off,
                           uint8_t start_frame, uint8_t frame_count, uint8_t old_color,
                           uint8_t new_color, bool stochastic)
{
    uint16_t row_bytes = (uint16_t)(src->width_units << 2);
    uint8_t old_hi = (uint8_t)(old_color << NIBBLE_SHIFT);
    uint8_t new_hi = (uint8_t)(new_color << NIBBLE_SHIFT);
    uint16_t dst_off = 0;

    for (uint8_t f = 0; f < frame_count; f++) {
        current_frame_index = (uint8_t)(start_frame + f);
        for (uint16_t row = 0; row < dst->height; row++) {
            for (uint16_t col = 0; col < row_bytes; col++) {
                if ((src->pixels[src_off] & HIGH_NIBBLE_MASK) == old_hi &&
                    should_replace_pixel(stochastic)) {
                    dst->pixels[dst_off] = (uint8_t)((dst->pixels[dst_off] & LOW_NIBBLE_MASK) | new_hi);
                }
                if ((src->pixels[src_off] & LOW_NIBBLE_MASK) == old_color &&
                    should_replace_pixel(stochastic)) {
                    dst->pixels[dst_off] = (uint8_t)((dst->pixels[dst_off] & HIGH_NIBBLE_MASK) | new_color);
                }
                src_off++;
                dst_off++;
            }
        }
    }
}

/* Remap colors in one frame (or all frames if frame_index is negative) according to map_from -> map_to. */
void remap_bitmap_colors(struct bitmap *bmp, const uint8_t map_from[PALETTE_MAP_SIZE],
                         const uint8_t map_to[PALETTE_MAP_SIZE], int16_t frame_index,
                         bool stochastic)
{
    if (!bmp)
        return;

    uint8_t start_frame;
    uint8_t count;
    if (frame_index < 0) {
        start_frame = 0;
        count = bmp->frame_count;
    } else {
        start_frame = (uint8_t)frame_index;
        count = 1;
    }

    uint16_t src_off = (uint16_t)(start_frame * bmp->frame_bytes);
    uint16_t span_bytes = (uint16_t)(count * bmp->frame_bytes);
    struct bitmap *temp = NULL;

    create_bitmap(&temp, bmp->height, bmp->width_units, count, 0);
    if (!temp)
        return;

    memcpy(temp->header, bmp->header, BITMAP_NIBBLE_TABLE_BYTES);
    memcpy(temp->pixels, &bmp->pixels[src_off], span_bytes);

    for (uint8_t color = 0; color < PALETTE_MAP_SIZE; color++) {
        if (map_from[color] == map_to[color])
            continue;

        switch ((enum display_layout)display_layout_mode) {
        case LAYOUT_TWO_BYTE_UNITS:
            remap_mode_zero(bmp, temp, src_off, start_frame, count,
                            map_from[color], map_to[color], stochastic);
            break;
        case LAYOUT_FOUR_BYTE_GROUPS:
            remap_mode_one(bmp, temp, src_off, start_frame, count,
                           map_from[color], map_to[color], stochastic);
            break;
        case LAYOUT_FOUR_SEPARATE_BYTES:
            remap_mode_two(bmp, temp, src_off, start_frame, count,
                           map_from[color], map_to[color], stochastic);
            break;
        default:
            break;
        }
    }

    memcpy(&bmp->pixels[src_off], temp->pixels, span_bytes);
    release_bitmap(&temp);
}
