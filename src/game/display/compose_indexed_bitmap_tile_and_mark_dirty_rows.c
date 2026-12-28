/* RES_0464_08D4: Copy or mask rows from the far source (BP+0A) into the far
 * destination (BP+06), marking each destination row and extending its byte bounds.
 * BP+0E bit 0 requests masking; the byte at BP+10 selects the source by stride.
 * BP+12 gives the starting row in groups of eight, BP+14 the signed left inset
 * in width units (both words). The result is in memory; RETF 0x10. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 1685)

enum row_layout {
    TWO_BYTE_UNITS = 0,
    FOUR_BYTE_GROUPS = 1,  /* one mask byte per group */
    FOUR_SEPARATE_BYTES = 2
};

enum {
    DST_RECORD = 6,
    SRC_RECORD = 0xA,
    MASK_FLAGS = 0xE,
    SOURCE_INDEX = 0x10,
    START_ROW_GROUP = 0x12,
    LEFT_INSET = 0x14,

    LEFT_SKIP = -2,          /* width units until scaled to bytes */
    RIGHT_SKIP = -4,
    ROW_BYTES = -6,
    SRC_OFFSET = -8,
    DST_OFFSET = -0xA,
    LAST_SOURCE_ROW = -0xC,
    SOURCE_ROW = -0xE,
    MASK_OFFSET = -0x10,
    BYTES_LEFT_IN_GROUP = -0x11,
    DST_ROW = -0x13,
    LEFT_AT_MINIMUM = -0x15,
    USE_MASK = -0x16,
    ROW_LIMIT = -0x18,
    BYTE_LIMIT = -0x19,

    ROW_COUNT = 0,
    WIDTH_UNITS = 2,
    SOURCE_STRIDE = 0x11,
    MASK_PTR = 0x13,
    DATA_BYTES = 0x17,

    DS_ROW_LAYOUT = 0x4A1E,
    DS_ROW_MARKED = 0x4A28,
    DS_ROW_LEFT = 0x4AD0,
    DS_ROW_MIN_OFFSET = 0x4C20,
    DS_ROW_MAX_OFFSET = 0x4D70,
    DS_BYTE_INDEX = 0x70C7
};

/* The mask is a far pointer; the data bytes are inline in the record. */
static bool source_has_mask(machine *m, cpu *c, int source)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, source), MASK_PTR);
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + MASK_PTR + 2)));
    return c->ax != 0;
}

/* AX is the byte offset. Data loads and stores use DATA_BYTES as a displacement. */
static void locate_data(machine *m, cpu *c, int record)
{
    c->di = les(m, c, c->ss, frame_address(c, record));
    c->di = add16(c, c->di, c->ax);
}

static void push_data_address(machine *m, cpu *c, int record)
{
    locate_data(m, c, record);
    c->di = add16(c, c->di, DATA_BYTES);
    push_far_pointer(m, c, c->es, c->di);
}

static void locate_mask(machine *m, cpu *c, int record)
{
    c->di = les(m, c, c->ss, frame_address(c, record));
    c->di = les(m, c, c->es, (uint16_t)(c->di + MASK_PTR));
    c->di = add16(c, c->di, c->ax);
}

static void select_mask(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, MASK_FLAGS));
    set_al(c, and8(c, get_al(c), 1));
    bool masked = test_al(m, c) != 0 && source_has_mask(m, c, SRC_RECORD);
    set_al(c, masked ? 1 : 0);
    frame_store8(m, c, USE_MASK, get_al(c));
}

