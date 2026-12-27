/* Headless platform backend; see headless.h. */
#include "headless.h"

#include <stdio.h>
#include <string.h>

/* ------------------------------------------------------------------ helpers */

static void hl_log(pr_headless *h, const char *prefix, const char *message)
{
    size_t room = PR_HL_LOG_MAX - 1u - h->log_len;
    int n;
    if (room == 0u)
        return;
    n = snprintf(h->log + h->log_len, room + 1u, "%s%s\n", prefix, message);
    if (n > 0)
        h->log_len += (size_t)n < room ? (size_t)n : room;
}

static void hl_error(pr_headless *h, const char *message)
{
    h->errors++;
    hl_log(h, "error: ", message);
}

static pr_headless *hl(void *user) { return (pr_headless *)user; }

/* ------------------------------------------------------------------ video */

static uint64_t fnv_byte(uint64_t hash, uint8_t byte)
{
    return (hash ^ byte) * 0x100000001B3ull;
}

static uint64_t fnv_u16(uint64_t hash, uint16_t v)
{
    return fnv_byte(fnv_byte(hash, (uint8_t)v), (uint8_t)(v >> 8));
}

uint64_t pr_headless_hash_frame(const pr_frame *f)
{
    uint64_t hash = 0xCBF29CE484222325ull;
    unsigned bpp = f->format == PR_PIXELS_XRGB8888 ? 4u : 1u;
    unsigned x, y, i;
    const uint8_t *pixels = (const uint8_t *)f->pixels;
    hash = fnv_u16(hash, f->width);
    hash = fnv_u16(hash, f->height);
    hash = fnv_byte(hash, f->format);
    if (f->format == PR_PIXELS_INDEX8 && f->palette) {
        hash = fnv_u16(hash, f->palette_count);
        for (i = 0; i < f->palette_count; i++) {
            hash = fnv_byte(hash, f->palette[i].r);
            hash = fnv_byte(hash, f->palette[i].g);
            hash = fnv_byte(hash, f->palette[i].b);
        }
    }
    for (y = 0; y < f->height; y++) {
        const uint8_t *row = pixels + (size_t)y * f->pitch;
        if (bpp == 1u) {
            for (x = 0; x < f->width; x++)
                hash = fnv_byte(hash, row[x]);
        } else {
            for (x = 0; x < f->width; x++) {
                uint32_t value;
                memcpy(&value, row + (size_t)x * sizeof value, sizeof value);
                for (i = 0; i < 4u; ++i)
                    hash = fnv_byte(hash, (uint8_t)(value >> (8u * i)));
            }
        }
    }
    return hash;
}

static int frame_is_valid(pr_headless *h, const pr_frame *f)
{
    unsigned bpp, i;
    if (!f || !f->pixels) {
        hl_error(h, "present: no frame or no pixels");
        return 0;
    }
    if (f->format != PR_PIXELS_INDEX8 && f->format != PR_PIXELS_XRGB8888) {
        hl_error(h, "present: unknown pixel format");
        return 0;
    }
    if (!(h->video.pixel_formats & (1u << f->format))) {
        hl_error(h, "present: pixel format not declared by the backend");
        return 0;
    }
    if (f->width == 0u || f->height == 0u || f->width > PR_FRAME_MAX_WIDTH ||
        f->height > PR_FRAME_MAX_HEIGHT) {
        hl_error(h, "present: frame size out of range");
        return 0;
    }
    bpp = f->format == PR_PIXELS_XRGB8888 ? 4u : 1u;
    if (f->pitch < (uint32_t)f->width * bpp) {
        hl_error(h, "present: pitch smaller than a row");
        return 0;
    }
    if ((size_t)f->width * f->height * bpp > h->store_size) {
        hl_error(h, "present: frame larger than the store");
        return 0;
    }
    if (f->format == PR_PIXELS_INDEX8) {
        if (!f->palette || f->palette_count == 0u || f->palette_count > PR_PALETTE_MAX) {
            hl_error(h, "present: INDEX8 frame without a valid palette");
            return 0;
        }
        if ((unsigned)f->palette_first + f->palette_changed > f->palette_count) {
            hl_error(h, "present: changed palette range outside the palette");
            return 0;
        }
    } else if (f->palette || f->palette_count) {
        hl_error(h, "present: XRGB8888 frame with a palette");
        return 0;
    }
    if (f->dirty_count && !f->dirty) {
        hl_error(h, "present: missing dirty rectangles");
        return 0;
    }
    for (i = 0; i < f->dirty_count; i++) {
        const pr_rect *r = &f->dirty[i];
        if (r->w == 0u || r->h == 0u || (unsigned)r->x + r->w > f->width ||
            (unsigned)r->y + r->h > f->height) {
            hl_error(h, "present: changed area outside the frame");
            return 0;
        }
    }
    if (h->frames > 0u && (f->width != h->width || f->height != h->height || f->format != h->format)) {
        hl_error(h, "present: frame size or format changed during the run");
        return 0;
    }
    return 1;
}

