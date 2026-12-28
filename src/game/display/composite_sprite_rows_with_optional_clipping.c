/* RES_0464_0D71: Draw sprite rows, optionally clipping them, and update dirty-row bounds.
 * Arguments: destination and sprite far pointers, a flags byte, a source block index
 * byte, and signed word positions Y (in eight-row units) and X (in width units).
 * Masked bytes become (destination & mask) | source; unmasked spans go to 0AF8:1685.
 * Results are in memory; the far return drops 16 argument bytes. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0A5B)
DOS16_CALL_FAR(0AF8, 1685)

enum {
    DEST_PTR = 6,       DEST_SEG = 8,
    SPRITE_PTR = 0xA,   SPRITE_SEG = 0xC,
    DRAW_FLAGS = 0xE,
    SOURCE_BLOCK_INDEX = 0x10,
    Y_POSITION = 0x12,
    X_POSITION = 0x14,

    /* Horizontal skips start in width units and are scaled to bytes before drawing. */
    SOURCE_LEFT_SKIP = -2,
    SOURCE_RIGHT_SKIP = -4,
    DEST_LEFT_SKIP = -6,
    DEST_RIGHT_SKIP = -8,
    MASK_LEFT_SKIP = -0xA,
    MASK_RIGHT_SKIP = -0xC,
    SPAN_BYTES = -0xE,
    SOURCE_OFFSET = -0x10,
    DEST_OFFSET = -0x12,
    AUX_OFFSET = -0x14,
    LAST_ROW = -0x16,
    ROW_INDEX = -0x18,
    MASK_OFFSET = -0x1A,
    MASK_RUN_LEFT = -0x1B,  /* data bytes left for the current mask byte */
    DEST_ROW = -0x1D,
    DIRTY_X = -0x1F,
    USE_MASK = -0x20,
    USE_AUX = -0x21,
    ROW_LIMIT = -0x23,
    BYTE_LIMIT = -0x24,

    /* Fields relative to the sprite or destination far pointer. */
    HEIGHT_ROWS = 0,
    WIDTH_UNITS = 2,
    BLOCK_STRIDE = 0x11,  /* word: offset bound before scaling; also the source block step */
    MASK_PTR = 0x13,
    MASK_SEG = 0x15,
    DATA_START = 0x17,

    ROW_LAYOUT_SELECTOR = 0x4A1E,
    /* Resolved: PR_AUX_BUFFER_PTR - far pointer used for the second span address when flag 4 is set.
     * Earlier guess: background buffer; because the first address is the destination before drawing. */
    PR_AUX_BUFFER_PTR = 0x4A24,
    DIRTY_ROWS = 0x4A28,
    DIRTY_LEFT_X = 0x4AD0,
    DIRTY_FIRST_OFFSET = 0x4C20,
    DIRTY_LAST_OFFSET = 0x4D70,
    CLIPPING_ENABLED = 0x5370,
    MASKED_BYTE_INDEX = 0x70C7
};

enum row_layout {
    TWO_BYTE_UNITS,
    FOUR_BYTE_UNITS,
    FOUR_BYTE_UNITS_SHARED_MASK
};

static bool have_both_buffers(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, SPRITE_PTR);
    c->ax = or16(c, c->ax, frame_word(m, c, SPRITE_SEG));
    if (c->ax == 0)
        return false;

    c->ax = frame_word(m, c, DEST_PTR);
    c->ax = or16(c, c->ax, frame_word(m, c, DEST_SEG));
    return c->ax != 0;
}

static bool mask_requested_and_present(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, DRAW_FLAGS));
    set_al(c, and8(c, get_al(c), 1));
    if (!test_al(m, c))
        return false;

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SPRITE_PTR), MASK_PTR);
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + MASK_SEG)));
    return c->ax != 0;
}

