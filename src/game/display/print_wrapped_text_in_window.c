/* RES_0709_0768 prints a far Pascal string in a window and updates its cursor.
 * Arguments: left, top, right, bottom, PR_COLOR, clear-first (low bytes of
 * words), then the far string pointer. No scalar result. For nonempty text
 * repeat until the byte index exceeds the saved length. Inverted horizontal
 * bounds can keep a one-byte final word wrapping forever. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(0DD3)
DOS16_CALL_FAR(0AF8, 0D12)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_NEAR(06A7)
DOS16_CALL_NEAR(0714)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0BF5)
DOS16_CALL_FAR(0899, 0104)

enum {
    LEFT_COLUMN = 0x14,
    TOP_ROW = 0x12,
    RIGHT_COLUMN = 0x10,
    BOTTOM_ROW = 0xE,
    PR_COLOR = 0xC, /* Resolved: PR_COLOR - byte passed third to the glyph routine by 06A7 */
    CLEAR_FIRST = 0xA,
    MESSAGE_PTR = 6,

    MESSAGE = -0x100,
    LENGTH = -0x101,
    WINDOW_WIDTH = -0x102,
    CHAR_INDEX = -0x103,
    WORD_END = -0x104,
    LITERAL_SLOT = -0x11F,
    SET_SLOT = -0x125,

    CURSOR_COLUMN = 0x5E24,
    CURSOR_ROW = 0x5E25,
    PR_WRAP_SCAN_SET_SOURCE = 0x0D16, /* Resolved: PR_WRAP_SCAN_SET_SOURCE - source address for SYSTEM set expansion */
    PR_WINDOW_FULL_PROMPT = 0x074E, /* Resolved: PR_WINDOW_FULL_PROMPT - Pascal literal used when the window fills */
};

/* StrStore (RES_0709_0626): far source, local Pascal string, maximum length. */
static bool copy_message(machine *m, cpu *c, uint16_t ret_ip)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, MESSAGE_PTR));
    dos16_push_ss_di_offset(m, c, frame_address(c, MESSAGE));
    push_word_arg(m, c, 0xFF);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool valid_coordinates(machine *m, cpu *c)
{
    /* Only the top row has a limit of 24. Neither pair is checked for order. */
    uint8_t left = frame_byte(m, c, LEFT_COLUMN);
    cmp8(c, left, 0x27);
    if (left > 0x27)
        return false;

    uint8_t top = frame_byte(m, c, TOP_ROW);
    cmp8(c, top, 0x18);
    if (top > 0x18)
        return false;

    uint8_t right = frame_byte(m, c, RIGHT_COLUMN);
    cmp8(c, right, 0x27);
    if (right > 0x27)
        return false;

    uint8_t bottom = frame_byte(m, c, BOTTOM_ROW);
    cmp8(c, bottom, 0x27);
    return bottom <= 0x27;
}

static bool cursor_inside_window(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, CURSOR_COLUMN));
    uint8_t left = frame_byte(m, c, LEFT_COLUMN);
    cmp8(c, get_al(c), left);
    if (get_al(c) < left)
        return false;

    set_al(c, rd8(m, c->ds, CURSOR_COLUMN));
    uint8_t right = frame_byte(m, c, RIGHT_COLUMN);
    cmp8(c, get_al(c), right);
    if (get_al(c) > right)
        return false;

    set_al(c, rd8(m, c->ds, CURSOR_ROW));
    uint8_t top = frame_byte(m, c, TOP_ROW);
    cmp8(c, get_al(c), top);
    if (get_al(c) < top)
        return false;

    set_al(c, rd8(m, c->ds, CURSOR_ROW));
    uint8_t bottom = frame_byte(m, c, BOTTOM_ROW);
    cmp8(c, get_al(c), bottom);
    return get_al(c) <= bottom;
}

static void home_cursor(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, LEFT_COLUMN));
    wr8(m, c->ds, CURSOR_COLUMN, get_al(c));
    set_al(c, frame_byte(m, c, TOP_ROW));
    wr8(m, c->ds, CURSOR_ROW, get_al(c));
}

static void next_row(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, LEFT_COLUMN));
    wr8(m, c->ds, CURSOR_COLUMN, get_al(c));
    wr8(m, c->ds, CURSOR_ROW, inc8(c, rd8(m, c->ds, CURSOR_ROW)));
}