static void hl_present(void *user, const pr_frame *f)
{
    pr_headless *h = hl(user);
    unsigned bpp, y, i;
    if (!frame_is_valid(h, f))
        return;
    bpp = f->format == PR_PIXELS_XRGB8888 ? 4u : 1u;
    for (y = 0; y < f->height; y++)
        memcpy(h->store + (size_t)y * f->width * bpp,
               (const uint8_t *)f->pixels + (size_t)y * f->pitch, (size_t)f->width * bpp);
    h->width = f->width;
    h->height = f->height;
    h->format = f->format;
    h->palette_count = f->palette_count;
    for (i = 0; i < f->palette_count; i++)
        h->palette[i] = f->palette[i];
    h->last_hash = pr_headless_hash_frame(f);
    if (h->frames < PR_HL_MAX_HASHES)
        h->hashes[h->frames] = h->last_hash;
    h->frames++;
    h->dirty_rects += f->dirty_count;
    if (f->dirty_count == 0u)
        h->full_frames++;
}

uint32_t pr_headless_pixel(const pr_headless *h, unsigned x, unsigned y)
{
    if (h->frames == 0u || x >= h->width || y >= h->height)
        return 0u;
    if (h->format == PR_PIXELS_XRGB8888) {
        const uint8_t *p = h->store + ((size_t)y * h->width + x) * 4u;
        uint32_t v;
        memcpy(&v, p, sizeof v);
        return v;
    }
    return h->store[(size_t)y * h->width + x];
}

static void put_u16(FILE *f, unsigned v)
{
    fputc((int)(v & 0xFFu), f);
    fputc((int)((v >> 8) & 0xFFu), f);
}

static void put_u32(FILE *f, unsigned long v)
{
    put_u16(f, (unsigned)(v & 0xFFFFu));
    put_u16(f, (unsigned)((v >> 16) & 0xFFFFu));
}

int pr_headless_write_bmp(const pr_headless *h, const char *path)
{
    FILE *f;
    unsigned bpp, row_bytes, pad, y, x, i;
    unsigned long palette_bytes, offset, image_bytes;
    int ok;
    if (h->frames == 0u || !path)
        return -1;
    bpp = h->format == PR_PIXELS_XRGB8888 ? 4u : 1u;
    row_bytes = (unsigned)h->width * bpp;
    pad = (4u - row_bytes % 4u) % 4u;
    palette_bytes = bpp == 1u ? 256ul * 4ul : 0ul;
    offset = 14ul + 40ul + palette_bytes;
    image_bytes = (unsigned long)(row_bytes + pad) * h->height;
    f = fopen(path, "wb");
    if (!f)
        return -1;
    fputc('B', f);
    fputc('M', f);
    put_u32(f, offset + image_bytes);
    put_u32(f, 0ul);
    put_u32(f, offset);
    put_u32(f, 40ul);
    put_u32(f, h->width);
    put_u32(f, h->height); /* positive: rows bottom-up */
    put_u16(f, 1u);
    put_u16(f, bpp * 8u);
    put_u32(f, 0ul);
    put_u32(f, image_bytes);
    put_u32(f, 2835ul);
    put_u32(f, 2835ul);
    put_u32(f, bpp == 1u ? 256ul : 0ul);
    put_u32(f, 0ul);
    if (bpp == 1u) {
        for (i = 0; i < 256u; i++) {
            pr_rgb c = i < h->palette_count ? h->palette[i] : (pr_rgb){0, 0, 0};
            fputc(c.b, f);
            fputc(c.g, f);
            fputc(c.r, f);
            fputc(0, f);
        }
    }
    for (y = h->height; y-- > 0u;) {
        fwrite(h->store + (size_t)y * row_bytes, 1u, row_bytes, f);
        for (x = 0; x < pad; x++)
            fputc(0, f);
    }
    ok = !ferror(f);
    if (fclose(f) != 0)
        ok = 0;
    return ok ? 0 : -1;
}