static void select_draw_options(machine *m, cpu *c)
{
    bool masked = mask_requested_and_present(m, c);
    set_al(c, masked ? 1 : 0);
    frame_store8(m, c, USE_MASK, get_al(c));

    /* The second flag is tested before AL is cleared; the increment is word-sized. */
    set_al(c, frame_byte(m, c, DRAW_FLAGS));
    set_al(c, and8(c, get_al(c), 4));
    bool auxiliary = test_al(m, c) != 0;
    set_al(c, 0);
    if (auxiliary)
        c->ax = inc16(c, c->ax);
    frame_store8(m, c, USE_AUX, get_al(c));
}

static void zero_slot(machine *m, cpu *c, int slot)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, slot, c->ax);
}

static void load_position_magnitude(machine *m, cpu *c, int position)
{
    c->ax = frame_word(m, c, position);
    cwd(c);
    c->ax = xor16(c, c->ax, c->dx);
    c->ax = sub16(c, c->ax, c->dx);
}

/* Dimensions are unsigned words, zero-extended into DX:AX. */
static void load_extent(machine *m, cpu *c, int buffer, uint16_t field)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, buffer), field);
    c->dx = xor16(c, c->dx, c->dx);
}

static void push_extent(machine *m, cpu *c, int buffer, uint16_t field)
{
    load_extent(m, c, buffer, field);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
}

/* Compare DX:AX >= BX:CX as signed double words. Only equal high words need a low-word test. */
static bool destination_reaches_edge(cpu *c)
{
    cmp16(c, c->dx, c->bx);
    if (c->dx != c->bx)
        return (int16_t)c->dx > (int16_t)c->bx;
    cmp16(c, c->ax, c->cx);
    return c->ax >= c->cx;
}

static bool skip_fits_width(machine *m, cpu *c, int skip, int buffer)
{
    c->ax = frame_word(m, c, skip);
    c->di = les(m, c, c->ss, frame_address(c, buffer));
    uint16_t width = rd16(m, c->es, (uint16_t)(c->di + WIDTH_UNITS));
    cmp16(c, c->ax, width);
    return c->ax <= width;
}

static bool clip_left(machine *m, cpu *c)
{
    uint16_t x = frame_word(m, c, X_POSITION);
    cmp16(c, x, 0);
    if ((int16_t)x < 0) {
        load_position_magnitude(m, c, X_POSITION);
        frame_store16(m, c, SOURCE_LEFT_SKIP, c->ax);
        if (!skip_fits_width(m, c, SOURCE_LEFT_SKIP, SPRITE_PTR))
            return false;
        zero_slot(m, c, DEST_LEFT_SKIP);
        return true;
    }

    zero_slot(m, c, SOURCE_LEFT_SKIP);
    c->ax = frame_word(m, c, X_POSITION);
    frame_store16(m, c, DEST_LEFT_SKIP, c->ax);
    return skip_fits_width(m, c, DEST_LEFT_SKIP, DEST_PTR);
}

/* DX:AX = sign-extended X + zero-extended sprite width. */
static void load_right_edge(machine *m, cpu *c)
{
    load_extent(m, c, SPRITE_PTR, WIDTH_UNITS);
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = frame_word(m, c, X_POSITION);
    cwd(c);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
}

static void load_width_and_edge(machine *m, cpu *c)
{
    load_right_edge(m, c);
    c->cx = c->ax;
    c->bx = c->dx;
    load_extent(m, c, DEST_PTR, WIDTH_UNITS);
}

static void set_dest_right_skip(machine *m, cpu *c)
{
    load_width_and_edge(m, c);
    c->ax = sub16(c, c->ax, c->cx);
    c->dx = sbb16(c, c->dx, c->bx);
    frame_store16(m, c, DEST_RIGHT_SKIP, c->ax);
}

