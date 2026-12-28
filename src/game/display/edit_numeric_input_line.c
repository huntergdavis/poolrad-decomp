/* OVL_007F_0294: display a far prompt string with a caller-supplied
 * printer byte. Edit decimal digits up to a word maximum until the saved
 * key is Enter or Esc. Return AX = 0 for Esc, else the low word from Val. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0709, 05EB)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0899, 0059)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 13B1)
DOS16_CALL_FAR(0AF8, 0B57)

enum {
    PR_PROMPT_COLOR = 6, /* Resolved: PR_PROMPT_COLOR - third byte passed to the prompt printer. Earlier guess: attribute; because the digit printer passes 0Fh in this position. */
    ARG_PROMPT = 8,
    ARG_MAXIMUM = 0xC,
    LOC_RESULT = -2,
    LOC_PROMPT = -0x2B,
    LOC_COLUMN = -0x2C,
    LOC_START_COLUMN = -0x2E,
    LOC_MAX_TEXT = -0x34,
    LOC_DIGITS = -0x3B,
    LOC_KEY = -0x3C,
    LOC_VALUE_HIGH = -0x3E,
    LOC_VALUE_LOW = -0x40,
    LOC_VAL_CODE = -0x42,
    LOC_SELECTION = -0x44,
    LOC_TEXT_TEMP = -0x144,
    LOC_CHAR_TEMP = -0x244,
    STATUS_ROW = 24,
    PROMPT_CAPACITY = 40,
    DIGIT_CAPACITY = 6,
    KEY_BACKSPACE = 8,
    KEY_ENTER = 13,
    KEY_ESCAPE = 27,
};

/* Callees from the +0294 closure table. */
#define call_tp_str_load  call_0AF8_0B0B
#define call_tp_char_str  call_0AF8_0C3B
#define call_tp_str_cat   call_0AF8_0B98
#define call_tp_str_store call_0AF8_0B25
#define call_tp_str       call_0AF8_1366
#define call_tp_copy      call_0AF8_0B57
#define call_tp_val       call_0AF8_13B1
#define call_read_key     call_0899_0059
#define call_print_text   call_0709_0626

/* StrStore copies a far string argument into a Pascal string in this frame. */
static bool copy_string_argument(machine *m, cpu *c, int argument, int local,
                                 uint16_t capacity, uint16_t return_ip)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, argument));
    dos16_push_ss_di_offset(m, c, frame_address(c, local));
    push_word_arg(m, c, capacity);
    return call_0AF8_0B25(m, c, return_ip);
}

static bool clear_prompt(machine *m, cpu *c, uint16_t return_ip)
{
    PUSH_BYTE_ARGS(m, c, 0, STATUS_ROW, 0, PROMPT_CAPACITY);
    return call_0709_05EB(m, c, return_ip);
}

static bool show_prompt(machine *m, cpu *c)
{
    if (!copy_string_argument(m, c, ARG_PROMPT, LOC_PROMPT, PROMPT_CAPACITY, 0x02AE))
        return false;
    if (!clear_prompt(m, c, 0x02BF))
        return false;
    PUSH_BYTE_ARGS(m, c, 0, STATUS_ROW);
    push_byte_arg(m, c, frame_byte(m, c, PR_PROMPT_COLOR));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_PROMPT));
    if (!call_print_text(m, c, 0x02D3))
        return false;

    /* Start the input immediately after the copied prompt. */
    set_al(c, frame_byte(m, c, LOC_PROMPT));
    frame_store8(m, c, LOC_START_COLUMN, get_al(c));
    set_al(c, frame_byte(m, c, LOC_START_COLUMN));
    frame_store8(m, c, LOC_COLUMN, get_al(c));
    return true;
}

static bool format_maximum(machine *m, cpu *c)
{
    /* Str gets the zero-extended maximum, a zero word and a width of five. */
    c->ax = frame_word(m, c, ARG_MAXIMUM);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_MAX_TEXT));
    push_word_arg(m, c, 5);
    return call_tp_str(m, c, 0x02F7);
}

static bool store_digits(machine *m, cpu *c, uint16_t return_ip)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_DIGITS));
    push_word_arg(m, c, DIGIT_CAPACITY);
    return call_tp_str_store(m, c, return_ip);
}

static bool parse_digits(machine *m, cpu *c, uint16_t return_ip)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_DIGITS));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_VAL_CODE));
    return call_tp_val(m, c, return_ip);
}

