/* SDL2 adapter for PC: runs a pr_core (today the demo core) in a window.
 *
 *   poolrad_sdl_demo [--scale N] [--zoom K] [--save DIR] [--script FILE [--out BMP]]
 *
 * Interactive: integer-scaled window (letterboxed, resizable), keys, optional mouse,
 * palette frames, PC-speaker/PSG tones, saves in DIR (default ./poolrad-save).
 * With --script it runs on the headless backend's virtual clock and scripted input,
 * still draws every frame through SDL, reads the rendered window back and checks each
 * frame pixel against its palette colour, then prints the same "frame N hash" lines as
 * poolrad_headless_demo so the two can be compared.
 *
 * The core sees only include/poolrad/platform.h. Files and the script runner come from
 * the headless backend (plain stdio); everything else here is SDL. Integer arithmetic only
 * in the sound synthesis. Written against SDL 2.0.x; SDL3 is not ported yet. */
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "headless.h"

#define QUEUE_LEN 64u
#define AUDIO_RATE 44100

static uint8_t store[1280u * 800u * 4u];
static uint64_t core_memory[(1280u * 800u + 65536u) / 8u];
static pr_headless h;
static char script_text[65536];

typedef struct {
    SDL_Window *win;
    SDL_Renderer *ren;
    SDL_Texture *tex;
    uint32_t *argb; /* converted copy of the last frame */
    int fw, fh;
    int have_frame;
    int scripted;
    int zoom; /* initial window zoom */
    long mismatches, checked_frames;
    pr_event queue[QUEUE_LEN];
    unsigned q_head, q_count;
    void (*hl_present)(void *, const pr_frame *);
    /* sound */
    SDL_AudioDeviceID audio;
    uint32_t freq_q8[PR_VOICE_COUNT];
    uint8_t vol[PR_VOICE_COUNT];
    uint32_t phase[PR_VOICE_COUNT];
    uint16_t lfsr;
} sdl_state;

static sdl_state S;

/* ---------------------------------------------------------------- video */

static void dest_rect(SDL_Rect *r, int *k)
{
    int ww, wh, kx, ky;
    SDL_GetRendererOutputSize(S.ren, &ww, &wh);
    kx = ww / S.fw;
    ky = wh / S.fh;
    *k = kx < ky ? kx : ky;
    if (*k < 1)
        *k = 1;
    r->w = S.fw * *k;
    r->h = S.fh * *k;
    r->x = (ww - r->w) / 2;
    r->y = (wh - r->h) / 2;
}

static void draw(void)
{
    SDL_Rect r;
    int k;
    if (!S.have_frame)
        return;
    dest_rect(&r, &k);
    SDL_SetRenderDrawColor(S.ren, 0, 0, 0, 255);
    SDL_RenderClear(S.ren);
    SDL_RenderCopy(S.ren, S.tex, NULL, &r);
    SDL_RenderPresent(S.ren);
}

static void check_readback(const pr_frame *f)
{
    SDL_Rect r;
    SDL_Surface *s;
    int k, x, y;
    dest_rect(&r, &k);
    s = SDL_CreateRGBSurfaceWithFormat(0, r.w, r.h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!s || SDL_RenderReadPixels(S.ren, &r, SDL_PIXELFORMAT_ARGB8888, s->pixels, s->pitch) != 0) {
        fprintf(stderr, "readback failed: %s\n", SDL_GetError());
        S.mismatches += (long)S.fw * S.fh;
        SDL_FreeSurface(s);
        return;
    }
    for (y = 0; y < S.fh; y++)
        for (x = 0; x < S.fw; x++) {
            uint32_t got = ((const uint32_t *)((const uint8_t *)s->pixels + (size_t)(y * k + k / 2) * (size_t)s->pitch))
                               [x * k + k / 2] & 0x00FFFFFFu;
            uint32_t want;
            if (f->format == PR_PIXELS_XRGB8888)
                want = ((const uint32_t *)((const uint8_t *)f->pixels + (size_t)y * f->pitch))[x] & 0x00FFFFFFu;
            else {
                const pr_rgb *c = &f->palette[((const uint8_t *)f->pixels)[(size_t)y * f->pitch + (size_t)x]];
                want = ((uint32_t)c->r << 16) | ((uint32_t)c->g << 8) | c->b;
            }
            if (got != want)
                S.mismatches++;
        }
    S.checked_frames++;
    SDL_FreeSurface(s);
}

