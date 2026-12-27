/* Tiny native frontend for an actual libretro shared module. No RetroArch or game files. */
#define _POSIX_C_SOURCE 200809L
#include "headless.h"
#include <libretro.h>

#undef NDEBUG
#include <assert.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define FRAMES 6u
#define WIDTH PR_FRAME_ORIGINAL_WIDTH
#define HEIGHT PR_FRAME_ORIGINAL_HEIGHT
#define PATH_SPACE 1024u
#define BIT(n) ((uint16_t)(1u << (n)))

static const uint64_t indexed_hashes[FRAMES] = {
    UINT64_C(0x43b484631b622c48), UINT64_C(0xe9827e9ef9ba0c48), UINT64_C(0x1683d09cfee106cc),
    UINT64_C(0xd8822f2d20f060e8), UINT64_C(0x16d6b33af3153914), UINT64_C(0x61c8d24b35587da8),
};

static struct {
    pr_headless backend;
    uint8_t indexed[WIDTH * HEIGHT];
    uint32_t rgb[WIDTH * HEIGHT];
    uint64_t hashes[FRAMES];
} ref;

static void reference_frame(void *user, const pr_frame *f)
{
    pr_frame rgb = {0};
    uint32_t i = ref.backend.frames;
    unsigned x, y;
    (void)user;
    assert(i < FRAMES && f->format == PR_PIXELS_INDEX8 && f->width == WIDTH && f->height == HEIGHT);
    ref.backend.video.present(ref.backend.video.user, f);
    assert(ref.backend.frames == i + 1u && ref.backend.last_hash == indexed_hashes[i]);
    for (y = 0; y < HEIGHT; ++y) {
        const uint8_t *row = (const uint8_t *)f->pixels + (size_t)y * f->pitch;
        for (x = 0; x < WIDTH; ++x) {
            const pr_rgb c = f->palette[row[x]];
            ref.rgb[(size_t)y * WIDTH + x] = (uint32_t)c.r * 65536u + (uint32_t)c.g * 256u + c.b;
        }
    }
    rgb.format = PR_PIXELS_XRGB8888;
    rgb.width = WIDTH;
    rgb.height = HEIGHT;
    rgb.pitch = WIDTH * (uint32_t)sizeof *ref.rgb;
    rgb.pixels = ref.rgb;
    ref.hashes[i] = pr_headless_hash_frame(&rgb);
}

static void path(char *out, const char *dir, const char *name)
{
    int n = snprintf(out, PATH_SPACE, "%s/%s", dir, name);
    assert(n >= 0 && (size_t)n < PATH_SPACE);
}

static void cursor_save(const char *dir)
{
    char name[PATH_SPACE];
    FILE *f;
    path(name, dir, "DEMO.SAV");
    f = fopen(name, "rb");
    assert(f && fgetc(f) == 4 && fgetc(f) == 3 && fgetc(f) == EOF && !ferror(f));
    assert(fclose(f) == 0);
}

static void baseline(const char *script, const char *save)
{
    char text[4096];
    const pr_core_config cfg = {.pixel_format = PR_PIXELS_INDEX8, .scale = 1};
    const pr_video video = {.pixel_formats = PR_CAN_INDEX8, .present = reference_frame};
    FILE *f = fopen(script, "rb");
    void *memory = malloc(pr_core_memory_size(&cfg));
    pr_core *core;
    size_t n;
    assert(f && memory);
    n = fread(text, 1, sizeof text - 1u, f);
    assert(fgetc(f) == EOF && !ferror(f) && fclose(f) == 0);
    text[n] = '\0';
    pr_headless_init(&ref.backend, ref.indexed, sizeof ref.indexed);
    assert(pr_headless_set_dir(&ref.backend, PR_AREA_SAVE, save) == 0);
    assert(pr_headless_load_script(&ref.backend, text) > 0);
    ref.backend.plat.video = &video;
    core = pr_core_init(memory, pr_core_memory_size(&cfg), &ref.backend.plat, &cfg);
    assert(core && pr_core_run(core) == PR_CORE_EXIT);
    assert(ref.backend.frames == FRAMES && ref.backend.errors == 0u);
    cursor_save(save);
    pr_headless_close_all(&ref.backend);
    free(memory);
}

