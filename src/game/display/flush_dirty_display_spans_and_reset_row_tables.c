/* RES_0464_1B52: flush dirty spans from the DS bitmap, then reset the dirty
 * flags and both source bounds even for an unsupported mode. No arguments or
 * scalar result (RETF). EGA uses 03C4h/03C5h to stage one plane at a time,
 * then 03CEh/03CFh to select write mode 1 for the copy and return to mode 0.
 * The test uses flat RAM and callbacks, not real EGA planes, latches or timing. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 1685) /* System.Move */
DOS16_CALL_FAR(0AF8, 16A8) /* System.FillChar */

enum {
    VIDEO_MODE = 0x4A1E, BITMAP = 0x4A20, BITMAP_DATA = 0x17,
    DIRTY_FLAGS = 0x4A28, DEST_COLUMNS = 0x4AD0,
    SOURCE_STARTS = 0x4C20, SOURCE_ENDS = 0x4D70,
    CGA_ROW_SEGMENTS = 0x4EC0, EGA_ROW_OFFSETS = 0x5050, TANDY_ROW_SEGMENTS = 0x51E0,
    ROW_COUNT = 168, TOP_ROW = 8, EGA_STRIDE = 40,
    PLANE_MASKS = 0x25F6, SEQUENCER_INDEX = 0x3C4, SEQUENCER_DATA = 0x3C5,
    MAP_MASK = 2, ALL_PLANES = 0x0F, GRAPHICS_INDEX = 0x3CE, GRAPHICS_DATA = 0x3CF,
    GRAPHICS_MODE = 5, STAGING = 0xA200, DISPLAY = 0xA000
};

/* BP-relative. The second EGA pass reuses the destination cursor as a row base. */
enum { ROW = -2, SOURCE_OFFSET = -4, DEST_OFFSET = -6, SPAN_OFFSET = -8 };

static bool write_ega(machine *m, cpu *c, uint16_t port, uint8_t value, uint16_t site)
{
    set_al(c, value);
    c->dx = port;
    return dos16_out8(m, c, port, site, (uint16_t)(site + 1));
}

static void first_row(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, ROW, c->ax);
}

static bool next_row(machine *m, cpu *c)
{
    uint16_t row = frame_word(m, c, ROW);
    cmp16(c, row, ROW_COUNT - 1);
    if (row == ROW_COUNT - 1)
        return false;
    frame_store16(m, c, ROW, inc16(c, frame_word(m, c, ROW)));
    return true;
}

static bool row_is_dirty(machine *m, cpu *c)
{
    c->di = frame_word(m, c, ROW);
    uint8_t dirty = rd8(m, c->ds, (uint16_t)(DIRTY_FLAGS + c->di));
    cmp8(c, dirty, 0);
    return dirty != 0;
}

static uint16_t row_word(machine *m, cpu *c, uint16_t table)
{
    c->di = shl16(c, frame_word(m, c, ROW), 1);
    return rd16(m, c->ds, (uint16_t)(table + c->di));
}

static uint16_t screen_row_word(machine *m, cpu *c, uint16_t table)
{
    c->ax = add16(c, frame_word(m, c, ROW), TOP_ROW);
    c->di = shl16(c, c->ax, 1);
    return rd16(m, c->ds, (uint16_t)(table + c->di));
}

/* System.Move gets an inclusive byte count, or one latch transfer per four bytes. */
static bool move_span(machine *m, cpu *c, bool planar, uint16_t return_ip)
{
    c->ax = row_word(m, c, SOURCE_ENDS);
    c->ax = sub16(c, c->ax, row_word(m, c, SOURCE_STARTS));
    if (planar) {
        c->ax = shr16(c, c->ax, 1);
        c->ax = shr16(c, c->ax, 1);
    }
    push_ax(m, c, inc16(c, c->ax));
    return call_0AF8_1685(m, c, return_ip);
}

static bool flush_packed(machine *m, cpu *c, bool tandy)
{
    uint16_t segments = tandy ? TANDY_ROW_SEGMENTS : CGA_ROW_SEGMENTS;
    uint16_t return_ip = tandy ? 0x1E1E : 0x1BC0;
    first_row(m, c);
    do {
        if (!row_is_dirty(m, c))
            continue;

        c->ax = row_word(m, c, SOURCE_STARTS);
        c->di = les(m, c, c->ds, BITMAP);
        c->di = add16(c, c->di, c->ax);
        c->di = add16(c, c->di, BITMAP_DATA);
        push_far_pointer(m, c, c->es, c->di);

        /* Leave a one-column margin: two bytes on CGA, four on Tandy. */
        push_ax(m, c, screen_row_word(m, c, segments));
        c->ax = row_word(m, c, DEST_COLUMNS);
        if (tandy)
            c->ax = add16(c, c->ax, 4);
        else {
            c->ax = inc16(c, c->ax);
            c->ax = inc16(c, c->ax);
        }
        c->di = c->ax;
        c->es = pop16(m, c);
        push_far_pointer(m, c, c->es, c->di);
        if (!move_span(m, c, false, return_ip))
            return false;
    } while (next_row(m, c));
    return true;
}

