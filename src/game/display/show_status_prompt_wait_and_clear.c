/* RES_0802_0193: show up to 40 characters from a far Pascal message
 * on row 24 in the supplied byte attribute. Wait for a key and clear
 * the row if ReadKey returns. The key is not returned to the caller. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(0175)
DOS16_CALL_NEAR(0105)
DOS16_CALL_FAR(0899, 0059)

enum {
    ARG_MESSAGE = 6,
    ARG_ATTRIBUTE = 0xA,
    LOC_MESSAGE = -0x29,
    LOC_KEY = -0x2A,
    STATUS_ROW = 24,
    PROMPT_CAPACITY = 40,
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

static bool clear_status_line(machine *m, cpu *c, uint16_t return_ip)
{
    PUSH_BYTE_ARGS(m, c, 0, STATUS_ROW, 0, PROMPT_CAPACITY);
    return call_near_0175(m, c, return_ip);
}

static bool write_status_message(machine *m, cpu *c)
{
    PUSH_BYTE_ARGS(m, c, 0, STATUS_ROW);
    push_byte_arg(m, c, frame_byte(m, c, ARG_ATTRIBUTE));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_MESSAGE));
    return call_near_0105(m, c, 0x01CF);
}

static void res_0802_0193(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x2A);
    if (!copy_string_argument(m, c, ARG_MESSAGE, LOC_MESSAGE, PROMPT_CAPACITY, 0x01AC))
        return;
    if (!clear_status_line(m, c, 0x01BC))
        return;
    if (!write_status_message(m, c))
        return;

    /* ReadKey can exit or break before the second clear. */
    if (!call_0899_0059(m, c, 0x01D4))
        return;
    frame_store8(m, c, LOC_KEY, get_al(c));
    if (!clear_status_line(m, c, 0x01E7))
        return;
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_show_status_prompt_wait_and_clear, 0x0193u, res_0802_0193)
