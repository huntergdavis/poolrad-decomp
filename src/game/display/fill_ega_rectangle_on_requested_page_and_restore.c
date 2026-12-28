/* RES_0709_00B7: fill an inclusive cell rectangle on a selected draw page.
 * Stack words after the far return: color, page, bottom, right, top, left;
 * only low bytes are used, with signed coordinates. OUT 3CE/3CF selects
 * graphics register 5 and sets write mode 2 for FillChar, then mode 0.
 * Restores the saved page and returns far, dropping 12 bytes. Calls and
 * ports are callbacks; flat RAM models neither EGA latches nor timing. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(00A0)        /* select draw page */
DOS16_CALL_NEAR(0000)        /* reset EGA registers */
DOS16_CALL_FAR(0AF8, 16A8)   /* SYSTEM.FillChar */

enum {
    COLOR = 6, PAGE = 8, BOTTOM = 10, RIGHT = 12, TOP = 14, LEFT = 16,
    SAVED_PAGE = -1, ROW_OFFSET = -3, LAST_ROW = -5, ROW = -7, LIMIT_ROW = -9,
    DRAW_SEGMENT = 0x4A18, ACTIVE_PAGE = 0x4A1A, ROW_BYTES = 40
};

static void coordinate(machine *m, cpu *c, int slot)
{
    set_al(c, frame_byte(m, c, slot));
    cbw(c);
}

/* DX:AX holds the signed left coordinate across the stack round trip.
 * Only the low word of top * 40 * 8 + left is used as a page offset. */
static void locate_rectangle(machine *m, cpu *c)
{
    coordinate(m, c, LEFT);
    cwd(c);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    coordinate(m, c, TOP);
    c->dx = ROW_BYTES;
    mul16(c, c->dx);
    set_cl(c, 3);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = pop16(m, c);
    c->bx = pop16(m, c);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
    frame_store16(m, c, ROW_OFFSET, c->ax);

    /* Last scan line, inclusive: (bottom - top + 1) * 8 - 1. */
    coordinate(m, c, TOP);
    c->dx = c->ax;
    coordinate(m, c, BOTTOM);
    c->ax = inc16(c, sub16(c, c->ax, c->dx));
    set_cl(c, 3);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->ax = dec16(c, c->ax);
    frame_store16(m, c, LAST_ROW, c->ax);
}

static bool write_mode(machine *m, cpu *c, uint8_t mode, uint16_t index_ip, uint16_t data_ip)
{
    set_al(c, 5);
    c->dx = 0x03CE;
    if (!dos16_out8(m, c, c->dx, index_ip, index_ip + 1))
        return false;
    set_al(c, mode);
    c->dx = 0x03CF;
    return dos16_out8(m, c, c->dx, data_ip, data_ip + 1);
}

static bool fill_scan_line(machine *m, cpu *c)
{
    push_ax(m, c, rd16(m, c->ds, DRAW_SEGMENT));
    c->di = frame_word(m, c, ROW_OFFSET);
    c->es = pop16(m, c);
    push_far_pointer(m, c, c->es, c->di);

    /* Recompute the live width on every line, including zero and wrap. */
    coordinate(m, c, LEFT);
    c->dx = c->ax;
    coordinate(m, c, RIGHT);
    c->ax = inc16(c, sub16(c, c->ax, c->dx));
    push16(m, c, c->ax);
    push_al(m, c, frame_byte(m, c, COLOR));
    return call_0AF8_16A8(m, c, 0x0145);
}

static void fill_rectangle(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 10);
    set_al(c, rd8(m, c->ds, ACTIVE_PAGE));
    frame_store8(m, c, SAVED_PAGE, get_al(c));
    locate_rectangle(m, c);
    push_al(m, c, frame_byte(m, c, PAGE));
    if (!call_near_00A0(m, c, 0x00FF) || !call_near_0000(m, c, 0x0103))
        return;
    if (!write_mode(m, c, 2, 0x0108, 0x010E))
        return;

    c->ax = frame_word(m, c, LAST_ROW);
    frame_store16(m, c, LIMIT_ROW, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    /* +011A cannot skip the loop: unsigned zero is never above a word. */
    cmp16(c, c->ax, frame_word(m, c, LIMIT_ROW));
    frame_store16(m, c, ROW, c->ax);
    for (;;) {
        if (!fill_scan_line(m, c))
            return;
        frame_store16(m, c, ROW_OFFSET, add16(c, frame_word(m, c, ROW_OFFSET), ROW_BYTES));
        c->ax = frame_word(m, c, ROW);
        uint16_t last = frame_word(m, c, LIMIT_ROW);
        cmp16(c, c->ax, last);
        if (c->ax == last)
            break;
        frame_store16(m, c, ROW, inc16(c, frame_word(m, c, ROW)));
    }

    if (!write_mode(m, c, 0, 0x0156, 0x015C))
        return;
    set_al(c, frame_byte(m, c, SAVED_PAGE));
    wr8(m, c->ds, ACTIVE_PAGE, get_al(c));
    push_al(m, c, rd8(m, c->ds, ACTIVE_PAGE));
    if (!call_near_00A0(m, c, 0x016B))
        return;
    LEAVE_FRAME(m, c, 12);
}

DOS16_HANDLER(pr_fill_ega_rectangle_on_requested_page_and_restore, 0x00B7, fill_rectangle)
