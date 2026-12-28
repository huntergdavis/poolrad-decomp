/* RES_0464_02A5: convert packed nibbles by table (mode 0) or by bit tests
 * (mode 1), or copy whole spans (mode 2). Arguments: far destination record,
 * match byte, source offset word and far source base. Results go to record+17h
 * and the optional mask buffer pointed to at +13h. A nil record or an
 * unrecognized mode skips processing; the far return drops 14 argument bytes. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(007B)

/* Frame slots. The copy path reuses two of the block-loop words. */
enum {
    RECORD_ARG = 6,
    MATCH_BYTE = 0xA,
    SOURCE_OFFSET = 0xE,
    SOURCE_BASE = 0x10,

    INPUT_BLOCK = -0x15,     /* Four bytes, high nibble first in each byte. */
    PASS_INDEX = -0x16,
    BLOCK_INDEX = -0x18,
    COPY_INDEX = BLOCK_INDEX,
    GROUP_INDEX = -0x1A,
    OUTPUT_OFFSET = -0x1C,
    MASK_OFFSET = -0x1E,
    BLOCK_MASK = -0x1F,
    NIBBLE_INDEX = -0x20,
    MASK_WORD_INDEX = NIBBLE_INDEX,
    MASK_BYTE_NUMBER = -0x21,
    POSITION_BIT = -0x22,
    LANE_INDEX = -0x23,
    NIBBLE = -0x24,
    RECORD_PTR = -0x28,
    LAST_PASS = -0x29,
    LAST_GROUP = -0x2B,
    LAST_COPY_INDEX = LAST_GROUP,
    LAST_BLOCK = -0x2D
};

/* Destination record, including the inline output bytes. */
enum {
    GROUP_COUNT = 0,
    BLOCKS_PER_GROUP = 2,
    PASS_COUNT = 8,
    PR_BITMAP_NIBBLE_TABLE_OFFSET = 9,             /* Resolved: PR_BITMAP_NIBBLE_TABLE_OFFSET - Bitmap packed nibble table address at destination header +09h. */
    COPY_LENGTH = 0x11,
    MASK_PTR = 0x13,
    OUTPUT_BYTES = 0x17
};

enum {
    MASK_WORDS = 0x25E5,     /* DS words indexed by position when expanding the block mask. */
    LANE_TESTS = 0x25F6,     /* DS byte masks tested against the current nibble. */
    TABLE_BITS = 0x25FA,     /* DS byte at 4 * AL from 007B + saved position. */
    CONVERSION_MODE = 0x4A1E,
    TABLE_MODE = 0,
    LANE_MODE = 1,
    COPY_MODE = 2
};

/* Loop tests and increments are separate reads of the frame slot. */
static bool next_byte_index(machine *m, cpu *c, int slot, uint8_t last)
{
    uint8_t index = frame_byte(m, c, slot);
    cmp8(c, index, last);
    if (index == last)
        return false;
    frame_store8(m, c, slot, inc8(c, frame_byte(m, c, slot)));
    return true;
}

/* AX holds the first index; the inclusive limit is an unsigned word. */
static bool start_word_range(machine *m, cpu *c, int slot, int limit_slot)
{
    uint16_t last = frame_word(m, c, limit_slot);
    cmp16(c, c->ax, last);
    if (c->ax > last)
        return false;
    frame_store16(m, c, slot, c->ax);
    return true;
}

static bool next_word_index(machine *m, cpu *c, int slot, int limit_slot)
{
    c->ax = frame_word(m, c, slot);
    uint16_t last = frame_word(m, c, limit_slot);
    cmp16(c, c->ax, last);
    if (c->ax == last)
        return false;
    frame_store16(m, c, slot, inc16(c, frame_word(m, c, slot)));
    return true;
}

static void push_source_address(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, SOURCE_OFFSET);
    c->di = les(m, c, c->ss, frame_address(c, SOURCE_BASE));
    c->di = add16(c, c->di, c->ax);
    push_far_pointer(m, c, c->es, c->di);
}

static bool has_mask(machine *m, cpu *c)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, RECORD_PTR), MASK_PTR);
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + MASK_PTR + 2)));
    return c->ax != 0;
}

