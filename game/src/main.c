#define _XOPEN_SOURCE 700
#include "device.h"
#include "headless.h"

#if defined(PR_USE_SDL2) || defined(PR_USE_SDL3)
#include "sdl_host.h"
#endif

#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

extern void poolrad_core_set_options(const struct dev_options *opts);

static uint8_t g_frame_store[DEV_SCREEN_WIDTH * DEV_SCREEN_HEIGHT * 4u];
static uint8_t g_core_memory[131072u];
static pr_headless g_headless;

/* Print command-line usage instructions. */
static void print_usage(const char *prog)
{
    fprintf(stderr,
            "Usage: %s --game DIR --save DIR [options]\n"
            "Options:\n"
            "  --game DIR             Folder containing player's Pool of Radiance files\n"
            "  --save DIR             Separate writable directory for saves and dumps\n"
            "  --headless             Run without a window using the headless backend\n"
            "  --script FILE          Timed input script (headless backend syntax)\n"
            "  --keys STR             Queue simple scripted key sequence (e.g. \" \\r\")\n"
            "  --ticks N              Stop and dump picture after N virtual timer ticks\n"
            "  --dump NAME            Write a .ppm or .png under --save\n"
            "  --dump-milestones      Write milestone pictures under --save\n"
            "  --skip-title           Skip the title screen\n"
            "  --zoom N               Window zoom factor for SDL (default 3)\n",
            prog);
}

/* Resolve both directories before the DOS core changes working directory.
 * Reserve half of each fixed DOS path buffer for a separator and filename. */
static bool directory(const char *arg, char *out)
{
    if (!arg || !*arg)
        return false;
    char *path = realpath(arg, NULL);
    if (!path)
        return false;
    struct stat st;
    bool ok = strlen(path) < DEV_PATH_MAX / 2 && strcmp(path, "/") != 0 &&
              stat(path, &st) == 0 && S_ISDIR(st.st_mode);
    if (ok)
        strcpy(out, path);
    free(path);
    return ok;
}

static bool contains_dir(const char *parent, const char *other)
{
    size_t n = strlen(parent);
    return strncmp(parent, other, n) == 0 && (other[n] == '/' || other[n] == '\0');
}

/* Add a simple key sequence string to the headless backend at spaced intervals. */
static void add_key_string_to_headless(pr_headless *h, const char *keys)
{
    uint64_t at_ms = 600;
    for (const char *p = keys; *p; p++) {
        uint16_t key = (uint8_t)*p;
        if (*p == '\\' && p[1] == 'r') {
            key = PR_KEY_ENTER;
            p++;
        } else if (*p == '\\' && p[1] == 'n') {
            key = PR_KEY_ENTER;
            p++;
        } else if (*p == '\\' && p[1] == 'e') {
            key = PR_KEY_ESCAPE;
            p++;
        } else if (*p == '\\' && p[1] == 'u') {
            key = PR_KEY_UP;
            p++;
        } else if (*p == '\\' && p[1] == 'd') {
            key = PR_KEY_DOWN;
            p++;
        } else if (*p == '\\' && p[1] == 'l') {
            key = PR_KEY_LEFT;
            p++;
        } else if (*p == '\\' && p[1] == 'R') {
            key = PR_KEY_RIGHT;
            p++;
        }
        pr_headless_add_key(h, at_ms, key, 0);
        at_ms += 600;
    }
}

/* Load a text script file into the headless backend. */
static int load_script_file(pr_headless *h, const char *path)
{
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        fprintf(stderr, "Cannot open script file: %s\n", path);
        return -1;
    }
    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (sz < 0 || sz > 65535) {
        fclose(fp);
        return -1;
    }
    char *buf = malloc((size_t)sz + 1);
    if (!buf) {
        fclose(fp);
        return -1;
    }
    size_t got = fread(buf, 1, (size_t)sz, fp);
    fclose(fp);
    buf[got] = '\0';
    int rc = pr_headless_load_script(h, buf);
    free(buf);
    /* The headless parser returns an event count, or a negative line number. */
    if (rc < 0) {
        fprintf(stderr, "Invalid script syntax in %s at line %d\n", path, -rc);
        return -1;
    }
    return 0;
}

