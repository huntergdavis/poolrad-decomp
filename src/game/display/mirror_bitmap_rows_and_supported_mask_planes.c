/* RES_0464_15C7: Mirror source rows horizontally into a destination record.
 * BP+0A and BP+06 are the source and destination far pointers; either nil skips
 * the operation. Copy eight bytes at +09, then mirror data and any source mask
 * for layouts 0, 1 and 2. The result is in destination memory; RETF 8. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_NEAR(1509)
DOS16_CALL_NEAR(1484)
DOS16_CALL_NEAR(1596)

enum row_layout {
    TWO_BYTE_UNITS = 0,
    FOUR_BYTE_GROUPS = 1,  /* one mask byte per group */
    FOUR_SEPARATE_BYTES = 2
};

enum {
    DST_RECORD = 6,
    SRC_RECORD = 0xA,

    DST_OFFSET = -2,
    LAST_UNIT = -4,           /* byte offset of the row's last source unit */
    MASK_ROW_START = -4,      /* same slot in the separate group-mask pass */
    DST_ROW_START = -6,
    ROW_BYTES = -8,
    COLUMN = -0xA,
    ROW = -0xC,
    BYTE_IN_GROUP = -0xD,
    WORD_BUFFER = -0xF,
    SAVED_SOURCE = -0x13,     /* far pointer */
    ROW_LIMIT = -0x15,
    COLUMN_LIMIT = -0x17,

    ROW_COUNT = 0,
    WIDTH_UNITS = 2,
    PR_BITMAP_HEADER_SUBSPAN_OFFSET = 9,              /* Resolved: PR_BITMAP_HEADER_SUBSPAN_OFFSET - Eight-byte bitmap header subspan copied unchanged before mirror layout dispatch. */
    MASK_PTR = 0x13,
    DATA_BYTES = 0x17,
    DS_ROW_LAYOUT = 0x4A1E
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

static bool record_present(machine *m, cpu *c, int record)
{
    c->ax = frame_word(m, c, record);
    c->ax = or16(c, c->ax, frame_word(m, c, record + 2));
    return c->ax != 0;
}

static void push_field_9(machine *m, cpu *c, int record)
{
    c->di = les(m, c, c->ss, frame_address(c, record));
    c->di = add16(c, c->di, PR_BITMAP_HEADER_SUBSPAN_OFFSET);
    push_far_pointer(m, c, c->es, c->di);
}

static bool copy_header_bytes(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, SRC_RECORD));
    frame_store16(m, c, SAVED_SOURCE, c->di);
    frame_store16(m, c, SAVED_SOURCE + 2, c->es);

    /* SYSTEM.Move (also identified at RES_0464_08D4): source, destination, count. */
    push_field_9(m, c, SAVED_SOURCE);
    push_field_9(m, c, DST_RECORD);
    push_word_arg(m, c, 8);
    return call_0AF8_1685(m, c, 0x1604);
}

static bool begin_rows(machine *m, cpu *c)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SAVED_SOURCE), ROW_COUNT);
    frame_store16(m, c, ROW_LIMIT, c->ax);
    c->ax = 1;
    uint16_t limit = frame_word(m, c, ROW_LIMIT);
    cmp16(c, c->ax, limit);
    if (c->ax > limit)
        return false;
    frame_store16(m, c, ROW, c->ax);
    return true;
}

/* AX holds the count. Zero-based loops use an inclusive word limit of count - 1,
 * which wraps to 0xFFFF for a zero count. */
static bool begin_columns(machine *m, cpu *c, bool zero_based)
{
    if (zero_based)
        c->ax = dec16(c, c->ax);
    frame_store16(m, c, COLUMN_LIMIT, c->ax);
    c->ax = zero_based ? xor16(c, c->ax, c->ax) : 1;

    uint16_t limit = frame_word(m, c, COLUMN_LIMIT);
    cmp16(c, c->ax, limit);
    if (c->ax > limit)
        return false;
    frame_store16(m, c, COLUMN, c->ax);
    return true;
}

static bool advance_index(machine *m, cpu *c, int index_slot, int limit_slot)
{
    c->ax = frame_word(m, c, index_slot);
    uint16_t limit = frame_word(m, c, limit_slot);
    cmp16(c, c->ax, limit);
    if (c->ax == limit)
        return false;
    frame_store16(m, c, index_slot, inc16(c, frame_word(m, c, index_slot)));
    return true;
}

/* Read from the right by the distance already written from the left. */
static void mirrored_offset(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, LAST_UNIT);
    c->ax = sub16(c, c->ax, frame_word(m, c, DST_OFFSET));
    c->ax = add16(c, c->ax, frame_word(m, c, DST_ROW_START));
}

enum row_part { ROW_DATA, ROW_MASK };

