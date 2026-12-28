/* OVL_03BD_0E08 (LoadWallSet): load a WALLDEF block into consecutive wall
 * slots and adjust its piece bytes. Arguments are the low bytes of the
 * block ID and first slot words. Slots outside 1..3 do nothing. On success
 * the first slot records the ID and slot number; there is no value result. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0802, 0716)
DOS16_CALL_FAR(0464, 00FF)
DOS16_CALL_FAR(0AF8, 0919)
DOS16_CALL_FAR(0AF8, 084A)
DOS16_CALL_FAR(0899, 0059)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0AF8, 0254)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0428, 0025)

enum {
    FIRST_SLOT = 6, BLOCK_ID = 8,
    BLOCK_SIZE = -2, BLOCK_PTR = -6, SOURCE_OFFSET = -8,
    PIECE_DELTA = -0xA, ROW = -0xB, RECORD_NUMBER = -0xD, COLUMN = -0xF,
    RECORD_COUNT = -0x10, FILE_SUFFIX = -0x12, NOTICE_KEY = -0x13,
    RECORD_LIMIT = -0x15, FILE_NAME = -0x113, EXTENSION = -0x118,

    PR_BAND_BASES = 0x2722, /* Resolved: PR_BAND_BASES - slot-indexed words; subtract slot one's word for the piece delta */
    DS_272C = 0x272C, /* UNKNOWN: DS_272C - unsigned word threshold for adjusting a piece byte */
    WALL_PIECES = 0x6A58, SLOT_BLOCK_IDS = 0x6AAE, SLOT_NUMBERS = 0x6AB0,
    PR_OUTPUT = 0x8608, /* Resolved: PR_OUTPUT - address pushed for Writeln before the notice is written */

    WALLDEF_LITERAL = 0x0DB4, DAX_LITERAL = 0x0DBC,
    LOAD_NOTICE = 0x0DC1, VALID_SLOTS = 0x0DE8,
    SLICE_BYTES = 156, RECORD_BYTES = 5 * SLICE_BYTES
};

static bool valid_first_slot(machine *m, cpu *c)
{
    uint8_t slot = frame_byte(m, c, FIRST_SLOT);
    cmp8(c, slot, 1);
    if (slot < 1)
        return false;
    slot = frame_byte(m, c, FIRST_SLOT);
    cmp8(c, slot, 3);
    return slot <= 3;
}

static bool prepare_wall_filename(machine *m, cpu *c)
{
    /* Str converts the unsigned file number with width one. */
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    dos16_push_ss_di_offset(m, c, frame_address(c, FILE_SUFFIX));
    push_word_arg(m, c, 1);
    if (!call_0AF8_1366(m, c, 0x0E38))
        return false;

    /* StrLoad and StrCat leave the name and extension ready for the DAX loader. */
    if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, FILE_NAME),
                                              WALLDEF_LITERAL, 0x0E48, call_0AF8_0B0B))
        return false;
    dos16_push_ss_di_offset(m, c, frame_address(c, FILE_SUFFIX));
    if (!call_0AF8_0B98(m, c, 0x0E52))
        return false;
    return dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, EXTENSION),
                                               DAX_LITERAL, 0x0E62, call_0AF8_0B0B);
}

static bool load_block_and_check_size(machine *m, cpu *c)
{
    if (!prepare_wall_filename(m, c))
        return false;
    push_byte_arg(m, c, frame_byte(m, c, BLOCK_ID));
    dos16_push_ss_di_offset(m, c, frame_address(c, BLOCK_SIZE));
    dos16_push_ss_di_offset(m, c, frame_address(c, BLOCK_PTR));
    if (!call_0802_0716(m, c, 0x0E75))
        return false;

    /* The size check counts whole records only, even for a partial last record. */
    uint16_t size = frame_word(m, c, BLOCK_SIZE);
    cmp16(c, size, 0);
    if (size == 0)
        return false;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, FIRST_SLOT));
    c->bx = c->ax;
    c->ax = frame_word(m, c, BLOCK_SIZE);
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = RECORD_BYTES;
    div16(c, c->cx);
    c->ax = add16(c, c->ax, c->bx);
    cmp16(c, c->ax, 4);
    return c->ax <= 4;
}

