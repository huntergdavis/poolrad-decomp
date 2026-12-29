#include "device.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Standard IBM EGA 16-color RGB values for graphics mode 320x200x16. */
static const pr_rgb standard_ega_rgb[DEV_PALETTE_SIZE] = {
    {   0,   0,   0 }, /* 0: black */
    {   0,   0, 170 }, /* 1: blue */
    {   0, 170,   0 }, /* 2: green */
    {   0, 170, 170 }, /* 3: cyan */
    { 170,   0,   0 }, /* 4: red */
    { 170,   0, 170 }, /* 5: magenta */
    { 170,  85,   0 }, /* 6: brown */
    { 170, 170, 170 }, /* 7: light gray */
    {  85,  85,  85 }, /* 8: dark gray */
    {  85,  85, 255 }, /* 9: light blue */
    {  85, 255,  85 }, /* 10: light green */
    {  85, 255, 255 }, /* 11: light cyan */
    { 255,  85,  85 }, /* 12: light red */
    { 255,  85, 255 }, /* 13: light magenta */
    { 255, 255,  85 }, /* 14: yellow */
    { 255, 255, 255 }  /* 15: white */
};

enum {
    BIOS_SET_MODE = 0,
    BIOS_SET_CURSOR = 2,
    BIOS_SET_PAGE = 5,
    BIOS_WRITE_CHAR_ATTR = 9,
    BIOS_GET_MODE = 15,
    CELL_HEIGHT = 8,
    CELL_WIDTH = 8,
    TEXT_COLS = 40,
    TEXT_ROWS = 25,
    EGA_DEFAULT_COLOR_OFFSET = 16
};

/* Reset EGA, CGA, and Tandy video memory and restore the default 16-color palette. */
void dev_video_reset(void)
{
    memset(g_dev.ega_planes, 0, sizeof(g_dev.ega_planes));
    memset(g_dev.cga_banks, 0, sizeof(g_dev.cga_banks));
    memset(g_dev.tandy_banks, 0, sizeof(g_dev.tandy_banks));
    memset(g_dev.indexed_frame, 0, sizeof(g_dev.indexed_frame));

    for (uint8_t i = 0; i < DEV_PALETTE_SIZE; i++) {
        g_dev.ega_palette[i] = i;
        g_dev.rgb_palette[i] = standard_ega_rgb[i];
    }
    g_dev.display_page = 0;
    g_dev.draw_page = 0;
    g_dev.ega_write_mode = 0;
    g_dev.frame_dirty = true;
}

/* Convert one EGA 6-bit rgbiRGB code or 4-bit color index into RGB. */
static pr_rgb ega_value_to_rgb(uint8_t value)
{
    if (value < DEV_PALETTE_SIZE)
        return standard_ega_rgb[value];

    uint8_t r = (uint8_t)((((value >> 2) & 1u) * 2u + ((value >> 5) & 1u)) * 85u);
    uint8_t g = (uint8_t)((((value >> 1) & 1u) * 2u + ((value >> 4) & 1u)) * 85u);
    uint8_t b = (uint8_t)(((value & 1u) * 2u + ((value >> 3) & 1u)) * 85u);
    return (pr_rgb){ r, g, b };
}