static bool clip_right(machine *m, cpu *c)
{
    load_width_and_edge(m, c);
    if (destination_reaches_edge(c)) {
        zero_slot(m, c, SOURCE_RIGHT_SKIP);
        set_dest_right_skip(m, c);
        return skip_fits_width(m, c, DEST_RIGHT_SKIP, DEST_PTR);
    }

    /* The overhang is the sprite's right edge minus the saved destination width. */
    push_extent(m, c, DEST_PTR, WIDTH_UNITS);
    load_right_edge(m, c);
    c->cx = pop16(m, c);
    c->bx = pop16(m, c);
    c->ax = sub16(c, c->ax, c->cx);
    c->dx = sbb16(c, c->dx, c->bx);
    frame_store16(m, c, SOURCE_RIGHT_SKIP, c->ax);
    if (!skip_fits_width(m, c, SOURCE_RIGHT_SKIP, SPRITE_PTR))
        return false;
    zero_slot(m, c, DEST_RIGHT_SKIP);
    return true;
}

static void scale_y_to_rows(cpu *c)
{
    set_cl(c, 3);
    c->ax = shl16(c, c->ax, get_cl(c));
}

static void use_full_sprite_height(machine *m, cpu *c)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SPRITE_PTR), HEIGHT_ROWS);
    c->ax = dec16(c, c->ax);
    frame_store16(m, c, LAST_ROW, c->ax);
}

/* Start at source row zero, with the low word of (Y << 3) * destination width. */
static void start_at_sprite_top(machine *m, cpu *c)
{
    zero_slot(m, c, SOURCE_OFFSET);
    c->ax = frame_word(m, c, Y_POSITION);
    scale_y_to_rows(c);
    frame_store16(m, c, DEST_ROW, c->ax);
    c->ax = frame_word(m, c, DEST_ROW);
    c->di = les(m, c, c->ss, frame_address(c, DEST_PTR));
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + WIDTH_UNITS)));
    frame_store16(m, c, DEST_OFFSET, c->ax);
    use_full_sprite_height(m, c);
}

static void prepare_unclipped(machine *m, cpu *c)
{
    zero_slot(m, c, SOURCE_LEFT_SKIP);
    zero_slot(m, c, SOURCE_RIGHT_SKIP);
    start_at_sprite_top(m, c);
    c->ax = frame_word(m, c, X_POSITION);
    frame_store16(m, c, DEST_LEFT_SKIP, c->ax);
    set_dest_right_skip(m, c);
}

/* The bound is decremented as a word before the unsigned comparison. */
static bool within_extent(machine *m, cpu *c, int buffer, uint16_t field, int slot)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, buffer), field);
    c->ax = dec16(c, c->ax);
    uint16_t index = frame_word(m, c, slot);
    cmp16(c, c->ax, index);
    return c->ax >= index;
}

/* Subtract the sign-extended row displacement from zero-extended (height - 1). */
static void shorten_height(machine *m, cpu *c, int buffer)
{
    scale_y_to_rows(c);
    cwd(c);
    c->cx = c->ax;
    c->bx = c->dx;
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, buffer), HEIGHT_ROWS);
    c->ax = dec16(c, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = sub16(c, c->ax, c->cx);
    c->dx = sbb16(c, c->dx, c->bx);
    frame_store16(m, c, LAST_ROW, c->ax);
}

static bool clip_top(machine *m, cpu *c)
{
    load_extent(m, c, SPRITE_PTR, WIDTH_UNITS);
    c->cx = c->ax;
    c->bx = c->dx;
    load_position_magnitude(m, c, Y_POSITION);
    cwd(c);
    /* Resolved: SYSTEM.LongIntMultiply - no stack arguments. DX:AX starts with the sign-extended
     * magnitude word, BX:CX with width. Repeat with BX:CX = 8, then use AX as source offset.
     * Earlier guess: multiplication; because skipping a band of eight rows takes eight widths. */
    if (!call_0AF8_0A5B(m, c, 0x0ECC))
        return false;
    c->cx = 8;
    c->bx = xor16(c, c->bx, c->bx);
    if (!call_0AF8_0A5B(m, c, 0x0ED6))
        return false;
    frame_store16(m, c, SOURCE_OFFSET, c->ax);
    zero_slot(m, c, DEST_OFFSET);
    zero_slot(m, c, DEST_ROW);

    load_position_magnitude(m, c, Y_POSITION);
    shorten_height(m, c, SPRITE_PTR);
    return within_extent(m, c, SPRITE_PTR, BLOCK_STRIDE, SOURCE_OFFSET) &&
           within_extent(m, c, SPRITE_PTR, HEIGHT_ROWS, LAST_ROW);
}