#if defined(PR_USE_SDL2) || defined(PR_USE_SDL3)
struct sdl_host_state {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    pr_sdl_pad *pads;
    pr_sdl_sound sound;
    pr_video video;
    pr_input input;
    pr_audio audio;
    pr_time time;
    pr_plat plat;
    uint32_t rgba[DEV_SCREEN_WIDTH * DEV_SCREEN_HEIGHT];
};

static struct sdl_host_state g_sdl;

/* Present an INDEX8 pr_frame into the SDL streaming texture. */
static void sdl_present(void *user, const pr_frame *frame)
{
    struct sdl_host_state *s = (struct sdl_host_state *)user;
    if (!s || !s->texture || !s->renderer || !frame || !frame->pixels)
        return;

    const uint8_t *px = (const uint8_t *)frame->pixels;
    for (uint16_t y = 0; y < frame->height && y < DEV_SCREEN_HEIGHT; y++) {
        const uint8_t *row = px + (size_t)y * frame->pitch;
        for (uint16_t x = 0; x < frame->width && x < DEV_SCREEN_WIDTH; x++) {
            uint8_t idx = row[x];
            pr_rgb c = (frame->palette && idx < frame->palette_count)
                ? frame->palette[idx]
                : (pr_rgb){ 0, 0, 0 };
            s->rgba[(size_t)y * DEV_SCREEN_WIDTH + x] =
                0xFF000000u | ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | c.b;
        }
    }
    SDL_UpdateTexture(s->texture, NULL, s->rgba, DEV_SCREEN_WIDTH * 4);
    SDL_RenderClear(s->renderer);
#if defined(PR_USE_SDL3)
    SDL_RenderTexture(s->renderer, s->texture, NULL, NULL);
#else
    SDL_RenderCopy(s->renderer, s->texture, NULL, NULL);
#endif
    SDL_RenderPresent(s->renderer);
}

/* Map an SDL keycode to a neutral pr_key. */
static uint16_t map_sdl_key(SDL_Keycode key)
{
    if (key >= 0x20 && key <= 0x7E)
        return (uint16_t)key;
    switch (key) {
    case SDLK_RETURN:    return PR_KEY_ENTER;
    case SDLK_ESCAPE:    return PR_KEY_ESCAPE;
    case SDLK_BACKSPACE: return PR_KEY_BACKSPACE;
    case SDLK_TAB:       return PR_KEY_TAB;
    case SDLK_UP:        return PR_KEY_UP;
    case SDLK_DOWN:      return PR_KEY_DOWN;
    case SDLK_LEFT:      return PR_KEY_LEFT;
    case SDLK_RIGHT:     return PR_KEY_RIGHT;
    case SDLK_HOME:      return PR_KEY_HOME;
    case SDLK_END:       return PR_KEY_END;
    case SDLK_PAGEUP:    return PR_KEY_PAGE_UP;
    case SDLK_PAGEDOWN:  return PR_KEY_PAGE_DOWN;
    case SDLK_DELETE:    return PR_KEY_DELETE;
    default:             return PR_KEY_NONE;
    }
}