/* Rebuild the 320x200 indexed framebuffer from the active display page. */
void dev_video_compose(void)
{
    uint8_t page = g_dev.display_page & 1u;

    for (uint16_t y = 0; y < DEV_SCREEN_HEIGHT; y++) {
        uint8_t *out_row = &g_dev.indexed_frame[(size_t)y * DEV_SCREEN_WIDTH];
        if (display_layout_mode == LAYOUT_FOUR_SEPARATE_BYTES) {
            uint16_t bank = (uint16_t)(y & 3u);
            uint16_t row_base = (uint16_t)((y >> 2) * 160u);
            for (uint16_t x = 0; x < 160; x++) {
                uint8_t packed = g_dev.tandy_banks[bank][row_base + x];
                out_row[x * 2] = (uint8_t)(packed >> 4);
                out_row[x * 2 + 1] = (uint8_t)(packed & 0x0Fu);
            }
        } else if (display_layout_mode == LAYOUT_TWO_BYTE_UNITS) {
            uint16_t bank = (uint16_t)(y & 1u);
            uint16_t row_base = (uint16_t)((y >> 1) * 80u);
            for (uint16_t x = 0; x < 80; x++) {
                uint8_t packed = g_dev.cga_banks[bank][row_base + x];
                out_row[x * 4 + 0] = (uint8_t)((packed >> 6) & 3u);
                out_row[x * 4 + 1] = (uint8_t)((packed >> 4) & 3u);
                out_row[x * 4 + 2] = (uint8_t)((packed >> 2) & 3u);
                out_row[x * 4 + 3] = (uint8_t)(packed & 3u);
            }
        } else {
            uint16_t row_base = (uint16_t)(y * DEV_ROW_BYTES_EGA);
            for (uint16_t col = 0; col < DEV_ROW_BYTES_EGA; col++) {
                uint8_t p0 = g_dev.ega_planes[page][0][row_base + col];
                uint8_t p1 = g_dev.ega_planes[page][1][row_base + col];
                uint8_t p2 = g_dev.ega_planes[page][2][row_base + col];
                uint8_t p3 = g_dev.ega_planes[page][3][row_base + col];
                for (uint8_t bit = 0; bit < 8; bit++) {
                    uint8_t shift = (uint8_t)(7u - bit);
                    uint8_t idx = (uint8_t)((((p0 >> shift) & 1u) << 0) |
                                            (((p1 >> shift) & 1u) << 1) |
                                            (((p2 >> shift) & 1u) << 2) |
                                            (((p3 >> shift) & 1u) << 3));
                    out_row[col * 8 + bit] = idx;
                }
            }
        }
    }

    for (uint8_t i = 0; i < DEV_PALETTE_SIZE; i++)
        g_dev.rgb_palette[i] = ega_value_to_rgb(g_dev.ega_palette[i]);
}

/* Compose and present the current 320x200 indexed frame through pr_plat. */
void dev_video_present(void)
{
    dev_video_compose();
    g_dev.frame_dirty = false;
    g_dev.presented_frames++;

    if (!g_dev.plat || !g_dev.plat->video || !g_dev.plat->video->present)
        return;

    pr_frame frame;
    memset(&frame, 0, sizeof(frame));
    frame.pixels = g_dev.indexed_frame;
    frame.width = DEV_SCREEN_WIDTH;
    frame.height = DEV_SCREEN_HEIGHT;
    frame.pitch = DEV_SCREEN_WIDTH;
    frame.format = PR_PIXELS_INDEX8;
    frame.palette_count = DEV_PALETTE_SIZE;
    frame.palette = g_dev.rgb_palette;
    frame.palette_first = 0;
    frame.palette_changed = DEV_PALETTE_SIZE;
    g_dev.plat->video->present(g_dev.plat->video->user, &frame);
}

/* Write the current 320x200 image as a binary PPM (P6) file. */
int dev_write_ppm(const char *path)
{
    if (!path || path[0] == '\0')
        return -1;

    dev_video_compose();
    FILE *fp = dev_open_output(path);
    if (!fp)
        return -1;

    fprintf(fp, "P6\n%u %u\n255\n", (unsigned)DEV_SCREEN_WIDTH, (unsigned)DEV_SCREEN_HEIGHT);
    for (size_t i = 0; i < (size_t)DEV_SCREEN_WIDTH * DEV_SCREEN_HEIGHT; i++) {
        uint8_t idx = g_dev.indexed_frame[i];
        pr_rgb c = g_dev.rgb_palette[idx & 0x0Fu];
        uint8_t rgb[3] = { c.r, c.g, c.b };
        if (fwrite(rgb, 1, 3, fp) != 3) {
            fclose(fp);
            return -1;
        }
    }
    return fclose(fp) == 0 ? 0 : -1;
}

/* Compute IEEE CRC-32 for PNG chunk headers. */
static uint32_t png_crc32(const uint8_t *data, size_t len)
{
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++)
            crc = (crc & 1u) ? ((crc >> 1) ^ 0xEDB88320u) : (crc >> 1);
    }
    return crc ^ 0xFFFFFFFFu;
}

