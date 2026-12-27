/* A tiny demo core that implements the pr_core_* half of include/poolrad/platform.h.
 *
 * It is not the game. It exists to prove the interface before any real backend or core:
 *   - draws a palette picture: the 16 EGA colours as bars (entries 0..15) above a block of
 *     240 extra colours (entries 16..255), so frames with more than 16 colours are exercised;
 *   - a blinking cursor box over the bars moves with the arrow keys;
 *   - 's' saves the cursor in the save area (DEMO.SAV), which the next run loads;
 *   - Ctrl+S toggles a 440 Hz speaker tone; Enter asks for the "title" music cue;
 *   - 'q' or Escape ends the run (PR_CORE_EXIT); a quit event ends it with PR_CORE_QUIT.
 * Both entry points work: pr_core_run blocks through time.wait, pr_core_step returns.
 *
 * Like a real core it includes only the portable platform API (no libc, no platform header), allocates
 * nothing, uses no threads and no floating point. It defines the pr_core_* symbols, so it
 * is built as its own library and never linked together with the real core. */
#include "poolrad/input_map.h"
#include "demo_actions.h"

#define DEMO_CELL_W 20u /* cursor grid: 16 x 4 cells over the bars */
#define DEMO_CELL_H 25u
#define DEMO_BLINK_MS 500u
#define DEMO_MAX_DIRTY 8u
#define DEMO_NAME_X 14u
#define DEMO_NAME_COLUMNS ((PR_FRAME_ORIGINAL_WIDTH - DEMO_NAME_X) / 4u)

struct pr_core {
    const pr_plat *plat;
    const pr_input_binding *bindings;
    size_t binding_count;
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
    uint8_t name_mode;
    size_t name_pick, name_length;
    char name[DEMO_NAME_COLUMNS]; /* one synthetic preview row, not a game name limit */
    uint8_t started;
    uint8_t finished;
    pr_core_status result;
    uint32_t next_blink;
};

static size_t align_up(size_t v, size_t a) { return (v + a - 1u) / a * a; }