/* Reload the far mask pointer and index it by the byte offset in AX. */
static void select_mask_byte(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, RECORD_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + MASK_PTR));
    c->di = add16(c, c->di, c->ax);
}

/* ES:DI + OUTPUT_BYTES addresses the byte. Only mode 1 adds a lane index. */
static void select_output(machine *m, cpu *c, uint8_t mode)
{
    if (mode == LANE_MODE) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LANE_INDEX));
        c->ax = add16(c, c->ax, frame_word(m, c, OUTPUT_OFFSET));
    } else {
        c->ax = frame_word(m, c, mode == COPY_MODE ? COPY_INDEX : OUTPUT_OFFSET);
    }
    c->di = les(m, c, c->ss, frame_address(c, RECORD_PTR));
    c->di = add16(c, c->di, c->ax);
}

/* The mask index arrives in AX. Recompute the destination for the store. */
static void clear_masked_bits(machine *m, cpu *c, uint8_t mode)
{
    select_mask_byte(m, c);
    set_al(c, rd8(m, c->es, c->di));
    set_al(c, (uint8_t)~get_al(c));
    set_dl(c, get_al(c));

    select_output(m, c, mode);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + OUTPUT_BYTES)));
    set_al(c, and8(c, get_al(c), get_dl(c)));
    set_dl(c, get_al(c));
    select_output(m, c, mode);
    wr8(m, c->es, (uint16_t)(c->di + OUTPUT_BYTES), get_dl(c));
}

static void shift_position_bit(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, POSITION_BIT));
    c->ax = shr16(c, c->ax, 1);
    frame_store8(m, c, POSITION_BIT, get_al(c));
}

/* Odd indices select the low nibble. The shift still sets AL and flags. */
static bool uses_low_nibble(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, NIBBLE_INDEX));
    bool odd = (get_al(c) & 1) != 0;
    set_al(c, shr8(c, get_al(c), 1));
    return odd;
}

/* The table path saves a position on the stack between testing the index
 * and reading it again. Only that path masks off the low bits before SHR. */
static void load_nibble(machine *m, cpu *c, bool low, uint8_t mode)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, NIBBLE_INDEX));
    c->ax = shr16(c, c->ax, 1);
    c->di = c->ax;
    uint8_t packed = frame_byte(m, c, INPUT_BLOCK + c->di);
    if (low) {
        set_al(c, packed);
        set_al(c, and8(c, get_al(c), 0x0F));
        return;
    }

    if (mode == TABLE_MODE) {
        set_al(c, packed);
        set_al(c, and8(c, get_al(c), 0xF0));
        clear_ah(c);
    } else {
        dos16_zero_extend_byte_ax(c, packed);
    }
    c->cx = 4;
    c->ax = shr16(c, c->ax, get_cl(c));
}

/* Mode 0: merge a table word with the zero-extended mask byte; store only AL. */
static void merge_mask_word(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, MASK_WORD_INDEX));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + MASK_WORDS));

    c->ax = frame_word(m, c, MASK_OFFSET);
    select_mask_byte(m, c);
    dos16_zero_extend_byte_ax(c, rd8(m, c->es, c->di));
    c->ax = or16(c, c->ax, c->dx);
    set_dl(c, get_al(c));
    c->ax = frame_word(m, c, MASK_OFFSET);
    select_mask_byte(m, c);
    wr8(m, c->es, c->di, get_dl(c));
}

/* Use the two halves of the returned mask in turn, starting with bit 7. */
static void expand_block_mask(machine *m, cpu *c)
{
    frame_store8(m, c, BLOCK_MASK, get_al(c));
    frame_store8(m, c, POSITION_BIT, 0x80);
    frame_store8(m, c, MASK_BYTE_NUMBER, 1);
    do {
        frame_store8(m, c, MASK_WORD_INDEX, 4);
        do {
            set_al(c, frame_byte(m, c, POSITION_BIT));
            set_al(c, and8(c, get_al(c), frame_byte(m, c, BLOCK_MASK)));
            if (test_al(m, c) != 0)
                merge_mask_word(m, c);
            shift_position_bit(m, c);
        } while (next_byte_index(m, c, MASK_WORD_INDEX, 7));
        frame_store16(m, c, MASK_OFFSET, inc16(c, frame_word(m, c, MASK_OFFSET)));
    } while (next_byte_index(m, c, MASK_BYTE_NUMBER, 2));
}