/* Compute Adler-32 for an uncompressed zlib stream inside a PNG IDAT chunk. */
static uint32_t png_adler32(const uint8_t *data, size_t len)
{
    uint32_t s1 = 1, s2 = 0;
    for (size_t i = 0; i < len; i++) {
        s1 = (s1 + data[i]) % 65521u;
        s2 = (s2 + s1) % 65521u;
    }
    return (s2 << 16) | s1;
}

/* Write a big-endian 32-bit unsigned integer to a file. */
static bool write_be32(FILE *fp, uint32_t v)
{
    uint8_t b[4] = {
        (uint8_t)(v >> 24), (uint8_t)(v >> 16),
        (uint8_t)(v >> 8), (uint8_t)v
    };
    return fwrite(b, 1, 4, fp) == 4;
}

/* Write one PNG chunk with type tag, payload, and CRC-32. */
static bool write_png_chunk(FILE *fp, const char type[4], const uint8_t *data, size_t len)
{
    uint8_t *buf = malloc(4 + len);
    if (!buf)
        return false;
    memcpy(buf, type, 4);
    if (len > 0)
        memcpy(buf + 4, data, len);
    uint32_t crc = png_crc32(buf, 4 + len);
    bool ok = write_be32(fp, (uint32_t)len) &&
              fwrite(buf, 1, 4 + len, fp) == 4 + len &&
              write_be32(fp, crc);
    free(buf);
    return ok;
}

/* Write the current 320x200 image as an uncompressed RGB PNG file (zero external deps). */
int dev_write_png(const char *path)
{
    static const uint8_t sig[8] = { 137, 80, 78, 71, 13, 10, 26, 10 };
    if (!path || path[0] == '\0')
        return -1;

    dev_video_compose();
    const size_t row_bytes = 1u + (size_t)DEV_SCREEN_WIDTH * 3u;
    const size_t raw_size = row_bytes * DEV_SCREEN_HEIGHT;
    uint8_t *raw = malloc(raw_size);
    if (!raw)
        return -1;

    for (size_t y = 0; y < DEV_SCREEN_HEIGHT; y++) {
        uint8_t *dst = raw + y * row_bytes;
        dst[0] = 0; /* filter: None */
        for (size_t x = 0; x < DEV_SCREEN_WIDTH; x++) {
            pr_rgb c = g_dev.rgb_palette[g_dev.indexed_frame[y * DEV_SCREEN_WIDTH + x] & 0x0Fu];
            dst[1 + x * 3 + 0] = c.r;
            dst[1 + x * 3 + 1] = c.g;
            dst[1 + x * 3 + 2] = c.b;
        }
    }

    size_t pos = 0;
    size_t max_blocks = (raw_size + 65534u) / 65535u;
    size_t zlib_size = 2u + raw_size + max_blocks * 5u + 4u;
    uint8_t *zbuf = malloc(zlib_size);
    if (!zbuf) {
        free(raw);
        return -1;
    }

    size_t zpos = 0;
    zbuf[zpos++] = 0x78; /* deflate, 32K window */
    zbuf[zpos++] = 0x01; /* no compression, FCHECK ok */
    while (pos < raw_size) {
        size_t chunk = raw_size - pos;
        if (chunk > 65535u)
            chunk = 65535u;
        bool last = (pos + chunk == raw_size);
        zbuf[zpos++] = last ? 0x01 : 0x00;
        zbuf[zpos++] = (uint8_t)(chunk & 0xFFu);
        zbuf[zpos++] = (uint8_t)(chunk >> 8);
        uint16_t nlen = (uint16_t)(~chunk);
        zbuf[zpos++] = (uint8_t)(nlen & 0xFFu);
        zbuf[zpos++] = (uint8_t)(nlen >> 8);
        memcpy(zbuf + zpos, raw + pos, chunk);
        zpos += chunk;
        pos += chunk;
    }
    uint32_t adler = png_adler32(raw, raw_size);
    zbuf[zpos++] = (uint8_t)(adler >> 24);
    zbuf[zpos++] = (uint8_t)(adler >> 16);
    zbuf[zpos++] = (uint8_t)(adler >> 8);
    zbuf[zpos++] = (uint8_t)adler;
    free(raw);

    FILE *fp = dev_open_output(path);
    if (!fp) {
        free(zbuf);
        return -1;
    }

    uint8_t ihdr[13] = {
        0, 0, (uint8_t)(DEV_SCREEN_WIDTH >> 8), (uint8_t)DEV_SCREEN_WIDTH,
        0, 0, (uint8_t)(DEV_SCREEN_HEIGHT >> 8), (uint8_t)DEV_SCREEN_HEIGHT,
        8, 2, 0, 0, 0 /* 8-bit RGB */
    };
    bool ok = fwrite(sig, 1, sizeof(sig), fp) == sizeof(sig) &&
              write_png_chunk(fp, "IHDR", ihdr, sizeof(ihdr)) &&
              write_png_chunk(fp, "IDAT", zbuf, zpos) &&
              write_png_chunk(fp, "IEND", NULL, 0);
    free(zbuf);
    if (fclose(fp) != 0)
        ok = false;
    return ok ? 0 : -1;
}

