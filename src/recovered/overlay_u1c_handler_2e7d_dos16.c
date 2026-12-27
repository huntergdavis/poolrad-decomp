/* OVL_001C_2E7D: ECL text, one script operand, no stack arguments.
 * Load words at the packed slot-1 base plus a wrapping byte index. After
 * incrementing each word, low byte 0 or 1 sets the stop flag; otherwise
 * draw that byte as a glyph and advance X and the index. Advance Y when
 * the live stop flag is nonzero at the end of an iteration. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0057)
DOS16_CALL_FAR(0709, 01DF)

enum {
    BASE_ADDRESS = -2,
    GLYPH_ADDRESS = -4,
    BYTE_INDEX = -5,
    GLYPH_BYTE = -6,
    STOP_TEXT = -7,
    CURSOR_X = 0x5E24,
    CURSOR_Y = 0x5E25,
    SLOT_1_LOW = 0x7046,
    SLOT_1_HIGH = 0x7086,
    /* UNKNOWN: DS_84C8 - start of two bytes cleared by FillChar before loading the operand */
    DS_84C8 = 0x84C8,
    /* UNKNOWN: DS_84DE - byte set by 2B14 after clearing; nonzero enables the cursor Y test */
    DS_84DE = 0x84DE,
    /* UNKNOWN: DS_84DF - byte set to 1 before the first word load */
    DS_84DF = 0x84DF,
    /* UNKNOWN: DS_84E0 - byte cleared after FillChar */
    DS_84E0 = 0x84E0,
    /* UNKNOWN: DS_84E2 - byte set to 1 when the cursor is reset to (2,5) */
    DS_84E2 = 0x84E2
};

static void push_ds_address(machine *m, cpu *c, uint16_t offset)
{
    c->di = offset;
    push_far_pointer(m, c, c->ds, c->di);
}

static bool clear_ds_bytes(machine *m, cpu *c, uint16_t offset, uint16_t count,
                           uint16_t return_ip)
{
    push_ds_address(m, c, offset);
    push_word_arg(m, c, count);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, return_ip);
}

static bool load_ecl_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

/* U25:06AF assembles AX. Push the high byte before reading the low byte. */
static bool pack_ecl_word(machine *m, cpu *c, uint16_t high_offset,
                          uint16_t low_offset, uint16_t return_ip)
{
    push_byte_arg(m, c, rd8(m, c->ds, high_offset));
    push_byte_arg(m, c, rd8(m, c->ds, low_offset));
    return call_002B_004D(m, c, return_ip);
}

static bool initialize_and_keep_cursor(machine *m, cpu *c)
{
    if (!clear_ds_bytes(m, c, DS_84C8, 2, 0x2E94))
        return false;
    wr8(m, c->ds, DS_84E0, 0);

    if (!load_ecl_operands(m, c, 1, 0x2EA1))
        return false;
    if (!pack_ecl_word(m, c, SLOT_1_HIGH, SLOT_1_LOW, 0x2EAE))
        return false;
    frame_store16(m, c, BASE_ADDRESS, c->ax);
    frame_store8(m, c, BYTE_INDEX, 0);
    frame_store8(m, c, STOP_TEXT, 0);

    uint8_t test_y = rd8(m, c->ds, DS_84DE);
    cmp8(c, test_y, 0);
    if (test_y == 0)
        return true;

    uint8_t y = rd8(m, c->ds, CURSOR_Y);
    cmp8(c, y, 13);
    return y <= 13;
}

static bool load_glyph_byte(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BYTE_INDEX));
    c->ax = add16(c, c->ax, frame_word(m, c, BASE_ADDRESS));
    frame_store16(m, c, GLYPH_ADDRESS, c->ax);
    push_frame_word(m, c, (uint16_t)GLYPH_ADDRESS);
    if (!call_002B_0057(m, c, 0x2EEE))
        return false;
    c->ax = inc16(c, c->ax);
    frame_store8(m, c, GLYPH_BYTE, get_al(c));
    return true;
}

static bool draw_glyph_and_advance(machine *m, cpu *c)
{
    /* One glyph in color 15, with transform 0. */
    push_byte_arg(m, c, rd8(m, c->ds, CURSOR_X));
    push_byte_arg(m, c, rd8(m, c->ds, CURSOR_Y));
    PUSH_BYTE_ARGS(m, c, 15, 1);
    push_byte_arg(m, c, frame_byte(m, c, GLYPH_BYTE));
    push_byte_arg(m, c, 0);
    if (!call_0709_01DF(m, c, 0x2F12))
        return false;

    wr8(m, c->ds, CURSOR_X, inc8(c, rd8(m, c->ds, CURSOR_X)));
    frame_store8(m, c, BYTE_INDEX, inc8(c, frame_byte(m, c, BYTE_INDEX)));
    return true;
}

static void ovl_001c_2e7d(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    bool keep_cursor = initialize_and_keep_cursor(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (!keep_cursor) {
        wr8(m, c->ds, CURSOR_Y, 5);
        wr8(m, c->ds, CURSOR_X, 2);
        wr8(m, c->ds, DS_84E2, 1);
    }
    wr8(m, c->ds, DS_84DF, 1);

    for (;;) {
        if (!load_glyph_byte(m, c))
            return;
        uint8_t glyph = frame_byte(m, c, GLYPH_BYTE);
        cmp8(c, glyph, 1);
        if (glyph <= 1)
            frame_store8(m, c, STOP_TEXT, 1);
        else if (!draw_glyph_and_advance(m, c))
            return;

        uint8_t stop = frame_byte(m, c, STOP_TEXT);
        cmp8(c, stop, 0);
        if (stop != 0)
            break;
    }
    wr8(m, c->ds, CURSOR_Y, inc8(c, rd8(m, c->ds, CURSOR_Y)));
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_2e7d, 0x2E7Du, ovl_001c_2e7d)