static void push_word_address(machine *m, cpu *c, int record, enum row_part part)
{
    if (part == ROW_DATA) {
        push_data_address(m, c, record);
        return;
    }
    locate_mask(m, c, record);
    push_far_pointer(m, c, c->es, c->di);
}

static bool mirror_word(machine *m, cpu *c, enum row_part part)
{
    /* Move the word through a stack buffer on both sides of the transform. */
    mirrored_offset(m, c);
    push_word_address(m, c, SAVED_SOURCE, part);
    dos16_push_ss_di_offset(m, c, frame_address(c, WORD_BUFFER));
    push_word_arg(m, c, 2);
    if (!call_0AF8_1685(m, c, part == ROW_DATA ? 0x1688 : 0x16DD))
        return false;

    push_frame_word(m, c, (uint16_t)WORD_BUFFER);
    /* Resolved: reverse_word_two_bit_groups_using_mask_table - takes the buffered word; AX replaces it for data and mask */
    if (!call_near_1509(m, c, part == ROW_DATA ? 0x168F : 0x16E4))
        return false;
    frame_store16(m, c, WORD_BUFFER, c->ax);

    dos16_push_ss_di_offset(m, c, frame_address(c, WORD_BUFFER));
    c->ax = frame_word(m, c, DST_OFFSET);
    push_word_address(m, c, DST_RECORD, part);
    push_word_arg(m, c, 2);
    return call_0AF8_1685(m, c, part == ROW_DATA ? 0x16AE : 0x1703);
}

static uint16_t byte_address(machine *m, cpu *c, int record, enum row_part part)
{
    if (part == ROW_MASK) {
        locate_mask(m, c, record);
        return c->di;
    }
    locate_data(m, c, record);
    return (uint16_t)(c->di + DATA_BYTES);
}

static bool mirror_byte(machine *m, cpu *c, enum row_part part)
{
    mirrored_offset(m, c);
    uint16_t source = byte_address(m, c, SAVED_SOURCE, part);
    push_byte_arg(m, c, rd8(m, c->es, source));
    /* Resolved: swap_high_and_low_nibbles_of_byte - takes AX with data or mask in AL and offset high byte in AH; stores returned AL */
    if (!call_near_1596(m, c, part == ROW_DATA ? 0x18E9 : 0x191E))
        return false;
    set_dl(c, get_al(c));
    c->ax = frame_word(m, c, DST_OFFSET);
    uint16_t destination = byte_address(m, c, DST_RECORD, part);
    wr8(m, c->es, destination, get_dl(c));
    return true;
}

static bool mirror_group(machine *m, cpu *c)
{
    /* Reverse group order, retaining the byte position within each group. */
    frame_store8(m, c, BYTE_IN_GROUP, 0);
    for (;;) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BYTE_IN_GROUP));
        c->dx = c->ax;
        mirrored_offset(m, c);
        c->ax = add16(c, c->ax, c->dx);
        locate_data(m, c, SAVED_SOURCE);
        push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + DATA_BYTES)));
        /* Resolved: reverse_bits_in_unsigned_byte - takes AX with source byte in AL and offset high byte in AH; returns AL for storage */
        if (!call_near_1484(m, c, 0x17AE))
            return false;

        set_dl(c, get_al(c));
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BYTE_IN_GROUP));
        c->ax = add16(c, c->ax, frame_word(m, c, DST_OFFSET));
        locate_data(m, c, DST_RECORD);
        wr8(m, c->es, (uint16_t)(c->di + DATA_BYTES), get_dl(c));

        uint8_t position = frame_byte(m, c, BYTE_IN_GROUP);
        cmp8(c, position, 3);
        if (position == 3)
            return true;
        frame_store8(m, c, BYTE_IN_GROUP, inc8(c, frame_byte(m, c, BYTE_IN_GROUP)));
    }
}

static bool mirror_unit(machine *m, cpu *c, enum row_layout layout)
{
    /* Only layout 1 defers its mask to a second pass. */
    if (layout == FOUR_BYTE_GROUPS) {
        if (!mirror_group(m, c))
            return false;
        frame_store16(m, c, DST_OFFSET, add16(c, frame_word(m, c, DST_OFFSET), 4));
    } else if (layout == TWO_BYTE_UNITS) {
        if (!mirror_word(m, c, ROW_DATA))
            return false;
        if (source_has_mask(m, c, SAVED_SOURCE) && !mirror_word(m, c, ROW_MASK))
            return false;
        frame_store16(m, c, DST_OFFSET, add16(c, frame_word(m, c, DST_OFFSET), 2));
    } else {
        if (!mirror_byte(m, c, ROW_DATA))
            return false;
        if (source_has_mask(m, c, SAVED_SOURCE) && !mirror_byte(m, c, ROW_MASK))
            return false;
        frame_store16(m, c, DST_OFFSET, inc16(c, frame_word(m, c, DST_OFFSET)));
    }
    return true;
}