static int config_ok(const pr_core_config *config)
{
    return config && config->scale >= 1u && config->scale <= 4u &&
           (!config->art_set_count || config->art_sets) &&
           (!config->sound_set_count || config->sound_sets) &&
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

static const uint32_t name_glyphs[] = {
    'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z',' '
};
#define NAME_GLYPHS (sizeof name_glyphs / sizeof name_glyphs[0])

static void draw_glyph(pr_core *c, unsigned x, unsigned char glyph, uint8_t ink)
{
#define G(a,b,d,e,f) ((a) << 12 | (b) << 9 | (d) << 6 | (e) << 3 | (f))
    static const uint16_t bits[] = {
        G(2,5,7,5,5), G(6,5,6,5,6), G(3,4,4,4,3), G(6,5,5,5,6), G(7,4,6,4,7),
        G(7,4,6,4,4), G(3,4,5,5,3), G(5,5,7,5,5), G(7,2,2,2,7), G(1,1,1,5,2),
        G(5,5,6,5,5), G(4,4,4,4,7), G(5,7,7,5,5), G(5,7,7,7,5), G(2,5,5,5,2),
        G(6,5,6,4,4), G(2,5,5,7,3), G(6,5,6,5,5), G(3,4,2,1,6), G(7,2,2,2,2),
        G(5,5,5,5,7), G(5,5,5,5,2), G(5,5,7,7,5), G(5,5,2,5,5), G(5,5,2,2,2),
        G(7,1,2,4,7),
    };
#undef G
    unsigned bit;
    if (glyph < 'A' || glyph > 'Z')
        return; /* space is blank */
    for (bit = 0; bit < 15u; ++bit)
        if (bits[glyph - 'A'] & (1u << (14u - bit)))
            fill(c, x + bit % 3u, 192u + bit / 3u, 1u, 1u, ink);
}

static void draw_name(pr_core *c)
{
    unsigned i;
    fill(c, 0u, 190u, 320u, 10u, 8u);
    if (c->name_mode) {
        draw_glyph(c, 4u, (unsigned char)name_glyphs[c->name_pick], 14u);
        fill(c, 4u, 198u, 3u, 1u, 14u); /* mark the picker even for space */
    }
    for (i = 0; i < c->name_length; ++i)
        draw_glyph(c, DEMO_NAME_X + 4u * i, (unsigned char)c->name[i], 15u);
    mark_dirty(c, 0u, 190u, 320u, 10u);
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
    if (c->plat->video)
        c->plat->video->present(c->plat->video->user, &f);
    c->dirty_count = 0;
    c->full_redraw = 0;
    c->palette_changed = 0;
}

/* ------------------------------------------------------------------ saves, sound */

static void save_warning(const pr_core *c, const char *message)
{
    if (c->plat->log)
        c->plat->log(c->plat->log_user, 1u, message);
}

static void load_cursor(pr_core *c)
{
    const pr_storage *p = c->plat->storage;
    uint8_t b[2];
    uint32_t done = 0;
    pr_file f;
    if (!p)
        return;
    f = p->file_open(p->user, PR_AREA_SAVE, "DEMO.SAV", PR_OPEN_READ);
    if (f < 0)
        return;
    while (done < 2u) {
        int32_t n = p->file_read(p->user, f, b + done, 2u - done);
        if (n <= 0 || (uint32_t)n > 2u - done)
            break;
        done += (uint32_t)n;
    }
    if (p->file_close(p->user, f) < 0) {
        save_warning(c, "cannot close DEMO.SAV after reading");
        return;
    }
    if (done == 2u && b[0] < 16u && b[1] < 4u) {
        c->cursor_x = b[0];
        c->cursor_y = b[1];
    }
}

static void save_cursor(pr_core *c)
{
    const pr_storage *p = c->plat->storage;
    uint8_t b[2];
    uint32_t done = 0;
    pr_file f;
    if (!p || !p->file_write)
        return;
    b[0] = c->cursor_x;
    b[1] = c->cursor_y;
    f = p->file_open(p->user, PR_AREA_SAVE, "DEMO.SAV", PR_OPEN_WRITE);
    if (f < 0) {
        save_warning(c, "cannot save DEMO.SAV");
        return;
    }
    while (done < 2u) {
        int32_t n = p->file_write(p->user, f, b + done, 2u - done);
        if (n <= 0 || (uint32_t)n > 2u - done)
            break;
        done += (uint32_t)n;
    }
    if (done != 2u)
        save_warning(c, "short write to DEMO.SAV");
    if (p->file_close(p->user, f) < 0)
        save_warning(c, "cannot close DEMO.SAV after writing");
}

static uint32_t ticks(const pr_core *c)
{
    return c->plat->time->ticks_ms(c->plat->time->user);
}

static void toggle_tone(pr_core *c)
{
    const pr_audio *p = c->plat->audio;
    pr_tone t;
    c->tone_on = (uint8_t)!c->tone_on;
    if (!p || !p->tones)
        return;
    t.tick_ms = ticks(c);
    t.freq_hz_q8 = c->tone_on ? 440u << 8 : 0u;
    t.voice = PR_VOICE_SPEAKER;
    t.volume = c->tone_on ? 15u : 0u;
    t.reserved = 0;
    p->tones(p->user, &t, 1u);
}

static void title_cue(pr_core *c)
{
    /* What a sound set would answer for "title": a module, else an Ogg recording. */
    static const struct { uint8_t format; const char *file; } alternatives[] = {
        {PR_MUSIC_MODULE, "demo/title.xm"}, {PR_MUSIC_OGG, "demo/title.ogg"}};
    const pr_audio *p = c->plat->audio;
    unsigned i;
    if (!p || !p->music)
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
    c->next_blink = ticks(c) + DEMO_BLINK_MS;
}

#define KEY(code, mods, act) {.event = PR_EVENT_KEY, .control = code, \
    .mods_mask = PR_MOD_CTRL | PR_MOD_ALT, .mods_value = mods, .action = act}