static struct {
    void (*set_environment)(retro_environment_t);
    void (*set_video_refresh)(retro_video_refresh_t);
    void (*set_audio_sample)(retro_audio_sample_t);
    void (*set_audio_sample_batch)(retro_audio_sample_batch_t);
    void (*set_input_poll)(retro_input_poll_t);
    void (*set_input_state)(retro_input_state_t);
    unsigned (*api_version)(void);
    void (*get_system_info)(struct retro_system_info *);
    void (*get_system_av_info)(struct retro_system_av_info *);
    void (*set_controller_port_device)(unsigned, unsigned);
    void (*init)(void);
    void (*deinit)(void);
    bool (*load_game)(const struct retro_game_info *);
    void (*unload_game)(void);
    void (*run)(void);
} api;

static void *load_module(const char *name)
{
    void *library = dlopen(name, RTLD_NOW | RTLD_LOCAL);
    if (!library) {
        fprintf(stderr, "Cannot load the libretro demo: %s\n", dlerror());
        exit(1);
    }
#define LOAD(member) do { \
    void *symbol = dlsym(library, "retro_" #member); \
    assert(symbol && sizeof symbol == sizeof api.member); \
    memcpy(&api.member, &symbol, sizeof symbol); \
} while (0)
    LOAD(set_environment);
    LOAD(set_video_refresh);
    LOAD(set_audio_sample);
    LOAD(set_audio_sample_batch);
    LOAD(set_input_poll);
    LOAD(set_input_state);
    LOAD(api_version);
    LOAD(get_system_info);
    LOAD(get_system_av_info);
    LOAD(set_controller_port_device);
    LOAD(init);
    LOAD(deinit);
    LOAD(load_game);
    LOAD(unload_game);
    LOAD(run);
#undef LOAD
    return library;
}

static struct {
    const char *save;
    char notice[192];
    unsigned frame, shutdowns, videos, batches, polls, duplicates, num_hashes, keyboard_requests;
    uint64_t last_hash;
    bool dupe, naming, have_frame, pcm_ok, tone_high, tone_low, selected_glyph;
} mock;

static bool RETRO_CALLCONV environment(unsigned cmd, void *data)
{
    switch (cmd) {
    case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:
        assert(*(const enum retro_pixel_format *)data == RETRO_PIXEL_FORMAT_XRGB8888);
        return true;
    case RETRO_ENVIRONMENT_GET_CAN_DUPE:
        *(bool *)data = mock.dupe;
        return true;
    case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY:
        *(const char **)data = mock.save;
        return true;
    case RETRO_ENVIRONMENT_SET_MESSAGE:
        (void)snprintf(mock.notice, sizeof mock.notice, "%s", ((const struct retro_message *)data)->msg);
        return true;
    case RETRO_ENVIRONMENT_SET_KEYBOARD_CALLBACK:
        if (((const struct retro_keyboard_callback *)data)->callback)
            ++mock.keyboard_requests;
        return false; /* The glyph picker must work without the optional keyboard callback. */
    case RETRO_ENVIRONMENT_SHUTDOWN:
        ++mock.shutdowns;
        return true;
    default:
        return false;
    }
}

static void RETRO_CALLCONV video_callback(const void *data, unsigned w, unsigned h, size_t pitch)
{
    pr_frame f;
    uint64_t hash;
    ++mock.videos;
    assert(w == WIDTH && h == HEIGHT && pitch == WIDTH * sizeof(uint32_t));
    if (!data) {
        assert(mock.dupe && mock.have_frame);
        ++mock.duplicates;
        return;
    }
    if (mock.naming && (mock.frame == 0u || mock.frame == 2u || mock.frame == 3u)) {
        uint32_t pixel;
        memcpy(&pixel, (const uint8_t *)data + 192u * pitch + 14u * sizeof pixel, sizeof pixel);
        assert((pixel & 0xffffffu) == (mock.frame == 0u ? 0x555555u : 0xffffffu));
        if (mock.frame == 3u)
            mock.selected_glyph = true;
    }
    f = (pr_frame){.pixels = data, .width = (uint16_t)w, .height = (uint16_t)h,
                   .pitch = (uint32_t)pitch, .format = PR_PIXELS_XRGB8888};
    hash = pr_headless_hash_frame(&f);
    if (!mock.naming && (!mock.have_frame || hash != mock.last_hash)) {
        assert(mock.num_hashes < FRAMES && hash == ref.hashes[mock.num_hashes]);
        ++mock.num_hashes;
    }
    mock.last_hash = hash;
    mock.have_frame = true;
}

