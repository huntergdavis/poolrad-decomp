/* RES_0802_0105: write a far Pascal message one character per column
 * from the supplied byte column and row, using the supplied attribute
 * byte. No return value; an empty message draws nothing. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(0040)

enum {
    ARG_MESSAGE = 6,
    ARG_ATTRIBUTE = 0xA,
    ARG_ROW = 0xC,
    ARG_COLUMN = 0xE,
    LOC_MESSAGE = -0x100,
    LOC_LENGTH = -0x101,
    LOC_INDEX = -0x102,
    LOC_LAST_INDEX = -0x103,
};

/* StrStore copies a far string argument into a Pascal string in this frame. */
static bool copy_string_argument(machine *m, cpu *c, int argument, int local,
                                 uint16_t capacity, uint16_t return_ip)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, argument));
    dos16_push_ss_di_offset(m, c, frame_address(c, local));
    push_word_arg(m, c, capacity);
    return call_0AF8_0B25(m, c, return_ip);
}

static bool draw_character(machine *m, cpu *c)
{
    /* RES_0802_0040 draws a run of length one here. */
    push_byte_arg(m, c, frame_byte(m, c, ARG_COLUMN));
    push_byte_arg(m, c, frame_byte(m, c, ARG_ROW));
    push_byte_arg(m, c, frame_byte(m, c, ARG_ATTRIBUTE));
    push_byte_arg(m, c, 1);
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_INDEX));
    c->di = c->ax;
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + c->di + LOC_MESSAGE)));
    return call_near_0040(m, c, 0x0162);
}

static bool write_message(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, LOC_MESSAGE));
    frame_store8(m, c, LOC_LENGTH, get_al(c));
    set_al(c, frame_byte(m, c, LOC_LENGTH));
    frame_store8(m, c, LOC_LAST_INDEX, get_al(c));

    set_al(c, 1);
    uint8_t last = frame_byte(m, c, LOC_LAST_INDEX);
    cmp8(c, get_al(c), last);
    if (get_al(c) > last)
        return true;

    frame_store8(m, c, LOC_INDEX, get_al(c));
    for (;;) {
        if (!draw_character(m, c))
            return false;
        frame_store8(m, c, ARG_COLUMN, inc8(c, frame_byte(m, c, ARG_COLUMN)));

        /* The call can change either bound. Stop on equality, not overflow. */
        set_al(c, frame_byte(m, c, LOC_INDEX));
        last = frame_byte(m, c, LOC_LAST_INDEX);
        cmp8(c, get_al(c), last);
        if (get_al(c) == last)
            return true;
        frame_store8(m, c, LOC_INDEX, inc8(c, frame_byte(m, c, LOC_INDEX)));
    }
}

static void res_0802_0105(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x104);
    if (!copy_string_argument(m, c, ARG_MESSAGE, LOC_MESSAGE, 255, 0x0120))
        return;
    if (!write_message(m, c))
        return;
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_write_pascal_message_across_bios_columns, 0x0105u, res_0802_0105)
