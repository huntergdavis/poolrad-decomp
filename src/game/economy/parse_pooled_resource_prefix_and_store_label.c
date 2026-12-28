/* OVL_007F_0B93: parse a coin type after leading spaces in a far
 * Pascal string. On a match, copy the selected literal to the far output
 * string. AL returns the local type byte, left stale on a miss. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 182A)

enum {
    ARG_OUTPUT = 6,
    ARG_INPUT = 0xA,
    LOC_COIN_TYPE = -1,
    LOC_INPUT = -0x101,
    LOC_INDEX = -0x102,
    STRING_CAPACITY = 255,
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

static uint8_t indexed_character(machine *m, cpu *c)
{
    return rd8(m, c->ss, (uint16_t)(c->bp + c->di + LOC_INPUT));
}

static void skip_spaces(machine *m, cpu *c)
{
    /* The byte index can wrap; there is no comparison with the string length. */
    frame_store8(m, c, LOC_INDEX, 1);
    for (;;) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_INDEX));
        c->di = c->ax;
        uint8_t ch = indexed_character(m, c);
        cmp8(c, ch, ' ');
        if (ch != ' ')
            return;
        frame_store8(m, c, LOC_INDEX, inc8(c, frame_byte(m, c, LOC_INDEX)));
    }
}

static bool store_coin_name(machine *m, cpu *c, uint16_t literal, uint16_t return_ip)
{
    push_cs_pointer(m, c, literal);
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_OUTPUT));
    push_word_arg(m, c, STRING_CAPACITY);
    return call_0AF8_0B25(m, c, return_ip);
}

static bool store_name_then_type(machine *m, cpu *c, uint16_t literal,
                                 uint16_t return_ip, uint8_t type)
{
    if (!store_coin_name(m, c, literal, return_ip))
        return false;
    frame_store8(m, c, LOC_COIN_TYPE, type);
    return true;
}

static bool parse_g_prefix(machine *m, cpu *c)
{
    /* Only the second character goes through UpCase. Increment the widened index. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_INDEX));
    c->ax = inc16(c, c->ax);
    c->di = c->ax;
    push_byte_arg(m, c, indexed_character(m, c));
    if (!call_0AF8_182A(m, c, 0x0BEB))
        return false;
    cmp8(c, get_al(c), 'E');
    if (get_al(c) != 'E')
        return store_name_then_type(m, c, 0x0B60, 0x0C1B, 3);

    /* Only this path sets the type before the possibly aliasing string store. */
    frame_store8(m, c, LOC_COIN_TYPE, 5);
    return store_coin_name(m, c, 0x0B5A, 0x0C06);
}

static bool select_coin_type(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_INDEX));
    c->di = c->ax;
    set_al(c, indexed_character(m, c));

    cmp8(c, get_al(c), 'G');
    if (get_al(c) == 'G')
        return parse_g_prefix(m, c);
    cmp8(c, get_al(c), 'P');
    if (get_al(c) == 'P')
        return store_name_then_type(m, c, 0x0B66, 0x0C39, 4);
    cmp8(c, get_al(c), 'E');
    if (get_al(c) == 'E')
        return store_name_then_type(m, c, 0x0B70, 0x0C56, 2);
    cmp8(c, get_al(c), 'S');
    if (get_al(c) == 'S')
        return store_name_then_type(m, c, 0x0B7A, 0x0C73, 1);
    cmp8(c, get_al(c), 'C');
    if (get_al(c) == 'C')
        return store_name_then_type(m, c, 0x0B82, 0x0C90, 0);
    cmp8(c, get_al(c), 'J');
    if (get_al(c) == 'J')
        return store_name_then_type(m, c, 0x0B8A, 0x0CAD, 6);
    return true;
}

static void ovl_007f_0b93(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x102);
    if (!copy_string_argument(m, c, ARG_INPUT, LOC_INPUT, STRING_CAPACITY, 0x0BAE))
        return;
    skip_spaces(m, c);
    if (!select_coin_type(m, c))
        return;
    set_al(c, frame_byte(m, c, LOC_COIN_TYPE));
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_parse_pooled_resource_prefix_and_store_label, 0x0B93u, ovl_007f_0b93)
