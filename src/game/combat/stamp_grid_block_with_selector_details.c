/* OVL_0033_02BA: Stamp a block of glyph 0x16, then a diagonal or two corners
 * according to the secondary byte at caller frame -8. BP+6 is the caller's
 * SS frame offset. The result is written through the clipped grid writer. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0221)

enum {
    CALLER_FRAME = 6,
    COLUMN = -1,
    ROW = -2,
    CALLER_SECONDARY = -8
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

/* Compare the live counter after a stamp. Only the increment rereads it. */
static bool advance_counter(machine *m, cpu *c, int slot, uint8_t last)
{
    uint8_t current = frame_byte(m, c, slot);
    cmp8(c, current, last);
    if (current == last)
        return false;
    frame_store8(m, c, slot, inc8(c, frame_byte(m, c, slot)));
    return true;
}

static bool stamp_block(machine *m, cpu *c)
{
    frame_store8(m, c, ROW, 2);
    do {
        frame_store8(m, c, COLUMN, 0);
        do {
            push_byte_arg(m, c, frame_byte(m, c, COLUMN));
            push_byte_arg(m, c, frame_byte(m, c, ROW));
            if (!write_clipped_glyph(m, c, 0x16, 0x02E4))
                return false;
        } while (advance_counter(m, c, COLUMN, 5));
    } while (advance_counter(m, c, ROW, 4));
    return true;
}

static bool stamp_diagonal(machine *m, cpu *c)
{
    frame_store8(m, c, ROW, 2);
    do {
        /* Only the two outer columns use word arithmetic on the zero-extended row. */
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ROW));
        c->ax = dec16(c, c->ax);
        push16(m, c, c->ax);
        push_byte_arg(m, c, frame_byte(m, c, ROW));
        if (!write_clipped_glyph(m, c, 4, 0x0318))
            return false;

        push_byte_arg(m, c, frame_byte(m, c, ROW));
        push_byte_arg(m, c, frame_byte(m, c, ROW));
        if (!write_clipped_glyph(m, c, 3, 0x032A))
            return false;

        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ROW));
        c->ax = inc16(c, c->ax);
        push16(m, c, c->ax);
        push_byte_arg(m, c, frame_byte(m, c, ROW));
        if (!write_clipped_glyph(m, c, 0x0D, 0x033F))
            return false;
    } while (advance_counter(m, c, ROW, 4));
    return true;
}

static bool stamp_details(machine *m, cpu *c)
{
    uint8_t secondary = caller_byte(m, c, CALLER_SECONDARY);
    cmp8(c, secondary, 1);
    if (secondary == 1)
        return stamp_diagonal(m, c);

    secondary = caller_byte(m, c, CALLER_SECONDARY);
    cmp8(c, secondary, 3);
    if (secondary != 3)
        return true;

    return stamp_fixed(m, c, 1, 2, 8, 0x0361) &&
           stamp_fixed(m, c, 5, 4, 0, 0x0371);
}

static void ovl_0033_02ba(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    if (!stamp_block(m, c) || !stamp_details(m, c))
        return;
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_stamp_grid_block_with_selector_details, 0x02BAu, ovl_0033_02ba)