/* Keep the position below the six argument bytes until 007B returns. */
static bool merge_table_nibble(machine *m, cpu *c, bool second_byte)
{
    bool low = uses_low_nibble(m, c);
    if (second_byte) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, NIBBLE_INDEX));
        c->ax = sub16(c, c->ax, 4);
        push16(m, c, c->ax);
    } else {
        push_zero_extended_byte(m, c, frame_byte(m, c, NIBBLE_INDEX));
    }

    load_nibble(m, c, low, TABLE_MODE);
    push16(m, c, c->ax);
    c->di = les(m, c, c->ss, frame_address(c, RECORD_PTR));
    c->di = add16(c, c->di, PR_BITMAP_NIBBLE_TABLE_OFFSET);
    push_far_pointer(m, c, c->es, c->di);
    uint16_t return_ip = second_byte ? (low ? 0x04FA : 0x0553)
                                     : (low ? 0x03FA : 0x0450);
    /* Resolved: read_high_first_nibble_from_eight_byte_copy - takes the nibble word and record+9 far address; AL selects a table row */
    if (!call_near_007B(m, c, return_ip))
        return false;

    clear_ah(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = pop16(m, c);
    c->di = add16(c, c->di, c->ax);
    set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + TABLE_BITS)));

    select_output(m, c, TABLE_MODE);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + OUTPUT_BYTES)));
    set_al(c, or8(c, get_al(c), get_dl(c)));
    set_dl(c, get_al(c));
    select_output(m, c, TABLE_MODE);
    wr8(m, c->es, (uint16_t)(c->di + OUTPUT_BYTES), get_dl(c));
    return true;
}

static bool build_table_byte(machine *m, cpu *c, bool second_byte)
{
    frame_store8(m, c, NIBBLE_INDEX, second_byte ? 4 : 0);
    do {
        if (!merge_table_nibble(m, c, second_byte))
            return false;
    } while (next_byte_index(m, c, NIBBLE_INDEX, second_byte ? 7 : 3));

    /* Mask expansion advanced past both bytes. Test the pointer again after the calls. */
    if (has_mask(m, c)) {
        c->ax = frame_word(m, c, MASK_OFFSET);
        c->ax = dec16(c, c->ax);
        if (!second_byte)
            c->ax = dec16(c, c->ax);
        clear_masked_bits(m, c, TABLE_MODE);
    }
    frame_store16(m, c, OUTPUT_OFFSET, inc16(c, frame_word(m, c, OUTPUT_OFFSET)));
    return true;
}

/* Mode 1: set the position bit in each lane selected by the nibble. */
static void scatter_nibble(machine *m, cpu *c)
{
    bool low = uses_low_nibble(m, c);
    load_nibble(m, c, low, LANE_MODE);
    frame_store8(m, c, NIBBLE, get_al(c));

    frame_store8(m, c, LANE_INDEX, 0);
    do {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LANE_INDEX));
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + LANE_TESTS)));
        set_al(c, and8(c, get_al(c), frame_byte(m, c, NIBBLE)));
        if (test_al(m, c) == 0)
            continue;

        select_output(m, c, LANE_MODE);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + OUTPUT_BYTES)));
        set_al(c, or8(c, get_al(c), frame_byte(m, c, POSITION_BIT)));
        set_dl(c, get_al(c));
        select_output(m, c, LANE_MODE);
        wr8(m, c->es, (uint16_t)(c->di + OUTPUT_BYTES), get_dl(c));
    } while (next_byte_index(m, c, LANE_INDEX, 3));
}

static void build_lanes(machine *m, cpu *c)
{
    frame_store8(m, c, POSITION_BIT, 0x80);
    frame_store8(m, c, NIBBLE_INDEX, 0);
    do {
        scatter_nibble(m, c);
        shift_position_bit(m, c);
    } while (next_byte_index(m, c, NIBBLE_INDEX, 7));

    /* Each lane reads the preceding mask byte afresh. */
    if (has_mask(m, c)) {
        frame_store8(m, c, LANE_INDEX, 0);
        do {
            c->ax = frame_word(m, c, MASK_OFFSET);
            c->ax = dec16(c, c->ax);
            clear_masked_bits(m, c, LANE_MODE);
        } while (next_byte_index(m, c, LANE_INDEX, 3));
    }
    frame_store16(m, c, OUTPUT_OFFSET, add16(c, frame_word(m, c, OUTPUT_OFFSET), 4));
}