static void RETRO_CALLCONV single_sample(int16_t left, int16_t right)
{
    (void)left;
    (void)right;
    assert(0 && "the demo is batch-only");
}

static size_t RETRO_CALLCONV audio_callback(const int16_t *data, size_t frames)
{
    static const int16_t pulse[] = {1234, -2345, 32767, -32768};
    size_t i;
    assert(!mock.naming && mock.batches++ == mock.frame);
    assert(frames == (mock.frame == 1u ? 1200u : 800u)); /* frame 0 consumed only 400 */
    for (i = 0; i < frames; ++i) {
        const int16_t l = data[i * 2u], r = data[i * 2u + 1u];
        assert(l == r);
        if (mock.frame == 0u)
            assert(l == 0);
        if (mock.frame == 1u && i >= 400u && i < 400u + sizeof pulse / sizeof pulse[0])
            assert(l == pulse[i - 400u]);
        if (mock.frame == 18u) {
            mock.tone_high |= l == 4500;
            mock.tone_low |= l == -4500;
        }
    }
    if (mock.frame == 1u)
        mock.pcm_ok = true;
    return mock.frame == 0u ? 400u : frames;
}

static void RETRO_CALLCONV poll_callback(void) { ++mock.polls; }

static uint16_t frame_buttons(unsigned frame)
{
    const uint16_t right = BIT(RETRO_DEVICE_ID_JOYPAD_RIGHT);
    const uint16_t down = BIT(RETRO_DEVICE_ID_JOYPAD_DOWN);
    if (mock.naming) {
        switch (frame) {
        case 0: return BIT(RETRO_DEVICE_ID_JOYPAD_SELECT);
        case 1: return right;
        case 2: return BIT(RETRO_DEVICE_ID_JOYPAD_B);
        case 3: case 5: return BIT(RETRO_DEVICE_ID_JOYPAD_START);
        default: return 0;
        }
    }
    switch (frame) {
    case 0: return right;
    case 1: return BIT(RETRO_DEVICE_ID_JOYPAD_R); /* optional PCM, no frame change */
    case 2: return right; /* disabled port; this must not move */
    case 7: return down;
    case 8: return right;
    case 9: case 11: return (uint16_t)(right | down); /* same two diagonal moves as the pointer fixture */
    case 12: return BIT(RETRO_DEVICE_ID_JOYPAD_Y);
    case 18: return BIT(RETRO_DEVICE_ID_JOYPAD_X);
    case 54: return BIT(RETRO_DEVICE_ID_JOYPAD_START);
    default: return 0;
    }
}

static int16_t RETRO_CALLCONV state(unsigned port, unsigned device, unsigned idx, unsigned id)
{
    assert(port == 0u && device == RETRO_DEVICE_JOYPAD && idx == 0u);
    assert(mock.polls == mock.frame + 1u);
    assert(id <= RETRO_DEVICE_ID_JOYPAD_R3);
    return (frame_buttons(mock.frame) & BIT(id)) != 0u;
}

static void content_marker(const char *file, const char *folder)
{
    FILE *f = fopen(file, "wb");
    assert(f && fprintf(f, "%s\n", folder) > 0 && fclose(f) == 0);
}

enum batch_order { BATCH_NONE, BATCH_EARLY, BATCH_LATE };

