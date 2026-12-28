/* RES_03F1_0137: clear an inclusive rectangle; no scalar result.
 * Arguments are the low bytes of the left, top, right and bottom words.
 * Modes 0 and 2 sign-extend coordinates for row spans; mode 1 passes the
 * bytes to two rectangle fills. Other modes leave the rectangle alone. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0709, 00B7)

enum {
    BOTTOM = 6, RIGHT = 8, TOP = 0xA, LEFT = 0xC,
    FIRST_ROW = -2, LAST_ROW = -4, LEFT_OFFSET = -6,
    SPAN_BYTES = -8, ROW = -0xA, ROW_LIMIT = -0xC,
    CLEAR_MODE = 0x4A1E,
    TWO_BANK_STRIDE = 80, FOUR_BANK_STRIDE = 160,
};

/* RES_0709_RECT_FILL_00B7_CPU: pass the four coordinates, then (0,0) or
 * (1,0). Each byte replaces only AL, and neither result is tested. */
static bool fill_rectangle(machine *m, cpu *c, uint8_t fifth_byte, uint16_t return_ip)
{
    push_byte_arg(m, c, frame_byte(m, c, LEFT));
    push_byte_arg(m, c, frame_byte(m, c, TOP));
    push_byte_arg(m, c, frame_byte(m, c, RIGHT));
    push_byte_arg(m, c, frame_byte(m, c, BOTTOM));
    PUSH_BYTE_ARGS(m, c, fifth_byte, 0);
    return call_0709_00B7(m, c, return_ip);
}

static void load_coordinate(machine *m, cpu *c, int slot)
{
    set_al(c, frame_byte(m, c, slot));
    cbw(c);
}

static void measure_span(machine *m, cpu *c, uint16_t stride)
{
    load_coordinate(m, c, LEFT);
    c->dx = c->ax;
    load_coordinate(m, c, RIGHT);
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = inc16(c, c->ax);
    c->ax = shl16(c, c->ax, 1);
    if (stride == FOUR_BANK_STRIDE)
        c->ax = shl16(c, c->ax, 1);
    frame_store16(m, c, SPAN_BYTES, c->ax);
}

static void prepare_two_banks(machine *m, cpu *c)
{
    /* Four rows per input y, two bytes per input x. */
    load_coordinate(m, c, TOP);
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    frame_store16(m, c, FIRST_ROW, c->ax);
    load_coordinate(m, c, BOTTOM);
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, 3);
    frame_store16(m, c, LAST_ROW, c->ax);
    measure_span(m, c, TWO_BANK_STRIDE);
}

static void prepare_four_banks(machine *m, cpu *c)
{
    /* Two rows per input y, four bytes per input x. */
    load_coordinate(m, c, TOP);
    c->ax = shl16(c, c->ax, 1);
    frame_store16(m, c, FIRST_ROW, c->ax);
    load_coordinate(m, c, BOTTOM);
    c->ax = shl16(c, c->ax, 1);
    c->ax = inc16(c, c->ax);
    frame_store16(m, c, LAST_ROW, c->ax);

    load_coordinate(m, c, LEFT);
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    frame_store16(m, c, LEFT_OFFSET, c->ax);
    measure_span(m, c, FOUR_BANK_STRIDE);
}

static bool clear_span(machine *m, cpu *c, uint16_t stride, uint16_t segment, uint16_t return_ip)
{
    /* Mode 0 recomputes x for each bank; mode 2 reloads the saved offset. */
    if (stride == TWO_BANK_STRIDE) {
        load_coordinate(m, c, LEFT);
        c->ax = shl16(c, c->ax, 1);
        c->cx = c->ax;
    } else {
        c->cx = frame_word(m, c, LEFT_OFFSET);
    }
    c->ax = stride;
    mul16(c, frame_word(m, c, ROW));
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);

    push_word_arg(m, c, segment);
    push16(m, c, c->di);
    push16(m, c, frame_word(m, c, SPAN_BYTES));
    push_byte_arg(m, c, 0);
    /* Resolved: SYSTEM.FillChar - takes segment:DI, a byte count (word) and AL=0; no result tested.
     * Earlier guess: FillChar; because RES_03F1_CLEAR_0137_CPU lists it and these arguments fit a byte fill. */
    return call_0AF8_16A8(m, c, return_ip);
}

static bool clear_row(machine *m, cpu *c, uint16_t stride)
{
    if (stride == TWO_BANK_STRIDE)
        return clear_span(m, c, stride, 0xB800, 0x01AA)
            && clear_span(m, c, stride, 0xBA00, 0x01CC);

    return clear_span(m, c, stride, 0xB800, 0x0283)
        && clear_span(m, c, stride, 0xBA00, 0x02A0)
        && clear_span(m, c, stride, 0xBC00, 0x02BD)
        && clear_span(m, c, stride, 0xBE00, 0x02DA);
}

static bool clear_rows(machine *m, cpu *c, uint16_t stride)
{
    /* Check the initial bounds as unsigned words, then stop only on equality. */
    c->ax = frame_word(m, c, LAST_ROW);
    frame_store16(m, c, ROW_LIMIT, c->ax);
    c->ax = frame_word(m, c, FIRST_ROW);
    uint16_t limit = frame_word(m, c, ROW_LIMIT);
    cmp16(c, c->ax, limit);
    if (c->ax > limit)
        return true;

    frame_store16(m, c, ROW, c->ax);
    for (;;) {
        if (!clear_row(m, c, stride))
            return false;
        c->ax = frame_word(m, c, ROW);
        limit = frame_word(m, c, ROW_LIMIT);
        cmp16(c, c->ax, limit);
        if (c->ax == limit)
            return true;
        frame_store16(m, c, ROW, inc16(c, frame_word(m, c, ROW)));
    }
}

static bool clear_by_mode(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, CLEAR_MODE));
    cmp8(c, get_al(c), 0);
    if (get_al(c) == 0) {
        prepare_two_banks(m, c);
        return clear_rows(m, c, TWO_BANK_STRIDE);
    }
    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1)
        return fill_rectangle(m, c, 0, 0x01F6) && fill_rectangle(m, c, 1, 0x0211);

    cmp8(c, get_al(c), 2);
    if (get_al(c) != 2)
        return true;
    prepare_four_banks(m, c);
    return clear_rows(m, c, FOUR_BANK_STRIDE);
}

static void res_03f1_0137(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xC);
    if (!clear_by_mode(m, c))
        return;
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_clear_display_rectangle_03f1, 0x0137u, res_03f1_0137)
