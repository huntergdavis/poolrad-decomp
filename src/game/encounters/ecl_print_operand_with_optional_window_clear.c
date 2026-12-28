/* OVL_001C_0A09: ECL PRINT / PRINTCLEAR. One script operand, no stack arguments.
 * Format a decoded word or use the loaded string at DS:70C8. Opcode 11h
 * prints at the live cursor; otherwise reset the cursor and clear the
 * window before printing. No separate result word. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:4A00 - byte set to 1 before the tag test and cleared after printing */
/* DS:84E4 - byte cleared immediately after loading the operand */

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(00BA, 1073)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0709, 0768)

enum {
    FORMATTED_WORD = -0x100,
    CURSOR_X = 0x5E24,
    CURSOR_Y = 0x5E25,
    ECL_OPCODE = 0x6F7F,
    FIRST_TAG = 0x7006,
    FIRST_STRING = 0x70C8,
    STRING_TAG_MIN = 0x80,
    STRING_CAPACITY = 0xFF,
    OP_PRINT = 0x11,
    WINDOW_LEFT = 1,
    WINDOW_TOP = 0x11,
    WINDOW_RIGHT = 0x26,
    WINDOW_BOTTOM = 0x16,
    TEXT_COLOR = 0x0A
};

static bool load_ecl_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

static bool read_ecl_slot(machine *m, cpu *c, uint8_t slot, uint16_t return_ip)
{
    push_byte_arg(m, c, slot);
    return call_002B_0025(m, c, return_ip);
}

static void push_ds_address(machine *m, cpu *c, uint16_t offset)
{
    c->di = offset;
    push_far_pointer(m, c, c->ds, c->di);
}

static bool format_first_word(machine *m, cpu *c)
{
    /* Leave the local string address on the stack while decoding slot 1. */
    push_frame_address(m, c, FORMATTED_WORD);
    if (!read_ecl_slot(m, c, 1, 0x0A37))
        return false;
    push16(m, c, c->ax);
    if (!call_00BA_1073(m, c, 0x0A3D))
        return false;

    /* StrStore copies the formatted string to the same buffer used by string tags. */
    push_ds_address(m, c, FIRST_STRING);
    push_word_arg(m, c, STRING_CAPACITY);
    return call_0AF8_0B25(m, c, 0x0A4B);
}

static bool print_window(machine *m, cpu *c, uint8_t clear, uint16_t return_ip)
{
    PUSH_BYTE_ARGS(m, c, WINDOW_LEFT, WINDOW_TOP, WINDOW_RIGHT, WINDOW_BOTTOM,
                   TEXT_COLOR, clear);
    push_ds_address(m, c, FIRST_STRING);
    return call_0709_0768(m, c, return_ip);
}

static void ovl_001c_0a09(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x100);
    if (!load_ecl_operands(m, c, 1, 0x0A18))
        return;
    wr8(m, c->ds, PR_IS_MESSAGE_AREA_CLEARED, 0);
    wr8(m, c->ds, PR_IS_GLYPH_DELAY_ENABLED, 1);

    uint8_t tag = rd8(m, c->ds, FIRST_TAG);
    cmp8(c, tag, STRING_TAG_MIN);
    if (tag < STRING_TAG_MIN && !format_first_word(m, c))
        return;

    uint8_t opcode = rd8(m, c->ds, ECL_OPCODE);
    cmp8(c, opcode, OP_PRINT);
    if (opcode == OP_PRINT) {
        if (!print_window(m, c, 0, 0x0A6E))
            return;
    } else {
        wr8(m, c->ds, CURSOR_Y, WINDOW_TOP);
        wr8(m, c->ds, CURSOR_X, WINDOW_LEFT);
        if (!print_window(m, c, 1, 0x0A96))
            return;
    }
    wr8(m, c->ds, PR_IS_GLYPH_DELAY_ENABLED, 0);
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_print_operand_with_optional_window_clear, 0x0A09u, ovl_001c_0a09)