static void run_content(const char *content, const char *save, bool naming,
                        enum batch_order batch, bool dupe)
{
    const struct retro_game_info game = {.path = content};
    const unsigned limit = naming ? 6u : 55u;
    const char *order = batch == BATCH_EARLY ? "early" : batch == BATCH_LATE ? "late" : "none";
    struct retro_system_av_info av;
    memset(&mock, 0, sizeof mock);
    mock.save = save;
    mock.naming = naming;
    mock.dupe = dupe;
    api.set_audio_sample_batch(batch == BATCH_EARLY ? audio_callback : NULL);
    assert(api.load_game(&game) && mock.keyboard_requests == 1u);
    api.get_system_av_info(&av);
    assert(av.geometry.base_width == WIDTH && av.geometry.base_height == HEIGHT &&
           av.timing.fps == 60.0 && av.timing.sample_rate == 48000.0);
    if (batch == BATCH_LATE)
        api.set_audio_sample_batch(audio_callback);
    for (mock.frame = 0; mock.frame < limit; ++mock.frame) {
        if (!naming && mock.frame == 2u)
            api.set_controller_port_device(0, RETRO_DEVICE_NONE);
        if (!naming && mock.frame == 3u)
            api.set_controller_port_device(0, RETRO_DEVICE_JOYPAD);
        api.run();
        assert(mock.videos == mock.frame + 1u && mock.polls == mock.frame + 1u);
        assert(mock.shutdowns == (mock.frame + 1u == limit ? 1u : 0u));
    }
    assert(batch == BATCH_NONE ? !mock.batches :
           mock.batches == limit && mock.pcm_ok && mock.tone_high && mock.tone_low);
    assert(dupe ? mock.duplicates != 0u : !mock.duplicates);
    if (naming) {
        assert(mock.selected_glyph);
    } else {
        if (mock.num_hashes != FRAMES)
            fprintf(stderr, "libretro: %u/%u changed RGB hashes, dupe=%d, batch=%s\n",
                    mock.num_hashes, FRAMES, dupe, order);
        assert(mock.num_hashes == FRAMES);
        cursor_save(save);
        printf("libretro: %u/%u changed RGB hashes, dupe=%d, batch=%s; last RGB %016llx; save 0403\n",
               mock.num_hashes, FRAMES, dupe, order, (unsigned long long)mock.last_hash);
    }
    api.unload_game();
}

int main(int argc, char **argv)
{
    char root[PATH_SPACE], good[PATH_SPACE], bad[PATH_SPACE], game_dir[PATH_SPACE];
    char expected[PATH_SPACE], first[PATH_SPACE], late[PATH_SPACE], again[PATH_SPACE];
    char names[PATH_SPACE], save[PATH_SPACE];
    struct retro_system_info info;
    struct retro_game_info wrong;
    void *library;
    assert(argc == 4);
    path(root, argv[3], "poolrad-libretro-XXXXXX");
    assert(mkdtemp(root));
    path(good, root, "demo.poolrad");
    path(bad, root, "invalid.poolrad");
    path(game_dir, root, "game-folder");
    path(expected, root, "headless-save");
    path(first, root, "libretro-save");
    path(late, root, "libretro-late-audio");
    path(again, root, "libretro-reload");
    path(names, root, "name-preview");
    assert(mkdir(game_dir, 0700) == 0 && mkdir(expected, 0700) == 0 && mkdir(first, 0700) == 0 &&
           mkdir(late, 0700) == 0 && mkdir(again, 0700) == 0 && mkdir(names, 0700) == 0);
    content_marker(good, "game-folder");
    content_marker(bad, "missing-folder");
    baseline(argv[2], expected);

    library = load_module(argv[1]);
    api.set_environment(environment);
    api.init();
    api.set_video_refresh(video_callback);
    api.set_audio_sample(single_sample);
    api.set_input_poll(poll_callback);
    api.set_input_state(state);
    assert(api.api_version() == RETRO_API_VERSION);
    api.get_system_info(&info);
    assert(info.need_fullpath && !strcmp(info.valid_extensions, "poolrad"));
    assert(!api.load_game(NULL) && strstr(mock.notice, "No content"));
    api.run();
    assert(mock.videos == 0u);
    wrong = (struct retro_game_info){.path = bad};
    assert(!api.load_game(&wrong) && strstr(mock.notice, "existing game directory"));
    api.run();
    assert(mock.videos == 0u);

    run_content(good, first, false, BATCH_EARLY, true);
    run_content(good, late, false, BATCH_LATE, true);
    run_content(good, again, false, BATCH_NONE, false);
    run_content(good, names, true, BATCH_NONE, true);
    api.deinit();
    assert(dlclose(library) == 0);
    path(save, expected, "DEMO.SAV"); assert(remove(save) == 0);
    path(save, first, "DEMO.SAV"); assert(remove(save) == 0);
    path(save, late, "DEMO.SAV"); assert(remove(save) == 0);
    path(save, again, "DEMO.SAV"); assert(remove(save) == 0);
    assert(remove(good) == 0 && remove(bad) == 0);
    assert(rmdir(names) == 0 && rmdir(again) == 0 && rmdir(late) == 0 && rmdir(first) == 0 &&
           rmdir(expected) == 0 && rmdir(game_dir) == 0 && rmdir(root) == 0);
    printf("libretro: headless last logical INDEX8 hash %016llx\n",
           (unsigned long long)indexed_hashes[FRAMES - 1u]);
    puts("libretro: early/late PCM and tones, no-batch reload, pad mapping, rejected content, glyph picker passed");
    return 0;
}
