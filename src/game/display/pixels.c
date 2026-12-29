#include "../common/runtime.h"


#include <stddef.h>
#include <stdint.h>

enum {
    NIBBLE_SHIFT = 4,
    LOW_NIBBLE_MASK = 0x0F,
    HIGH_NIBBLE_MASK = 0xF0,
    HIGH_BIT_MASK = 0x80,
    GROUP_BYTE_COUNT = 4,
    TWO_BIT_GROUP_COUNT = 8
};

/* Return an eight-bit mask marking each nibble of four packed bytes that matches target. */
uint8_t build_nibble_match_mask(const uint8_t bytes[PACKED_BYTE_COUNT], uint8_t target)
{
    uint8_t shifted_target = (uint8_t)(target << NIBBLE_SHIFT);
    uint8_t mask = 0;
    uint8_t bit = HIGH_BIT_MASK;

    for (int i = 0; i < PACKED_BYTE_COUNT; i++) {
        if ((bytes[i] & HIGH_NIBBLE_MASK) == shifted_target)
            mask = (uint8_t)(mask + bit);
        bit >>= 1;

        if ((bytes[i] & LOW_NIBBLE_MASK) == target)
            mask = (uint8_t)(mask + bit);
        bit >>= 1;
    }

    return mask;
}

/* Return the nibble at pixel index (0..7) from four packed bytes, high nibble first. */
uint8_t read_packed_nibble(const uint8_t bytes[PACKED_BYTE_COUNT], uint8_t index)
{
    uint8_t byte_value = bytes[index >> 1];

    if ((index & 1u) != 0)
        return (uint8_t)(byte_value & LOW_NIBBLE_MASK);
    return (uint8_t)((byte_value & HIGH_NIBBLE_MASK) >> NIBBLE_SHIFT);
}

/* Return value with its eight bits reversed. */
uint8_t reverse_byte_bits(uint8_t value)
{
    uint8_t result = 0;

    for (int bit = 0; bit < 8; bit++) {
        uint16_t masked = (uint16_t)(value & (1u << bit));
        if (bit < 4)
            masked = (uint16_t)(masked << (7 - 2 * bit));
        else
            masked = (uint16_t)(masked >> (2 * bit - 7));
        result = (uint8_t)(result + (uint8_t)masked);
    }

    return result;
}

/* Reverse the order of eight two-bit groups in a 16-bit word using the shared mask table. */
uint16_t reverse_two_bit_groups(uint16_t value)
{
    static const uint8_t shifts[TWO_BIT_GROUP_COUNT] = { 14, 10, 6, 2, 2, 6, 10, 14 };
    uint16_t result = 0;

    for (int i = 0; i < TWO_BIT_GROUP_COUNT; i++) {
        uint16_t group = (uint16_t)(value & two_bit_group_masks[TWO_BIT_GROUP_COUNT - 1 - i]);
        if (i < TWO_BIT_GROUP_COUNT / 2)
            group = (uint16_t)(group << shifts[i]);
        else
            group = (uint16_t)(group >> shifts[i]);
        result = (uint16_t)(result + group);
    }

    return result;
}

/* Swap the high and low four-bit nibbles of a byte. */
uint8_t swap_nibbles(uint8_t value)
{
    uint8_t low_to_high = (uint8_t)(value << NIBBLE_SHIFT);
    uint8_t high_to_low = (uint8_t)((value & HIGH_NIBBLE_MASK) >> NIBBLE_SHIFT);
    return (uint8_t)(low_to_high + high_to_low);
}

/* Read a little-endian 16-bit word from two bytes. */
static uint16_t read_u16(const uint8_t *ptr)
{
    return (uint16_t)((uint16_t)ptr[0] | ((uint16_t)ptr[1] << 8));
}

/* Write a little-endian 16-bit word to two bytes. */
static void write_u16(uint8_t *ptr, uint16_t value)
{
    ptr[0] = (uint8_t)(value & 0xFFu);
    ptr[1] = (uint8_t)(value >> 8);
}

