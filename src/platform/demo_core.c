/* A tiny demo core that implements the pr_core_* half of include/poolrad/platform.h.
 *
 * It is not the game. It exists to prove the interface before any real backend or core:
 *   - draws a palette picture: the 16 EGA colours as bars (entries 0..15) above a block of
 *     240 extra colours (entries 16..255), so frames with more than 16 colours are exercised;
 *   - a blinking cursor box over the bars moves with the arrow keys;
 *   - 's' saves the cursor in the save area (DEMO.SAV), which the next run loads;
 *   - Ctrl+S toggles a 440 Hz speaker tone; Enter asks for the "title" music cue;
 *   - 'q' or Escape ends the run (PR_CORE_EXIT); a quit event ends it with PR_CORE_QUIT.
 * Both entry points work: pr_core_run blocks through plat->wait, pr_core_step returns.
 *
 * Like a real core it includes only platform.h (no libc, no platform header), allocates
 * nothing, uses no threads and no floating point. It defines the pr_core_* symbols, so it
 * is built as its own library and never linked together with the real core. */
#include "poolrad/platform.h"

#define DEMO_CELL_W 20u /* cursor grid: 16 x 4 cells over the bars */
#define DEMO_CELL_H 25u
#define DEMO_BLINK_MS 500u
#define DEMO_MAX_DIRTY 8u

struct pr_core {
    const pr_plat *plat;
    uint8_t format;
    uint8_t scale;
    uint16_t width, height;
    uint32_t pitch;
    uint8_t *pixels;
    pr_rgb palette[PR_PALETTE_MAX];
    uint16_t palette_first, palette_changed;
    pr_rect dirty[DEMO_MAX_DIRTY];
    uint16_t dirty_count;
    uint8_t full_redraw;
    uint8_t cursor_x, cursor_y;
    uint8_t cursor_on;
    uint8_t tone_on;
    uint8_t started;
    uint8_t finished;
    pr_core_status result;
    uint32_t next_blink;
};

static size_t align_up(size_t v, size_t a) { return (v + a - 1u) / a * a; }

static int config_ok(const pr_core_config *config)
{
    return config && config->scale >= 1u && config->scale <= 4u &&
           (config->pixel_format == PR_PIXELS_INDEX8 || config->pixel_format == PR_PIXELS_XRGB8888);
}

size_t pr_core_memory_align(void) { return 8u; }

size_t pr_core_memory_size(const pr_core_config *config)
{
    size_t bpp, w, h;
    if (!config_ok(config))
        return 0u;
    bpp = config->pixel_format == PR_PIXELS_XRGB8888 ? 4u : 1u;
    w = PR_FRAME_ORIGINAL_WIDTH * config->scale;
    h = PR_FRAME_ORIGINAL_HEIGHT * config->scale;
    return align_up(sizeof(struct pr_core), 8u) + w * h * bpp;
}

/* ------------------------------------------------------------------ drawing */