/* Poll one neutral pr_event from SDL. */
static int sdl_poll_event(void *user, pr_event *out)
{
    struct sdl_host_state *s = (struct sdl_host_state *)user;
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == PR_SDLEV(QUIT, QUIT)) {
            memset(out, 0, sizeof(*out));
            out->type = PR_EVENT_QUIT;
            return 1;
        }
        if (ev.type == PR_SDLEV(KEYDOWN, KEY_DOWN)) {
            memset(out, 0, sizeof(*out));
            out->type = PR_EVENT_KEY;
            out->down = 1;
#if defined(PR_USE_SDL3)
            out->key = map_sdl_key(ev.key.key);
            if (ev.key.mod & SDL_KMOD_CTRL) out->mods |= PR_MOD_CTRL;
            if (ev.key.mod & SDL_KMOD_SHIFT) out->mods |= PR_MOD_SHIFT;
            if (ev.key.mod & SDL_KMOD_ALT) out->mods |= PR_MOD_ALT;
#else
            out->key = map_sdl_key(ev.key.keysym.sym);
            if (ev.key.keysym.mod & KMOD_CTRL) out->mods |= PR_MOD_CTRL;
            if (ev.key.keysym.mod & KMOD_SHIFT) out->mods |= PR_MOD_SHIFT;
            if (ev.key.keysym.mod & KMOD_ALT) out->mods |= PR_MOD_ALT;
#endif
            if (out->key != PR_KEY_NONE)
                return 1;
        }
        if (pr_sdl_pad_event(&s->pads, &ev, out))
            return 1;
    }
    return 0;
}

/* Return SDL monotonic milliseconds. */
static uint32_t sdl_ticks_ms(void *user)
{
    (void)user;
    return (uint32_t)SDL_GetTicks();
}

/* Wait until deadline_ms without busy-looping. */
static void sdl_wait(void *user, uint32_t deadline_ms, unsigned flags)
{
    (void)user;
    (void)flags;
    uint32_t now = (uint32_t)SDL_GetTicks();
    int32_t rem = (int32_t)(deadline_ms - now);
    if (rem > 0)
        SDL_Delay((uint32_t)rem);
}

/* Read host local time for DOS clock and RNG seeding. */
static void sdl_local_time(void *user, pr_clock *out)
{
    (void)user;
    if (!out)
        return;
    *out = (pr_clock){ 12, 0, 0, 0 };

    /* SDL ticks and wall seconds roll over at different times. Use one sample. */
#if defined(TIME_UTC) && (!defined(__APPLE__) || __MAC_OS_X_VERSION_MIN_REQUIRED >= 101500)
    struct timespec sample;
    if (timespec_get(&sample, TIME_UTC) != TIME_UTC)
        return;
    time_t now = sample.tv_sec;
    uint8_t hundredths = (uint8_t)(sample.tv_nsec / 10000000L);
#else
    time_t now = time(NULL);
    if (now == (time_t)-1)
        return;
    uint8_t hundredths = 0;
#endif
    struct tm *lt = localtime(&now);
    if (!lt)
        return;
    out->hour = (uint8_t)lt->tm_hour;
    out->minute = (uint8_t)lt->tm_min;
    out->second = (uint8_t)lt->tm_sec;
    out->hundredths = hundredths;
}