static bool clip_bottom(machine *m, cpu *c)
{
    start_at_sprite_top(m, c);

    /* Compare destination height with sprite height plus the signed, shifted Y word. */
    push_extent(m, c, SPRITE_PTR, HEIGHT_ROWS);
    c->ax = frame_word(m, c, Y_POSITION);
    scale_y_to_rows(c);
    cwd(c);
    c->cx = pop16(m, c);
    c->bx = pop16(m, c);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
    c->cx = c->ax;
    c->bx = c->dx;
    load_extent(m, c, DEST_PTR, HEIGHT_ROWS);
    if (destination_reaches_edge(c)) {
        use_full_sprite_height(m, c);
    } else {
        c->ax = frame_word(m, c, Y_POSITION);
        shorten_height(m, c, DEST_PTR);
    }

    return within_extent(m, c, SPRITE_PTR, BLOCK_STRIDE, SOURCE_OFFSET) &&
           within_extent(m, c, DEST_PTR, BLOCK_STRIDE, DEST_OFFSET) &&
           within_extent(m, c, SPRITE_PTR, HEIGHT_ROWS, LAST_ROW);
}

/* The four-byte layouts use two one-bit shifts, not one two-bit shift. */
static void scale_ax_to_bytes(cpu *c, enum row_layout layout)
{
    c->ax = shl16(c, c->ax, 1);
    if (layout != TWO_BYTE_UNITS)
        c->ax = shl16(c, c->ax, 1);
}

static void scale_slot_to_bytes(machine *m, cpu *c, int slot, enum row_layout layout)
{
    c->ax = frame_word(m, c, slot);
    scale_ax_to_bytes(c, layout);
    frame_store16(m, c, slot, c->ax);
}

static void set_mask_units(machine *m, cpu *c, int mask_slot, int byte_slot)
{
    c->ax = frame_word(m, c, byte_slot);
    c->ax = shr16(c, c->ax, 1);
    c->ax = shr16(c, c->ax, 1);
    frame_store16(m, c, mask_slot, c->ax);
}

static void prepare_spans(machine *m, cpu *c, enum row_layout layout)
{
    /* Only the shared-mask layout records X in unscaled units. */
    c->ax = frame_word(m, c, DEST_LEFT_SKIP);
    if (layout != FOUR_BYTE_UNITS_SHARED_MASK)
        scale_ax_to_bytes(c, layout);
    frame_store16(m, c, DIRTY_X, c->ax);

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SPRITE_PTR), WIDTH_UNITS);
    c->ax = sub16(c, c->ax, frame_word(m, c, SOURCE_LEFT_SKIP));
    c->ax = sub16(c, c->ax, frame_word(m, c, SOURCE_RIGHT_SKIP));
    scale_ax_to_bytes(c, layout);
    frame_store16(m, c, SPAN_BYTES, c->ax);

    scale_slot_to_bytes(m, c, SOURCE_LEFT_SKIP, layout);
    scale_slot_to_bytes(m, c, SOURCE_RIGHT_SKIP, layout);
    scale_slot_to_bytes(m, c, DEST_LEFT_SKIP, layout);
    scale_slot_to_bytes(m, c, DEST_RIGHT_SKIP, layout);
    scale_slot_to_bytes(m, c, SOURCE_OFFSET, layout);

    /* The auxiliary offset excludes the block selected by the zero-extended index byte. */
    c->ax = frame_word(m, c, SOURCE_OFFSET);
    frame_store16(m, c, AUX_OFFSET, c->ax);
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SOURCE_BLOCK_INDEX));
    c->di = les(m, c, c->ss, frame_address(c, SPRITE_PTR));
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + BLOCK_STRIDE)));
    c->ax = add16(c, c->ax, frame_word(m, c, SOURCE_OFFSET));
    frame_store16(m, c, SOURCE_OFFSET, c->ax);

    if (layout == FOUR_BYTE_UNITS_SHARED_MASK) {
        set_mask_units(m, c, MASK_OFFSET, SOURCE_OFFSET);
        set_mask_units(m, c, MASK_LEFT_SKIP, SOURCE_LEFT_SKIP);
        set_mask_units(m, c, MASK_RIGHT_SKIP, SOURCE_RIGHT_SKIP);
        frame_store8(m, c, MASK_RUN_LEFT, 4);
    }
    scale_slot_to_bytes(m, c, DEST_OFFSET, layout);
}