/* ------------------------------------------------------------------ input and time */

static int hl_poll_event(void *user, pr_event *out)
{
    pr_headless *h = hl(user);
    if (!out) {
        hl_error(h, "poll_event: NULL output");
        return 0;
    }
    if (h->script_next < h->script_count && h->script[h->script_next].at_ms <= h->now_ms) {
        *out = h->script[h->script_next++].event;
        return 1;
    }
    if (h->quit_pending && !h->quit_sent) {
        memset(out, 0, sizeof *out);
        out->type = PR_EVENT_QUIT;
        h->quit_sent = 1;
        return 1;
    }
    return 0;
}

static uint32_t hl_ticks_ms(void *user) { return (uint32_t)hl(user)->now_ms; }

static void hl_local_time(void *user, pr_clock *out)
{
    pr_headless *h = hl(user);
    uint32_t base = ((uint32_t)h->clock_at_zero.hour * 3600u + h->clock_at_zero.minute * 60u +
                     h->clock_at_zero.second) * 100u + h->clock_at_zero.hundredths;
    uint32_t elapsed = (uint32_t)((h->now_ms / 10u) % 8640000u);
    uint32_t t = (base + elapsed) % 8640000u;
    out->hundredths = (uint8_t)(t % 100u);
    t /= 100u;
    out->second = (uint8_t)(t % 60u);
    t /= 60u;
    out->minute = (uint8_t)(t % 60u);
    out->hour = (uint8_t)(t / 60u);
}

static uint64_t add_ms(uint64_t elapsed, uint32_t interval)
{
    return elapsed <= UINT64_MAX - interval ? elapsed + interval : UINT64_MAX;
}

static void hl_wait(void *user, uint32_t deadline_ms, unsigned flags)
{
    pr_headless *h = hl(user);
    int has_next = h->script_next < h->script_count;
    uint64_t last_at = h->script_count ? h->script[h->script_count - 1u].at_ms : 0u;
    uint64_t quit_at = add_ms(last_at, h->idle_quit_ms);
    uint64_t target = UINT64_MAX;
    int have_target = 0;

    if (++h->waits >= PR_HL_MAX_WAITS) {
        if (!h->runaway)
            hl_error(h, "wait: runaway core, sending quit");
        h->runaway = 1;
        h->quit_pending = 1;
        return;
    }
    if (flags & PR_WAIT_UNTIL) {
        /* Only the public deadline is modular; lift it to the script timeline. */
        uint32_t left = deadline_ms - (uint32_t)h->now_ms;
        if (!left || left > UINT32_C(0x7fffffff))
            return; /* reached/past deadline takes precedence over a later event */
        target = add_ms(h->now_ms, left);
        have_target = 1;
    }
    if (flags & PR_WAIT_INPUT) {
        if (h->quit_pending && !h->quit_sent)
            return;
        if (has_next) {
            uint64_t next_at = h->script[h->script_next].at_ms;
            if (next_at <= h->now_ms)
                return; /* do not consume queued input */
            if (next_at < target)
                target = next_at;
            have_target = 1;
        } else if (!h->quit_sent) {
            if (quit_at <= h->now_ms) {
                h->quit_pending = 1;
                return;
            }
            if (quit_at < target)
                target = quit_at;
            have_target = 1;
        }
    }
    if (have_target)
        h->now_ms = target;
    if ((flags & PR_WAIT_INPUT) && !has_next && !h->quit_sent && h->now_ms >= quit_at)
        h->quit_pending = 1;
}