static bool make_block_mask(machine *m, cpu *c, uint8_t mode)
{
    /* The match byte replaces AL only. Push the second input word before the first. */
    push_byte_arg(m, c, frame_byte(m, c, MATCH_BYTE));
    push16(m, c, frame_word(m, c, INPUT_BLOCK + 2));
    push16(m, c, frame_word(m, c, INPUT_BLOCK));
    /* Resolved: build_eight_nibble_match_mask - receives these three words; AL supplies the block mask */
    if (!call_near_0000(m, c, mode == TABLE_MODE ? 0x035B : 0x067E))
        return false;

    if (mode == TABLE_MODE) {
        expand_block_mask(m, c);
    } else {
        set_dl(c, get_al(c));
        c->ax = frame_word(m, c, MASK_OFFSET);
        select_mask_byte(m, c);
        wr8(m, c->es, c->di, get_dl(c));
        frame_store16(m, c, MASK_OFFSET, inc16(c, frame_word(m, c, MASK_OFFSET)));
    }
    return true;
}

static bool convert_block(machine *m, cpu *c, uint8_t mode)
{
    /* SYSTEM Move: stage four source bytes in the frame. */
    push_source_address(m, c);
    dos16_push_ss_di_offset(m, c, frame_address(c, INPUT_BLOCK));
    push_word_arg(m, c, 4);
    if (!call_0AF8_1685(m, c, mode == TABLE_MODE ? 0x0340 : 0x0663))
        return false;
    if (has_mask(m, c) && !make_block_mask(m, c, mode))
        return false;

    if (mode == TABLE_MODE) {
        if (!build_table_byte(m, c, false) || !build_table_byte(m, c, true))
            return false;
    } else {
        build_lanes(m, c);
    }
    frame_store16(m, c, SOURCE_OFFSET, add16(c, frame_word(m, c, SOURCE_OFFSET), 4));
    return true;
}

/* A zero count wraps to an inclusive limit of FFFFh, not an empty range. */
static bool start_counted_range(machine *m, cpu *c, uint16_t count_field, int index, int limit)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, RECORD_PTR), count_field);
    c->ax = dec16(c, c->ax);
    frame_store16(m, c, limit, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    return start_word_range(m, c, index, limit);
}

static bool convert_groups(machine *m, cpu *c, uint8_t mode)
{
    if (!start_counted_range(m, c, GROUP_COUNT, GROUP_INDEX, LAST_GROUP))
        return true;
    do {
        if (!start_counted_range(m, c, BLOCKS_PER_GROUP, BLOCK_INDEX, LAST_BLOCK))
            continue;
        do {
            if (!convert_block(m, c, mode))
                return false;
        } while (next_word_index(m, c, BLOCK_INDEX, LAST_BLOCK));
    } while (next_word_index(m, c, GROUP_INDEX, LAST_GROUP));
    return true;
}

/* Mode 2: a high-nibble match replaces the mask byte; a low match adds
 * to whatever is there. Even if neither matches, apply the existing mask. */
static void mask_copied_byte(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, MATCH_BYTE));
    c->dx = c->ax;
    select_output(m, c, COPY_MODE);
    dos16_zero_extend_byte_ax(c, rd8(m, c->es, (uint16_t)(c->di + OUTPUT_BYTES)));
    c->cx = 4;
    c->ax = shr16(c, c->ax, get_cl(c));
    cmp16(c, c->ax, c->dx);
    if (c->ax == c->dx) {
        c->ax = frame_word(m, c, COPY_INDEX);
        select_mask_byte(m, c);
        wr8(m, c->es, c->di, 0xF0);
    }

    select_output(m, c, COPY_MODE);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + OUTPUT_BYTES)));
    set_al(c, and8(c, get_al(c), 0x0F));
    uint8_t match = frame_byte(m, c, MATCH_BYTE);
    cmp8(c, get_al(c), match);
    if (get_al(c) == match) {
        c->ax = frame_word(m, c, COPY_INDEX);
        select_mask_byte(m, c);
        wr8(m, c->es, c->di, add8(c, rd8(m, c->es, c->di), 0x0F));
    }

    c->ax = frame_word(m, c, COPY_INDEX);
    clear_masked_bits(m, c, COPY_MODE);
}