static void advance_offset(machine *m, cpu *c, int offset, int distance)
{
    c->ax = frame_word(m, c, distance);
    frame_store16(m, c, offset, add16(c, frame_word(m, c, offset), c->ax));
}

static void increment_slot(machine *m, cpu *c, int slot)
{
    frame_store16(m, c, slot, inc16(c, frame_word(m, c, slot)));
}

static void skip_margins(machine *m, cpu *c, bool shared_mask,
                         int source_skip, int mask_skip, int dest_skip)
{
    advance_offset(m, c, SOURCE_OFFSET, source_skip);
    if (shared_mask)
        advance_offset(m, c, MASK_OFFSET, mask_skip);
    advance_offset(m, c, AUX_OFFSET, source_skip);
    advance_offset(m, c, DEST_OFFSET, dest_skip);
}

static void index_dirty_word(machine *m, cpu *c)
{
    c->di = frame_word(m, c, DEST_ROW);
    c->di = shl16(c, c->di, 1);
}

static void extend_dirty_left(machine *m, cpu *c)
{
    index_dirty_word(m, c);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + DIRTY_FIRST_OFFSET));
    uint16_t start = frame_word(m, c, DEST_OFFSET);
    cmp16(c, c->ax, start);
    if (c->ax <= start)
        return;

    /* Save the X coordinate alongside the new minimum offset for this row. */
    c->ax = frame_word(m, c, DIRTY_X);
    index_dirty_word(m, c);
    wr16(m, c->ds, (uint16_t)(c->di + DIRTY_LEFT_X), c->ax);
    c->ax = frame_word(m, c, DEST_OFFSET);
    index_dirty_word(m, c);
    wr16(m, c->ds, (uint16_t)(c->di + DIRTY_FIRST_OFFSET), c->ax);
}

static void extend_dirty_right(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, DEST_OFFSET);
    c->ax = dec16(c, c->ax);
    index_dirty_word(m, c);
    uint16_t last = rd16(m, c->ds, (uint16_t)(c->di + DIRTY_LAST_OFFSET));
    cmp16(c, c->ax, last);
    if (c->ax <= last)
        return;

    c->ax = frame_word(m, c, DEST_OFFSET);
    c->ax = dec16(c, c->ax);
    index_dirty_word(m, c);
    wr16(m, c->ds, (uint16_t)(c->di + DIRTY_LAST_OFFSET), c->ax);
}

/* Form ES:DI at the current offset; the data displacement is applied separately. */
static void locate_span(machine *m, cpu *c, int buffer, int offset)
{
    c->ax = frame_word(m, c, offset);
    if (buffer == PR_AUX_BUFFER_PTR)
        c->di = les(m, c, c->ds, PR_AUX_BUFFER_PTR);
    else
        c->di = les(m, c, c->ss, frame_address(c, buffer));
    c->di = add16(c, c->di, c->ax);
}

static void push_span_address(machine *m, cpu *c, int buffer, int offset)
{
    locate_span(m, c, buffer, offset);
    c->di = add16(c, c->di, DATA_START);
    push_far_pointer(m, c, c->es, c->di);
}