/* Save a milestone picture into milestone_dir when configured. */
void dev_on_milestone(const char *name)
{
    dev_video_present();
    fprintf(stderr, "milestone: %s (frames=%u ticks=%u)\n",
            name, (unsigned)g_dev.presented_frames, (unsigned)g_dev.virtual_ticks);
    if (!g_dev.opts.milestone_dir[0])
        return;

    char path[DEV_PATH_MAX + 64];
    snprintf(path, sizeof(path), "%s/%s.ppm", g_dev.opts.milestone_dir, name);
    dev_write_ppm(path);
    snprintf(path, sizeof(path), "%s/%s.png", g_dev.opts.milestone_dir, name);
    dev_write_png(path);
}

/* --- BIOS video call handler (platform/outside.h) --- */

/* Handle BIOS video calls (set mode, cursor, active page, glyph write, get mode). */
void bios_video_call(struct video_regs *regs)
{
    if (!regs)
        return;

    switch (regs->ah) {
    case BIOS_SET_MODE:
        if (regs->al == DEV_MODE_CGA)
            display_layout_mode = LAYOUT_TWO_BYTE_UNITS;
        else if (regs->al == DEV_MODE_TANDY)
            display_layout_mode = LAYOUT_FOUR_SEPARATE_BYTES;
        else if (regs->al == DEV_MODE_EGA)
            display_layout_mode = LAYOUT_FOUR_BYTE_GROUPS;
        dev_video_reset();
        dev_video_present();
        break;
    case BIOS_SET_CURSOR:
        text_cursor_x = regs->dl;
        text_cursor_y = regs->dh;
        break;
    case BIOS_SET_PAGE:
        g_dev.display_page = regs->al & 1u;
        active_ega_page = g_dev.display_page;
        g_dev.frame_dirty = true;
        dev_video_present();
        break;
    case BIOS_WRITE_CHAR_ATTR:
        if (font_bitmap_loaded()) {
            uint8_t count = regs->cx > 255 ? 255u : (uint8_t)regs->cx;
            render_repeated_glyph(text_cursor_x, text_cursor_y, regs->bl & 0x0Fu, count, regs->al, 0);
        }
        g_dev.frame_dirty = true;
        break;
    case BIOS_GET_MODE:
        regs->al = current_video_mode ? current_video_mode : DEV_MODE_EGA;
        break;
    default:
        break;
    }
}

/* --- Low-level video backend callbacks (display/outside.h) --- */

/* Apply a palette register update from the display layer. */
void video_apply_palette_command(const struct palette_command *cmd, uint8_t count)
{
    (void)count;
    if (!cmd)
        return;

    uint8_t idx = cmd->index;
    /* display/video.c shifts indices >= 8 by +8; fold 16..23 back into 8..15. */
    if (idx >= EGA_DEFAULT_COLOR_OFFSET && idx < EGA_DEFAULT_COLOR_OFFSET + 8)
        idx = (uint8_t)(idx - 8);

    if (idx < DEV_PALETTE_SIZE) {
        g_dev.ega_palette[idx] = cmd->value;
        g_dev.frame_dirty = true;
    }
}