#define PAD(kind, code, act) {.event = kind, .control = code, .action = act}
static const pr_input_binding defaults[] = {
    KEY(PR_KEY_LEFT, 0, DEMO_LEFT), KEY(PR_KEY_RIGHT, 0, DEMO_RIGHT),
    KEY(PR_KEY_UP, 0, DEMO_UP), KEY(PR_KEY_DOWN, 0, DEMO_DOWN),
    KEY(PR_KEY_ENTER, 0, DEMO_TITLE), KEY('s', 0, DEMO_SAVE),
    KEY('s', PR_MOD_CTRL, DEMO_TONE), KEY('S', PR_MOD_CTRL, DEMO_TONE),
    KEY('q', 0, DEMO_EXIT), KEY(PR_KEY_ESCAPE, 0, DEMO_EXIT),
    KEY(PR_KEY_TAB, 0, DEMO_NAME), KEY(PR_KEY_BACKSPACE, 0, DEMO_ERASE),
    PAD(PR_EVENT_PAD_DIRECTION, PR_DIR_N, DEMO_UP), PAD(PR_EVENT_PAD_DIRECTION, PR_DIR_NE, DEMO_NE),
    PAD(PR_EVENT_PAD_DIRECTION, PR_DIR_E, DEMO_RIGHT), PAD(PR_EVENT_PAD_DIRECTION, PR_DIR_SE, DEMO_SE),
    PAD(PR_EVENT_PAD_DIRECTION, PR_DIR_S, DEMO_DOWN), PAD(PR_EVENT_PAD_DIRECTION, PR_DIR_SW, DEMO_SW),
    PAD(PR_EVENT_PAD_DIRECTION, PR_DIR_W, DEMO_LEFT), PAD(PR_EVENT_PAD_DIRECTION, PR_DIR_NW, DEMO_NW),
    PAD(PR_EVENT_PAD_BUTTON, PR_PAD_SOUTH, DEMO_TITLE), PAD(PR_EVENT_PAD_BUTTON, PR_PAD_WEST, DEMO_SAVE),
    PAD(PR_EVENT_PAD_BUTTON, PR_PAD_START, DEMO_EXIT), PAD(PR_EVENT_PAD_BUTTON, PR_PAD_RAW_BASE, DEMO_TITLE),
    PAD(PR_EVENT_PAD_BUTTON, PR_PAD_SELECT, DEMO_NAME), PAD(PR_EVENT_PAD_BUTTON, PR_PAD_EAST, DEMO_ERASE),
    PAD(PR_EVENT_PAD_BUTTON, PR_PAD_NORTH, DEMO_TONE), PAD(PR_EVENT_PAD_BUTTON, PR_PAD_R, DEMO_SAMPLE),
    {.event = PR_EVENT_POINTER, .pointer = PR_POINTER_MOUSE, .control = 1, .action = DEMO_POINT},
    {.event = PR_EVENT_POINTER, .pointer = PR_POINTER_TOUCH, .control = 1, .action = DEMO_POINT},
};
#undef KEY
#undef PAD

static void set_name_mode(pr_core *c, uint8_t on)
{
    const pr_input *input = c->plat->input;
    c->name_mode = on;
    if (input && input->text_input)
        (void)input->text_input(input->user, on);
    draw_name(c);
}

static void append_name(pr_core *c, uint32_t glyph)
{
    if (glyph >= 'a' && glyph <= 'z')
        glyph = glyph - 'a' + 'A';
    if (c->name_length < sizeof c->name && ((glyph >= 'A' && glyph <= 'Z') || glyph == ' ')) {
        c->name[c->name_length++] = (char)glyph;
        draw_name(c);
    }
}

static void edit_name(pr_core *c, const pr_event *e, uint32_t action)
{
    if (e->type == PR_EVENT_TEXT) {
        append_name(c, e->codepoint);
        return;
    }
    switch (action) {
    case DEMO_LEFT: case DEMO_UP:
    case DEMO_RIGHT: case DEMO_DOWN:
        (void)pr_text_pick(name_glyphs, NAME_GLYPHS, &c->name_pick,
                           action == DEMO_LEFT || action == DEMO_UP ? PR_PICK_PREVIOUS : PR_PICK_NEXT);
        draw_name(c);
        break;
    case DEMO_TITLE:
        append_name(c, pr_text_pick(name_glyphs, NAME_GLYPHS, &c->name_pick, PR_PICK_CHOOSE));
        break;
    case DEMO_ERASE:
        if (c->name_length) {
            --c->name_length;
            draw_name(c);
        }
        break;
    case DEMO_NAME: case DEMO_EXIT:
        set_name_mode(c, 0);
        break;
    default: break;
    }
}

static void test_sample(pr_core *c)
{
    /* Tiny signed impulse for verifying an optional PCM lane; not music. */
    static const int16_t pulse[] = {1234, -2345, 32767, -32768};
    const pr_audio *audio = c->plat->audio;
    if (audio && audio->pcm_write)
        (void)audio->pcm_write(audio->user, pulse, sizeof pulse / sizeof pulse[0]);
}