static void position_rows(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, START_ROW_GROUP);
    set_cl(c, 3);
    c->ax = shl16(c, c->ax, get_cl(c));
    frame_store16(m, c, DST_ROW, c->ax);
    c->ax = frame_word(m, c, DST_ROW);
    c->di = les(m, c, c->ss, frame_address(c, DST_RECORD));
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + WIDTH_UNITS)));
    frame_store16(m, c, DST_OFFSET, c->ax);

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SRC_RECORD), ROW_COUNT);
    c->ax = dec16(c, c->ax);
    frame_store16(m, c, LAST_SOURCE_ROW, c->ax);
    c->ax = frame_word(m, c, LEFT_INSET);
    frame_store16(m, c, LEFT_SKIP, c->ax);

    /* Right skip = destination width - (signed inset + source width).
     * Both widths zero-extend; only the low word of the difference is kept. */
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SRC_RECORD), WIDTH_UNITS);
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = frame_word(m, c, LEFT_INSET);
    cwd(c);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
    c->cx = c->ax;
    c->bx = c->dx;
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, DST_RECORD), WIDTH_UNITS);
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = sub16(c, c->ax, c->cx);
    c->dx = sbb16(c, c->dx, c->bx);
    frame_store16(m, c, RIGHT_SKIP, c->ax);
}

static bool uses_byte_masks(cpu *c)
{
    cmp8(c, get_al(c), TWO_BYTE_UNITS);
    if (get_al(c) == TWO_BYTE_UNITS)
        return true;
    cmp8(c, get_al(c), FOUR_SEPARATE_BYTES);
    return get_al(c) == FOUR_SEPARATE_BYTES;
}

static void scale_to_bytes(cpu *c, enum row_layout layout)
{
    c->ax = shl16(c, c->ax, 1);
    if (layout != TWO_BYTE_UNITS)
        c->ax = shl16(c, c->ax, 1);
}

static void prepare_offsets(machine *m, cpu *c, enum row_layout layout)
{
    /* Only the grouped layout records the unscaled inset at a new minimum. */
    c->ax = frame_word(m, c, LEFT_SKIP);
    if (layout != FOUR_BYTE_GROUPS)
        scale_to_bytes(c, layout);
    frame_store16(m, c, LEFT_AT_MINIMUM, c->ax);

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SRC_RECORD), WIDTH_UNITS);
    scale_to_bytes(c, layout);
    frame_store16(m, c, ROW_BYTES, c->ax);
    c->ax = frame_word(m, c, LEFT_SKIP);
    scale_to_bytes(c, layout);
    frame_store16(m, c, LEFT_SKIP, c->ax);
    c->ax = frame_word(m, c, RIGHT_SKIP);
    scale_to_bytes(c, layout);
    frame_store16(m, c, RIGHT_SKIP, c->ax);

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SOURCE_INDEX));
    c->di = les(m, c, c->ss, frame_address(c, SRC_RECORD));
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + SOURCE_STRIDE)));
    frame_store16(m, c, SRC_OFFSET, c->ax);
    if (layout == FOUR_BYTE_GROUPS) {
        c->ax = frame_word(m, c, SRC_OFFSET);
        c->ax = shr16(c, c->ax, 1);
        c->ax = shr16(c, c->ax, 1);
        frame_store16(m, c, MASK_OFFSET, c->ax);
        frame_store8(m, c, BYTES_LEFT_IN_GROUP, 4);
    }
    c->ax = frame_word(m, c, DST_OFFSET);
    scale_to_bytes(c, layout);
    frame_store16(m, c, DST_OFFSET, c->ax);
}

static void index_row_words(machine *m, cpu *c)
{
    c->di = frame_word(m, c, DST_ROW);
    c->di = shl16(c, c->di, 1);
}

static void begin_row(machine *m, cpu *c)
{
    c->di = frame_word(m, c, DST_ROW);
    wr8(m, c->ds, (uint16_t)(c->di + DS_ROW_MARKED), 1);
    c->ax = frame_word(m, c, LEFT_SKIP);
    frame_store16(m, c, DST_OFFSET, add16(c, frame_word(m, c, DST_OFFSET), c->ax));

    index_row_words(m, c);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_ROW_MIN_OFFSET));
    uint16_t start = frame_word(m, c, DST_OFFSET);
    cmp16(c, c->ax, start);
    if (c->ax <= start)
        return;

    c->ax = frame_word(m, c, LEFT_AT_MINIMUM);
    index_row_words(m, c);
    wr16(m, c->ds, (uint16_t)(c->di + DS_ROW_LEFT), c->ax);
    c->ax = frame_word(m, c, DST_OFFSET);
    index_row_words(m, c);
    wr16(m, c->ds, (uint16_t)(c->di + DS_ROW_MIN_OFFSET), c->ax);
}

