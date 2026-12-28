/* RES_0709_0626 prints a far Pascal string horizontally. The other arguments
 * are column, row and ARG_A (low bytes of words). Both starting coordinates
 * must be <= 39 unsigned. Each glyph advances the column byte; stop when
 * the byte index equals the saved limit. No scalar result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(01DF)

enum {
    COLUMN = 0xE,
    ROW = 0xC,
    PR_COLOR = 0xA, /* Resolved: PR_COLOR - byte passed third to the glyph routine */
    MESSAGE_PTR = 6,
    MESSAGE = -0x100,
    LENGTH = -0x101,
    CHAR_INDEX = -0x102,
    LAST_INDEX = -0x103,
};

/* RES_0709_0626 calls StrStore at 0AF8:0B25 with a far source, local Pascal string and length cap. */
static bool copy_message(machine *m, cpu *c, uint16_t ret_ip)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, MESSAGE_PTR));
    dos16_push_ss_di_offset(m, c, frame_address(c, MESSAGE));
    push_word_arg(m, c, 0xFF);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool valid_start(machine *m, cpu *c)
{
    uint8_t column = frame_byte(m, c, COLUMN);
    cmp8(c, column, 0x27);
    if (column > 0x27)
        return false;

    uint8_t row = frame_byte(m, c, ROW);
    cmp8(c, row, 0x27);
    return row <= 0x27;
}

static bool draw_current_glyph(machine *m, cpu *c)
{
    push_byte_arg(m, c, frame_byte(m, c, COLUMN));
    push_byte_arg(m, c, frame_byte(m, c, ROW));
    push_byte_arg(m, c, frame_byte(m, c, PR_COLOR));
    push_byte_arg(m, c, 1);

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CHAR_INDEX));
    c->di = c->ax;
    push_byte_arg(m, c, frame_byte(m, c, MESSAGE + c->di));
    push_byte_arg(m, c, 1);
    return call_near_01DF(m, c, 0x0694); /* Glyph (RES_0709_01DF). */
}

static bool print_line(machine *m, cpu *c)
{
    /* The Pascal length and the loop limit occupy distinct bytes. */
    set_al(c, frame_byte(m, c, MESSAGE));
    frame_store8(m, c, LENGTH, get_al(c));
    set_al(c, frame_byte(m, c, LENGTH));
    frame_store8(m, c, LAST_INDEX, get_al(c));

    set_al(c, 1);
    uint8_t limit = frame_byte(m, c, LAST_INDEX);
    cmp8(c, get_al(c), limit);
    if (get_al(c) > limit)
        return true;

    frame_store8(m, c, CHAR_INDEX, get_al(c));
    for (;;) {
        if (!draw_current_glyph(m, c))
            return false;
        frame_store8(m, c, COLUMN, inc8(c, frame_byte(m, c, COLUMN)));

        set_al(c, frame_byte(m, c, CHAR_INDEX));
        limit = frame_byte(m, c, LAST_INDEX);
        cmp8(c, get_al(c), limit);
        if (get_al(c) == limit)
            return true;
        frame_store8(m, c, CHAR_INDEX, inc8(c, frame_byte(m, c, CHAR_INDEX)));
    }
}

static void res_0709_0626(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x104);
    bool ready = copy_message(m, c, 0x0641) && valid_start(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (ready && !print_line(m, c))
        return;
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_print_pascal_string_at, 0x0626u, res_0709_0626)
