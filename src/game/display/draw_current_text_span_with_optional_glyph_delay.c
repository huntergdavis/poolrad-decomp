/* RES_0709_06A7 takes the SS offset of the 0768 printer frame.
 * Draw characters at the window cursor while the unsigned byte index is
 * <= the inclusive end byte, advancing both index and column after each
 * glyph. With an unchanged end of 255 the index wraps. No scalar result. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(01DF)
DOS16_CALL_FAR(0A40, 029C)

enum {
    PRINTER_BP = 6,

    /* Slots relative to the printer's BP, not ours. */
    PR_COLOR = 0xC, /* Resolved: PR_COLOR - byte passed third to the glyph routine */
    MESSAGE = -0x100,
    CHAR_INDEX = -0x103,
    WORD_END = -0x104,

    DELAY_SCALE = 0x49E2,
    CURSOR_COLUMN = 0x5E24,
    CURSOR_ROW = 0x5E25,
};

/* Each access starts with a fresh copy of 0768's BP from the stack. */
static uint8_t printer_byte(machine *m, cpu *c, int slot)
{
    c->di = frame_word(m, c, PRINTER_BP);
    return rd8(m, c->ss, (uint16_t)(c->di + slot));
}

static uint8_t current_character(machine *m, cpu *c)
{
    dos16_zero_extend_byte_ax(c, printer_byte(m, c, CHAR_INDEX));
    c->di = frame_word(m, c, PRINTER_BP);
    c->di = add16(c, c->di, c->ax);
    return rd8(m, c->ss, (uint16_t)(c->di + MESSAGE));
}

static void advance_index(machine *m, cpu *c)
{
    c->di = frame_word(m, c, PRINTER_BP);
    uint16_t index_addr = (uint16_t)(c->di + CHAR_INDEX);
    wr8(m, c->ss, index_addr, inc8(c, rd8(m, c->ss, index_addr)));
}

static bool within_word(machine *m, cpu *c)
{
    set_al(c, printer_byte(m, c, CHAR_INDEX));
    uint8_t end = printer_byte(m, c, WORD_END);
    cmp8(c, get_al(c), end);
    return get_al(c) <= end;
}

static bool draw_current_glyph(machine *m, cpu *c)
{
    push_byte_arg(m, c, rd8(m, c->ds, CURSOR_COLUMN));
    push_byte_arg(m, c, rd8(m, c->ds, CURSOR_ROW));
    push_byte_arg(m, c, printer_byte(m, c, PR_COLOR));
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, current_character(m, c));
    push_byte_arg(m, c, 1);
    return call_near_01DF(m, c, 0x06EB);
}

static bool delay_scaled(machine *m, cpu *c, uint16_t factor, uint16_t ret_ip)
{
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, DELAY_SCALE));
    c->dx = factor;
    mul16(c, c->dx);
    push16(m, c, c->ax);
    return call_0A40_029C(m, c, ret_ip); /* CRT Delay */
}

static void res_0709_06a7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    while (within_word(m, c)) {
        if (!draw_current_glyph(m, c))
            return;

        uint8_t delay_enabled = rd8(m, c->ds, PR_IS_GLYPH_DELAY_ENABLED);
        cmp8(c, delay_enabled, 0);
        if (delay_enabled != 0 && !delay_scaled(m, c, 10, 0x0702))
            return;

        advance_index(m, c);
        wr8(m, c->ds, CURSOR_COLUMN, inc8(c, rd8(m, c->ds, CURSOR_COLUMN)));
    }

    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_draw_current_text_span_with_optional_glyph_delay, 0x06A7u, res_0709_06a7)