static void prepare_data_rows(machine *m, cpu *c, enum row_layout layout)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SAVED_SOURCE), WIDTH_UNITS);
    c->ax = shl16(c, c->ax, 1);
    if (layout != TWO_BYTE_UNITS)
        c->ax = shl16(c, c->ax, 1);
    frame_store16(m, c, ROW_BYTES, c->ax);

    /* Start at the last word, group or individual byte of the first row. */
    c->ax = frame_word(m, c, ROW_BYTES);
    if (layout == FOUR_BYTE_GROUPS) {
        c->ax = sub16(c, c->ax, 4);
    } else {
        c->ax = dec16(c, c->ax);
        if (layout == TWO_BYTE_UNITS)
            c->ax = dec16(c, c->ax);
    }
    frame_store16(m, c, LAST_UNIT, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, DST_OFFSET, c->ax);
}

static bool mirror_data_rows(machine *m, cpu *c, enum row_layout layout)
{
    prepare_data_rows(m, c, layout);
    if (!begin_rows(m, c))
        return true;

    do {
        c->ax = frame_word(m, c, DST_OFFSET);
        frame_store16(m, c, DST_ROW_START, c->ax);
        if (layout == FOUR_SEPARATE_BYTES)
            c->ax = frame_word(m, c, ROW_BYTES);
        else
            dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SAVED_SOURCE), WIDTH_UNITS);

        if (begin_columns(m, c, layout == TWO_BYTE_UNITS)) {
            do {
                if (!mirror_unit(m, c, layout))
                    return false;
            } while (advance_index(m, c, COLUMN, COLUMN_LIMIT));
        }
        c->ax = frame_word(m, c, ROW_BYTES);
        frame_store16(m, c, LAST_UNIT, add16(c, frame_word(m, c, LAST_UNIT), c->ax));
    } while (advance_index(m, c, ROW, ROW_LIMIT));
    return true;
}

static bool mirror_group_mask_byte(machine *m, cpu *c)
{
    /* The mask pass reads forward and writes back from the right edge. */
    c->ax = frame_word(m, c, MASK_ROW_START);
    c->ax = add16(c, c->ax, frame_word(m, c, COLUMN));
    locate_mask(m, c, SAVED_SOURCE);
    push_byte_arg(m, c, rd8(m, c->es, c->di));
    if (!call_near_1484(m, c, 0x1840))
        return false;

    set_dl(c, get_al(c));
    c->ax = frame_word(m, c, MASK_ROW_START);
    c->di = les(m, c, c->ss, frame_address(c, SAVED_SOURCE));
    c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + WIDTH_UNITS)));
    c->ax = sub16(c, c->ax, frame_word(m, c, COLUMN));
    c->ax = dec16(c, c->ax);
    locate_mask(m, c, DST_RECORD);
    wr8(m, c->es, c->di, get_dl(c));
    return true;
}

static bool mirror_group_masks(machine *m, cpu *c)
{
    if (!source_has_mask(m, c, SAVED_SOURCE))
        return true;
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, MASK_ROW_START, c->ax);
    if (!begin_rows(m, c))
        return true;

    do {
        dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SAVED_SOURCE), WIDTH_UNITS);
        if (begin_columns(m, c, true)) {
            do {
                if (!mirror_group_mask_byte(m, c))
                    return false;
            } while (advance_index(m, c, COLUMN, COLUMN_LIMIT));
        }
        dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SAVED_SOURCE), WIDTH_UNITS);
        frame_store16(m, c, MASK_ROW_START, add16(c, frame_word(m, c, MASK_ROW_START), c->ax));
    } while (advance_index(m, c, ROW, ROW_LIMIT));
    return true;
}

static bool mirror_records(machine *m, cpu *c)
{
    if (!record_present(m, c, SRC_RECORD) || !record_present(m, c, DST_RECORD))
        return true;
    if (!copy_header_bytes(m, c))
        return false;

    set_al(c, rd8(m, c->ds, DS_ROW_LAYOUT));
    cmp8(c, get_al(c), TWO_BYTE_UNITS);
    if (get_al(c) == TWO_BYTE_UNITS)
        return mirror_data_rows(m, c, TWO_BYTE_UNITS);
    cmp8(c, get_al(c), FOUR_BYTE_GROUPS);
    if (get_al(c) == FOUR_BYTE_GROUPS)
        return mirror_data_rows(m, c, FOUR_BYTE_GROUPS) && mirror_group_masks(m, c);
    cmp8(c, get_al(c), FOUR_SEPARATE_BYTES);
    if (get_al(c) == FOUR_SEPARATE_BYTES)
        return mirror_data_rows(m, c, FOUR_SEPARATE_BYTES);
    return true;
}

static void res_0464_15c7(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x18);
    if (!mirror_records(m, c))
        return;
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_mirror_bitmap_rows_and_supported_mask_planes, 0x15C7u, res_0464_15c7)