int pr_headless_add_event(pr_headless *h, uint64_t at_ms, const pr_event *event)
{
    if (!event || h->script_count >= PR_HL_MAX_EVENTS)
        return -1;
    if (h->script_count > 0u && at_ms < h->script[h->script_count - 1u].at_ms)
        return -1;
    if (event->type >= PR_EVENT_PAD_CONNECT && event->type <= PR_EVENT_PAD_DIRECTION) {
        int connected = 0;
        unsigned i;
        if (!event->device)
            return -1;
        for (i = h->script_count; i > 0u; --i) {
            const pr_event *prior = &h->script[i - 1u].event;
            if (prior->device == event->device &&
                (prior->type == PR_EVENT_PAD_CONNECT || prior->type == PR_EVENT_PAD_DISCONNECT)) {
                connected = prior->type == PR_EVENT_PAD_CONNECT;
                break;
            }
        }
        if ((event->type == PR_EVENT_PAD_CONNECT) == connected)
            return -1;
    }
    h->script[h->script_count].at_ms = at_ms;
    h->script[h->script_count].event = *event;
    h->script_count++;
    return 0;
}

int pr_headless_add_key(pr_headless *h, uint64_t at_ms, uint16_t key, uint8_t mods)
{
    pr_event e;
    memset(&e, 0, sizeof e);
    e.type = PR_EVENT_KEY;
    e.down = 1;
    e.mods = mods;
    e.key = key;
    return pr_headless_add_event(h, at_ms, &e);
}

static const struct {
    const char *name;
    uint16_t key;
} key_names[] = {
    {"UP", PR_KEY_UP},         {"DOWN", PR_KEY_DOWN},       {"LEFT", PR_KEY_LEFT},
    {"RIGHT", PR_KEY_RIGHT},   {"HOME", PR_KEY_HOME},       {"END", PR_KEY_END},
    {"PGUP", PR_KEY_PAGE_UP},  {"PGDN", PR_KEY_PAGE_DOWN},  {"INS", PR_KEY_INSERT},
    {"DEL", PR_KEY_DELETE},    {"ENTER", PR_KEY_ENTER},     {"ESC", PR_KEY_ESCAPE},
    {"BKSP", PR_KEY_BACKSPACE}, {"TAB", PR_KEY_TAB},        {"SPACE", ' '},
    {"KP5", PR_KEY_KEYPAD_CENTER},
};

static int parse_key(const char *word, uint16_t *key)
{
    size_t i;
    if (word[0] != '\0' && word[1] == '\0' && word[0] >= 0x21 && word[0] <= 0x7E) {
        *key = (uint16_t)(unsigned char)word[0];
        return 1;
    }
    for (i = 0; i < sizeof key_names / sizeof key_names[0]; i++) {
        if (strcmp(word, key_names[i].name) == 0) {
            *key = key_names[i].key;
            return 1;
        }
    }
    if (word[0] == 'F' && word[1] >= '1' && word[1] <= '9') {
        unsigned n = (unsigned)(word[1] - '0');
        if (word[2] == '0' && word[3] == '\0' && n == 1u)
            n = 10u;
        else if (word[2] != '\0')
            return 0;
        *key = (uint16_t)(PR_KEY_F1 + n - 1u);
        return 1;
    }
    return 0;
}

/* Splits `line` (modified) into at most `max` words. */
static unsigned split_words(char *line, char **words, unsigned max)
{
    unsigned n = 0;
    char *p = line;
    while (*p) {
        while (*p == ' ' || *p == '\t' || *p == '\r')
            p++;
        if (!*p)
            break;
        if (n == max)
            return max + 1u;
        words[n++] = p;
        while (*p && *p != ' ' && *p != '\t' && *p != '\r')
            p++;
        if (*p)
            *p++ = '\0';
    }
    return n;
}

static int parse_u64(const char *s, uint64_t *out)
{
    uint64_t v = 0;
    if (!*s)
        return 0;
    for (; *s; s++) {
        uint64_t digit;
        if (*s < '0' || *s > '9')
            return 0;
        digit = (uint64_t)(*s - '0');
        if (v > (UINT64_MAX - digit) / 10u)
            return 0;
        v = v * 10u + digit;
    }
    *out = v;
    return 1;
}

static int parse_u32(const char *s, uint32_t *out)
{
    uint64_t v;
    if (!parse_u64(s, &v) || v > UINT32_MAX)
        return 0;
    *out = (uint32_t)v;
    return 1;
}