static bool call_span_pair(machine *m, cpu *c, int first, int first_offset,
                          int second, int second_offset, uint16_t return_ip)
{
    push_span_address(m, c, first, first_offset);
    push_span_address(m, c, second, second_offset);
    push_frame_word(m, c, (uint16_t)SPAN_BYTES);
    /* Resolved: SYSTEM.Move - two far addresses and a word byte count; no result tested
     * by the original. Earlier guess: byte copy; because the unmasked path passes source then
     * destination and advances both by that count instead of blending individual bytes. */
    return call_0AF8_1685(m, c, return_ip);
}

static void blend_byte(machine *m, cpu *c, int mask_offset)
{
    locate_span(m, c, SPRITE_PTR, SOURCE_OFFSET);
    set_cl(c, rd8(m, c->es, (uint16_t)(c->di + DATA_START)));

    c->ax = frame_word(m, c, mask_offset);
    c->di = les(m, c, c->ss, frame_address(c, SPRITE_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + MASK_PTR));
    c->di = add16(c, c->di, c->ax);
    set_dl(c, rd8(m, c->es, c->di));

    /* Blend into DL before reloading the destination address for the store. */
    locate_span(m, c, DEST_PTR, DEST_OFFSET);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + DATA_START)));
    set_al(c, and8(c, get_al(c), get_dl(c)));
    set_al(c, or8(c, get_al(c), get_cl(c)));
    set_dl(c, get_al(c));
    locate_span(m, c, DEST_PTR, DEST_OFFSET);
    wr8(m, c->es, (uint16_t)(c->di + DATA_START), get_dl(c));
}

static void advance_shared_mask(machine *m, cpu *c)
{
    frame_store8(m, c, MASK_RUN_LEFT, dec8(c, frame_byte(m, c, MASK_RUN_LEFT)));
    uint8_t remaining = frame_byte(m, c, MASK_RUN_LEFT);
    cmp8(c, remaining, 0);
    if (remaining == 0) {
        frame_store8(m, c, MASK_RUN_LEFT, 4);
        increment_slot(m, c, MASK_OFFSET);
    }
}

static void blend_span(machine *m, cpu *c, bool shared_mask)
{
    /* Only the low byte of the span length participates in the signed entry test. */
    set_al(c, frame_byte(m, c, SPAN_BYTES));
    frame_store8(m, c, BYTE_LIMIT, get_al(c));
    set_al(c, 1);
    uint8_t limit = frame_byte(m, c, BYTE_LIMIT);
    cmp8(c, get_al(c), limit);
    if ((int8_t)get_al(c) > (int8_t)limit)
        return;

    wr8(m, c->ds, MASKED_BYTE_INDEX, get_al(c));
    for (;;) {
        blend_byte(m, c, shared_mask ? MASK_OFFSET : SOURCE_OFFSET);
        increment_slot(m, c, SOURCE_OFFSET);
        if (shared_mask)
            advance_shared_mask(m, c);
        increment_slot(m, c, DEST_OFFSET);

        set_al(c, rd8(m, c->ds, MASKED_BYTE_INDEX));
        limit = frame_byte(m, c, BYTE_LIMIT);
        cmp8(c, get_al(c), limit);
        if (get_al(c) == limit)
            return;
        wr8(m, c->ds, MASKED_BYTE_INDEX, inc8(c, rd8(m, c->ds, MASKED_BYTE_INDEX)));
    }
}

static bool draw_span(machine *m, cpu *c, bool shared_mask)
{
    /* The optional destination/auxiliary call precedes either drawing path. */
    uint8_t auxiliary = frame_byte(m, c, USE_AUX);
    cmp8(c, auxiliary, 0);
    if (auxiliary != 0) {
        if (!call_span_pair(m, c, DEST_PTR, DEST_OFFSET, PR_AUX_BUFFER_PTR, AUX_OFFSET,
                            shared_mask ? 0x1391 : 0x1197))
            return false;
    }
    advance_offset(m, c, AUX_OFFSET, SPAN_BYTES);

    uint8_t masked = frame_byte(m, c, USE_MASK);
    cmp8(c, masked, 0);
    if (masked != 0) {
        blend_span(m, c, shared_mask);
        return true;
    }

    if (!call_span_pair(m, c, SPRITE_PTR, SOURCE_OFFSET, DEST_PTR, DEST_OFFSET,
                        shared_mask ? 0x1430 : 0x1226))
        return false;
    advance_offset(m, c, SOURCE_OFFSET, SPAN_BYTES);
    advance_offset(m, c, DEST_OFFSET, SPAN_BYTES);
    return true;
}