static bool clear_window(machine *m, cpu *c, uint16_t ret_ip)
{
    push_byte_arg(m, c, frame_byte(m, c, LEFT_COLUMN));
    push_byte_arg(m, c, frame_byte(m, c, TOP_ROW));
    push_byte_arg(m, c, frame_byte(m, c, RIGHT_COLUMN));
    push_byte_arg(m, c, frame_byte(m, c, BOTTOM_ROW));
    return call_near_0DD3(m, c, ret_ip);
}

static bool prepare_window(machine *m, cpu *c)
{
    if (!cursor_inside_window(m, c))
        home_cursor(m, c);

    uint8_t clear_first = frame_byte(m, c, CLEAR_FIRST);
    cmp8(c, clear_first, 0);
    if (clear_first == 0)
        return true;
    if (!clear_window(m, c, 0x07E4))
        return false;
    home_cursor(m, c);
    return true;
}

static bool end_before_length(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, WORD_END));
    uint8_t length = frame_byte(m, c, LENGTH);
    cmp8(c, get_al(c), length);
    return get_al(c) < length;
}

static void load_end_index(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WORD_END));
    c->di = c->ax;
}

static bool ends_with_space(machine *m, cpu *c)
{
    load_end_index(m, c);
    uint8_t ch = frame_byte(m, c, MESSAGE + c->di);
    cmp8(c, ch, 0x20);
    return ch == 0x20;
}

static void extend_word(machine *m, cpu *c)
{
    frame_store8(m, c, WORD_END, inc8(c, frame_byte(m, c, WORD_END)));
}

/* DI selects a message byte. Leave it and the local set address on the
 * stack while SYSTEM expands the set from DS:0D16 with parameter 0404h. */
static bool probe_character(machine *m, cpu *c, uint16_t expand_ip, uint16_t test_ip,
                            bool *zero)
{
    push_byte_arg(m, c, frame_byte(m, c, MESSAGE + c->di));
    dos16_push_ss_di_offset(m, c, frame_address(c, SET_SLOT));
    c->di = PR_WRAP_SCAN_SET_SOURCE;
    push_far_pointer(m, c, c->ds, c->di);
    push_word_arg(m, c, 0x0404);
    if (!call_0AF8_0D12(m, c, expand_ip))
        return false;

    /* Resolved: SYSTEM.SetMembership - consumes the character word and far pointer.
     * Earlier guess: set membership test; because the character is paired with the expanded set. */
    if (!call_0AF8_0DC0(m, c, test_ip))
        return false;
    /* FLAGS: 0DC0 supplies ZF directly, with no compared values visible here. */
    *zero = flag_z(c);
    return true;
}

static bool lookahead_before_length(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LENGTH));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WORD_END));
    c->ax = inc16(c, c->ax);
    cmp16(c, c->ax, c->dx);
    return (int16_t)c->ax < (int16_t)c->dx;
}

/* The first two scans test the current byte, with opposite ZF conditions. */
static bool stop_on_zero(machine *m, cpu *c)
{
    if (!end_before_length(m, c))
        return true;
    load_end_index(m, c);
    bool zero;
    return probe_character(m, c, 0x084D, 0x0852, &zero) && zero;
}

static bool stop_on_nonzero_or_space(machine *m, cpu *c)
{
    if (!end_before_length(m, c))
        return true;
    load_end_index(m, c);
    bool zero;
    if (!probe_character(m, c, 0x0885, 0x088A, &zero))
        return false;
    return !zero || ends_with_space(m, c);
}

/* Look ahead one byte, but never test the last byte in this scan. */
static bool stop_on_next_zero(machine *m, cpu *c)
{
    if (!lookahead_before_length(m, c))
        return true;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WORD_END));
    c->ax = inc16(c, c->ax);
    c->di = c->ax;
    bool zero;
    return probe_character(m, c, 0x08E5, 0x08EA, &zero) && zero;
}

static bool scan_until(machine *m, cpu *c, bool (*stop)(machine *, cpu *))
{
    for (;;) {
        bool done = stop(m, c);
        if (m->status != PR_DOS16_OK)
            return false;
        if (done)
            return true;
        extend_word(m, c);
    }
}

static bool find_word_end(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CHAR_INDEX));
    frame_store8(m, c, WORD_END, get_al(c));

    if (!scan_until(m, c, stop_on_zero))
        return false;
    if (!scan_until(m, c, stop_on_nonzero_or_space))
        return false;
    return ends_with_space(m, c) || scan_until(m, c, stop_on_next_zero);
}