static void build_palette(pr_core *c)
{
    /* the standard EGA 16-colour palette, then a 16 x 15 colour ramp */
    static const uint8_t ega[16][3] = {
        {0, 0, 0},       {0, 0, 170},    {0, 170, 0},    {0, 170, 170},
        {170, 0, 0},     {170, 0, 170},  {170, 85, 0},   {170, 170, 170},
        {85, 85, 85},    {85, 85, 255},  {85, 255, 85},  {85, 255, 255},
        {255, 85, 85},   {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};
    unsigned i;
    for (i = 0; i < 16u; i++) {
        c->palette[i].r = ega[i][0];
        c->palette[i].g = ega[i][1];
        c->palette[i].b = ega[i][2];
    }
    for (i = 16u; i < PR_PALETTE_MAX; i++) {
        unsigned col = (i - 16u) % 16u, row = (i - 16u) / 16u;
        c->palette[i].r = (uint8_t)(col * 17u);
        c->palette[i].g = (uint8_t)(row * 18u);
        c->palette[i].b = (uint8_t)(255u - col * 17u);
    }
    c->palette_first = 0;
    c->palette_changed = PR_PALETTE_MAX;
}

/* Fills a rectangle given in original 320x200 coordinates with palette entry `index`. */
static void fill(pr_core *c, unsigned x0, unsigned y0, unsigned w, unsigned h, uint8_t index)
{
    unsigned s = c->scale, x, y;
    const pr_rgb *rgb = &c->palette[index];
    uint32_t value = (uint32_t)rgb->r << 16 | (uint32_t)rgb->g << 8 | rgb->b;
    for (y = y0 * s; y < (y0 + h) * s; y++) {
        uint8_t *row = c->pixels + (size_t)y * c->pitch;
        if (c->format == PR_PIXELS_INDEX8) {
            for (x = x0 * s; x < (x0 + w) * s; x++)
                row[x] = index;
        } else {
            /* rows start 4-byte aligned: the block is 8-aligned and the pitch is 4 * width */
            uint32_t *row32 = (uint32_t *)(void *)row;
            for (x = x0 * s; x < (x0 + w) * s; x++)
                row32[x] = value;
        }
    }
}

static void mark_dirty(pr_core *c, unsigned x, unsigned y, unsigned w, unsigned h)
{
    unsigned s = c->scale;
    if (c->dirty_count >= DEMO_MAX_DIRTY) {
        c->full_redraw = 1;
        return;
    }
    c->dirty[c->dirty_count].x = (uint16_t)(x * s);
    c->dirty[c->dirty_count].y = (uint16_t)(y * s);
    c->dirty[c->dirty_count].w = (uint16_t)(w * s);
    c->dirty[c->dirty_count].h = (uint16_t)(h * s);
    c->dirty_count++;
}

static void draw_cell(pr_core *c, unsigned cx, unsigned cy)
{
    unsigned x = cx * DEMO_CELL_W, y = cy * DEMO_CELL_H;
    fill(c, x, y, DEMO_CELL_W, DEMO_CELL_H, (uint8_t)cx); /* the bar's own colour */
    if (cx == c->cursor_x && cy == c->cursor_y && c->cursor_on) {
        uint8_t ink = cx == 15u ? 0u : 15u; /* white box, black on the white bar */
        fill(c, x, y, DEMO_CELL_W, 2u, ink);
        fill(c, x, y + DEMO_CELL_H - 2u, DEMO_CELL_W, 2u, ink);
        fill(c, x, y, 2u, DEMO_CELL_H, ink);
        fill(c, x + DEMO_CELL_W - 2u, y, 2u, DEMO_CELL_H, ink);
    }
    mark_dirty(c, x, y, DEMO_CELL_W, DEMO_CELL_H);
}

static void draw_all(pr_core *c)
{
    unsigned cx, cy, i;
    for (cy = 0; cy < 4u; cy++)
        for (cx = 0; cx < 16u; cx++)
            draw_cell(c, cx, cy);
    for (i = 16u; i < PR_PALETTE_MAX; i++) {
        unsigned col = (i - 16u) % 16u, row = (i - 16u) / 16u;
        fill(c, col * 20u, 100u + row * 6u, 20u, 6u, (uint8_t)i);
    }
    fill(c, 0u, 190u, 320u, 10u, 8u);
    c->full_redraw = 1;
}

static void present(pr_core *c)
{
    pr_frame f;
    if (!c->full_redraw && c->dirty_count == 0u && c->palette_changed == 0u)
        return;
    f.pixels = c->pixels;
    f.width = c->width;
    f.height = c->height;
    f.pitch = c->pitch;
    f.format = c->format;
    f.reserved0 = 0;
    f.palette_count = c->format == PR_PIXELS_INDEX8 ? PR_PALETTE_MAX : 0u;
    f.palette = c->format == PR_PIXELS_INDEX8 ? c->palette : 0;
    f.palette_first = c->format == PR_PIXELS_INDEX8 ? c->palette_first : 0u;
    f.palette_changed = c->format == PR_PIXELS_INDEX8 ? c->palette_changed : 0u;
    f.dirty = c->dirty;
    f.dirty_count = c->full_redraw ? 0u : c->dirty_count;
    f.reserved1 = 0;
    c->plat->present(c->plat->user, &f);
    c->dirty_count = 0;
    c->full_redraw = 0;
    c->palette_changed = 0;
}

/* ------------------------------------------------------------------ saves, sound */

static void load_cursor(pr_core *c)
{
    const pr_plat *p = c->plat;
    uint8_t b[2];
    pr_file f;
    if (!p->file_open)
        return;
    f = p->file_open(p->user, PR_AREA_SAVE, "DEMO.SAV", PR_OPEN_READ);
    if (f < 0)
        return;
    if (p->file_read(p->user, f, b, 2u) == 2 && b[0] < 16u && b[1] < 4u) {
        c->cursor_x = b[0];
        c->cursor_y = b[1];
    }
    p->file_close(p->user, f);
}

static void save_cursor(pr_core *c)
{
    const pr_plat *p = c->plat;
    uint8_t b[2];
    pr_file f;
    if (!p->file_open)
        return;
    b[0] = c->cursor_x;
    b[1] = c->cursor_y;
    f = p->file_open(p->user, PR_AREA_SAVE, "DEMO.SAV", PR_OPEN_WRITE);
    if (f < 0) {
        if (p->log)
            p->log(p->user, 1u, "cannot save DEMO.SAV");
        return;
    }
    if (p->file_write(p->user, f, b, 2u) != 2 && p->log)
        p->log(p->user, 1u, "short write to DEMO.SAV");
    p->file_close(p->user, f);
}

static void toggle_tone(pr_core *c)
{
    pr_tone t;
    c->tone_on = (uint8_t)!c->tone_on;
    if (!c->plat->tones)
        return;
    t.tick_ms = c->plat->ticks_ms(c->plat->user);
    t.freq_hz_q8 = c->tone_on ? 440u << 8 : 0u;
    t.voice = PR_VOICE_SPEAKER;
    t.volume = c->tone_on ? 15u : 0u;
    t.reserved = 0;
    c->plat->tones(c->plat->user, &t, 1u);
}

static void title_cue(pr_core *c)
{
    /* What a sound set would answer for "title": a module, else an Ogg recording. */
    static const struct { uint8_t format; const char *file; } alternatives[] = {
        {PR_MUSIC_MODULE, "demo/title.xm"}, {PR_MUSIC_OGG, "demo/title.ogg"}};
    const pr_plat *p = c->plat;
    unsigned i;
    if (!p->music)
        return;
    for (i = 0; i < 2u; i++) {
        pr_music m;
        if (!(p->music_formats & (1u << alternatives[i].format)))
            continue;
        m.action = PR_MUSIC_PLAY;
        m.format = alternatives[i].format;
        m.loop = 1;
        m.volume = 255;
        m.track = 0;
        m.fade_ms = 0;
        m.cue = "title";
        m.file = alternatives[i].file;
        if (p->music(p->user, &m) == 0)
            return;
    }
}

/* ------------------------------------------------------------------ the loop */

static void move_cursor(pr_core *c, int dx, int dy)
{
    unsigned ox = c->cursor_x, oy = c->cursor_y;
    int nx = (int)ox + dx, ny = (int)oy + dy;
    if (nx < 0 || nx > 15 || ny < 0 || ny > 3)
        return;
    c->cursor_x = (uint8_t)nx;
    c->cursor_y = (uint8_t)ny;
    c->cursor_on = 1;
    draw_cell(c, ox, oy);
    draw_cell(c, c->cursor_x, c->cursor_y);
    c->next_blink = c->plat->ticks_ms(c->plat->user) + DEMO_BLINK_MS;
}

static void handle_event(pr_core *c, const pr_event *e)
{
    if (e->type == PR_EVENT_QUIT) {
        c->finished = 1;
        c->result = PR_CORE_QUIT;
        return;
    }
    if (e->type != PR_EVENT_KEY || !e->down)
        return;
    if (e->mods & PR_MOD_CTRL) {
        if (e->key == 's' || e->key == 'S')
            toggle_tone(c);
        return;
    }
    switch (e->key) {
    case PR_KEY_LEFT: move_cursor(c, -1, 0); break;
    case PR_KEY_RIGHT: move_cursor(c, 1, 0); break;
    case PR_KEY_UP: move_cursor(c, 0, -1); break;
    case PR_KEY_DOWN: move_cursor(c, 0, 1); break;
    case PR_KEY_ENTER: title_cue(c); break;
    case 's': save_cursor(c); break;
    case 'q':
    case PR_KEY_ESCAPE:
        c->finished = 1;
        c->result = PR_CORE_EXIT;
        break;
    default: break;
    }
}

pr_core *pr_core_init(void *memory, size_t size, const pr_plat *plat, const pr_core_config *config)
{
    pr_core *c;
    unsigned bpp;
    size_t i;
    if (!memory || !plat || !config_ok(config) || size < pr_core_memory_size(config) ||
        ((uintptr_t)memory % pr_core_memory_align()) != 0u)
        return 0;
    if (plat->api_version != PR_PLAT_API_VERSION || !plat->present || !plat->poll_event ||
        !plat->ticks_ms || !plat->wait || !(plat->pixel_formats & (1u << config->pixel_format)))
        return 0;
    for (i = 0; i < size; i++)
        ((uint8_t *)memory)[i] = 0;
    c = (pr_core *)memory;
    bpp = config->pixel_format == PR_PIXELS_XRGB8888 ? 4u : 1u;
    c->plat = plat;
    c->format = config->pixel_format;
    c->scale = config->scale;
    c->width = (uint16_t)(PR_FRAME_ORIGINAL_WIDTH * config->scale);
    c->height = (uint16_t)(PR_FRAME_ORIGINAL_HEIGHT * config->scale);
    c->pitch = (uint32_t)c->width * bpp;
    c->pixels = (uint8_t *)memory + align_up(sizeof(struct pr_core), 8u);
    c->result = PR_CORE_OK;
    return c;
}

pr_core_status pr_core_step(pr_core *c, uint32_t *wake_ms)
{
    const pr_plat *p;
    pr_event e;
    uint32_t now;
    if (!c || !wake_ms)
        return PR_CORE_ERROR;
    p = c->plat;
    if (!c->started) {
        c->started = 1;
        build_palette(c);
        load_cursor(c);
        c->cursor_on = 1;
        draw_all(c);
        c->next_blink = p->ticks_ms(p->user) + DEMO_BLINK_MS;
    }
    while (!c->finished && p->poll_event(p->user, &e))
        handle_event(c, &e);
    now = p->ticks_ms(p->user);
    if (!c->finished && (int32_t)(now - c->next_blink) >= 0) {
        c->cursor_on = (uint8_t)!c->cursor_on;
        draw_cell(c, c->cursor_x, c->cursor_y);
        c->next_blink = now + DEMO_BLINK_MS;
    }
    present(c);
    if (c->finished) {
        if (c->tone_on)
            toggle_tone(c);
        return c->result;
    }
    *wake_ms = c->next_blink;
    return PR_CORE_WAITING;
}

pr_core_status pr_core_run(pr_core *c)
{
    uint32_t wake = 0;
    pr_core_status s;
    if (!c)
        return PR_CORE_ERROR;
    for (;;) {
        s = pr_core_step(c, &wake);
        if (s != PR_CORE_WAITING)
            return s;
        c->plat->wait(c->plat->user, wake, PR_WAIT_INPUT | PR_WAIT_UNTIL);
    }
}