int pr_headless_load_script(pr_headless *h, const char *text)
{
    char line[160];
    int line_no = 0, added = 0;
    const char *p = text;
    while (p && *p) {
        const char *end = strchr(p, '\n');
        size_t len = end ? (size_t)(end - p) : strlen(p);
        char *words[8];
        unsigned n, i;
        uint64_t at;
        pr_event e;
        char *hash;
        line_no++;
        if (len >= sizeof line)
            return -line_no;
        memcpy(line, p, len);
        line[len] = '\0';
        p = end ? end + 1 : NULL;
        hash = strchr(line, '#');
        if (hash)
            *hash = '\0';
        n = split_words(line, words, 8u);
        if (n == 0u)
            continue;
        if (n < 2u || n > 8u || !parse_u64(words[0], &at))
            return -line_no;
        memset(&e, 0, sizeof e);
        if (strcmp(words[1], "key") == 0 && n >= 3u) {
            e.type = PR_EVENT_KEY;
            e.down = 1;
            if (!parse_key(words[2], &e.key))
                return -line_no;
            for (i = 3; i < n; i++) {
                if (strcmp(words[i], "shift") == 0)
                    e.mods |= PR_MOD_SHIFT;
                else if (strcmp(words[i], "ctrl") == 0)
                    e.mods |= PR_MOD_CTRL;
                else if (strcmp(words[i], "alt") == 0)
                    e.mods |= PR_MOD_ALT;
                else
                    return -line_no;
            }
            if (pr_headless_add_event(h, at, &e) != 0)
                return -line_no;
            added++;
        } else if ((!strcmp(words[1], "touch") || !strcmp(words[1], "mouse")) && n == 4u) {
            uint32_t x, y;
            if (!parse_u32(words[2], &x) || !parse_u32(words[3], &y) || x > 32767u || y > 32767u)
                return -line_no;
            e.type = PR_EVENT_POINTER;
            e.x = (int16_t)x;
            e.y = (int16_t)y;
            e.pointer = words[1][0] == 't' ? PR_POINTER_TOUCH : PR_POINTER_MOUSE;
            e.button = 1;
            e.buttons = 1;
            e.down = 1;
            if (pr_headless_add_event(h, at, &e) != 0)
                return -line_no;
            e.buttons = 0;
            e.down = 0;
            if (pr_headless_add_event(h, at, &e) != 0)
                return -line_no;
            added += 2;
        } else if (n >= 3u && parse_u32(words[2], &e.device)) {
            uint32_t value, down;
            if (!strcmp(words[1], "connect") && n == 4u &&
                (!strcmp(words[3], "pad") || !strcmp(words[3], "stick"))) {
                e.type = PR_EVENT_PAD_CONNECT;
                e.pad_kind = words[3][0] == 'p' ? PR_PAD_GAMEPAD : PR_PAD_JOYSTICK;
            } else if (!strcmp(words[1], "disconnect") && n == 3u) {
                e.type = PR_EVENT_PAD_DISCONNECT;
            } else if (!strcmp(words[1], "direction") && n == 4u &&
                       parse_u32(words[3], &value) && value <= PR_DIR_NW) {
                e.type = PR_EVENT_PAD_DIRECTION;
                e.direction = (uint8_t)value;
            } else if (!strcmp(words[1], "button") && n == 5u &&
                       parse_u32(words[3], &value) && value && value <= UINT16_MAX &&
                       parse_u32(words[4], &down) && down <= 1u) {
                e.type = PR_EVENT_PAD_BUTTON;
                e.button = (uint16_t)value;
                e.down = (uint8_t)down;
            } else {
                return -line_no;
            }
            if (pr_headless_add_event(h, at, &e) != 0)
                return -line_no;
            added++;
        } else if (strcmp(words[1], "quit") == 0 && n == 2u) {
            e.type = PR_EVENT_QUIT;
            if (pr_headless_add_event(h, at, &e) != 0)
                return -line_no;
            added++;
        } else {
            return -line_no;
        }
    }
    return added;
}

/* ------------------------------------------------------------------ sound */

