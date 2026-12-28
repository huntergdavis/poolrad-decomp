/* RES_0709_01DF: render repeated glyphs; stack words after the far return
 * supply transform, character, count, color, y and x (low bytes only).
 * Modes 0/2 write packed pixels; mode 1 selects the EGA map mask at 3C4
 * and writes masks at 3C5 for both pages. Advances the x argument per copy,
 * returns far dropping 12 bytes. Flat RAM and callbacks, no device latches
 * or timing. See RES_0709_GLYPH_01DF_CPU.md. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 182A)   /* SYSTEM.UpCase */

enum {
    TRANSFORM = 6, CHARACTER = 8, REPEATS = 10, COLOR = 12, Y = 14, X = 16,
    COPY = -1, GLYPH = -2, LAST_COPY = -17,
    PLANE_MASKS = 0x25C9, COLOR_WORDS = 0x25CD, REMAP = 0x25D5, PIXEL_MASKS = 0x25E5,
    FIRST_PAGE = 0x4A16, SECOND_PAGE = 0x4A18, VIDEO_MODE = 0x4A1E, FONT = 0x5E20
};

/* The three renderers reuse the same frame slots for different counters. */
enum { PAIR_ROW = -4, WORD_FONT_ROW = -6, PIXELS = -10, PIXEL = -12, ROW_PAIR = -15 };
enum { PAGE_OFFSET = -4, PLANE = -12, SCAN_LINE = -15 };
enum { BYTE_FONT_ROW = -4, BANK_ROW = -6, LEFT_BYTE = -8, PACKED_BYTE = -11,
       BYTE_COLUMN = -12, BANK = -14, GROUP = -15 };
enum { FONT_BIT = -13 };

static void increment_byte(machine *m, cpu *c, int slot)
{
    frame_store8(m, c, slot, inc8(c, frame_byte(m, c, slot)));
}

static void increment_word(machine *m, cpu *c, int slot)
{
    frame_store16(m, c, slot, inc16(c, frame_word(m, c, slot)));
}

/* The last iteration does not increment. A continuing iteration reads
 * its counter again for the in-memory increment. */
static bool advance_index(machine *m, cpu *c, int slot, uint8_t last)
{
    uint8_t index = frame_byte(m, c, slot);
    cmp8(c, index, last);
    if (index == last)
        return false;
    increment_byte(m, c, slot);
    return true;
}

static bool can_draw(machine *m, cpu *c)
{
    uint8_t x = frame_byte(m, c, X);
    cmp8(c, x, 39);
    if (x > 39)
        return false;
    uint8_t y = frame_byte(m, c, Y);
    cmp8(c, y, 24);
    if (y > 24)
        return false;
    c->ax = rd16(m, c->ds, FONT);
    c->ax = or16(c, c->ax, rd16(m, c->ds, FONT + 2));
    return c->ax != 0;
}

static bool select_glyph(machine *m, cpu *c)
{
    uint8_t transform = frame_byte(m, c, TRANSFORM);
    cmp8(c, transform, 0);
    if (transform != 0) {
        push_al(m, c, frame_byte(m, c, CHARACTER));
        if (!call_0AF8_182A(m, c, 0x020C))
            return false;
        /* Use AL of UpCase's result modulo 64; DX keeps the quotient. */
        clear_ah(c);
        cwd(c);
        c->cx = 64;
        idiv16(c, c->cx);
        uint16_t quotient = c->ax;
        c->ax = c->dx;
        c->dx = quotient;
    } else {
        set_al(c, frame_byte(m, c, CHARACTER));
    }
    frame_store8(m, c, GLYPH, get_al(c));
    return true;
}

/* Look up font + glyph * 8 + DX anew for every source byte. */
static uint8_t read_font_row(machine *m, cpu *c)
{
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, GLYPH));
    set_cl(c, 3);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->di = les(m, c, c->ds, FONT);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->dx);
    return rd8(m, c->es, c->di);
}

static bool font_bit_set(machine *m, cpu *c, int row_slot)
{
    c->dx = frame_word(m, c, row_slot);
    set_al(c, read_font_row(m, c));
    set_al(c, and8(c, get_al(c), frame_byte(m, c, FONT_BIT)));
    return test_al(m, c) != 0;
}

static void shift_font_bit(machine *m, cpu *c)
{
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, FONT_BIT));
    c->ax = shr16(c, c->ax, 1);
    frame_store8(m, c, FONT_BIT, get_al(c));
}