static bool stage_plane(machine *m, cpu *c, unsigned plane, uint16_t mask_site)
{
    uint8_t mask = rd8(m, c->ds, (uint16_t)(PLANE_MASKS + plane));
    if (!write_ega(m, c, SEQUENCER_DATA, mask, mask_site))
        return false;

    c->ax = row_word(m, c, SOURCE_STARTS);
    if (plane == 3)
        c->ax = add16(c, c->ax, 3);
    else
        for (unsigned i = 0; i < plane; ++i)
            c->ax = inc16(c, c->ax);
    frame_store16(m, c, SOURCE_OFFSET, c->ax);
    c->ax = frame_word(m, c, SPAN_OFFSET);
    frame_store16(m, c, DEST_OFFSET, c->ax);

    /* Copy at least one byte. Test the next interleaved offset unsigned. */
    uint16_t end;
    do {
        c->ax = frame_word(m, c, SOURCE_OFFSET);
        c->di = les(m, c, c->ds, BITMAP);
        c->di = add16(c, c->di, c->ax);
        set_dl(c, rd8(m, c->es, (uint16_t)(c->di + BITMAP_DATA)));
        push_ax(m, c, STAGING);
        c->di = frame_word(m, c, DEST_OFFSET);
        c->es = pop16(m, c);
        wr8(m, c->es, c->di, get_dl(c));

        frame_store16(m, c, SOURCE_OFFSET, add16(c, frame_word(m, c, SOURCE_OFFSET), 4));
        frame_store16(m, c, DEST_OFFSET, inc16(c, frame_word(m, c, DEST_OFFSET)));
        c->ax = frame_word(m, c, SOURCE_OFFSET);
        end = row_word(m, c, SOURCE_ENDS);
        cmp16(c, c->ax, end);
    } while (c->ax <= end);
    return true;
}

static bool stage_rows(machine *m, cpu *c)
{
    static const uint16_t mask_sites[] = {0x1C0F, 0x1C55, 0x1C9C, 0x1CE4};

    if (!write_ega(m, c, SEQUENCER_INDEX, MAP_MASK, 0x1BD6))
        return false;
    first_row(m, c);
    do {
        if (!row_is_dirty(m, c))
            continue;
        c->ax = screen_row_word(m, c, EGA_ROW_OFFSETS);
        c->ax = add16(c, c->ax, row_word(m, c, DEST_COLUMNS));
        c->ax = inc16(c, c->ax);
        frame_store16(m, c, SPAN_OFFSET, c->ax);
        for (unsigned plane = 0; plane < 4; ++plane) {
            if (!stage_plane(m, c, plane, mask_sites[plane]))
                return false;
        }
    } while (next_row(m, c));
    return write_ega(m, c, SEQUENCER_DATA, ALL_PLANES, 0x1D36);
}

static void push_span_pointer(machine *m, cpu *c, uint16_t segment)
{
    push_ax(m, c, segment);
    c->ax = frame_word(m, c, DEST_OFFSET);
    c->ax = add16(c, c->ax, row_word(m, c, DEST_COLUMNS));
    c->di = c->ax;
    c->es = pop16(m, c);
    push_far_pointer(m, c, c->es, c->di);
}

static bool copy_staged_rows(machine *m, cpu *c)
{
    /* Unlike the staging pass, this pass advances a fixed stride even on clean rows. */
    c->ax = rd16(m, c->ds, EGA_ROW_OFFSETS + 2 * TOP_ROW);
    c->ax = inc16(c, c->ax);
    frame_store16(m, c, DEST_OFFSET, c->ax);
    if (!write_ega(m, c, GRAPHICS_INDEX, GRAPHICS_MODE, 0x1D43) ||
        !write_ega(m, c, GRAPHICS_DATA, 1, 0x1D49))
        return false;

    first_row(m, c);
    do {
        if (row_is_dirty(m, c)) {
            push_span_pointer(m, c, STAGING);
            push_span_pointer(m, c, DISPLAY);
            if (!move_span(m, c, true, 0x1DA5))
                return false;
        }
        frame_store16(m, c, DEST_OFFSET, add16(c, frame_word(m, c, DEST_OFFSET), EGA_STRIDE));
    } while (next_row(m, c));
    return write_ega(m, c, GRAPHICS_DATA, 0, 0x1DB5);
}

static bool flush_rows(machine *m, cpu *c)
{
    uint8_t mode = rd8(m, c->ds, VIDEO_MODE);
    set_al(c, mode);
    cmp8(c, mode, 0);
    if (mode == 0)
        return flush_packed(m, c, false);
    cmp8(c, mode, 1);
    if (mode == 1)
        return stage_rows(m, c) && copy_staged_rows(m, c);
    cmp8(c, mode, 2);
    if (mode == 2)
        return flush_packed(m, c, true);
    return true;
}

static bool fill_table(machine *m, cpu *c, uint16_t table, uint16_t bytes,
                       uint8_t value, uint16_t return_ip)
{
    c->di = table;
    push_far_pointer(m, c, c->ds, c->di);
    push_ax(m, c, bytes);
    push_al(m, c, value); /* AH still holds the high byte of the length. */
    return call_0AF8_16A8(m, c, return_ip);
}

static void res_0464_1b52(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 10);
    if (!flush_rows(m, c))
        return;
    if (!fill_table(m, c, DIRTY_FLAGS, ROW_COUNT, 0, 0x1E36) ||
        !fill_table(m, c, SOURCE_STARTS, 2 * ROW_COUNT, 0xFF, 0x1E47) ||
        !fill_table(m, c, SOURCE_ENDS, 2 * ROW_COUNT, 0, 0x1E58))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_flush_dirty_display_spans_and_reset_row_tables, 0x1B52, res_0464_1b52)
