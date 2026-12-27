/* SDL3 desktop/browser demo, with the retained SDL2 binding for Switch.
 * Platform services know devices, not the demo's actions. Scripted runs swap
 * in headless input/time but exercise the real SDL texture and renderer. */
#include "sdl_host.h"
#if defined(PR_USE_SDL3)
#include <SDL3/SDL_main.h>
#elif defined(_WIN32)
#include <direct.h>
#else
#include <sys/stat.h>
#endif
#if defined(__EMSCRIPTEN__)
#include <emscripten.h>
#endif

#include "headless.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FRAME_BYTES (PR_FRAME_MAX_WIDTH * PR_FRAME_MAX_HEIGHT * 4u)
static uint8_t store[FRAME_BYTES];
static uint64_t core_memory[(FRAME_BYTES + 65536u) / sizeof(uint64_t)];
static pr_headless recorder;
static char script_text[65536];

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_Event pending;
    int have_pending, have_frame, failed, scripted;
    int width, height;
    uint32_t checked_frames, mismatches;
    uint8_t mouse_buttons, touch_active;
    SDL_FingerID finger;
    const unsigned char *text;
    pr_sdl_pad *pads;
    pr_sdl_sound sound;
    pr_video video;
    pr_input input;
    pr_audio audio;
    pr_time time;
    pr_core *core;
} sdl_app;

static sdl_app app;

static void fail(sdl_app *s, const char *operation)
{
    if (!s->failed)
        fprintf(stderr, "%s: %s\n", operation, SDL_GetError());
    s->failed = 1;
}

static int output_rect(sdl_app *s, SDL_Rect *r, int *zoom, int *w, int *h)
{
    int sx, sy;
#if defined(PR_USE_SDL3)
    if (!SDL_GetRenderOutputSize(s->renderer, w, h))
#else
    if (SDL_GetRendererOutputSize(s->renderer, w, h) != 0)
#endif
        return 0;
    sx = *w / s->width;
    sy = *h / s->height;
    *zoom = sx < sy ? sx : sy;
    if (*zoom < 1)
        *zoom = 1;
    r->w = s->width * *zoom;
    r->h = s->height * *zoom;
    r->x = (*w - r->w) / 2;
    r->y = (*h - r->h) / 2;
    return 1;
}

static uint32_t pixel(const pr_frame *f, int x, int y)
{
    const uint8_t *row = (const uint8_t *)f->pixels + (size_t)y * f->pitch;
    if (f->format == PR_PIXELS_XRGB8888) {
        uint32_t rgb;
        memcpy(&rgb, row + (size_t)x * sizeof rgb, sizeof rgb);
        return rgb & 0xffffffu;
    }
    if (row[x] < f->palette_count) {
        const pr_rgb *p = &f->palette[row[x]];
        return (uint32_t)p->r << 16 | (uint32_t)p->g << 8 | p->b;
    }
    return 0;
}

