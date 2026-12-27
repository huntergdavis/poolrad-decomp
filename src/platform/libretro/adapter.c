/* Optional libretro adapter for the synthetic platform demo, not the game. */
#include "audio.h"
#include "files.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct {
    retro_environment_t env;
    retro_video_refresh_t video;
    retro_audio_sample_batch_t audio;
    retro_input_poll_t poll;
    retro_input_state_t state;
    retro_log_printf_t log;
} host;

static struct {
    pr_lr_files files;
    pr_lr_input input;
    pr_lr_audio audio;
    pr_video video;
    pr_time time;
    pr_plat plat;
    pr_core *core;
    void *memory;
    uint32_t frame[PR_FRAME_ORIGINAL_WIDTH * PR_FRAME_ORIGINAL_HEIGHT];
    uint32_t now_ms;
    unsigned remainder;
    bool can_dupe, submitted, dirty, keyboard, ended, bad_frame;
} app;

static const pr_core_config config = {.pixel_format = PR_PIXELS_INDEX8, .scale = 1};

static void report(enum retro_log_level level, const char *message)
{
    struct retro_message notice = {.msg = message, .frames = 180};
    bool shown = host.env && host.env(RETRO_ENVIRONMENT_SET_MESSAGE, &notice);
    if (host.log)
        host.log(level, "%s\n", message);
    else if (!shown)
        fprintf(stderr, "%s\n", message);
}

static void demo_log(void *user, unsigned level, const char *message)
{
    (void)user;
    report(level == 0u ? RETRO_LOG_ERROR : level == 1u ? RETRO_LOG_WARN : RETRO_LOG_INFO, message);
}

static uint32_t ticks(void *user)
{
    (void)user;
    return app.now_ms;
}

static void advance_time(void)
{
    app.remainder += 1000u;
    app.now_ms += app.remainder / PR_LR_FPS;
    app.remainder %= PR_LR_FPS;
}

static void present(void *user, const pr_frame *f)
{
    unsigned x, y;
    (void)user;
    if (!f || !f->pixels || f->width != PR_FRAME_ORIGINAL_WIDTH ||
        f->height != PR_FRAME_ORIGINAL_HEIGHT ||
        (f->format != PR_PIXELS_INDEX8 && f->format != PR_PIXELS_XRGB8888) ||
        (f->format == PR_PIXELS_INDEX8 && (!f->palette || f->pitch < f->width)) ||
        (f->format == PR_PIXELS_XRGB8888 && f->pitch < 4u * f->width)) {
        app.bad_frame = true;
        return;
    }
    for (y = 0; y < f->height; ++y) {
        const uint8_t *row = (const uint8_t *)f->pixels + (size_t)y * f->pitch;
        uint32_t *dst = app.frame + (size_t)y * PR_FRAME_ORIGINAL_WIDTH;
        if (f->format == PR_PIXELS_XRGB8888) {
            memcpy(dst, row, (size_t)f->width * sizeof *dst);
            continue;
        }
        for (x = 0; x < f->width; ++x) {
            if (row[x] < f->palette_count) {
                const pr_rgb *c = &f->palette[row[x]];
                dst[x] = (uint32_t)c->r << 16 | (uint32_t)c->g << 8 | c->b;
            } else {
                dst[x] = 0;
            }
        }
    }
    app.dirty = true;
}

static void RETRO_CALLCONV keyboard(bool down, unsigned key, uint32_t text, uint16_t mods)
{
    if (app.core && !app.ended)
        pr_lr_input_key(&app.input, down, key, text, mods);
}

void retro_set_environment(retro_environment_t cb) { host.env = cb; }
void retro_set_video_refresh(retro_video_refresh_t cb) { host.video = cb; }
void retro_set_audio_sample(retro_audio_sample_t cb) { (void)cb; } /* batch only */
void retro_set_audio_sample_batch(retro_audio_sample_batch_t cb)
{
    host.audio = cb;
    /* A frontend may register after load, up until the first retro_run. */
    if (app.core)
        app.plat.audio = cb ? &app.audio.service : NULL;
}
void retro_set_input_poll(retro_input_poll_t cb) { host.poll = cb; }
void retro_set_input_state(retro_input_state_t cb) { host.state = cb; }
unsigned retro_api_version(void) { return RETRO_API_VERSION; }
unsigned retro_get_region(void) { return RETRO_REGION_NTSC; }

void retro_init(void)
{
    struct retro_log_callback logger = {0};
    if (host.env && host.env(RETRO_ENVIRONMENT_GET_LOG_INTERFACE, &logger))
        host.log = logger.log;
    if (!pr_lr_input_default(&app.input))
        report(RETRO_LOG_ERROR, "Could not initialize the default RetroPad.");
}

void retro_unload_game(void)
{
    struct retro_keyboard_callback cb = {0};
    if (app.keyboard && host.env)
        host.env(RETRO_ENVIRONMENT_SET_KEYBOARD_CALLBACK, &cb);
    app.keyboard = false;
    app.core = NULL;
    free(app.memory);
    app.memory = NULL;
    if (!pr_lr_files_close(&app.files))
        report(RETRO_LOG_ERROR, "Could not close a platform file on unload.");
    pr_lr_input_reset(&app.input);
}

void retro_deinit(void)
{
    retro_unload_game();
    pr_lr_input_close(&app.input);
    host.log = NULL;
}

void retro_get_system_info(struct retro_system_info *info)
{
    *info = (struct retro_system_info){.library_name = "Poolrad Platform Demo",
        .library_version = "1", .valid_extensions = "poolrad", .need_fullpath = true,
        .block_extract = true};
}