static void hl_tones(void *user, const pr_tone *changes, uint16_t count)
{
    pr_headless *h = hl(user);
    uint16_t i;
    if (!changes && count) {
        hl_error(h, "tones: NULL changes");
        return;
    }
    for (i = 0; i < count; i++) {
        if (changes[i].voice >= PR_VOICE_COUNT || changes[i].volume > 15u)
            hl_error(h, "tones: voice or volume out of range");
        h->tone_changes++;
        h->last_tone = changes[i];
    }
}

static int hl_music(void *user, const pr_music *m)
{
    pr_headless *h = hl(user);
    if (!m || m->action > PR_MUSIC_STOP) {
        hl_error(h, "music: bad command");
        return -1;
    }
    if (m->action == PR_MUSIC_PLAY) {
        if (!m->file || m->format >= PR_MUSIC_FORMAT_COUNT ||
            !(h->audio.music_formats & (1u << m->format)))
            return -1; /* not playable here: the core tries the next alternative */
        snprintf(h->last_music_file, sizeof h->last_music_file, "%s", m->file);
    } else {
        h->last_music_file[0] = '\0';
    }
    h->music_commands++;
    h->last_music = *m;
    h->last_music.cue = NULL; /* pointers are only valid during the call */
    h->last_music.file = NULL;
    return 0;
}

/* ------------------------------------------------------------------ files */

static int name_is_valid(unsigned area, const char *name)
{
    size_t len = strlen(name), i, dot = 0, dots = 0, base = 0;
    if (len == 0u)
        return 0;
    if (area == PR_AREA_ASSETS) {
        if (len > 63u || name[0] == '/' || strstr(name, "..") || strchr(name, '\\'))
            return 0;
        for (i = 0; i < len; i++)
            if ((unsigned char)name[i] < 0x21u || (unsigned char)name[i] > 0x7Eu)
                return 0;
        return 1;
    }
    /* DOS 8.3, upper case, no path */
    for (i = 0; i < len; i++) {
        char c = name[i];
        if (c == '.') {
            dots++;
            dot = i;
            continue;
        }
        if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '$'))
            return 0;
    }
    if (dots > 1u)
        return 0;
    base = dots ? dot : len;
    return base >= 1u && base <= 8u && (!dots || len - dot - 1u <= 3u);
}

static int handle_ok(pr_headless *h, pr_file file)
{
    if (file < 0 || (uint32_t)file >= PR_HL_MAX_FILES || !h->files[file]) {
        hl_error(h, "file: bad handle");
        return 0;
    }
    return 1;
}

static pr_file hl_file_open(void *user, unsigned area, const char *name, unsigned mode)
{
    pr_headless *h = hl(user);
    char path[PR_HL_PATH_MAX + 80];
    const char *fmode;
    unsigned i;
    FILE *f;
    if (area > PR_AREA_ASSETS || !name || mode > PR_OPEN_UPDATE)
        return -1;
    if (h->dir[area][0] == '\0' || !name_is_valid(area, name))
        return -1;
    if (mode != PR_OPEN_READ && area != PR_AREA_SAVE)
        return -1; /* game and asset areas are read only */
    for (i = 0; i < PR_HL_MAX_FILES && h->files[i]; i++)
        ;
    if (i == PR_HL_MAX_FILES)
        return -1;
    if (snprintf(path, sizeof path, "%s/%s", h->dir[area], name) >= (int)sizeof path)
        return -1;
    fmode = mode == PR_OPEN_READ ? "rb" : mode == PR_OPEN_WRITE ? "wb" : "r+b";
    f = fopen(path, fmode);
    if (!f)
        return -1;
    h->files[i] = f;
    h->file_area[i] = (uint8_t)(mode == PR_OPEN_READ ? 0x80u | area : area);
    return (pr_file)i;
}

static int32_t hl_file_read(void *user, pr_file file, void *buffer, uint32_t size)
{
    pr_headless *h = hl(user);
    size_t n;
    if (!handle_ok(h, file) || (!buffer && size))
        return -1;
    if (!size)
        return 0;
    if (size > (uint32_t)INT32_MAX)
        size = (uint32_t)INT32_MAX;
    n = fread(buffer, 1u, size, (FILE *)h->files[file]);
    return !n && ferror((FILE *)h->files[file]) ? -1 : (int32_t)n;
}