/* Begin a sequence of planar EGA writes. */
void video_begin_planar_write(void)
{
}

/* End a sequence of planar EGA writes and mark the frame dirty. */
void video_end_planar_write(void)
{
    g_dev.frame_dirty = true;
}

/* Clear a packed byte span in CGA or Tandy video memory. */
void video_clear_packed_span(uint8_t bank, uint16_t row, uint16_t left_byte, uint8_t span_bytes)
{
    if (display_layout_mode == LAYOUT_TWO_BYTE_UNITS) {
        if (bank < 2 && row < 100 && span_bytes > 0 && left_byte < 80u &&
            span_bytes <= 80u - left_byte) {
            size_t base = (size_t)row * 80u + left_byte;
            if (base + span_bytes <= DEV_PLANE_BYTES)
                memset(&g_dev.cga_banks[bank][base], 0, span_bytes);
        }
    } else if (display_layout_mode == LAYOUT_FOUR_SEPARATE_BYTES) {
        if (bank < 4 && row < 50 && span_bytes > 0 && left_byte < 160u &&
            span_bytes <= 160u - left_byte) {
            size_t base = (size_t)row * 160u + left_byte;
            if (base + span_bytes <= DEV_PLANE_BYTES)
                memset(&g_dev.tandy_banks[bank][base], 0, span_bytes);
        }
    }
    g_dev.frame_dirty = true;
}

/* Fill a span across all four EGA planes on the active draw page with color. */
void video_fill_ega_span(uint16_t offset, uint16_t length, uint8_t color)
{
    uint8_t page = g_dev.draw_page & 1u;
    if (offset >= DEV_PLANE_BYTES)
        return;
    if (offset + length > DEV_PLANE_BYTES)
        length = (uint16_t)(DEV_PLANE_BYTES - offset);

    for (uint8_t plane = 0; plane < DEV_PLANE_COUNT; plane++) {
        uint8_t fill = (color & (1u << plane)) ? 0xFFu : 0x00u;
        memset(&g_dev.ega_planes[page][plane][offset], fill, length);
    }
    g_dev.frame_dirty = true;
}

/* Copy marked dirty planar spans from an offscreen bitmap to the active draw page. */
void video_flush_planar_dirty_rows(const struct bitmap *bmp, uint8_t row_count, uint8_t top_row,
                                   const uint8_t *flags, const int16_t *left,
                                   const int16_t *start, const int16_t *end)
{
    if (!bmp || !bmp->pixels || !flags || !left || !start || !end)
        return;

    uint8_t page = g_dev.draw_page & 1u;
    for (uint8_t r = 0; r < row_count; r++) {
        if (!flags[r])
            continue;
        uint16_t y = (uint16_t)(top_row + r);
        if (y >= DEV_SCREEN_HEIGHT)
            continue;
        int16_t s = start[r];
        int16_t e = end[r];
        if (s < 0 || e < s)
            continue;
        uint16_t count = (uint16_t)(e - s + 1);
        uint16_t groups = (uint16_t)(count / DEV_PLANE_COUNT);
        int16_t col = left[r];
        uint16_t src_off = (uint16_t)s;

        for (uint16_t g = 0; g < groups; g++) {
            int16_t dst_col = (int16_t)(col + 1 + g);
            if (dst_col >= 0 && dst_col < DEV_ROW_BYTES_EGA) {
                uint16_t dst_off = (uint16_t)(y * DEV_ROW_BYTES_EGA + dst_col);
                for (uint8_t p = 0; p < DEV_PLANE_COUNT; p++)
                    g_dev.ega_planes[page][p][dst_off] = bmp->pixels[src_off + p];
            }
            src_off = (uint16_t)(src_off + DEV_PLANE_COUNT);
        }
    }
    g_dev.frame_dirty = true;
}

/* Reset EGA write controller state to defaults. */
void video_reset_ega_defaults(void)
{
    g_dev.ega_write_mode = 0;
}

/* Select which EGA page receives subsequent drawing operations. */
void video_select_draw_page(uint8_t page)
{
    g_dev.draw_page = page & 1u;
}