static bool append_digit_exceeds_maximum(machine *m, cpu *c)
{
    /* Append the saved key as a one-character string before testing the value. */
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_TEXT_TEMP));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_DIGITS));
    if (!call_tp_str_load(m, c, 0x0324))
        return false;
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_CHAR_TEMP));
    push_byte_arg(m, c, frame_byte(m, c, LOC_KEY));
    if (!call_tp_char_str(m, c, 0x0333))
        return false;
    if (!call_tp_str_cat(m, c, 0x0338))
        return false;
    if (!store_digits(m, c, 0x0346))
        return false;
    if (!parse_digits(m, c, 0x0355))
        return false;

    /* Compare the high words as signed, then the low words as unsigned. */
    frame_store16(m, c, LOC_VALUE_LOW, c->ax);
    frame_store16(m, c, LOC_VALUE_HIGH, c->dx);
    c->ax = frame_word(m, c, ARG_MAXIMUM);
    c->dx = xor16(c, c->dx, c->dx);
    uint16_t high = frame_word(m, c, LOC_VALUE_HIGH);
    cmp16(c, c->dx, high);
    if (c->dx != high)
        return (int16_t)c->dx < (int16_t)high;
    uint16_t low = frame_word(m, c, LOC_VALUE_LOW);
    cmp16(c, c->ax, low);
    return c->ax < low;
}

static bool enter_digit(machine *m, cpu *c)
{
    bool over_maximum = append_digit_exceeds_maximum(m, c);
    if (m->status != PR_DOS16_OK)
        return false;

    if (over_maximum) {
        /* Replace the entire input with the preformatted maximum. */
        dos16_push_ss_di_offset(m, c, frame_address(c, LOC_MAX_TEXT));
        if (!store_digits(m, c, 0x0384))
            return false;
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_MAX_TEXT));
        c->dx = c->ax;
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_START_COLUMN));
        c->ax = add16(c, c->ax, c->dx);
        frame_store8(m, c, LOC_COLUMN, get_al(c));
    } else {
        frame_store8(m, c, LOC_COLUMN, inc8(c, frame_byte(m, c, LOC_COLUMN)));
    }

    push_byte_arg(m, c, frame_byte(m, c, LOC_START_COLUMN));
    PUSH_BYTE_ARGS(m, c, STATUS_ROW, 0x0F);
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_DIGITS));
    return call_print_text(m, c, 0x03A9);
}

static bool handle_non_digit(machine *m, cpu *c)
{
    cmp8(c, get_al(c), KEY_BACKSPACE);
    if (get_al(c) != KEY_BACKSPACE)
        return true;
    uint8_t length = frame_byte(m, c, LOC_DIGITS);
    cmp8(c, length, 0);
    if (length == 0)
        return true;

    /* Keep Copy(digits, 1, length - 1), then blank one cell before moving left. */
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_TEXT_TEMP));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_DIGITS));
    push_word_arg(m, c, 1);
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_DIGITS));
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);
    if (!call_tp_copy(m, c, 0x03D0))
        return false;
    if (!store_digits(m, c, 0x03DE))
        return false;
    push_byte_arg(m, c, frame_byte(m, c, LOC_COLUMN));
    PUSH_BYTE_ARGS(m, c, STATUS_ROW, 0, 1);
    if (!call_0709_05EB(m, c, 0x03F0))
        return false;
    frame_store8(m, c, LOC_COLUMN, dec8(c, frame_byte(m, c, LOC_COLUMN)));
    return true;
}

static bool key_is_digit(cpu *c)
{
    cmp8(c, get_al(c), '0');
    if (get_al(c) < '0')
        return false;
    cmp8(c, get_al(c), '9');
    return get_al(c) <= '9';
}

static bool input_finished(machine *m, cpu *c)
{
    uint8_t key = frame_byte(m, c, LOC_KEY);
    cmp8(c, key, KEY_ENTER);
    if (key == KEY_ENTER)
        return true;
    key = frame_byte(m, c, LOC_KEY);
    cmp8(c, key, KEY_ESCAPE);
    return key == KEY_ESCAPE;
}

static bool edit_number(machine *m, cpu *c)
{
    frame_store8(m, c, LOC_DIGITS, 0);
    do {
        if (!call_read_key(m, c, 0x0300))
            return false;
        frame_store8(m, c, LOC_KEY, get_al(c));
        set_al(c, frame_byte(m, c, LOC_KEY));
        if (key_is_digit(c)) {
            if (!enter_digit(m, c))
                return false;
        } else if (!handle_non_digit(m, c)) {
            return false;
        }
    } while (!input_finished(m, c));
    return true;
}

static void ovl_007f_0294(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x244);
    if (!show_prompt(m, c) || !format_maximum(m, c) || !edit_number(m, c))
        return;
    if (!clear_prompt(m, c, 0x0413))
        return;

    /* Reread the key after clearing; Val's error code is not tested here. */
    uint8_t key = frame_byte(m, c, LOC_KEY);
    cmp8(c, key, KEY_ESCAPE);
    if (key == KEY_ESCAPE)
        c->ax = xor16(c, c->ax, c->ax);
    else if (!parse_digits(m, c, 0x042F))
        return;

    frame_store16(m, c, LOC_SELECTION, c->ax);
    c->ax = frame_word(m, c, LOC_SELECTION);
    frame_store16(m, c, LOC_RESULT, c->ax);
    c->ax = frame_word(m, c, LOC_RESULT);
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_edit_numeric_input_line, 0x0294u, ovl_007f_0294)