void retro_get_system_av_info(struct retro_system_av_info *info)
{
    *info = (struct retro_system_av_info){
        .geometry = {.base_width = PR_FRAME_ORIGINAL_WIDTH, .base_height = PR_FRAME_ORIGINAL_HEIGHT,
                     .max_width = PR_FRAME_ORIGINAL_WIDTH, .max_height = PR_FRAME_ORIGINAL_HEIGHT,
                     .aspect_ratio = 4.0f / 3.0f},
        .timing = {.fps = PR_LR_FPS, .sample_rate = PR_LR_RATE},
    };
}

void retro_set_controller_port_device(unsigned port, unsigned device)
{
    if (!pr_lr_input_select(&app.input, port, device))
        report(RETRO_LOG_ERROR, "Could not configure the requested RetroPad port.");
}

static int start_core(void)
{
    pr_lr_input_reset(&app.input);
    pr_lr_audio_reset(&app.audio);
    memset(app.frame, 0, sizeof app.frame);
    app.now_ms = app.remainder = 0;
    app.submitted = app.dirty = app.ended = app.bad_frame = false;
    app.video = (pr_video){.pixel_formats = PR_CAN_INDEX8 | PR_CAN_XRGB8888,
        .max_width = PR_FRAME_ORIGINAL_WIDTH, .max_height = PR_FRAME_ORIGINAL_HEIGHT,
        .present = present};
    app.time = (pr_time){.ticks_ms = ticks}; /* frontend owns the cadence, never block in wait */
    app.plat = (pr_plat){.api_version = PR_PLAT_API_VERSION, .video = &app.video,
        .input = &app.input.service, .audio = host.audio ? &app.audio.service : NULL,
        .storage = &app.files.service, .time = &app.time, .log = demo_log};
    app.core = pr_core_init(app.memory, pr_core_memory_size(&config), &app.plat, &config);
    return app.core != NULL;
}

bool retro_load_game(const struct retro_game_info *game)
{
    struct retro_keyboard_callback kb = {.callback = keyboard};
    enum retro_pixel_format format = RETRO_PIXEL_FORMAT_XRGB8888;
    const char *save = NULL;
    char *root;
    if (app.memory) {
        report(RETRO_LOG_ERROR, "Unload the active content before loading another folder.");
        return false;
    }
    if (!game || !game->path || !*game->path) {
        report(RETRO_LOG_ERROR, "No content: select a .poolrad file naming a game folder.");
        return false;
    }
    root = pr_lr_content_root(game->path);
    if (!root) {
        report(RETRO_LOG_ERROR, "The .poolrad content file must name an existing game directory.");
        return false;
    }
    if (!host.env || !host.env(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT, &format)) {
        free(root);
        report(RETRO_LOG_ERROR, "The frontend did not accept XRGB8888 video.");
        return false;
    }
    app.can_dupe = false;
    host.env(RETRO_ENVIRONMENT_GET_CAN_DUPE, &app.can_dupe);
    if (!host.env(RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY, &save) || !pr_lr_is_dir(save)) {
        save = NULL;
        report(RETRO_LOG_WARN, "No usable frontend save directory; demo saves are disabled.");
    }
    if (!pr_lr_files_open(&app.files, root, save) || !pr_lr_input_default(&app.input) ||
        !(app.memory = malloc(pr_core_memory_size(&config))) || !start_core()) {
        retro_unload_game();
        report(RETRO_LOG_ERROR, "Could not initialize the platform demo.");
        return false;
    }
    app.keyboard = host.env(RETRO_ENVIRONMENT_SET_KEYBOARD_CALLBACK, &kb);
    return true;
}

void retro_reset(void)
{
    if (app.memory && !start_core()) {
        retro_unload_game();
        report(RETRO_LOG_ERROR, "Could not reset the platform demo.");
    }
}

void retro_run(void)
{
    bool shutdown = false;
    if (host.poll)
        host.poll();
    if (!app.core)
        return;
    if (!app.ended) {
        pr_wake wake;
        pr_core_status status;
        pr_lr_input_sample(&app.input, host.state);
        status = app.input.failed ? PR_CORE_ERROR : pr_core_step(app.core, &wake);
        if (status != PR_CORE_WAITING || app.bad_frame) {
            app.ended = true;
            shutdown = true;
            if (app.input.failed || app.bad_frame || (status != PR_CORE_EXIT && status != PR_CORE_QUIT))
                report(RETRO_LOG_ERROR, "The platform demo could not complete this frame.");
        }
    }
    if (host.video) {
        const void *data = app.can_dupe && app.submitted && !app.dirty ? NULL : app.frame;
        host.video(data, PR_FRAME_ORIGINAL_WIDTH, PR_FRAME_ORIGINAL_HEIGHT,
                   PR_FRAME_ORIGINAL_WIDTH * sizeof *app.frame);
        app.submitted = true;
        app.dirty = false;
    }
    pr_lr_audio_frame(&app.audio, host.audio);
    advance_time();
    if (shutdown && host.env)
        host.env(RETRO_ENVIRONMENT_SHUTDOWN, NULL);
}

size_t retro_serialize_size(void) { return 0; }
bool retro_serialize(void *data, size_t size) { (void)data; (void)size; return false; }
bool retro_unserialize(const void *data, size_t size) { (void)data; (void)size; return false; }
void retro_cheat_reset(void) {}
void retro_cheat_set(unsigned index, bool enabled, const char *code) { (void)index; (void)enabled; (void)code; }
bool retro_load_game_special(unsigned type, const struct retro_game_info *info, size_t n)
{
    (void)type;
    (void)info;
    (void)n;
    return false;
}
void *retro_get_memory_data(unsigned id) { (void)id; return NULL; }
size_t retro_get_memory_size(unsigned id) { (void)id; return 0; }