/* Compare the last column of this word (cursor + end - index) with the right edge. */
static void compare_last_column(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, RIGHT_COLUMN));
    c->bx = c->ax;
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, CURSOR_COLUMN));
    c->cx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CHAR_INDEX));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, WORD_END));
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    cmp16(c, c->ax, c->bx);
}

static bool draw_word(machine *m, cpu *c, uint16_t ret_ip)
{
    push16(m, c, c->bp);
    return call_near_06A7(m, c, ret_ip);
}

static bool start_new_window(machine *m, cpu *c)
{
    home_cursor(m, c);
    /* StrLoad copies the CS literal before the call to 0BF5. */
    /* Resolved: prompt_on_status_line_for_key - passed the word pushed with AL=0Dh
     * and the far address SS:(BP-11Fh). No scalar result tested. */
    if (!DOS16_CALL_LITERAL_WITH_BYTE_ARGS(m, c, frame_address(c, LITERAL_SLOT),
                                           PR_WINDOW_FULL_PROMPT, 0x0995, call_0AF8_0B0B,
                                           0x0999, call_near_0BF5, 0x0D))
        return false;
    /* Resolved: return_without_key_poll - no stack arguments; no result tested before clearing */
    if (!call_0899_0104(m, c, 0x099E))
        return false;
    if (!clear_window(m, c, 0x09B2))
        return false;
    return draw_word(m, c, 0x09B7);
}

static bool wrap_and_skip_spaces(machine *m, cpu *c)
{
    next_row(m, c);
    push16(m, c, c->bp);
    if (!call_near_0714(m, c, 0x0964))
        return false;

    set_al(c, rd8(m, c->ds, CURSOR_ROW));
    uint8_t bottom = frame_byte(m, c, BOTTOM_ROW);
    cmp8(c, get_al(c), bottom);
    if (get_al(c) <= bottom)
        return true;

    /* At the final byte even a wrap past the bottom bypasses the clear. */
    set_al(c, frame_byte(m, c, CHAR_INDEX));
    uint8_t length = frame_byte(m, c, LENGTH);
    cmp8(c, get_al(c), length);
    return get_al(c) >= length;
}

static bool draw_or_wrap(machine *m, cpu *c)
{
    compare_last_column(m, c);
    if ((int16_t)c->ax <= (int16_t)c->bx)
        return draw_word(m, c, 0x09BE);

    /* 0919 rereads all four bytes. With unchanged inputs the equality
     * branch cannot follow the signed greater-than result above. */
    compare_last_column(m, c);
    if (c->ax == c->bx && ends_with_space(m, c)) {
        frame_store8(m, c, WORD_END, dec8(c, frame_byte(m, c, WORD_END)));
        if (!draw_word(m, c, 0x0955))
            return false;
    }

    bool keep_window = wrap_and_skip_spaces(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    return keep_window || start_new_window(m, c);
}

static bool print_message(machine *m, cpu *c)
{
    frame_store8(m, c, CHAR_INDEX, 1);
    set_al(c, frame_byte(m, c, MESSAGE));
    frame_store8(m, c, LENGTH, get_al(c));
    uint8_t length = frame_byte(m, c, LENGTH);
    cmp8(c, length, 0);
    if (length == 0)
        return true;

    /* Store the low byte of the inclusive width even for reversed bounds. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LEFT_COLUMN));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, RIGHT_COLUMN));
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = inc16(c, c->ax);
    frame_store8(m, c, WINDOW_WIDTH, get_al(c));

    do {
        if (!find_word_end(m, c) || !draw_or_wrap(m, c))
            return false;
        set_al(c, frame_byte(m, c, CHAR_INDEX));
        length = frame_byte(m, c, LENGTH);
        cmp8(c, get_al(c), length);
    } while (get_al(c) <= length);

    set_al(c, rd8(m, c->ds, CURSOR_COLUMN));
    uint8_t right = frame_byte(m, c, RIGHT_COLUMN);
    cmp8(c, get_al(c), right);
    if (get_al(c) > right)
        next_row(m, c);
    return true;
}

static void res_0709_0768(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x126);
    bool ready = copy_message(m, c, 0x0783) && valid_coordinates(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (ready && (!prepare_window(m, c) || !print_message(m, c)))
        return;
    LEAVE_FRAME(m, c, 0x10);
}

DOS16_HANDLER(pr_print_wrapped_text_in_window, 0x0768u, res_0709_0768)