static void handle_event(pr_core *c, const pr_event *e)
{
    uint32_t action;
    if (e->type == PR_EVENT_QUIT) {
        if (c->name_mode)
            set_name_mode(c, 0);
        c->finished = 1;
        c->result = PR_CORE_QUIT;
        return;
    }
    action = pr_input_action(c->bindings, c->binding_count, e);
    if (c->name_mode) {
        edit_name(c, e, action);
        return;
    }
    switch (action) {
    case DEMO_LEFT: move_cursor(c, -1, 0); break;
    case DEMO_RIGHT: move_cursor(c, 1, 0); break;
    case DEMO_UP: move_cursor(c, 0, -1); break;
    case DEMO_DOWN: move_cursor(c, 0, 1); break;
    case DEMO_NE: move_cursor(c, 1, -1); break;
    case DEMO_SE: move_cursor(c, 1, 1); break;
    case DEMO_SW: move_cursor(c, -1, 1); break;
    case DEMO_NW: move_cursor(c, -1, -1); break;
    case DEMO_TITLE: title_cue(c); break;
    case DEMO_SAVE: save_cursor(c); break;
    case DEMO_TONE: toggle_tone(c); break;
    case DEMO_NAME: set_name_mode(c, 1); break;
    case DEMO_SAMPLE: test_sample(c); break;
    case DEMO_POINT:
        if (e->x >= 0 && e->y >= 0 && e->x < c->width && e->y < 100 * c->scale)
            move_cursor(c, e->x / (int)(DEMO_CELL_W * c->scale) - c->cursor_x,
                        e->y / (int)(DEMO_CELL_H * c->scale) - c->cursor_y);
        break;
    case DEMO_EXIT:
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
    size_t i, required = pr_core_memory_size(config);
    if (!memory || !plat || !required || size < required ||
        ((uintptr_t)memory % pr_core_memory_align()) != 0u)
        return 0;
    if (plat->api_version != PR_PLAT_API_VERSION || !plat->time || !plat->time->ticks_ms ||
        (plat->input && !plat->input->poll_event) ||
        (plat->video && (!plat->video->present || !(plat->video->pixel_formats & PR_CAN_INDEX8) ||
         !(plat->video->pixel_formats & (1u << config->pixel_format)) ||
         (plat->video->max_width && plat->video->max_width < PR_FRAME_ORIGINAL_WIDTH * config->scale) ||
         (plat->video->max_height && plat->video->max_height < PR_FRAME_ORIGINAL_HEIGHT * config->scale))) ||
        (plat->storage && (!plat->storage->file_open || !plat->storage->file_read ||
         !plat->storage->file_seek || !plat->storage->file_size || !plat->storage->file_close)))
        return 0;
    for (i = 0; i < required; i++)
        ((uint8_t *)memory)[i] = 0;
    c = (pr_core *)memory;
    bpp = config->pixel_format == PR_PIXELS_XRGB8888 ? 4u : 1u;
    c->plat = plat;
    c->bindings = config->bindings ? config->bindings : defaults;
    c->binding_count = config->bindings ? config->binding_count : sizeof defaults / sizeof defaults[0];
    c->format = config->pixel_format;
    c->scale = config->scale;
    c->width = (uint16_t)(PR_FRAME_ORIGINAL_WIDTH * config->scale);
    c->height = (uint16_t)(PR_FRAME_ORIGINAL_HEIGHT * config->scale);
    c->pitch = (uint32_t)c->width * bpp;
    c->pixels = (uint8_t *)memory + align_up(sizeof(struct pr_core), 8u);
    c->result = PR_CORE_OK;
    return c;
}

pr_core_status pr_core_step(pr_core *c, pr_wake *wake)
{
    const pr_input *p;
    pr_event e;
    uint32_t now;
    if (!c || !wake)
        return PR_CORE_ERROR;
    p = c->plat->input;
    if (!c->started) {
        c->started = 1;
        build_palette(c);
        load_cursor(c);
        c->cursor_on = 1;
        draw_all(c);
        c->next_blink = ticks(c) + DEMO_BLINK_MS;
    }
    while (!c->finished && p && p->poll_event(p->user, &e))
        handle_event(c, &e);
    now = ticks(c);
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
    wake->deadline_ms = c->next_blink;
    wake->flags = PR_WAIT_UNTIL | (p ? PR_WAIT_INPUT : 0u);
    return PR_CORE_WAITING;
}

pr_core_status pr_core_run(pr_core *c)
{
    pr_wake wake;
    pr_core_status s;
    const pr_time *time;
    if (!c)
        return PR_CORE_ERROR;
    time = c->plat->time;
    if (!time->wait)
        return PR_CORE_UNSUPPORTED;
    for (;;) {
        s = pr_core_step(c, &wake);
        if (s != PR_CORE_WAITING)
            return s;
        time->wait(time->user, wake.deadline_ms, wake.flags);
    }
}