static uint16_t lookup_word(machine *m, cpu *c, int slot, uint16_t table)
{
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, slot));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    return rd16(m, c->ds, (uint16_t)(table + c->di));
}

/* ES:DI = bank : row * stride + CX, with a 16-bit offset. */
static void packed_address(machine *m, cpu *c, int row_slot, uint16_t stride, uint16_t bank)
{
    c->cx = c->ax;
    c->ax = stride;
    mul16(c, frame_word(m, c, row_slot));
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    c->si = bank;
    c->es = c->si;
}

static void draw_word_row(machine *m, cpu *c, uint16_t bank)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, PIXELS, c->ax);
    frame_store8(m, c, FONT_BIT, 0x80);
    frame_store8(m, c, PIXEL, 0);
    do {
        if (font_bit_set(m, c, WORD_FONT_ROW)) {
            c->dx = lookup_word(m, c, COLOR, COLOR_WORDS);
            c->ax = lookup_word(m, c, PIXEL, PIXEL_MASKS);
            c->ax = and16(c, c->ax, c->dx);
            c->ax = or16(c, c->ax, frame_word(m, c, PIXELS));
            frame_store16(m, c, PIXELS, c->ax);
        }
        shift_font_bit(m, c);
    } while (advance_index(m, c, PIXEL, 7));

    /* Swap the packed word's bytes so the high byte is stored first. */
    c->ax = frame_word(m, c, PIXELS);
    c->ax = (uint16_t)((c->ax >> 8) | (c->ax << 8));
    c->bx = c->ax;
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, X));
    c->ax = shl16(c, c->ax, 1);
    packed_address(m, c, PAIR_ROW, 80, bank);
    wr16(m, c->es, c->di, c->bx);
    increment_word(m, c, WORD_FONT_ROW);
}

static void draw_packed_words(machine *m, cpu *c)
{
    /* Remap in the caller's argument: the next copy sees this new color. */
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, COLOR));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(REMAP + c->di)));
    frame_store8(m, c, COLOR, get_al(c));
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, Y));
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    frame_store16(m, c, PAIR_ROW, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, WORD_FONT_ROW, c->ax);
    frame_store8(m, c, ROW_PAIR, 0);
    do {
        draw_word_row(m, c, 0xB800);
        draw_word_row(m, c, 0xBA00);
        increment_word(m, c, PAIR_ROW);
    } while (advance_index(m, c, ROW_PAIR, 3));
}

static void load_plane_mask(machine *m, cpu *c)
{
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, PLANE));
    c->dx = c->ax;
    c->ax = sub16(c, 3, c->dx);
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(PLANE_MASKS + c->di)));
}

static void write_page(machine *m, cpu *c, uint16_t page, bool colored)
{
    if (colored) {
        dos16_zero_extend_byte_ax(c, frame_byte(m, c, SCAN_LINE));
        c->dx = c->ax;
        set_dl(c, read_font_row(m, c));
    }
    push_ax(m, c, rd16(m, c->ds, page));
    c->di = frame_word(m, c, PAGE_OFFSET);
    c->es = pop16(m, c);
    wr8(m, c->es, c->di, colored ? get_dl(c) : 0);
}

static bool draw_planes(machine *m, cpu *c)
{
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, X));
    c->bx = c->ax;
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, Y));
    set_cl(c, 3);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->dx = 40;
    mul16(c, c->dx);
    c->ax = add16(c, c->ax, c->bx);
    frame_store16(m, c, PAGE_OFFSET, c->ax);

    set_al(c, 2);
    c->dx = 0x03C4;
    if (!dos16_out8(m, c, c->dx, 0x03AD, 0x03AE))
        return false;
    frame_store8(m, c, SCAN_LINE, 0);
    do {
        frame_store8(m, c, PLANE, 0);
        do {
            load_plane_mask(m, c);
            c->dx = 0x03C5;
            if (!dos16_out8(m, c, c->dx, 0x03D5, 0x03D6))
                return false;

            /* Reload the mask after OUT; reload the font for each colored page. */
            load_plane_mask(m, c);
            set_al(c, and8(c, get_al(c), frame_byte(m, c, COLOR)));
            bool colored = test_al(m, c) != 0;
            write_page(m, c, FIRST_PAGE, colored);
            write_page(m, c, SECOND_PAGE, colored);
        } while (advance_index(m, c, PLANE, 3));
        frame_store16(m, c, PAGE_OFFSET, add16(c, frame_word(m, c, PAGE_OFFSET), 40));
    } while (advance_index(m, c, SCAN_LINE, 7));

    set_al(c, 0x0F);
    c->dx = 0x03C5;
    return dos16_out8(m, c, c->dx, 0x0470, 0x0471);
}

