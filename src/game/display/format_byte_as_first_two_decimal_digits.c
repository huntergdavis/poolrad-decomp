/* OVL_007D_0565: format the unsigned byte at BP+6 as two decimal digits.
 * Store a Pascal string through the far result pointer at BP+8, left on
 * the stack. Pad values below 10 with '0'; keep the first two digits. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B57)

enum {
    ARG_VALUE = 6,
    ARG_RESULT_PTR = 8,
    LOC_DIGITS = -0x29,
    LOC_TEMP = -0x129,
    CS_ZERO_STRING = 0x563,
    STRING_CAPACITY = 40
};

/* StrStore consumes the temporary pointer left by conversion or concatenation. */
static bool store_digits(machine *m, cpu *c, uint16_t return_ip)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_DIGITS));
    push_word_arg(m, c, STRING_CAPACITY);
    return call_0AF8_0B25(m, c, return_ip);
}

static bool prepend_zero(machine *m, cpu *c)
{
    if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, LOC_TEMP),
                                            CS_ZERO_STRING, 0x059F, call_0AF8_0B0B))
        return false;
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_DIGITS));
    if (!call_0AF8_0B98(m, c, 0x05A9))
        return false;
    return store_digits(m, c, 0x05B7);
}

static void ovl_007d_0565(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x12A);

    /* Byte-to-string receives the value in AL with the entry AH intact. */
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_TEMP));
    push_byte_arg(m, c, frame_byte(m, c, ARG_VALUE));
    if (!call_00BA_1037(m, c, 0x057B))
        return;
    if (!store_digits(m, c, 0x0589))
        return;

    uint8_t value = frame_byte(m, c, ARG_VALUE);
    cmp8(c, value, 10);
    if (value < 10 && !prepend_zero(m, c))
        return;

    /* Copy(digits, 1, 2) leaves the source for the final StrStore. */
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_TEMP));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_DIGITS));
    PUSH_WORD_ARGS(m, c, 1, 2);
    if (!call_0AF8_0B57(m, c, 0x05CF))
        return;
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_RESULT_PTR));
    push_word_arg(m, c, STRING_CAPACITY);
    if (!call_0AF8_0B25(m, c, 0x05DD))
        return;
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_format_byte_as_first_two_decimal_digits, 0x0565u, ovl_007d_0565)