static void finish_row(machine *m, cpu *c)
{
    /* The stored maximum is inclusive, even when the byte loop was skipped. */
    c->ax = frame_word(m, c, DST_OFFSET);
    c->ax = dec16(c, c->ax);
    index_row_words(m, c);
    uint16_t maximum = rd16(m, c->ds, (uint16_t)(c->di + DS_ROW_MAX_OFFSET));
    cmp16(c, c->ax, maximum);
    if (c->ax > maximum) {
        c->ax = frame_word(m, c, DST_OFFSET);
        c->ax = dec16(c, c->ax);
        index_row_words(m, c);
        wr16(m, c->ds, (uint16_t)(c->di + DS_ROW_MAX_OFFSET), c->ax);
    }

    c->ax = frame_word(m, c, RIGHT_SKIP);
    frame_store16(m, c, DST_OFFSET, add16(c, frame_word(m, c, DST_OFFSET), c->ax));
    frame_store16(m, c, DST_ROW, inc16(c, frame_word(m, c, DST_ROW)));
}

static bool move_row(machine *m, cpu *c, uint16_t return_ip)
{
    /* SYSTEM.Move takes source, destination, then the full word byte count. */
    c->ax = frame_word(m, c, SRC_OFFSET);
    push_data_address(m, c, SRC_RECORD);
    c->ax = frame_word(m, c, DST_OFFSET);
    push_data_address(m, c, DST_RECORD);
    push_frame_word(m, c, (uint16_t)ROW_BYTES);
    if (!call_0AF8_1685(m, c, return_ip))
        return false;

    c->ax = frame_word(m, c, ROW_BYTES);
    frame_store16(m, c, SRC_OFFSET, add16(c, frame_word(m, c, SRC_OFFSET), c->ax));
    c->ax = frame_word(m, c, ROW_BYTES);
    frame_store16(m, c, DST_OFFSET, add16(c, frame_word(m, c, DST_OFFSET), c->ax));
    return true;
}

static void merge_byte(machine *m, cpu *c, int mask_index)
{
    /* Destination = (old destination & mask) | source. */
    c->ax = frame_word(m, c, SRC_OFFSET);
    locate_data(m, c, SRC_RECORD);
    set_cl(c, rd8(m, c->es, (uint16_t)(c->di + DATA_BYTES)));
    c->ax = frame_word(m, c, mask_index);
    locate_mask(m, c, SRC_RECORD);
    set_dl(c, rd8(m, c->es, c->di));

    c->ax = frame_word(m, c, DST_OFFSET);
    locate_data(m, c, DST_RECORD);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + DATA_BYTES)));
    set_al(c, and8(c, get_al(c), get_dl(c)));
    set_al(c, or8(c, get_al(c), get_cl(c)));
    set_dl(c, get_al(c));
    c->ax = frame_word(m, c, DST_OFFSET);
    locate_data(m, c, DST_RECORD);
    wr8(m, c->es, (uint16_t)(c->di + DATA_BYTES), get_dl(c));
}

static void advance_group_mask(machine *m, cpu *c)
{
    frame_store8(m, c, BYTES_LEFT_IN_GROUP, dec8(c, frame_byte(m, c, BYTES_LEFT_IN_GROUP)));
    uint8_t remaining = frame_byte(m, c, BYTES_LEFT_IN_GROUP);
    cmp8(c, remaining, 0);
    if (remaining == 0) {
        frame_store8(m, c, BYTES_LEFT_IN_GROUP, 4);
        frame_store16(m, c, MASK_OFFSET, inc16(c, frame_word(m, c, MASK_OFFSET)));
    }
}