/* Run the core inside an SDL2 or SDL3 window. */
static int run_sdl(const struct dev_options *opts, int zoom)
{
    if (zoom < 1) zoom = 1;
    if (zoom > 8) zoom = 8;
#if defined(PR_USE_SDL3)
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
#else
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) != 0) {
#endif
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

#ifndef POOLRAD_BUILD_VERSION
#define POOLRAD_BUILD_VERSION "dev"
#endif

    memset(&g_sdl, 0, sizeof(g_sdl));
#if defined(PR_USE_SDL3)
    g_sdl.window = SDL_CreateWindow("Pool of Radiance (" POOLRAD_BUILD_VERSION ")",
                                    DEV_SCREEN_WIDTH * zoom, DEV_SCREEN_HEIGHT * zoom, 0);
    g_sdl.renderer = g_sdl.window ? SDL_CreateRenderer(g_sdl.window, NULL) : NULL;
#else
    g_sdl.window = SDL_CreateWindow("Pool of Radiance (" POOLRAD_BUILD_VERSION ")",
                                    SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                    DEV_SCREEN_WIDTH * zoom, DEV_SCREEN_HEIGHT * zoom,
                                    SDL_WINDOW_RESIZABLE);
    g_sdl.renderer = g_sdl.window
        ? SDL_CreateRenderer(g_sdl.window, -1, SDL_RENDERER_ACCELERATED)
        : NULL;
    if (!g_sdl.renderer && g_sdl.window)
        g_sdl.renderer = SDL_CreateRenderer(g_sdl.window, -1, SDL_RENDERER_SOFTWARE);
    if (g_sdl.renderer)
        SDL_RenderSetLogicalSize(g_sdl.renderer, DEV_SCREEN_WIDTH, DEV_SCREEN_HEIGHT);
#endif
    if (!g_sdl.renderer) {
        fprintf(stderr, "SDL window/renderer failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    g_sdl.texture = SDL_CreateTexture(g_sdl.renderer, SDL_PIXELFORMAT_ARGB8888,
                                      SDL_TEXTUREACCESS_STREAMING,
                                      DEV_SCREEN_WIDTH, DEV_SCREEN_HEIGHT);

    g_sdl.video = (pr_video){ .user = &g_sdl, .pixel_formats = PR_CAN_INDEX8, .present = sdl_present };
    g_sdl.input = (pr_input){ .user = &g_sdl, .poll_event = sdl_poll_event };
    g_sdl.time = (pr_time){ .user = &g_sdl, .ticks_ms = sdl_ticks_ms, .wait = sdl_wait, .local_time = sdl_local_time };
    bool have_audio = pr_sdl_audio_open(&g_sdl.sound, &g_sdl.audio) != 0;
    g_sdl.plat = (pr_plat){
        .api_version = PR_PLAT_API_VERSION,
        .video = &g_sdl.video,
        .input = &g_sdl.input,
        .audio = have_audio ? &g_sdl.audio : NULL,
        .time = &g_sdl.time
    };

    poolrad_core_set_options(opts);
    pr_core_config cfg;
    memset(&cfg, 0, sizeof(cfg));
    cfg.pixel_format = PR_PIXELS_INDEX8;
    cfg.scale = 1;
    pr_core *core = pr_core_init(g_core_memory, sizeof(g_core_memory), &g_sdl.plat, &cfg);
    pr_core_status st = core ? pr_core_run(core) : PR_CORE_ERROR;

    pr_sdl_pad_close_all(&g_sdl.pads);
    if (have_audio)
        pr_sdl_audio_close(&g_sdl.sound);
    if (g_sdl.texture) SDL_DestroyTexture(g_sdl.texture);
    if (g_sdl.renderer) SDL_DestroyRenderer(g_sdl.renderer);
    if (g_sdl.window) SDL_DestroyWindow(g_sdl.window);
    SDL_Quit();
    return (st == PR_CORE_OK || st == PR_CORE_EXIT || st == PR_CORE_QUIT) ? 0 : 1;
}
#endif

/* Program entry point: parse options and run via headless or SDL pr_plat adapter. */
int main(int argc, char **argv)
{
    struct dev_options opts;
    memset(&opts, 0, sizeof(opts));
    const char *game_arg = NULL;
    const char *save_arg = NULL;
    const char *script_arg = NULL;
    const char *keys_arg = NULL;
    const char *dump_arg = NULL;
    bool milestones = false;
    int zoom = 3;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--game") == 0 && i + 1 < argc) {
            game_arg = argv[++i];
        } else if (strcmp(argv[i], "--save") == 0 && i + 1 < argc) {
            save_arg = argv[++i];
        } else if (strcmp(argv[i], "--headless") == 0) {
            opts.headless = true;
        } else if (strcmp(argv[i], "--script") == 0 && i + 1 < argc) {
            script_arg = argv[++i];
        } else if (strcmp(argv[i], "--keys") == 0 && i + 1 < argc) {
            keys_arg = argv[++i];
        } else if (strcmp(argv[i], "--ticks") == 0 && i + 1 < argc) {
            opts.max_ticks = (uint32_t)strtoul(argv[++i], NULL, 10);
            opts.stop_at_max_ticks = true;
        } else if (strcmp(argv[i], "--dump") == 0 && i + 1 < argc) {
            dump_arg = argv[++i];
        } else if (strcmp(argv[i], "--dump-milestones") == 0) {
            milestones = true;
        } else if (strcmp(argv[i], "--skip-title") == 0) {
            opts.skip_title = true;
        } else if (strcmp(argv[i], "--zoom") == 0 && i + 1 < argc) {
            zoom = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_usage(argv[0]);
            return 0;
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }

    if (!directory(game_arg, opts.game_dir) || !directory(save_arg, opts.save_dir) ||
        contains_dir(opts.game_dir, opts.save_dir) || contains_dir(opts.save_dir, opts.game_dir) ||
        access(opts.save_dir, W_OK | X_OK) != 0) {
        fprintf(stderr, "Existing disjoint --game and writable --save directories required.\n");
        return 1;
    }
    if (dump_arg) {
        const char *ext = strrchr(dump_arg, '.');
        if (!ext || (strcmp(ext, ".png") && strcmp(ext, ".ppm")) ||
            strpbrk(dump_arg, "/\\") || strlen(dump_arg) >= DEV_PATH_MAX / 2) {
            fprintf(stderr, "--dump expects a .png or .ppm filename, not a path.\n");
            return 1;
        }
        int n = snprintf(opts.dump_path, sizeof opts.dump_path, "%s/%s", opts.save_dir, dump_arg);
        if (n < 0 || (size_t)n >= sizeof opts.dump_path) {
            fprintf(stderr, "Dump path too long.\n");
            return 1;
        }
    }
    if (milestones)
        strcpy(opts.milestone_dir, opts.save_dir);

    if (opts.headless) {
        pr_headless_init(&g_headless, g_frame_store, sizeof(g_frame_store));
        pr_headless_set_dir(&g_headless, PR_AREA_GAME, opts.game_dir);
        if (opts.save_dir[0])
            pr_headless_set_dir(&g_headless, PR_AREA_SAVE, opts.save_dir);
        g_headless.idle_quit_ms = 20000u;

        if (script_arg && load_script_file(&g_headless, script_arg) != 0)
            return 1;
        if (keys_arg)
            add_key_string_to_headless(&g_headless, keys_arg);

        poolrad_core_set_options(&opts);
        pr_core_config cfg;
        memset(&cfg, 0, sizeof(cfg));
        cfg.pixel_format = PR_PIXELS_INDEX8;
        cfg.scale = 1;
        pr_core *core = pr_core_init(g_core_memory, sizeof(g_core_memory), &g_headless.plat, &cfg);
        if (!core) {
            fprintf(stderr, "pr_core_init failed\n");
            return 1;
        }
        pr_core_status st = pr_core_run(core);
        const bool success = st == PR_CORE_OK || st == PR_CORE_EXIT || st == PR_CORE_QUIT;
        if (success && opts.dump_path[0]) {
            const char *ext = strrchr(opts.dump_path, '.');
            if (ext && (strcmp(ext, ".png") == 0 || strcmp(ext, ".PNG") == 0))
                dev_write_png(opts.dump_path);
            else
                dev_write_ppm(opts.dump_path);
        }
        fprintf(stderr, "Headless exit status=%d frames=%u ticks=%u hash=%016llx\n",
                (int)st, (unsigned)g_headless.frames, (unsigned)g_dev.virtual_ticks,
                (unsigned long long)g_headless.last_hash);
        return success ? 0 : 1;
    }

#if defined(PR_USE_SDL2) || defined(PR_USE_SDL3)
    return run_sdl(&opts, zoom);
#else
    (void)zoom;
    fprintf(stderr, "SDL backend not compiled in. Rebuild with -DPOOLRAD_ENABLE_SDL2=ON or use --headless.\n");
    return 1;
#endif
}