static void check_readback(sdl_app *s, const SDL_Rect *r, int zoom, const pr_frame *f)
{
    SDL_Surface *image;
    int x, y;
#if defined(PR_USE_SDL3)
    SDL_Surface *raw = SDL_RenderReadPixels(s->renderer, r);
    image = raw ? SDL_ConvertSurface(raw, SDL_PIXELFORMAT_ARGB8888) : NULL;
    if (raw)
        SDL_DestroySurface(raw);
#else
    image = SDL_CreateRGBSurfaceWithFormat(0, r->w, r->h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (image && SDL_RenderReadPixels(s->renderer, r, SDL_PIXELFORMAT_ARGB8888,
                                     image->pixels, image->pitch) != 0) {
        SDL_FreeSurface(image);
        image = NULL;
    }
#endif
    if (!image) {
        fail(s, "renderer readback");
        return;
    }
    if (image->w != r->w || image->h != r->h) {
        fail(s, "unexpected readback dimensions");
    } else {
        for (y = 0; y < s->height; ++y) {
            const uint8_t *row = (const uint8_t *)image->pixels +
                (size_t)(y * zoom + zoom / 2) * (size_t)image->pitch;
            for (x = 0; x < s->width; ++x) {
                uint32_t got;
                memcpy(&got, row + (size_t)(x * zoom + zoom / 2) * sizeof got, sizeof got);
                if ((got & 0xffffffu) != pixel(f, x, y))
                    ++s->mismatches;
            }
        }
        ++s->checked_frames;
    }
#if defined(PR_USE_SDL3)
    SDL_DestroySurface(image);
#else
    SDL_FreeSurface(image);
#endif
}

static void draw(sdl_app *s, const pr_frame *verify)
{
    SDL_Rect r;
    int zoom, w, h;
    if (!s->have_frame || s->failed)
        return;
    if (!output_rect(s, &r, &zoom, &w, &h)) {
        fail(s, "render output size");
        return;
    }
#if defined(PR_USE_SDL3)
    {
        SDL_FRect rect = {(float)r.x, (float)r.y, (float)r.w, (float)r.h};
        if (!SDL_SetRenderDrawColor(s->renderer, 0, 0, 0, 255) || !SDL_RenderClear(s->renderer) ||
            !SDL_RenderTexture(s->renderer, s->texture, NULL, &rect)) {
            fail(s, "render texture");
            return;
        }
    }
#else
    if (SDL_SetRenderDrawColor(s->renderer, 0, 0, 0, 255) != 0 || SDL_RenderClear(s->renderer) != 0 ||
        SDL_RenderCopy(s->renderer, s->texture, NULL, &r) != 0) {
        fail(s, "render texture");
        return;
    }
#endif
    /* SDL readback refers to the current render target, not the displayed LCD. */
    if (verify)
        check_readback(s, &r, zoom, verify);
#if defined(PR_USE_SDL3)
    if (!SDL_RenderPresent(s->renderer))
        fail(s, "present window");
#else
    SDL_RenderPresent(s->renderer);
#endif
}

static void present(void *user, const pr_frame *f)
{
    sdl_app *s = user;
    void *texture_pixels;
    int pitch, x, y;
    if (s->scripted) {
        uint32_t errors = recorder.errors;
        recorder.video.present(recorder.video.user, f);
        if (recorder.errors != errors) {
            fail(s, "invalid scripted frame");
            return;
        }
    }
    if (f->width != s->width || f->height != s->height) {
        fail(s, "unexpected frame size");
        return;
    }
#if defined(PR_USE_SDL3)
    if (!SDL_LockTexture(s->texture, NULL, &texture_pixels, &pitch))
#else
    if (SDL_LockTexture(s->texture, NULL, &texture_pixels, &pitch) != 0)
#endif
    {
        fail(s, "lock texture");
        return;
    }
    for (y = 0; y < s->height; ++y) {
        uint8_t *row = (uint8_t *)texture_pixels + (size_t)y * (size_t)pitch;
        for (x = 0; x < s->width; ++x) {
            uint32_t argb = 0xff000000u | pixel(f, x, y);
            memcpy(row + (size_t)x * sizeof argb, &argb, sizeof argb);
        }
    }
    SDL_UnlockTexture(s->texture);
    s->have_frame = 1;
    draw(s, s->scripted ? f : NULL);
}

static uint16_t key_code(SDL_Keycode key)
{
    if (key >= 0x20 && key <= 0x7e)
        return (uint16_t)key;
    switch (key) {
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
        return key >= SDLK_F1 && key <= SDLK_F10 ? (uint16_t)(PR_KEY_F1 + (key - SDLK_F1)) : 0;
    }
}

static int16_t coordinate(float p)
{
    int n;
    if (p <= -32768.0f)
        return INT16_MIN;
    if (p >= 32767.0f)
        return INT16_MAX;
    n = (int)p;
    return (int16_t)(n - ((float)n > p));
}

static int pointer(sdl_app *s, pr_event *out, float x, float y, int normalized)
{
    SDL_Rect r;
    int w, h, ww, wh, zoom;
    if (!output_rect(s, &r, &zoom, &w, &h))
        return 0;
    SDL_GetWindowSize(s->window, &ww, &wh);
    if (ww <= 0 || wh <= 0)
        return 0;
    out->type = PR_EVENT_POINTER;
    out->x = coordinate((x * (float)w / (normalized ? 1.0f : (float)ww) - (float)r.x) / (float)zoom);
    out->y = coordinate((y * (float)h / (normalized ? 1.0f : (float)wh) - (float)r.y) / (float)zoom);
    return 1;
}

/* Take one scalar from the SDL event before polling the next raw event. */
static uint32_t next_scalar(const unsigned char **cursor)
{
    const unsigned char *p = *cursor;
    uint32_t c = *p++, min;
    unsigned more;
    if (c < 0x80u) {
        *cursor = p;
        return c;
    }
    if (c >= 0xc2u && c <= 0xdfu) { more = 1; min = 0x80; c &= 0x1f; }
    else if (c >= 0xe0u && c <= 0xefu) { more = 2; min = 0x800; c &= 0xf; }
    else if (c >= 0xf0u && c <= 0xf4u) { more = 3; min = 0x10000; c &= 7; }
    else { *cursor = p; return 0xfffd; }
    while (more--) {
        if ((*p & 0xc0u) != 0x80u) {
            *cursor = p;
            return 0xfffd;
        }
        c = (c << 6) | (*p++ & 0x3fu);
    }
    *cursor = p;
    return c < min || c > 0x10ffffu || (c >= 0xd800u && c <= 0xdfffu) ? 0xfffdu : c;
}

static int events(sdl_app *s, const SDL_Event *event, pr_event *out)
{
    switch (event->type) {
    case PR_SDLEV(QUIT, QUIT):
#if defined(PR_USE_SDL3)
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
#endif
        out->type = PR_EVENT_QUIT;
        return 1;
#if defined(PR_USE_SDL3)
    case SDL_EVENT_WINDOW_EXPOSED:
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        draw(s, NULL);
        return 0;
#else
    case SDL_WINDOWEVENT:
        if (event->window.event == SDL_WINDOWEVENT_CLOSE) {
            out->type = PR_EVENT_QUIT;
            return 1;
        }
        if (event->window.event == SDL_WINDOWEVENT_EXPOSED || event->window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
            draw(s, NULL);
        return 0;
#endif
    case PR_SDLEV(KEYDOWN, KEY_DOWN):
    case PR_SDLEV(KEYUP, KEY_UP): {
#if defined(PR_USE_SDL3)
        SDL_Keymod m = event->key.mod;
        SDL_Keycode key = event->key.key;
        out->mods = (uint8_t)(((m & SDL_KMOD_SHIFT) ? PR_MOD_SHIFT : 0) |
                     ((m & SDL_KMOD_CTRL) ? PR_MOD_CTRL : 0) | ((m & SDL_KMOD_ALT) ? PR_MOD_ALT : 0));
#else
        Uint16 m = event->key.keysym.mod;
        SDL_Keycode key = event->key.keysym.sym;
        out->mods = (uint8_t)(((m & KMOD_SHIFT) ? PR_MOD_SHIFT : 0) |
                     ((m & KMOD_CTRL) ? PR_MOD_CTRL : 0) | ((m & KMOD_ALT) ? PR_MOD_ALT : 0));
#endif
        out->type = PR_EVENT_KEY;
        out->key = key_code(key);
        out->down = event->type == PR_SDLEV(KEYDOWN, KEY_DOWN);
        return out->key != 0;
    }
    case PR_SDLEV(TEXTINPUT, TEXT_INPUT):
        s->text = (const unsigned char *)event->text.text;
        return 0;
    case PR_SDLEV(MOUSEMOTION, MOUSE_MOTION):
        if (event->motion.which == SDL_TOUCH_MOUSEID)
            return 0;
        out->buttons = s->mouse_buttons;
        return pointer(s, out, (float)event->motion.x, (float)event->motion.y, 0);
    case PR_SDLEV(MOUSEBUTTONDOWN, MOUSE_BUTTON_DOWN):
    case PR_SDLEV(MOUSEBUTTONUP, MOUSE_BUTTON_UP): {
        uint8_t b = event->button.button;
        uint8_t bit = b == SDL_BUTTON_LEFT ? 1 : b == SDL_BUTTON_RIGHT ? 2 : b == SDL_BUTTON_MIDDLE ? 4 : 0;
        if (!bit || event->button.which == SDL_TOUCH_MOUSEID)
            return 0;
        out->down = event->type == PR_SDLEV(MOUSEBUTTONDOWN, MOUSE_BUTTON_DOWN);
        s->mouse_buttons = out->down ? (uint8_t)(s->mouse_buttons | bit) : (uint8_t)(s->mouse_buttons & ~bit);
        out->buttons = s->mouse_buttons;
        out->button = bit;
        return pointer(s, out, (float)event->button.x, (float)event->button.y, 0);
    }
    case PR_SDLEV(FINGERDOWN, FINGER_DOWN):
    case PR_SDLEV(FINGERUP, FINGER_UP):
    case PR_SDLEV(FINGERMOTION, FINGER_MOTION):
#if defined(PR_USE_SDL3)
    case SDL_EVENT_FINGER_CANCELED:
#endif
    {
#if defined(PR_USE_SDL3)
        SDL_FingerID id = event->tfinger.fingerID;
#else
        SDL_FingerID id = event->tfinger.fingerId;
#endif
        int start = event->type == PR_SDLEV(FINGERDOWN, FINGER_DOWN);
        int move = event->type == PR_SDLEV(FINGERMOTION, FINGER_MOTION);
        if (start) {
            if (s->touch_active)
                return 0;
            s->touch_active = 1;
            s->finger = id;
        } else if (!s->touch_active || s->finger != id) {
            return 0;
        } else if (!move) {
            s->touch_active = 0;
        }
        out->pointer = PR_POINTER_TOUCH;
        out->button = (uint16_t)!move;
        out->down = (uint8_t)start;
        out->buttons = s->touch_active;
        return pointer(s, out, event->tfinger.x, event->tfinger.y, 1);
    }
    default:
        return pr_sdl_pad_event(&s->pads, event, out);
    }
}

static int poll_event(void *user, pr_event *out)
{
    sdl_app *s = user;
    for (;;) {
        memset(out, 0, sizeof *out);
        if (s->failed) {
            out->type = PR_EVENT_QUIT;
            return 1;
        }
        if (s->text && *s->text) {
            out->type = PR_EVENT_TEXT;
            out->codepoint = next_scalar(&s->text);
            return 1;
        }
        s->text = NULL;
        if (s->have_pending)
            s->have_pending = 0;
        else if (!SDL_PollEvent(&s->pending))
            return 0;
        if (events(s, &s->pending, out))
            return 1;
    }
}

static int text_input(void *user, int enabled)
{
    sdl_app *s = user;
#if defined(PR_USE_SDL3)
    return enabled ? SDL_StartTextInput(s->window) : SDL_StopTextInput(s->window);
#else
    (void)s;
    if (enabled)
        SDL_StartTextInput();
    else
        SDL_StopTextInput();
    return 1;
#endif
}

static uint32_t ticks_ms(void *user)
{
    (void)user;
    return (uint32_t)SDL_GetTicks();
}

static void local_time(void *user, pr_clock *out)
{
    time_t t = time(NULL);
    const struct tm *tm = localtime(&t);
    (void)user;
    *out = (pr_clock){0};
    if (tm) {
        out->hour = (uint8_t)tm->tm_hour;
        out->minute = (uint8_t)tm->tm_min;
        out->second = (uint8_t)tm->tm_sec;
    }
}

#if !defined(__EMSCRIPTEN__)
#if defined(PR_SDL_TEST_NATIVE)
/* Native test targets run the same main and core with a real SDL queue. The
 * fixture observes lifecycle and injects a quit at a timed-wait boundary. */
int pr_sdl_test_wait_timeout(SDL_Event *event, int ms);
void pr_sdl_test_ready(const pr_plat *plat);
void pr_sdl_test_finished(pr_core_status status);
#endif

static int wait_timeout(SDL_Event *event, int ms)
{
#if defined(PR_SDL_TEST_NATIVE)
    return pr_sdl_test_wait_timeout(event, ms);
#else
    return SDL_WaitEventTimeout(event, ms);
#endif
}

static void wait_event(void *user, uint32_t deadline, unsigned flags)
{
    sdl_app *s = user;
    int32_t left = -1;
    if (s->failed || ((flags & PR_WAIT_INPUT) && (s->have_pending || (s->text && *s->text))))
        return;
    if (flags & PR_WAIT_UNTIL) {
        left = (int32_t)(deadline - ticks_ms(user));
        if (left <= 0)
            return;
    }
    if (flags & PR_WAIT_INPUT) {
        s->have_pending = left < 0 ? SDL_WaitEvent(&s->pending) : wait_timeout(&s->pending, left);
        if (left < 0 && !s->have_pending)
            fail(s, "wait for input");
    } else if (left > 0) {
        SDL_Delay((uint32_t)left);
    }
}
#endif

static int window_open(sdl_app *s, int zoom)
{
    int w = s->width * zoom, h = s->height * zoom;
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
#if defined(PR_USE_SDL3)
    if (!SDL_Init(SDL_INIT_VIDEO))
        return 0;
    (void)SDL_InitSubSystem(SDL_INIT_GAMEPAD);
    s->window = SDL_CreateWindow("Poolrad platform demo", w, h, SDL_WINDOW_RESIZABLE);
    if (s->window)
        s->renderer = SDL_CreateRenderer(s->window, s->scripted ? "software" : NULL);
#else
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        return 0;
    (void)SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);
    s->window = SDL_CreateWindow("Poolrad platform demo", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                 w, h, SDL_WINDOW_RESIZABLE);
    if (s->window) {
        s->renderer = SDL_CreateRenderer(s->window, -1,
                                         s->scripted ? SDL_RENDERER_SOFTWARE : SDL_RENDERER_PRESENTVSYNC);
        if (!s->renderer && !s->scripted)
            s->renderer = SDL_CreateRenderer(s->window, -1, SDL_RENDERER_SOFTWARE);
    }
#endif
    if (!s->renderer)
        return 0;
    s->texture = SDL_CreateTexture(s->renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                   s->width, s->height);
    if (!s->texture)
        return 0;
#if defined(PR_USE_SDL3)
    (void)SDL_StopTextInput(s->window);
    return SDL_SetTextureScaleMode(s->texture, SDL_SCALEMODE_NEAREST);
#else
    SDL_StopTextInput();
    return SDL_SetTextureScaleMode(s->texture, SDL_ScaleModeNearest) == 0;
#endif
}

static void shutdown_app(sdl_app *s)
{
    pr_headless_close_all(&recorder);
    pr_sdl_audio_close(&s->sound);
    pr_sdl_pad_close_all(&s->pads);
    if (s->texture)
        SDL_DestroyTexture(s->texture);
    if (s->renderer)
        SDL_DestroyRenderer(s->renderer);
    if (s->window)
        SDL_DestroyWindow(s->window);
    SDL_Quit();
}

#if defined(__EMSCRIPTEN__)
static void web_frame(void *user)
{
    sdl_app *s = user;
    pr_wake wake;
    if (pr_core_step(s->core, &wake) != PR_CORE_WAITING || s->failed) {
        emscripten_cancel_main_loop();
        shutdown_app(s);
    }
}
#else
static int create_save_root(const char *path)
{
#if defined(PR_USE_SDL3)
    return SDL_CreateDirectory(path);
#elif defined(_WIN32)
    return _mkdir(path) == 0 || errno == EEXIST;
#else
    return mkdir(path, 0777) == 0 || errno == EEXIST;
#endif
}
#endif

static int number(const char *s, int max, int *out)
{
    char *end;
    long n = strtol(s, &end, 10);
    if (end == s || *end || n < 1 || n > max)
        return 0;
    *out = (int)n;
    return 1;
}

static int load_script(const char *path)
{
    FILE *f = fopen(path, "rb");
    size_t n;
    int ok, parsed;
    if (!f) {
        perror(path);
        return 0;
    }
    n = fread(script_text, 1, sizeof script_text - 1u, f);
    ok = fgetc(f) == EOF && !ferror(f) && !memchr(script_text, '\0', n);
    fclose(f);
    if (!ok) {
        fprintf(stderr, "%s: unreadable or too large for the demo script buffer\n", path);
        return 0;
    }
    script_text[n] = '\0';
    parsed = pr_headless_load_script(&recorder, script_text);
    if (parsed < 0)
        fprintf(stderr, "%s: bad line %d\n", path, -parsed);
    return parsed >= 0;
}

int main(int argc, char **argv)
{
    sdl_app *s = &app;
    pr_core_config cfg = {.pixel_format = PR_PIXELS_INDEX8, .scale = 1};
    const char *script = NULL, *bmp = NULL, *save = "poolrad-save";
    int i, scale = 1, zoom = 3;
    pr_core_status status;
    uint32_t f;
    for (i = 1; i < argc; ++i) {
        if (i + 1 < argc && !strcmp(argv[i], "--scale") && number(argv[i + 1], 4, &scale))
            ++i;
        else if (i + 1 < argc && !strcmp(argv[i], "--zoom") && number(argv[i + 1], 8, &zoom))
            ++i;
        else if (i + 1 < argc && !strcmp(argv[i], "--script"))
            script = argv[++i];
        else if (i + 1 < argc && !strcmp(argv[i], "--out"))
            bmp = argv[++i];
        else if (i + 1 < argc && !strcmp(argv[i], "--save"))
            save = argv[++i];
        else {
            fprintf(stderr, "usage: %s [--scale 1..4] [--zoom 1..8] [--save DIR] [--script FILE [--out BMP]]\n",
                    argv[0]);
            return 2;
        }
    }
    cfg.scale = (uint8_t)scale;
    s->width = (int)PR_FRAME_ORIGINAL_WIDTH * scale;
    s->height = (int)PR_FRAME_ORIGINAL_HEIGHT * scale;
    s->scripted = script != NULL;
    pr_headless_init(&recorder, store, sizeof store);
    if (pr_headless_set_dir(&recorder, PR_AREA_SAVE, save) || (script && !load_script(script)))
        return 2;
    if (!window_open(s, zoom)) {
        fail(s, "open SDL window");
        shutdown_app(s);
        return 1;
    }
    s->video = (pr_video){.user = s, .pixel_formats = PR_CAN_INDEX8 | PR_CAN_XRGB8888, .present = present};
    recorder.plat.video = &s->video;
    if (!s->scripted) {
        s->input = (pr_input){s, poll_event, text_input};
        s->time = (pr_time){.user = s, .ticks_ms = ticks_ms, .local_time = local_time};
#if defined(__EMSCRIPTEN__)
        recorder.plat.storage = NULL; /* no durable save filesystem in this demo */
#else
        s->time.wait = wait_event;
        if (!create_save_root(save)) {
            fprintf(stderr, "cannot create save directory: %s\n", save);
            recorder.plat.storage = NULL;
        }
#endif
        recorder.plat.input = &s->input;
        recorder.plat.time = &s->time;
#if defined(PR_USE_SDL3)
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) && pr_sdl_audio_open(&s->sound, &s->audio))
#else
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) == 0 && pr_sdl_audio_open(&s->sound, &s->audio))
#endif
            recorder.plat.audio = &s->audio;
        else
            recorder.plat.audio = NULL;
    } else {
        recorder.plat.audio = NULL; /* exercise optional services in the parity run */
    }
    s->core = pr_core_init(core_memory, sizeof core_memory, &recorder.plat, &cfg);
    if (!s->core) {
        shutdown_app(s);
        return 2;
    }