static void sdl_present(void *user, const pr_frame *f)
{
    int x, y;
    S.hl_present(user, f); /* validates, hashes, stores (headless) */
    if (f->width != S.fw || f->height != S.fh || !S.tex) {
        if (S.tex)
            SDL_DestroyTexture(S.tex);
        S.fw = f->width;
        S.fh = f->height;
        S.tex = SDL_CreateTexture(S.ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, S.fw, S.fh);
        S.argb = (uint32_t *)realloc(S.argb, (size_t)S.fw * (size_t)S.fh * 4u);
        if (!S.tex || !S.argb) {
            fprintf(stderr, "texture: %s\n", SDL_GetError());
            exit(1);
        }
        if (!S.scripted)
            SDL_SetWindowSize(S.win, S.fw * S.zoom, S.fh * S.zoom);
    }
    for (y = 0; y < S.fh; y++)
        for (x = 0; x < S.fw; x++) {
            uint32_t v;
            if (f->format == PR_PIXELS_XRGB8888)
                v = ((const uint32_t *)((const uint8_t *)f->pixels + (size_t)y * f->pitch))[x];
            else {
                const pr_rgb *c = &f->palette[((const uint8_t *)f->pixels)[(size_t)y * f->pitch + (size_t)x]];
                v = ((uint32_t)c->r << 16) | ((uint32_t)c->g << 8) | c->b;
            }
            S.argb[(size_t)y * (size_t)S.fw + (size_t)x] = 0xFF000000u | v;
        }
    SDL_UpdateTexture(S.tex, NULL, S.argb, S.fw * 4);
    S.have_frame = 1;
    draw();
    if (S.scripted)
        check_readback(f);
}

/* ---------------------------------------------------------------- input */

static void push(const pr_event *e)
{
    if (S.q_count < QUEUE_LEN)
        S.queue[(S.q_head + S.q_count++) % QUEUE_LEN] = *e;
}

static uint8_t mods_now(void)
{
    SDL_Keymod m = SDL_GetModState();
    return (uint8_t)(((m & KMOD_SHIFT) ? PR_MOD_SHIFT : 0) | ((m & KMOD_CTRL) ? PR_MOD_CTRL : 0) |
                     ((m & KMOD_ALT) ? PR_MOD_ALT : 0));
}

static uint16_t map_special(SDL_Keycode k)
{
    switch (k) {
    case SDLK_BACKSPACE: return PR_KEY_BACKSPACE;
    case SDLK_TAB: return PR_KEY_TAB;
    case SDLK_RETURN: case SDLK_KP_ENTER: return PR_KEY_ENTER;
    case SDLK_ESCAPE: return PR_KEY_ESCAPE;
    case SDLK_UP: return PR_KEY_UP;
    case SDLK_DOWN: return PR_KEY_DOWN;
    case SDLK_LEFT: return PR_KEY_LEFT;
    case SDLK_RIGHT: return PR_KEY_RIGHT;
    case SDLK_HOME: return PR_KEY_HOME;
    case SDLK_END: return PR_KEY_END;
    case SDLK_PAGEUP: return PR_KEY_PAGE_UP;
    case SDLK_PAGEDOWN: return PR_KEY_PAGE_DOWN;
    case SDLK_INSERT: return PR_KEY_INSERT;
    case SDLK_DELETE: return PR_KEY_DELETE;
    case SDLK_KP_5: return PR_KEY_KEYPAD_CENTER;
    default:
        if (k >= SDLK_F1 && k <= SDLK_F10)
            return (uint16_t)(PR_KEY_F1 + (k - SDLK_F1));
        return 0;
    }
}