static int32_t hl_file_write(void *user, pr_file file, const void *buffer, uint32_t size)
{
    pr_headless *h = hl(user);
    size_t n;
    if (!handle_ok(h, file) || (!buffer && size))
        return -1;
    if (h->file_area[file] & 0x80u) {
        hl_error(h, "file_write: handle opened for reading");
        return -1;
    }
    if (!size)
        return 0;
    if (size > (uint32_t)INT32_MAX)
        size = (uint32_t)INT32_MAX;
    n = fwrite(buffer, 1u, size, (FILE *)h->files[file]);
    return !n && ferror((FILE *)h->files[file]) ? -1 : (int32_t)n;
}

static int32_t hl_file_seek(void *user, pr_file file, uint32_t offset)
{
    pr_headless *h = hl(user);
    if (!handle_ok(h, file) || offset > 0x7FFFFFFFu)
        return -1;
    return fseek((FILE *)h->files[file], (long)offset, SEEK_SET) == 0 ? 0 : -1;
}

static int32_t hl_file_size(void *user, pr_file file)
{
    pr_headless *h = hl(user);
    FILE *f;
    long here, size;
    if (!handle_ok(h, file))
        return -1;
    f = (FILE *)h->files[file];
    here = ftell(f);
    if (here < 0 || fseek(f, 0, SEEK_END) != 0)
        return -1;
    size = ftell(f);
    if (fseek(f, here, SEEK_SET) != 0 || size < 0 || size > 0x7FFFFFFFL)
        return -1;
    return (int32_t)size;
}

static int32_t hl_file_close(void *user, pr_file file)
{
    pr_headless *h = hl(user);
    int writing;
    int rc;
    if (!handle_ok(h, file))
        return -1;
    writing = !(h->file_area[file] & 0x80u);
    rc = fclose((FILE *)h->files[file]);
    h->files[file] = NULL;
    if (rc != 0)
        return -1;
    if (writing)
        h->files_written++;
    return PR_CLOSE_COMPLETE; /* Checked stdio close, not a power-loss guarantee. */
}

void pr_headless_close_all(pr_headless *h)
{
    unsigned i;
    for (i = 0; i < PR_HL_MAX_FILES; i++) {
        if (h->files[i]) {
            fclose((FILE *)h->files[i]);
            h->files[i] = NULL;
        }
    }
}

int pr_headless_set_dir(pr_headless *h, unsigned area, const char *path)
{
    if (area > PR_AREA_ASSETS)
        return -1;
    if (!path) {
        h->dir[area][0] = '\0';
        return 0;
    }
    if (strlen(path) >= PR_HL_PATH_MAX)
        return -1;
    snprintf(h->dir[area], PR_HL_PATH_MAX, "%s", path);
    return 0;
}

/* ------------------------------------------------------------------ setup */

static void hl_core_log(void *user, unsigned level, const char *message)
{
    static const char *const prefix[3] = {"core error: ", "core warning: ", "core: "};
    hl_log(hl(user), prefix[level < 3u ? level : 2u], message ? message : "(null)");
}

void pr_headless_init(pr_headless *h, uint8_t *store, size_t store_size)
{
    memset(h, 0, sizeof *h);
    h->store = store;
    h->store_size = store ? store_size : 0u;
    h->clock_at_zero.hour = 12;
    h->idle_quit_ms = PR_HL_DEFAULT_IDLE_QUIT_MS;
    h->video = (pr_video){.user = h, .pixel_formats = PR_CAN_INDEX8 | PR_CAN_XRGB8888,
                          .present = hl_present};
    h->input = (pr_input){.user = h, .poll_event = hl_poll_event};
    h->audio = (pr_audio){.user = h, .tones = hl_tones, .music = hl_music,
        .music_formats = (1u << PR_MUSIC_PCM_WAV) | (1u << PR_MUSIC_OGG) | (1u << PR_MUSIC_MODULE)};
    h->storage = (pr_storage){h, hl_file_open, hl_file_read, hl_file_write, hl_file_seek,
                             hl_file_size, hl_file_close};
    h->time = (pr_time){h, hl_ticks_ms, hl_local_time, hl_wait};
    h->plat = (pr_plat){PR_PLAT_API_VERSION, &h->video, &h->input, &h->audio, &h->storage,
                        &h->time, h, hl_core_log};
}