static bool draw_rows(machine *m, cpu *c, enum row_layout layout)
{
    bool shared_mask = layout == FOUR_BYTE_UNITS_SHARED_MASK;
    prepare_spans(m, c, layout);
    c->ax = frame_word(m, c, LAST_ROW);
    frame_store16(m, c, ROW_LIMIT, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    uint16_t limit = frame_word(m, c, ROW_LIMIT);
    cmp16(c, c->ax, limit);
    if (c->ax > limit)
        return true;

    frame_store16(m, c, ROW_INDEX, c->ax);
    for (;;) {
        c->di = frame_word(m, c, DEST_ROW);
        wr8(m, c->ds, (uint16_t)(c->di + DIRTY_ROWS), 1);
        skip_margins(m, c, shared_mask, SOURCE_LEFT_SKIP, MASK_LEFT_SKIP, DEST_LEFT_SKIP);
        extend_dirty_left(m, c);
        if (!draw_span(m, c, shared_mask))
            return false;
        extend_dirty_right(m, c);
        skip_margins(m, c, shared_mask, SOURCE_RIGHT_SKIP, MASK_RIGHT_SKIP, DEST_RIGHT_SKIP);
        increment_slot(m, c, DEST_ROW);

        /* Both the row counter and its inclusive limit are live frame words. */
        c->ax = frame_word(m, c, ROW_INDEX);
        limit = frame_word(m, c, ROW_LIMIT);
        cmp16(c, c->ax, limit);
        if (c->ax == limit)
            return true;
        increment_slot(m, c, ROW_INDEX);
    }
}

static bool draw_selected_layout(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, ROW_LAYOUT_SELECTOR));
    cmp8(c, get_al(c), 0);
    if (get_al(c) != 0)
        cmp8(c, get_al(c), 2);

    /* Modes 0 and 2 reread the selector to choose the width of a unit. */
    if (get_al(c) == 0 || get_al(c) == 2) {
        uint8_t mode = rd8(m, c->ds, ROW_LAYOUT_SELECTOR);
        cmp8(c, mode, 0);
        return draw_rows(m, c, mode == 0 ? TWO_BYTE_UNITS : FOUR_BYTE_UNITS);
    }
    cmp8(c, get_al(c), 1);
    if (get_al(c) != 1)
        return true;
    return draw_rows(m, c, FOUR_BYTE_UNITS_SHARED_MASK);
}

/* A clipped-out sprite returns normally. Keep a call failure distinct from a clipping exit. */
static bool draw_sprite(machine *m, cpu *c)
{
    if (!have_both_buffers(m, c))
        return true;
    select_draw_options(m, c);

    uint8_t clip = rd8(m, c->ds, CLIPPING_ENABLED);
    cmp8(c, clip, 0);
    if (clip == 0) {
        prepare_unclipped(m, c);
        return draw_selected_layout(m, c);
    }

    if (!clip_left(m, c) || !clip_right(m, c))
        return true;

    uint16_t y = frame_word(m, c, Y_POSITION);
    cmp16(c, y, 0);
    if ((int16_t)y < 0) {
        bool visible = clip_top(m, c);
        if (m->status != PR_DOS16_OK)
            return false;
        if (!visible)
            return true;
    } else if (!clip_bottom(m, c)) {
        return true;
    }
    return draw_selected_layout(m, c);
}

static void res_0464_0d71(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x24);
    if (!draw_sprite(m, c))
        return;
    LEAVE_FRAME(m, c, 0x10);
}

DOS16_HANDLER(pr_composite_sprite_rows_with_optional_clipping, 0x0D71u, res_0464_0d71)