static bool report_load_failure(machine *m, cpu *c)
{
    /* Restore video mode, Write the notice, then Writeln and ReadKey. */
    if (!call_0464_00FF(m, c, 0x0E98))
        return false;
    c->di = PR_OUTPUT;
    push_far_pointer(m, c, c->ds, c->di);
    push_cs_pointer(m, c, LOAD_NOTICE);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    if (!call_0AF8_0919(m, c, 0x0EAA))
        return false;
    if (!call_0AF8_084A(m, c, 0x0EAF))
        return false;
    if (!call_0899_0059(m, c, 0x0EB4))
        return false;
    frame_store8(m, c, NOTICE_KEY, get_al(c));
    if (!call_0464_00FF(m, c, 0x0EBC))
        return false;
    return call_0899_0000(m, c, 0x0EC1); /* QUIT halts the original game. */
}

static void set_piece_delta(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, FIRST_SLOT));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + PR_BAND_BASES));
    c->ax = sub16(c, c->ax, rd16(m, c->ds, PR_BAND_BASES + 2));
    frame_store16(m, c, PIECE_DELTA, c->ax);
}

static void current_slot_ax(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, FIRST_SLOT));
    c->ax = add16(c, c->ax, frame_word(m, c, RECORD_NUMBER));
    c->ax = dec16(c, c->ax);
}

static bool copy_record(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, SOURCE_OFFSET);
    c->di = les(m, c, c->ss, frame_address(c, BLOCK_PTR));
    c->di = add16(c, c->di, c->ax);
    push_far_pointer(m, c, c->es, c->di);

    /* Move a full record to the one-based slot, including on the last copy. */
    current_slot_ax(m, c);
    c->dx = RECORD_BYTES;
    mul16(c, c->dx);
    c->di = les(m, c, c->ds, WALL_PIECES);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, (uint16_t)-RECORD_BYTES);
    push_far_pointer(m, c, c->es, c->di);
    push_word_arg(m, c, RECORD_BYTES);
    return call_0AF8_1685(m, c, 0x0F0C);
}

static bool copy_and_free_block(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, SOURCE_OFFSET, c->ax);
    frame_store16(m, c, RECORD_NUMBER, 1);
    for (;;) {
        if (!copy_record(m, c))
            return false;
        frame_store16(m, c, SOURCE_OFFSET, add16(c, frame_word(m, c, SOURCE_OFFSET), RECORD_BYTES));
        frame_store16(m, c, RECORD_NUMBER, inc16(c, frame_word(m, c, RECORD_NUMBER)));
        c->ax = frame_word(m, c, SOURCE_OFFSET);
        uint16_t size = frame_word(m, c, BLOCK_SIZE);
        cmp16(c, c->ax, size);
        if (c->ax >= size)
            break;
    }

    /* FreeMem uses the live block pointer and byte size, not the copy offset. */
    push_frame_far_pointer(m, c, BLOCK_PTR);
    push_frame_word(m, c, BLOCK_SIZE);
    return call_0AF8_0254(m, c, 0x0F2A);
}

static void store_slot_word(machine *m, cpu *c, uint16_t table, uint16_t value)
{
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    wr16(m, c->ds, (uint16_t)(c->di + table), value);
}

static uint16_t piece_offset(machine *m, cpu *c)
{
    c->bx = frame_word(m, c, COLUMN);
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ROW));
    c->dx = SLICE_BYTES;
    mul16(c, c->dx);
    c->cx = c->ax;
    current_slot_ax(m, c);
    c->dx = RECORD_BYTES;
    mul16(c, c->dx);
    c->di = les(m, c, c->ds, WALL_PIECES);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->cx);
    c->di = add16(c, c->di, c->bx);
    /* Slot and row are one-based; column is zero-based. */
    return (uint16_t)(c->di - RECORD_BYTES - SLICE_BYTES);
}

static void adjust_piece(machine *m, cpu *c)
{
    uint16_t offset = piece_offset(m, c);
    dos16_zero_extend_byte_ax(c, rd8(m, c->es, offset));
    uint16_t threshold = rd16(m, c->ds, DS_272C);
    cmp16(c, c->ax, threshold);
    if (c->ax < threshold)
        return;

    /* Recompute the address after saving the low byte of the delta through AX. */
    push_byte_arg(m, c, frame_byte(m, c, PIECE_DELTA));
    offset = piece_offset(m, c);
    c->ax = pop16(m, c);
    wr8(m, c->es, offset, add8(c, rd8(m, c->es, offset), get_al(c)));
}

static void adjust_row(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, COLUMN, c->ax);
    for (;;) {
        adjust_piece(m, c);
        uint16_t column = frame_word(m, c, COLUMN);
        cmp16(c, column, SLICE_BYTES - 1);
        if (column == SLICE_BYTES - 1)
            return;
        frame_store16(m, c, COLUMN, inc16(c, frame_word(m, c, COLUMN)));
    }
}

