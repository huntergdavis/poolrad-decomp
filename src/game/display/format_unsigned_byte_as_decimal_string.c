/* RES_00BA_1037: format an unsigned byte as a decimal Pascal string.
 * BP+6 holds the byte and BP+8 the far result pointer. RETF 2 removes
 * only the byte's word, leaving the pointer on the caller's stack. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B25)

enum {
    ARG_BYTE = 6,
    ARG_RESULT = 8,
    LOCAL_TEXT = -0x100,
    MAX_STRING_LENGTH = 255,
};

static bool format_byte_into_temporary(machine *m, cpu *c)
{
    /* Str takes a zero-extended Longint, width zero, buffer and length limit. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_BYTE));
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    dos16_push_ss_di_offset(m, c, frame_address(c, LOCAL_TEXT));
    push_word_arg(m, c, MAX_STRING_LENGTH);
    return call_0AF8_1366(m, c, 0x1059);
}

static void res_00ba_1037(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x100);
    if (!format_byte_into_temporary(m, c))
        return;

    /* StrStore reads the destination pointer only after Str returns. */
    dos16_push_ss_di_offset(m, c, frame_address(c, LOCAL_TEXT));
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_RESULT));
    push_word_arg(m, c, MAX_STRING_LENGTH);
    if (!call_0AF8_0B25(m, c, 0x106D))
        return;
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_format_unsigned_byte_as_decimal_string, 0x1037u, res_00ba_1037)