static void merge_row(machine *m, cpu *c, bool grouped)
{
    /* Unlike Move, this loop tests the low byte of the row size as signed. */
    set_al(c, frame_byte(m, c, ROW_BYTES));
    frame_store8(m, c, BYTE_LIMIT, get_al(c));
    set_al(c, 1);
    uint8_t limit = frame_byte(m, c, BYTE_LIMIT);
    cmp8(c, get_al(c), limit);
    if ((int8_t)get_al(c) > (int8_t)limit)
        return;

    wr8(m, c->ds, DS_BYTE_INDEX, get_al(c));
    for (;;) {
        merge_byte(m, c, grouped ? MASK_OFFSET : SRC_OFFSET);
        frame_store16(m, c, SRC_OFFSET, inc16(c, frame_word(m, c, SRC_OFFSET)));
        if (grouped)
            advance_group_mask(m, c);
        frame_store16(m, c, DST_OFFSET, inc16(c, frame_word(m, c, DST_OFFSET)));

        set_al(c, rd8(m, c->ds, DS_BYTE_INDEX));
        limit = frame_byte(m, c, BYTE_LIMIT);
        cmp8(c, get_al(c), limit);
        if (get_al(c) == limit)
            return;
        wr8(m, c->ds, DS_BYTE_INDEX, inc8(c, rd8(m, c->ds, DS_BYTE_INDEX)));
    }
}

static bool compose_rows(machine *m, cpu *c, bool grouped)
{
    uint8_t masked = frame_byte(m, c, USE_MASK);
    cmp8(c, masked, 0);

    /* The inclusive word limit is height minus one, wrapping at zero height. */
    c->ax = frame_word(m, c, LAST_SOURCE_ROW);
    frame_store16(m, c, ROW_LIMIT, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    uint16_t limit = frame_word(m, c, ROW_LIMIT);
    cmp16(c, c->ax, limit);
    if (c->ax > limit)
        return true;

    frame_store16(m, c, SOURCE_ROW, c->ax);
    for (;;) {
        begin_row(m, c);
        if (masked) {
            merge_row(m, c, grouped);
        } else if (!move_row(m, c, grouped ? 0x0D2F : 0x0B35)) {
            return false;
        }
        finish_row(m, c);

        c->ax = frame_word(m, c, SOURCE_ROW);
        limit = frame_word(m, c, ROW_LIMIT);
        cmp16(c, c->ax, limit);
        if (c->ax == limit)
            return true;
        frame_store16(m, c, SOURCE_ROW, inc16(c, frame_word(m, c, SOURCE_ROW)));
    }
}

static bool compose(machine *m, cpu *c)
{
    select_mask(m, c);
    position_rows(m, c);

    enum row_layout layout;
    set_al(c, rd8(m, c->ds, DS_ROW_LAYOUT));
    if (uses_byte_masks(c)) {
        /* The second layout read selects the byte scale independently. */
        uint8_t scale_selector = rd8(m, c->ds, DS_ROW_LAYOUT);
        cmp8(c, scale_selector, TWO_BYTE_UNITS);
        layout = scale_selector == TWO_BYTE_UNITS ? TWO_BYTE_UNITS : FOUR_SEPARATE_BYTES;
    } else {
        cmp8(c, get_al(c), FOUR_BYTE_GROUPS);
        if (get_al(c) != FOUR_BYTE_GROUPS)
            return true;
        layout = FOUR_BYTE_GROUPS;
    }

    prepare_offsets(m, c, layout);
    return compose_rows(m, c, layout == FOUR_BYTE_GROUPS);
}

static void res_0464_08d4(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x1A);
    if (!compose(m, c))
        return;
    LEAVE_FRAME(m, c, 0x10);
}

DOS16_HANDLER(pr_compose_indexed_bitmap_tile_and_mark_dirty_rows, 0x08D4u, res_0464_08d4)
