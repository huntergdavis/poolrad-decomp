/* RES_0464_1951: blit a far bitmap at row 8*X, column Y (word arguments).
 * RETF 8; no scalar result. A null pointer or unsupported video mode draws nothing.
 * CGA/Tandy use System.Move per row. EGA selects the sequencer map mask at
 * 03C4h, writes plane masks at 03C5h and re-enables all planes at the end.
 * The test uses flat RAM and callbacks, not real EGA planes, latches or timing. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 1685) /* System.Move */

enum {
    VIDEO_MODE = 0x4A1E, PLANE_MASKS = 0x25F6,
    CGA_ROW_SEGMENTS = 0x4EC0, EGA_ROW_OFFSETS = 0x5050, TANDY_ROW_SEGMENTS = 0x51E0,
    SEQUENCER_INDEX = 0x3C4, SEQUENCER_DATA = 0x3C5,
    MAP_MASK = 2, ALL_PLANES = 0x0F, DISPLAY = 0xA000,
    BITMAP_ROWS = 0, BITMAP_COLUMNS = 2, BITMAP_DATA = 0x17
};

/* BP-relative. Loop bounds are copies; a row transfer can overwrite the frame. */
enum {
    BITMAP = 6, ROW_GROUP = 10, COLUMN_ARGUMENT = 12,
    COLUMN = -2, ROW = -4, FIRST_COLUMN = -6, FIRST_ROW = -8,
    LAST_COLUMN = -10, LAST_ROW = -12, ROW_BYTES = -14, SOURCE_OFFSET = -16,
    PLANE = -17, BITMAP_OFFSET = -21, BITMAP_SEGMENT = -19,
    ROW_LIMIT = -23, COLUMN_LIMIT = -25
};

static bool write_ega(machine *m, cpu *c, uint16_t port, uint8_t value, uint16_t site)
{
    set_al(c, value);
    c->dx = port;
    return dos16_out8(m, c, port, site, (uint16_t)(site + 1));
}

static void position_bitmap(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, SOURCE_OFFSET, c->ax);

    c->ax = frame_word(m, c, ROW_GROUP);
    set_cl(c, 3);
    c->ax = shl16(c, c->ax, get_cl(c));
    frame_store16(m, c, FIRST_ROW, c->ax);

    c->ax = frame_word(m, c, FIRST_ROW);
    c->di = les(m, c, c->ss, frame_address(c, BITMAP_OFFSET));
    c->ax = add16(c, c->ax, rd16(m, c->es, c->di + BITMAP_ROWS));
    c->ax = dec16(c, c->ax);
    frame_store16(m, c, LAST_ROW, c->ax);
}

/* Only the initial comparison is signed. Once started, stop on equality. */
static bool begin_span(machine *m, cpu *c, int first, int last, int limit, int index)
{
    c->ax = frame_word(m, c, last);
    frame_store16(m, c, limit, c->ax);
    c->ax = frame_word(m, c, first);
    uint16_t end = frame_word(m, c, limit);
    cmp16(c, c->ax, end);
    if ((int16_t)c->ax > (int16_t)end)
        return false;
    frame_store16(m, c, index, c->ax);
    return true;
}

static bool advance_span(machine *m, cpu *c, int index, int limit)
{
    c->ax = frame_word(m, c, index);
    uint16_t end = frame_word(m, c, limit);
    cmp16(c, c->ax, end);
    if (c->ax == end)
        return false;
    frame_store16(m, c, index, inc16(c, frame_word(m, c, index)));
    return true;
}

static uint16_t row_word(machine *m, cpu *c, uint16_t table)
{
    c->di = shl16(c, frame_word(m, c, ROW), 1);
    return rd16(m, c->ds, (uint16_t)(table + c->di));
}

static void locate_source(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, SOURCE_OFFSET);
    c->di = les(m, c, c->ss, frame_address(c, BITMAP));
    c->di = add16(c, c->di, c->ax);
}

/* Both the width and the destination column are in units of two or four bytes. */
static uint16_t packed_bytes(cpu *c, uint16_t columns, bool tandy)
{
    uint16_t bytes = shl16(c, columns, 1);
    return tandy ? shl16(c, bytes, 1) : bytes;
}