/* Set the active EGA graphics write mode. */
void video_set_ega_write_mode(uint8_t mode)
{
    g_dev.ega_write_mode = mode;
}

/* Write one 16-bit CGA glyph word to the specified bank, row, and column byte. */
void video_write_cga_glyph_word(uint8_t bank, uint16_t row, uint16_t col, uint16_t word)
{
    if (bank >= 2)
        return;
    size_t off = (size_t)row * 80u + col;
    if (off + 1u < DEV_PLANE_BYTES) {
        g_dev.cga_banks[bank][off] = (uint8_t)(word & 0xFFu);
        g_dev.cga_banks[bank][off + 1u] = (uint8_t)(word >> 8);
    }
    g_dev.frame_dirty = true;
}

/* Write one byte of an EGA glyph scanline into the planes selected by plane_mask on both pages. */
void video_write_ega_glyph_plane(uint8_t plane_mask, uint16_t page_offset, uint8_t value)
{
    if (page_offset >= DEV_PLANE_BYTES)
        return;
    for (uint8_t page = 0; page < DEV_PAGE_COUNT; page++) {
        for (uint8_t plane = 0; plane < DEV_PLANE_COUNT; plane++) {
            if ((plane_mask & (1u << plane)) != 0)
                g_dev.ega_planes[page][plane][page_offset] = value;
        }
    }
    g_dev.frame_dirty = true;
}

/* Write a packed row span to CGA or Tandy video memory. */
void video_write_packed_row(enum display_layout layout, uint16_t row, uint16_t col_byte,
                            const uint8_t *src, uint16_t length)
{
    if (!src || row >= DEV_SCREEN_HEIGHT)
        return;

    if (layout == LAYOUT_TWO_BYTE_UNITS) {
        uint8_t bank = (uint8_t)(row & 1u);
        size_t off = (size_t)(row >> 1) * 80u + col_byte;
        if (off + length <= DEV_PLANE_BYTES)
            memcpy(&g_dev.cga_banks[bank][off], src, length);
    } else if (layout == LAYOUT_FOUR_SEPARATE_BYTES) {
        uint8_t bank = (uint8_t)(row & 3u);
        size_t off = (size_t)(row >> 2) * 160u + col_byte;
        if (off + length <= DEV_PLANE_BYTES)
            memcpy(&g_dev.tandy_banks[bank][off], src, length);
    }
    g_dev.frame_dirty = true;
}

/* Write one planar byte into the active draw page at (plane, row, col). */
void video_write_planar_byte(uint8_t plane, uint16_t row, int16_t col, uint8_t value)
{
    if (plane >= DEV_PLANE_COUNT || row >= DEV_SCREEN_HEIGHT || col < 0 || col >= DEV_ROW_BYTES_EGA)
        return;
    g_dev.ega_planes[g_dev.draw_page & 1u][plane][row * DEV_ROW_BYTES_EGA + col] = value;
    g_dev.frame_dirty = true;
}

/* Write one byte of a Tandy glyph scanline into the specified bank, row, and column. */
void video_write_tandy_glyph_byte(uint8_t bank, uint16_t row, uint16_t col, uint8_t byte)
{
    if (bank >= 4)
        return;
    size_t off = (size_t)row * 160u + col;
    if (off < DEV_PLANE_BYTES)
        g_dev.tandy_banks[bank][off] = byte;
    g_dev.frame_dirty = true;
}

/* Clear one CGA or Tandy video plane/bank (platform/outside.h). */
void clear_video_plane(uint16_t plane_index, uint16_t byte_count, uint8_t fill_value)
{
    if (byte_count > DEV_PLANE_BYTES)
        byte_count = DEV_PLANE_BYTES;
    if (screen_clear_mode == 0 && plane_index < 2)
        memset(g_dev.cga_banks[plane_index], fill_value, byte_count);
    else if (screen_clear_mode == 2 && plane_index < 4)
        memset(g_dev.tandy_banks[plane_index], fill_value, byte_count);
    else if (plane_index < DEV_PLANE_COUNT)
        memset(g_dev.ega_planes[g_dev.draw_page & 1u][plane_index], fill_value, byte_count);
    g_dev.frame_dirty = true;
}