/* Return the number of data bytes per row for the given display layout. */
static uint16_t bitmap_row_bytes(const struct bitmap *src, enum display_layout layout)
{
    uint16_t row_bytes = (uint16_t)(src->width_units << 1);
    if (layout != LAYOUT_TWO_BYTE_UNITS)
        row_bytes = (uint16_t)(row_bytes << 1);
    return row_bytes;
}

/* Mirror one four-byte planar group horizontally by reversing bits in each plane byte. */
static void mirror_planar_group(const uint8_t *src_data, uint8_t *dst_data)
{
    for (int i = 0; i < GROUP_BYTE_COUNT; i++)
        dst_data[i] = reverse_byte_bits(src_data[i]);
}

/* Mirror all pixel data rows (and inline masks for non-group layouts). */
static void mirror_data_rows(const struct bitmap *src, struct bitmap *dst,
                             enum display_layout layout)
{
    uint16_t row_bytes = bitmap_row_bytes(src, layout);
    uint16_t unit_size = (layout == LAYOUT_FOUR_BYTE_GROUPS) ? 4u
                       : (layout == LAYOUT_TWO_BYTE_UNITS) ? 2u : 1u;
    uint16_t units_per_row = (layout == LAYOUT_FOUR_SEPARATE_BYTES) ? row_bytes : src->width_units;
    bool has_mask = src->mask != NULL && dst->mask != NULL;

    for (uint16_t row = 0; row < src->height; row++) {
        uint16_t row_start = (uint16_t)(row * row_bytes);
        uint16_t last_unit = (uint16_t)(row_start + row_bytes - unit_size);

        for (uint16_t col = 0; col < units_per_row; col++) {
            uint16_t dst_off = (uint16_t)(row_start + col * unit_size);
            uint16_t src_off = (uint16_t)(last_unit - col * unit_size);

            if (layout == LAYOUT_FOUR_BYTE_GROUPS) {
                mirror_planar_group(&src->pixels[src_off], &dst->pixels[dst_off]);
            } else if (layout == LAYOUT_TWO_BYTE_UNITS) {
                write_u16(&dst->pixels[dst_off], reverse_two_bit_groups(read_u16(&src->pixels[src_off])));
                if (has_mask)
                    write_u16(&dst->mask[dst_off], reverse_two_bit_groups(read_u16(&src->mask[src_off])));
            } else {
                dst->pixels[dst_off] = swap_nibbles(src->pixels[src_off]);
                if (has_mask)
                    dst->mask[dst_off] = swap_nibbles(src->mask[src_off]);
            }
        }
    }
}

/* Mirror the separate one-byte-per-group mask plane used by four-byte group layout. */
static void mirror_group_masks(const struct bitmap *src, struct bitmap *dst)
{
    if (!src->mask || !dst->mask)
        return;

    for (uint16_t row = 0; row < src->height; row++) {
        uint16_t row_start = (uint16_t)(row * src->width_units);
        for (uint16_t col = 0; col < src->width_units; col++) {
            uint8_t value = src->mask[row_start + col];
            dst->mask[row_start + src->width_units - col - 1u] = reverse_byte_bits(value);
        }
    }
}

/* Mirror source bitmap pixels and any mask plane horizontally into dst for supported layouts. */
void mirror_bitmap(const struct bitmap *src, struct bitmap *dst)
{
    if (!src || !dst)
        return;

    for (int i = 0; i < BITMAP_HEADER_BYTES; i++)
        dst->header[i] = src->header[i];

    switch ((enum display_layout)display_layout_mode) {
    case LAYOUT_TWO_BYTE_UNITS:
        mirror_data_rows(src, dst, LAYOUT_TWO_BYTE_UNITS);
        break;
    case LAYOUT_FOUR_BYTE_GROUPS:
        mirror_data_rows(src, dst, LAYOUT_FOUR_BYTE_GROUPS);
        mirror_group_masks(src, dst);
        break;
    case LAYOUT_FOUR_SEPARATE_BYTES:
        mirror_data_rows(src, dst, LAYOUT_FOUR_SEPARATE_BYTES);
        break;
    default:
        break;
    }
}