static bool blit_packed(machine *m, cpu *c, bool tandy)
{
    uint16_t segments = tandy ? TANDY_ROW_SEGMENTS : CGA_ROW_SEGMENTS;
    uint16_t return_ip = tandy ? 0x1B3E : 0x19E1;
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, BITMAP_OFFSET), BITMAP_COLUMNS);
    c->ax = packed_bytes(c, c->ax, tandy);
    frame_store16(m, c, ROW_BYTES, c->ax);
    position_bitmap(m, c);
    c->ax = packed_bytes(c, frame_word(m, c, COLUMN_ARGUMENT), tandy);
    frame_store16(m, c, FIRST_COLUMN, c->ax);

    if (!begin_span(m, c, FIRST_ROW, LAST_ROW, ROW_LIMIT, ROW))
        return true;
    do {
        locate_source(m, c);
        c->di = add16(c, c->di, BITMAP_DATA);
        push_far_pointer(m, c, c->es, c->di);

        push_ax(m, c, row_word(m, c, segments));
        c->di = frame_word(m, c, FIRST_COLUMN);
        c->es = pop16(m, c);
        push_far_pointer(m, c, c->es, c->di);
        push_frame_word(m, c, (uint16_t)ROW_BYTES);
        if (!call_0AF8_1685(m, c, return_ip))
            return false;

        c->ax = frame_word(m, c, ROW_BYTES);
        frame_store16(m, c, SOURCE_OFFSET, add16(c, frame_word(m, c, SOURCE_OFFSET), c->ax));
    } while (advance_span(m, c, ROW, ROW_LIMIT));
    return true;
}

static void store_plane_byte(machine *m, cpu *c)
{
    locate_source(m, c);
    push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + BITMAP_DATA)));
    push_ax(m, c, DISPLAY);

    /* Add the signed column to the unsigned row offset; DI takes the low word. */
    c->ax = frame_word(m, c, COLUMN);
    cwd(c);
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = row_word(m, c, EGA_ROW_OFFSETS);
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
    c->di = c->ax;
    c->es = pop16(m, c);
    c->ax = pop16(m, c);
    wr8(m, c->es, c->di, get_al(c));
    frame_store16(m, c, SOURCE_OFFSET, inc16(c, frame_word(m, c, SOURCE_OFFSET)));
}

static bool blit_column(machine *m, cpu *c)
{
    frame_store8(m, c, PLANE, 0);
    for (;;) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, PLANE));
        c->di = c->ax;
        uint8_t mask = rd8(m, c->ds, (uint16_t)(PLANE_MASKS + c->di));
        if (!write_ega(m, c, SEQUENCER_DATA, mask, 0x1A75))
            return false;
        store_plane_byte(m, c);

        uint8_t plane = frame_byte(m, c, PLANE);
        cmp8(c, plane, 3);
        if (plane == 3)
            return true;
        frame_store8(m, c, PLANE, inc8(c, frame_byte(m, c, PLANE)));
    }
}

static bool blit_planar(machine *m, cpu *c)
{
    position_bitmap(m, c);
    c->ax = frame_word(m, c, COLUMN_ARGUMENT);
    frame_store16(m, c, FIRST_COLUMN, c->ax);
    c->ax = frame_word(m, c, FIRST_COLUMN);
    c->di = les(m, c, c->ss, frame_address(c, BITMAP_OFFSET));
    c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + BITMAP_COLUMNS)));
    c->ax = dec16(c, c->ax);
    frame_store16(m, c, LAST_COLUMN, c->ax);

    if (!write_ega(m, c, SEQUENCER_INDEX, MAP_MASK, 0x1A2E))
        return false;
    if (begin_span(m, c, FIRST_ROW, LAST_ROW, ROW_LIMIT, ROW)) {
        do {
            if (!begin_span(m, c, FIRST_COLUMN, LAST_COLUMN, COLUMN_LIMIT, COLUMN))
                continue;
            do {
                if (!blit_column(m, c))
                    return false;
            } while (advance_span(m, c, COLUMN, COLUMN_LIMIT));
        } while (advance_span(m, c, ROW, ROW_LIMIT));
    }
    return write_ega(m, c, SEQUENCER_DATA, ALL_PLANES, 0x1AC3);
}

static bool blit_bitmap(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, BITMAP);
    c->ax = or16(c, c->ax, frame_word(m, c, BITMAP + 2));
    if (c->ax == 0)
        return true;

    c->di = les(m, c, c->ss, frame_address(c, BITMAP));
    frame_store16(m, c, BITMAP_OFFSET, c->di);
    frame_store16(m, c, BITMAP_SEGMENT, c->es);
    uint8_t mode = rd8(m, c->ds, VIDEO_MODE);
    set_al(c, mode);
    cmp8(c, mode, 0);
    if (mode == 0)
        return blit_packed(m, c, false);
    cmp8(c, mode, 1);
    if (mode == 1)
        return blit_planar(m, c);
    cmp8(c, mode, 2);
    if (mode == 2)
        return blit_packed(m, c, true);
    return true;
}

static void res_0464_1951(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x1A);
    if (!blit_bitmap(m, c))
        return;
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_blit_bitmap_to_video_storage_by_layout, 0x1951, res_0464_1951)
