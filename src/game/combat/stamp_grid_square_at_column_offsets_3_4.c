/* OVL_0033_0377: Stamp a 2 by 2 square relative to the caller's SS frame
 * (offset at BP+6). Category 1 selects glyphs 5 and 0x0A by row; otherwise
 * all four clipped grid writes use glyph 0x16. No separate return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0221)

enum {
    CALLER_FRAME = 6,
    CALLER_CATEGORY = -7
};

static uint8_t caller_byte(machine *m, cpu *c, int displacement)
{
    c->di = frame_word(m, c, CALLER_FRAME);
    return rd8(m, c->ss, (uint16_t)(c->di + displacement));
}

/* Column and row are already on the stack. Read the link after pushing the glyph. */
static bool write_clipped_glyph(machine *m, cpu *c, uint8_t glyph, uint16_t return_ip)
{
    push_byte_arg(m, c, glyph);
    push_frame_word(m, c, CALLER_FRAME);
    return call_near_0221(m, c, return_ip);
}

static bool stamp_fixed(machine *m, cpu *c, uint8_t column, uint8_t row,
                        uint8_t glyph, uint16_t return_ip)
{
    PUSH_BYTE_ARGS(m, c, column, row);
    return write_clipped_glyph(m, c, glyph, return_ip);
}

static bool stamp_square(machine *m, cpu *c)
{
    uint8_t category = caller_byte(m, c, CALLER_CATEGORY);
    cmp8(c, category, 1);
    if (category == 1) {
        return stamp_fixed(m, c, 3, 0, 5,    0x0397) &&
               stamp_fixed(m, c, 4, 0, 5,    0x03A7) &&
               stamp_fixed(m, c, 3, 1, 0x0A, 0x03B7) &&
               stamp_fixed(m, c, 4, 1, 0x0A, 0x03C7);
    }

    return stamp_fixed(m, c, 3, 0, 0x16, 0x03D9) &&
           stamp_fixed(m, c, 4, 0, 0x16, 0x03E9) &&
           stamp_fixed(m, c, 3, 1, 0x16, 0x03F9) &&
           stamp_fixed(m, c, 4, 1, 0x16, 0x0409);
}

static void ovl_0033_0377(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    if (!stamp_square(m, c))
        return;
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_stamp_grid_square_at_column_offsets_3_4, 0x0377u, ovl_0033_0377)