static void adjust_record(machine *m, cpu *c)
{
    current_slot_ax(m, c);
    store_slot_word(m, c, SLOT_BLOCK_IDS, 0xFFFF);
    current_slot_ax(m, c);
    store_slot_word(m, c, SLOT_NUMBERS, 0xFFFF);

    frame_store8(m, c, ROW, 1);
    for (;;) {
        adjust_row(m, c);
        uint8_t row = frame_byte(m, c, ROW);
        cmp8(c, row, 5);
        if (row == 5)
            return;
        frame_store8(m, c, ROW, inc8(c, frame_byte(m, c, ROW)));
    }
}

static bool pass_record_to_40c(machine *m, cpu *c)
{
    uint16_t return_ip;
    uint8_t count = frame_byte(m, c, RECORD_COUNT);
    cmp8(c, count, 1);
    if (count > 1) {
        /* Multiple records use 10 * ID + record number, with zero encoded as ten. */
        uint8_t id = frame_byte(m, c, BLOCK_ID);
        cmp8(c, id, 0);
        if (id == 0)
            frame_store8(m, c, BLOCK_ID, 10);
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BLOCK_ID));
        c->dx = 10;
        mul16(c, c->dx);
        c->ax = add16(c, c->ax, frame_word(m, c, RECORD_NUMBER));
        push16(m, c, c->ax);
        return_ip = 0x1041;
    } else {
        push_byte_arg(m, c, frame_byte(m, c, BLOCK_ID));
        return_ip = 0x1056;
    }
    current_slot_ax(m, c);
    push16(m, c, c->ax);
    /* Resolved: load_8x8_symbol_set_into_slot - U40C:003B takes the ID word then slot word; result unused */
    return call_0428_0025(m, c, return_ip);
}

static bool process_records(machine *m, cpu *c)
{
    /* Keep the low byte of the copy count, then widen it for the loop bound. */
    c->ax = frame_word(m, c, RECORD_NUMBER);
    c->ax = dec16(c, c->ax);
    frame_store8(m, c, RECORD_COUNT, get_al(c));
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, RECORD_COUNT));
    frame_store16(m, c, RECORD_LIMIT, c->ax);
    c->ax = 1;
    uint16_t limit = frame_word(m, c, RECORD_LIMIT);
    cmp16(c, c->ax, limit);
    if (c->ax > limit)
        return true;

    frame_store16(m, c, RECORD_NUMBER, c->ax);
    for (;;) {
        current_slot_ax(m, c);
        push16(m, c, c->ax);
        push_cs_pointer(m, c, VALID_SLOTS);
        if (!call_0AF8_0DC0(m, c, 0x0F60))
            return false;
        /* FLAGS: SYSTEM IN returns membership in {1,2,3} as ZF clear, not a value. */
        if (!flag_z(c)) {
            adjust_record(m, c);
            if (!pass_record_to_40c(m, c))
                return false;
        }
        c->ax = frame_word(m, c, RECORD_NUMBER);
        limit = frame_word(m, c, RECORD_LIMIT);
        cmp16(c, c->ax, limit);
        if (c->ax == limit)
            return true;
        frame_store16(m, c, RECORD_NUMBER, inc16(c, frame_word(m, c, RECORD_NUMBER)));
    }
}

static void record_first_slot(machine *m, cpu *c)
{
    uint8_t id = frame_byte(m, c, BLOCK_ID);
    cmp8(c, id, 10);
    if (id == 10)
        frame_store8(m, c, BLOCK_ID, 0);

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BLOCK_ID));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, FIRST_SLOT));
    store_slot_word(m, c, SLOT_BLOCK_IDS, c->dx);
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, FIRST_SLOT));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, FIRST_SLOT));
    store_slot_word(m, c, SLOT_NUMBERS, c->dx);
}

static bool load_wall_set(machine *m, cpu *c)
{
    if (!valid_first_slot(m, c))
        return true;
    bool fits = load_block_and_check_size(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    if (!fits && !report_load_failure(m, c))
        return false;

    set_piece_delta(m, c);
    if (!copy_and_free_block(m, c) || !process_records(m, c))
        return false;
    record_first_slot(m, c);
    return true;
}

static void ovl_03bd_0e08(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x118);
    if (!load_wall_set(m, c))
        return;
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_load_wall_set_into_slots, 0x0E08u, ovl_03bd_0e08)
