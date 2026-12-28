/* OVL_03B0_0923: scan a copy of the far Pascal string at
 * BP+8 backwards. AL returns the last non-space position (one-based),
 * 1 for nonempty all-space input, or 0 for empty input. BP+6 is an
 * unused static link. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)

enum {
    ARG_STRING_PTR = 8,
    LOC_RESULT = -1,
    LOC_STRING = -0x2A,
    LOC_POSITION = -0x2B,
    STRING_CAPACITY = 40
};

/* StrStore copies at most 40 characters to the local Pascal string. */
static bool copy_input_string(machine *m, cpu *c, uint16_t return_ip)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_STRING_PTR));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_STRING));
    push_word_arg(m, c, STRING_CAPACITY);
    return call_0AF8_0B25(m, c, return_ip);
}

static bool can_trim_space(machine *m, cpu *c)
{
    uint8_t position = frame_byte(m, c, LOC_POSITION);
    cmp8(c, position, 1);
    if (position <= 1)
        return false;

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_POSITION));
    c->di = c->ax;
    uint8_t character = frame_byte(m, c, LOC_STRING + c->di);
    cmp8(c, character, ' ');
    return character == ' ';
}

static void ovl_03b0_0923(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x2C);
    if (!copy_input_string(m, c, 0x093C))
        return;

    /* Start at the copied length; never inspect the byte at position 1. */
    set_al(c, frame_byte(m, c, LOC_STRING));
    frame_store8(m, c, LOC_POSITION, get_al(c));
    while (can_trim_space(m, c))
        frame_store8(m, c, LOC_POSITION, dec8(c, frame_byte(m, c, LOC_POSITION)));

    set_al(c, frame_byte(m, c, LOC_POSITION));
    frame_store8(m, c, LOC_RESULT, get_al(c));
    set_al(c, frame_byte(m, c, LOC_RESULT));
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_find_trailing_space_scan_bound_in_short_string, 0x0923u, ovl_03b0_0923)