#if defined(__EMSCRIPTEN__)
    if (!s->scripted) {
        emscripten_set_main_loop_arg(web_frame, s, 0, 1);
        return 0;
    }
#endif
#if defined(PR_SDL_TEST_NATIVE)
    pr_sdl_test_ready(&recorder.plat);
#endif
    status = pr_core_run(s->core);
    if (s->scripted) {
        printf("status %d, %u frames, %llu ms virtual, %u errors\n", (int)status,
               (unsigned)recorder.frames, (unsigned long long)recorder.now_ms, (unsigned)recorder.errors);
        for (f = 0; f < recorder.frames && f < PR_HL_MAX_HASHES; ++f)
            printf("frame %u %016llx\n", (unsigned)f, (unsigned long long)recorder.hashes[f]);
        printf("SDL render target: %u frames checked, %u pixel mismatches\n",
               (unsigned)s->checked_frames, (unsigned)s->mismatches);
        if (bmp && pr_headless_write_bmp(&recorder, bmp))
            s->failed = 1;
        if (s->checked_frames != recorder.frames)
            s->failed = 1;
    }
    shutdown_app(s);
#if defined(PR_SDL_TEST_NATIVE)
    pr_sdl_test_finished(status);
#endif
    return s->failed || recorder.errors || s->mismatches ||
           (status != PR_CORE_EXIT && status != PR_CORE_QUIT) ? 1 : 0;
}
