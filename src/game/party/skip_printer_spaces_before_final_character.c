/* RES_0709_0714 takes the SS offset of the 0768 printer frame.
 * Advance its unsigned byte index over spaces only while index < length.
 * This leaves a final space for the printer. No scalar result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    PRINTER_BP = 6,

    /* Slots relative to the printer's BP, not ours. */
    MESSAGE = -0x100,
    LENGTH = -0x101,
    CHAR_INDEX = -0x103,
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

static bool space_before_end(machine *m, cpu *c)
{
    set_al(c, printer_byte(m, c, CHAR_INDEX));
    uint8_t length = printer_byte(m, c, LENGTH);
    cmp8(c, get_al(c), length);
    if (get_al(c) >= length)
        return false;

    uint8_t ch = current_character(m, c);
    cmp8(c, ch, 0x20);
    return ch == 0x20;
}

static void res_0709_0714(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    while (space_before_end(m, c))
        advance_index(m, c);
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_skip_printer_spaces_before_final_character, 0x0714u, res_0709_0714)