static void to_frame(int wx, int wy, int16_t *ox, int16_t *oy)
{
    SDL_Rect r;
    int k;
    dest_rect(&r, &k);
    *ox = (int16_t)((wx - r.x) / k - (wx < r.x));
    *oy = (int16_t)((wy - r.y) / k - (wy < r.y));
}

static void handle(const SDL_Event *ev)
{
    pr_event e;
    memset(&e, 0, sizeof e);
    switch (ev->type) {
    case SDL_QUIT:
        e.type = PR_EVENT_QUIT;
        push(&e);
        break;
    case SDL_WINDOWEVENT:
        if (ev->window.event == SDL_WINDOWEVENT_EXPOSED || ev->window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
            draw();
        break;
    case SDL_KEYDOWN:
    case SDL_KEYUP: {
        uint16_t key = map_special(ev->key.keysym.sym);
        uint8_t mods = mods_now();
        int down = ev->type == SDL_KEYDOWN;
        if (!key && (mods & (PR_MOD_CTRL | PR_MOD_ALT)) && ev->key.keysym.sym >= 0x20 && ev->key.keysym.sym <= 0x7E)
            key = (uint16_t)ev->key.keysym.sym; /* plain character plus the modifier bit */
        if (key) {
            e.type = PR_EVENT_KEY;
            e.down = (uint8_t)down;
            e.mods = mods;
            e.key = key;
            push(&e);
        }
        break;
    }
    case SDL_TEXTINPUT: { /* printable characters after layout and Shift */
        const unsigned char *p;
        for (p = (const unsigned char *)ev->text.text; *p; p++)
            if (*p >= 0x20 && *p <= 0x7E && !(mods_now() & (PR_MOD_CTRL | PR_MOD_ALT))) {
                e.type = PR_EVENT_KEY;
                e.down = 1;
                e.mods = mods_now();
                e.key = *p;
                push(&e);
            }
        break;
    }
    case SDL_MOUSEMOTION:
    case SDL_MOUSEBUTTONDOWN:
    case SDL_MOUSEBUTTONUP: {
        uint32_t b = SDL_GetMouseState(NULL, NULL);
        int mx, my;
        SDL_GetMouseState(&mx, &my);
        e.type = PR_EVENT_POINTER;
        e.buttons = (uint8_t)(((b & SDL_BUTTON_LMASK) ? 1 : 0) | ((b & SDL_BUTTON_RMASK) ? 2 : 0));
        to_frame(mx, my, &e.x, &e.y);
        push(&e);
        break;
    }
    default:
        break;
    }
}

static void pump(void)
{
    SDL_Event ev;
    while (SDL_PollEvent(&ev))
        handle(&ev);
}

static int sdl_poll_event(void *user, pr_event *out)
{
    (void)user;
    pump();
    if (!S.q_count)
        return 0;
    *out = S.queue[S.q_head];
    S.q_head = (S.q_head + 1u) % QUEUE_LEN;
    S.q_count--;
    return 1;
}

/* ---------------------------------------------------------------- time */

static uint32_t sdl_ticks_ms(void *user)
{
    (void)user;
    return SDL_GetTicks();
}

static void sdl_local_time(void *user, pr_clock *out)
{
    time_t t = time(NULL);
    struct tm tmv;
    (void)user;
    localtime_r(&t, &tmv);
    out->hour = (uint8_t)tmv.tm_hour;
    out->minute = (uint8_t)tmv.tm_min;
    out->second = (uint8_t)tmv.tm_sec;
    out->hundredths = (uint8_t)((SDL_GetTicks() % 1000u) / 10u);
}

static void sdl_wait(void *user, uint32_t deadline_ms, unsigned flags)
{
    SDL_Event ev;
    int32_t left;
    (void)user;
    if ((flags & PR_WAIT_INPUT) && S.q_count)
        return;
    if (flags & PR_WAIT_UNTIL) {
        left = (int32_t)(deadline_ms - SDL_GetTicks());
        if (left <= 0)
            return;
    } else
        left = -1; /* until input */
    if (left < 0 ? SDL_WaitEvent(&ev) : SDL_WaitEventTimeout(&ev, left))
        handle(&ev);
}

/* ---------------------------------------------------------------- sound */

static void audio_cb(void *ud, Uint8 *stream, int len)
{
    int16_t *out = (int16_t *)stream;
    int n = len / 2, i;
    unsigned v;
    (void)ud;
    for (i = 0; i < n; i++) {
        int32_t mix = 0;
        for (v = 0; v < PR_VOICE_COUNT; v++) {
            int32_t amp = (int32_t)S.vol[v] * 300;
            if (!amp || !S.freq_q8[v])
                continue;
            if (v == PR_VOICE_NOISE) {
                S.phase[v] += S.freq_q8[v] ? 4000u << 8 : 0u; /* fixed noise rate */
                if (S.phase[v] >= (uint32_t)AUDIO_RATE << 8) {
                    S.phase[v] -= (uint32_t)AUDIO_RATE << 8;
                    S.lfsr = (uint16_t)((S.lfsr >> 1) ^ (-(S.lfsr & 1u) & 0xB400u));
                }
                mix += (S.lfsr & 1u) ? amp : -amp;
            } else {
                /* square wave: phase in Hz*256 units, one period = AUDIO_RATE*256 */
                S.phase[v] += S.freq_q8[v];
                if (S.phase[v] >= (uint32_t)AUDIO_RATE << 8)
                    S.phase[v] -= (uint32_t)AUDIO_RATE << 8;
                mix += S.phase[v] < ((uint32_t)AUDIO_RATE << 7) ? amp : -amp;
            }
        }
        if (mix > 32767)
            mix = 32767;
        if (mix < -32768)
            mix = -32768;
        out[i] = (int16_t)mix;
    }
}

static void sdl_tones(void *user, const pr_tone *c, uint16_t count)
{
    uint16_t i;
    (void)user;
    if (S.audio)
        SDL_LockAudioDevice(S.audio);
    for (i = 0; i < count; i++)
        if (c[i].voice < PR_VOICE_COUNT) {
            S.freq_q8[c[i].voice] = c[i].freq_hz_q8;
            S.vol[c[i].voice] = c[i].volume > 15 ? 15 : c[i].volume;
        }
    if (S.audio)
        SDL_UnlockAudioDevice(S.audio);
}

/* ---------------------------------------------------------------- main */

int main(int argc, char **argv)
{
    pr_core_config cfg = {{NULL}, {NULL}, PR_PIXELS_INDEX8, 1, 0};
    const char *script = NULL, *out_bmp = NULL, *save = "poolrad-save";
    pr_core *core;
    pr_core_status st;
    int i;

    S.zoom = 3;
    S.lfsr = 0xACE1u;
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--scale") && i + 1 < argc)
            cfg.scale = (uint8_t)atoi(argv[++i]);
        else if (!strcmp(argv[i], "--zoom") && i + 1 < argc)
            S.zoom = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--save") && i + 1 < argc)
            save = argv[++i];
        else if (!strcmp(argv[i], "--script") && i + 1 < argc)
            script = argv[++i];
        else if (!strcmp(argv[i], "--out") && i + 1 < argc)
            out_bmp = argv[++i];
        else {
            fprintf(stderr, "usage: %s [--scale N] [--zoom K] [--save DIR] [--script FILE [--out BMP]]\n", argv[0]);
            return 2;
        }
    }
    if (S.zoom < 1 || S.zoom > 8)
        S.zoom = 3;
    S.scripted = script != NULL;

    pr_headless_init(&h, store, sizeof store);
    h.plat.pixel_formats = PR_CAN_INDEX8 | PR_CAN_XRGB8888;
    if (pr_headless_set_dir(&h, PR_AREA_SAVE, save) != 0) {
        fputs("save folder path too long\n", stderr);
        return 2;
    }
    if (!S.scripted) {
        char cmd[PR_HL_PATH_MAX + 16];
        (void)snprintf(cmd, sizeof cmd, "mkdir -p '%s'", save); /* simple; the folder is the user's choice */
        if (system(cmd) != 0)
            fprintf(stderr, "warning: cannot create %s\n", save);
    }
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_AUDIO) != 0 && SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    {
        int w = (int)(PR_FRAME_ORIGINAL_WIDTH * cfg.scale) * S.zoom;
        int hgt = (int)(PR_FRAME_ORIGINAL_HEIGHT * cfg.scale) * S.zoom;
        S.win = SDL_CreateWindow("Pool of Radiance (platform demo)", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                 w, hgt, SDL_WINDOW_RESIZABLE);
        if (S.win)
            S.ren = SDL_CreateRenderer(S.win, -1, S.scripted ? SDL_RENDERER_SOFTWARE : SDL_RENDERER_PRESENTVSYNC);
        if (!S.win || !S.ren) {
            fprintf(stderr, "window: %s\n", SDL_GetError());
            return 1;
        }
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0"); /* nearest: crisp pixels */
    }
    {
        SDL_AudioSpec want, have;
        SDL_zero(want);
        want.freq = AUDIO_RATE;
        want.format = AUDIO_S16SYS;
        want.channels = 1;
        want.samples = 1024;
        want.callback = audio_cb;
        S.audio = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
        if (S.audio)
            SDL_PauseAudioDevice(S.audio, 0);
        else
            fprintf(stderr, "no audio (%s): running silent\n", SDL_GetError());
    }
    S.hl_present = h.plat.present;
    h.plat.present = sdl_present;
    h.plat.tones = sdl_tones;
    if (S.scripted) {
        FILE *f = fopen(script, "rb");
        size_t n;
        int added;
        if (!f) {
            perror(script);
            return 2;
        }
        n = fread(script_text, 1, sizeof script_text - 1u, f);
        fclose(f);
        script_text[n] = '\0';
        added = pr_headless_load_script(&h, script_text);
        if (added < 0) {
            fprintf(stderr, "%s: bad line %d\n", script, -added);
            return 2;
        }
    } else {
        h.plat.poll_event = sdl_poll_event;
        h.plat.ticks_ms = sdl_ticks_ms;
        h.plat.local_time = sdl_local_time;
        h.plat.wait = sdl_wait;
    }

    core = pr_core_init(core_memory, sizeof core_memory, &h.plat, &cfg);
    if (!core) {
        fputs("pr_core_init refused the configuration\n", stderr);
        return 2;
    }
    SDL_StartTextInput();
    st = pr_core_run(core);
    pr_headless_close_all(&h);

    if (S.scripted) {
        uint32_t k;
        printf("status %d, %u frames, %u ms virtual, %u errors\n", (int)st, (unsigned)h.frames,
               (unsigned)h.now_ms, (unsigned)h.errors);
        for (k = 0; k < h.frames && k < PR_HL_MAX_HASHES; k++)
            printf("frame %u %016llx\n", (unsigned)k, (unsigned long long)h.hashes[k]);
        printf("sdl readback: %ld frames checked, %ld pixel mismatches\n", S.checked_frames, S.mismatches);
        if (out_bmp && pr_headless_write_bmp(&h, out_bmp) != 0)
            fprintf(stderr, "cannot write %s\n", out_bmp);
    }
    if (S.audio)
        SDL_CloseAudioDevice(S.audio);
    SDL_Quit();
    return (h.errors || S.mismatches) ? 1 : 0;
}