static void mask_copied_span(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, OUTPUT_OFFSET);
    c->di = les(m, c, c->ss, frame_address(c, RECORD_PTR));
    c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + COPY_LENGTH)));
    c->ax = dec16(c, c->ax);
    frame_store16(m, c, LAST_COPY_INDEX, c->ax);

    c->ax = frame_word(m, c, OUTPUT_OFFSET);
    if (!start_word_range(m, c, COPY_INDEX, LAST_COPY_INDEX))
        return;
    do {
        mask_copied_byte(m, c);
    } while (next_word_index(m, c, COPY_INDEX, LAST_COPY_INDEX));
}

static bool copy_span(machine *m, cpu *c)
{
    /* SYSTEM Move: copy directly into the inline output. */
    push_source_address(m, c);
    c->ax = frame_word(m, c, OUTPUT_OFFSET);
    c->di = les(m, c, c->ss, frame_address(c, RECORD_PTR));
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, OUTPUT_BYTES);
    push_far_pointer(m, c, c->es, c->di);
    c->di = les(m, c, c->ss, frame_address(c, RECORD_PTR));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + COPY_LENGTH)));
    if (!call_0AF8_1685(m, c, 0x07F3))
        return false;

    if (has_mask(m, c))
        mask_copied_span(m, c);

    /* Each advance uses a separate read of the record's length word. */
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, RECORD_PTR), COPY_LENGTH);
    frame_store16(m, c, OUTPUT_OFFSET, add16(c, frame_word(m, c, OUTPUT_OFFSET), c->ax));
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, RECORD_PTR), COPY_LENGTH);
    frame_store16(m, c, SOURCE_OFFSET, add16(c, frame_word(m, c, SOURCE_OFFSET), c->ax));
    return true;
}

static bool run_passes(machine *m, cpu *c, uint8_t mode)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, RECORD_PTR), PASS_COUNT);
    frame_store8(m, c, LAST_PASS, get_al(c));
    set_al(c, 1);
    uint8_t last = frame_byte(m, c, LAST_PASS);
    cmp8(c, get_al(c), last);
    if (get_al(c) > last)
        return true;

    frame_store8(m, c, PASS_INDEX, get_al(c));
    for (;;) {
        if (mode == COPY_MODE) {
            if (!copy_span(m, c))
                return false;
        } else if (!convert_groups(m, c, mode)) {
            return false;
        }

        set_al(c, frame_byte(m, c, PASS_INDEX));
        last = frame_byte(m, c, LAST_PASS);
        cmp8(c, get_al(c), last);
        if (get_al(c) == last)
            return true;
        frame_store8(m, c, PASS_INDEX, inc8(c, frame_byte(m, c, PASS_INDEX)));
    }
}

static bool convert_record(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, RECORD_ARG);
    c->ax = or16(c, c->ax, frame_word(m, c, RECORD_ARG + 2));
    if (c->ax == 0)
        return true;

    c->di = les(m, c, c->ss, frame_address(c, RECORD_ARG));
    frame_store16(m, c, RECORD_PTR, c->di);
    frame_store16(m, c, RECORD_PTR + 2, c->es);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, OUTPUT_OFFSET, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, MASK_OFFSET, c->ax);

    set_al(c, rd8(m, c->ds, CONVERSION_MODE));
    cmp8(c, get_al(c), TABLE_MODE);
    if (get_al(c) == TABLE_MODE)
        return run_passes(m, c, TABLE_MODE);
    cmp8(c, get_al(c), LANE_MODE);
    if (get_al(c) == LANE_MODE)
        return run_passes(m, c, LANE_MODE);
    cmp8(c, get_al(c), COPY_MODE);
    if (get_al(c) == COPY_MODE)
        return run_passes(m, c, COPY_MODE);
    return true;
}

static void res_0464_02a5(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x2E);
    if (!convert_record(m, c))
        return;
    LEAVE_FRAME(m, c, 0xE);
}

DOS16_HANDLER(pr_postprocess_bitmap_block_by_display_mode, 0x02A5u, res_0464_02a5)