static void pack_pixel_pair(machine *m, cpu *c)
{
    if (font_bit_set(m, c, BYTE_FONT_ROW)) {
        dos16_zero_extend_byte_ax(c, frame_byte(m, c, COLOR));
        c->cx = 4;
        c->ax = shl16(c, c->ax, get_cl(c));
        frame_store8(m, c, PACKED_BYTE, get_al(c));
    } else {
        frame_store8(m, c, PACKED_BYTE, 0);
    }
    shift_font_bit(m, c);
    if (font_bit_set(m, c, BYTE_FONT_ROW)) {
        /* The second color is ORed in whole, not masked to four bits. */
        set_al(c, frame_byte(m, c, PACKED_BYTE));
        set_al(c, or8(c, get_al(c), frame_byte(m, c, COLOR)));
        frame_store8(m, c, PACKED_BYTE, get_al(c));
    }
    shift_font_bit(m, c);
}

static void write_pixel_pair(machine *m, cpu *c)
{
    /* An overlapping store can change BANK. Values above 3 skip the store. */
    set_al(c, frame_byte(m, c, BANK));
    uint8_t bank = get_al(c);
    for (uint8_t i = 0; i < 4; ++i) {
        cmp8(c, bank, i);
        if (bank == i) {
            set_bl(c, frame_byte(m, c, PACKED_BYTE));
            dos16_zero_extend_byte_ax(c, frame_byte(m, c, BYTE_COLUMN));
            c->ax = add16(c, c->ax, frame_word(m, c, LEFT_BYTE));
            packed_address(m, c, BANK_ROW, 160, (uint16_t)(0xB800 + i * 0x200));
            wr8(m, c->es, c->di, get_bl(c));
            return;
        }
    }
}

static void draw_packed_pairs(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, BYTE_FONT_ROW, c->ax);
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, Y));
    c->ax = shl16(c, c->ax, 1);
    frame_store16(m, c, BANK_ROW, c->ax);
    dos16_zero_extend_byte_ax(c, frame_byte(m, c, X));
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    frame_store16(m, c, LEFT_BYTE, c->ax);

    frame_store8(m, c, GROUP, 0);
    do {
        frame_store8(m, c, BANK, 0);
        do {
            frame_store8(m, c, FONT_BIT, 0x80);
            frame_store8(m, c, BYTE_COLUMN, 0);
            do {
                pack_pixel_pair(m, c);
                write_pixel_pair(m, c);
            } while (advance_index(m, c, BYTE_COLUMN, 3));
            increment_word(m, c, BYTE_FONT_ROW);
        } while (advance_index(m, c, BANK, 3));
        increment_word(m, c, BANK_ROW);
    } while (advance_index(m, c, GROUP, 1));
}

static bool draw_copy(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, VIDEO_MODE));
    cmp8(c, get_al(c), 0);
    if (get_al(c) == 0) {
        draw_packed_words(m, c);
        return true;
    }
    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1)
        return draw_planes(m, c);
    cmp8(c, get_al(c), 2);
    if (get_al(c) == 2)
        draw_packed_pairs(m, c);
    return true;
}

static void render_glyph(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 18);
    if (!can_draw(m, c)) {
        LEAVE_FRAME(m, c, 12);
        return;
    }
    if (!select_glyph(m, c))
        return;

    /* Check coordinates only once. Each copy advances the byte x even
     * in an unrecognized mode and compares against the live saved count. */
    set_al(c, frame_byte(m, c, REPEATS));
    frame_store8(m, c, LAST_COPY, get_al(c));
    set_al(c, 1);
    uint8_t last = frame_byte(m, c, LAST_COPY);
    cmp8(c, get_al(c), last);
    if (get_al(c) <= last) {
        frame_store8(m, c, COPY, get_al(c));
        for (;;) {
            if (!draw_copy(m, c))
                return;
            increment_byte(m, c, X);
            set_al(c, frame_byte(m, c, COPY));
            last = frame_byte(m, c, LAST_COPY);
            cmp8(c, get_al(c), last);
            if (get_al(c) == last)
                break;
            increment_byte(m, c, COPY);
        }
    }
    LEAVE_FRAME(m, c, 12);
}

DOS16_HANDLER(pr_render_repeated_glyph_by_video_mode, 0x01DF, render_glyph)
