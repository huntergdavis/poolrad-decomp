/* Headless backend + demo core: proves include/poolrad/platform.h end to end.
 * Synthetic only; no game data. Files go to a fresh temporary folder (under $TMPDIR). */
#define _POSIX_C_SOURCE 200809L
#ifdef __APPLE__
#define _DARWIN_C_SOURCE  /* Apple headers hide mkdtemp under _POSIX_C_SOURCE alone */
#endif
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "headless.h"
#include "poolrad/input_map.h"

#define STORE_SIZE (1280u * 800u * 4u)
#define CORE_SIZE (STORE_SIZE + 65536u)

static uint8_t store[STORE_SIZE];
static uint64_t core_memory[CORE_SIZE / 8u]; /* 8-byte aligned block for the core */
static pr_headless h;
static char tmpdir[512];

static pr_core_config config_of(uint8_t format, uint8_t scale)
{
    pr_core_config c;
    memset(&c, 0, sizeof c);
    c.pixel_format = format;
    c.scale = scale;
    return c;
}

/* One complete run of the demo core; returns its final status. */
static pr_core_status run_demo(const char *script, const pr_core_config *config, int use_step)
{
    pr_core *core;
    pr_core_status s;
    pr_wake wake;
    pr_headless_init(&h, store, sizeof store);
    assert(pr_headless_set_dir(&h, PR_AREA_SAVE, tmpdir) == 0);
    assert(pr_headless_load_script(&h, script) >= 0);
    assert(pr_core_memory_size(config) <= sizeof core_memory);
    core = pr_core_init(core_memory, sizeof core_memory, &h.plat, config);
    assert(core != NULL);
    if (!use_step) {
        s = pr_core_run(core);
    } else {
        /* a host that must not block: it calls step and does the waiting itself */
        while ((s = pr_core_step(core, &wake)) == PR_CORE_WAITING)
            h.time.wait(h.time.user, wake.deadline_ms, wake.flags);
    }
    pr_headless_close_all(&h);
    return s;
}

static void remove_save(void)
{
    char path[600];
    snprintf(path, sizeof path, "%s/DEMO.SAV", tmpdir);
    remove(path);
}

static long file_size(const char *path)
{
    FILE *f = fopen(path, "rb");
    long n;
    if (!f)
        return -1;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fclose(f);
    return n;
}

static const char *const SCRIPT_A =
    "# move right twice and down once, save, sound on and off, music, quit\n"
    "0 key RIGHT\n"
    "100 key RIGHT\n"
    "150 key DOWN\n"
    "200 key s\n"
    "300 key s ctrl\n"
    "400 key s ctrl\n"
    "450 key ENTER\n"
    "2000 key q\n";

/* The cursor box of cell (cx, cy) has its top-left corner at (20*cx, 25*cy). */
static uint32_t corner(unsigned cx, unsigned cy, unsigned scale)
{
    return pr_headless_pixel(&h, cx * 20u * scale, cy * 25u * scale);
}

int main(void)
{
    const char *base = getenv("TMPDIR");
    pr_core_config cfg = config_of(PR_PIXELS_INDEX8, 1);
    pr_core_status s;
    uint64_t first_hashes[PR_HL_MAX_HASHES];
    uint32_t first_frames;
    char path[600];
    FILE *f;
    uint8_t saved[2];

    snprintf(tmpdir, sizeof tmpdir, "%s/poolrad-headless-XXXXXX", base && *base ? base : "/tmp");
    assert(mkdtemp(tmpdir) != NULL);

    /* 1. script parser */
    pr_headless_init(&h, store, sizeof store);
    assert(pr_headless_load_script(&h, "0 key F10\n5 key a alt shift\n7 touch 10 20\n9 quit\n") == 5);
    assert(h.script[0].event.key == PR_KEY_F10);
    assert(h.script[1].event.key == 'a' && h.script[1].event.mods == (PR_MOD_ALT | PR_MOD_SHIFT));
    assert(h.script[2].event.type == PR_EVENT_POINTER && h.script[2].event.buttons == 1);
    assert(h.script[4].event.type == PR_EVENT_QUIT);
    pr_headless_init(&h, store, sizeof store);
    assert(pr_headless_load_script(&h, "0 key UP\nbogus\n") == -2);
    assert(pr_headless_load_script(&h, "50 key UP\n10 key DOWN\n") < 0); /* out of order */

    /* 2. a full run through pr_core_run */
    remove_save();
    s = run_demo(SCRIPT_A, &cfg, 0);
    assert(s == PR_CORE_EXIT);
    assert(h.errors == 0u);
    assert(h.frames > 3u && h.full_frames == 1u && h.dirty_rects > 0u);
    assert(h.width == 320u && h.height == 200u && h.format == PR_PIXELS_INDEX8);
    assert(h.palette_count == 256u);
    assert(h.palette[1].b == 170u && h.palette[15].r == 255u); /* EGA blue, white */
    assert(h.palette[16].r == 0u && h.palette[16].b == 255u);  /* ramp start */
    assert(pr_headless_pixel(&h, 10, 12) == 0u);               /* bar 0, inside */
    assert(pr_headless_pixel(&h, 310, 12) == 15u);             /* bar 15 */
    assert(pr_headless_pixel(&h, 5, 101) == 16u);              /* ramp, first cell */
    assert(pr_headless_pixel(&h, 315, 187) == 255u);           /* ramp, last cell */
    assert(h.now_ms == 2000u);                                 /* virtual time, no sleeping */
    /* the cursor ended at cell (2,1); white box unless the blink had it off */
    assert(corner(2, 1, 1) == 15u || corner(2, 1, 1) == 2u);
    assert(corner(0, 0, 1) == 0u);
    /* sound: on then off; music: the module alternative was taken */
    assert(h.tone_changes == 2u && h.last_tone.freq_hz_q8 == 0u);
    assert(h.music_commands == 1u && strcmp(h.last_music_file, "demo/title.xm") == 0);
    assert(h.last_music.format == PR_MUSIC_MODULE);
    /* the save */
    assert(h.files_written == 1u);
    snprintf(path, sizeof path, "%s/DEMO.SAV", tmpdir);
    f = fopen(path, "rb");
    assert(f != NULL);
    assert(fread(saved, 1, 2, f) == 2u);
    fclose(f);
    assert(saved[0] == 2u && saved[1] == 1u);
    first_frames = h.frames;
    memcpy(first_hashes, h.hashes, sizeof first_hashes);
    printf("run A: %u frames, last hash %016llx\n", (unsigned)h.frames, (unsigned long long)h.last_hash);
    /* pinned: the demo picture and the hash are pure integer code, the same on every host */
    assert(h.frames == 6u && h.last_hash == 0x61C8D24B35587DA8ull);

    /* 3. the same script through pr_core_step gives the same frames, hash for hash */
    remove_save();
    s = run_demo(SCRIPT_A, &cfg, 1);
    assert(s == PR_CORE_EXIT && h.errors == 0u);
    assert(h.frames == first_frames);
    assert(memcmp(h.hashes, first_hashes, sizeof(uint64_t) * (first_frames < PR_HL_MAX_HASHES ? first_frames : PR_HL_MAX_HASHES)) == 0);

    /* 4. the next run loads the save: its first frame shows the cursor at (2,1) */
    s = run_demo("500 key q\n", &cfg, 0);
    assert(s == PR_CORE_EXIT && h.errors == 0u);
    assert(h.hashes[0] != first_hashes[0]);

    /* 5. a used-up script: the core waits for input, gets PR_EVENT_QUIT after the idle tail */
    remove_save();
    s = run_demo("", &cfg, 0);
    assert(s == PR_CORE_QUIT && h.quit_sent && !h.runaway);
    assert(h.now_ms == PR_HL_DEFAULT_IDLE_QUIT_MS);

    /* 6. larger frame (scale 2) and truecolour */
    cfg = config_of(PR_PIXELS_INDEX8, 2);
    s = run_demo("10 key q\n", &cfg, 0);
    assert(s == PR_CORE_EXIT && h.errors == 0u && h.width == 640u && h.height == 400u);
    assert(pr_headless_pixel(&h, 620, 24) == 15u && pr_headless_pixel(&h, 10, 202) == 16u);
    cfg = config_of(PR_PIXELS_XRGB8888, 1);
    s = run_demo("10 key q\n", &cfg, 0);
    assert(s == PR_CORE_EXIT && h.errors == 0u && h.format == PR_PIXELS_XRGB8888);
    assert(pr_headless_pixel(&h, 30, 12) == 0x0000AAu);  /* EGA blue */
    assert(pr_headless_pixel(&h, 5, 101) == 0x0000FFu);  /* ramp start */
    {
        const uint32_t px[] = {0x00112233u, 0xffffffffu}; /* second word is pitch padding */
        const pr_frame frame = {.pixels = px, .width = 1, .height = 1, .pitch = 8,
                                .format = PR_PIXELS_XRGB8888};
        assert(pr_headless_hash_frame(&frame) == 0x11cb98d0aa5dc5c4ull);
    }

    /* 7. the core refuses a format the backend did not declare */
    pr_headless_init(&h, store, sizeof store);
    h.video.pixel_formats = PR_CAN_INDEX8;
    assert(pr_core_init(core_memory, sizeof core_memory, &h.plat, &cfg) == NULL);
    cfg = config_of(PR_PIXELS_INDEX8, 5);
    assert(pr_core_memory_size(&cfg) == 0u);

    /* 8. file rules of the backend */
    pr_headless_init(&h, store, sizeof store);
    assert(pr_headless_set_dir(&h, PR_AREA_GAME, tmpdir) == 0);
    assert(pr_headless_set_dir(&h, PR_AREA_SAVE, tmpdir) == 0);
    assert(pr_headless_set_dir(&h, PR_AREA_ASSETS, tmpdir) == 0);
    assert(h.storage.file_open(h.storage.user, PR_AREA_GAME, "X.DAX", PR_OPEN_WRITE) < 0); /* read only */
    assert(h.storage.file_open(h.storage.user, PR_AREA_ASSETS, "x/y.ogg", PR_OPEN_WRITE) < 0);
    assert(h.storage.file_open(h.storage.user, PR_AREA_SAVE, "../EVIL.SAV", PR_OPEN_WRITE) < 0);
    assert(h.storage.file_open(h.storage.user, PR_AREA_SAVE, "lower.sav", PR_OPEN_WRITE) < 0);
    assert(h.storage.file_open(h.storage.user, PR_AREA_SAVE, "TOOLONGNAME.SAV", PR_OPEN_WRITE) < 0);
    assert(h.storage.file_open(h.storage.user, PR_AREA_ASSETS, "../x", PR_OPEN_READ) < 0);
    assert(h.storage.file_open(h.storage.user, PR_AREA_GAME, "MISSING.DAX", PR_OPEN_READ) < 0);
    {
        pr_file w = h.storage.file_open(h.storage.user, PR_AREA_SAVE, "T.DAT", PR_OPEN_WRITE);
        pr_file r;
        char buf[8];
        assert(w >= 0);
        assert(h.storage.file_write(h.storage.user, w, "abcdef", 6) == 6);
        assert(h.storage.file_close(h.storage.user, w) == 0);
        r = h.storage.file_open(h.storage.user, PR_AREA_GAME, "T.DAT", PR_OPEN_READ);
        assert(r >= 0 && h.storage.file_size(h.storage.user, r) == 6);
        assert(h.storage.file_seek(h.storage.user, r, 2) == 0 && h.storage.file_read(h.storage.user, r, buf, 8) == 4);
        assert(memcmp(buf, "cdef", 4) == 0);
        assert(h.storage.file_write(h.storage.user, r, "x", 1) < 0); /* read handle */
        assert(h.storage.file_close(h.storage.user, r) == 0);
        assert(h.storage.file_close(h.storage.user, r) < 0);         /* already closed */
        assert(h.errors == 2u);
        snprintf(path, sizeof path, "%s/T.DAT", tmpdir);
        remove(path);
    }

    /* 9. the frame check catches a bad frame */
    {
        pr_frame bad;
        uint8_t px[4] = {0};
        memset(&bad, 0, sizeof bad);
        pr_headless_init(&h, store, sizeof store);
        bad.pixels = px;
        bad.width = 2;
        bad.height = 2;
        bad.pitch = 2;
        bad.format = PR_PIXELS_INDEX8; /* but no palette */
        h.video.present(h.video.user, &bad);
        assert(h.errors == 1u && h.frames == 0u);
    }

    /* 10. the last frame as an indexed BMP */
    cfg = config_of(PR_PIXELS_INDEX8, 1);
    remove_save();
    s = run_demo("10 key q\n", &cfg, 0);
    assert(s == PR_CORE_EXIT);
    snprintf(path, sizeof path, "%s/frame.bmp", tmpdir);
    assert(pr_headless_write_bmp(&h, path) == 0);
    assert(file_size(path) == 14 + 40 + 256 * 4 + 320 * 200);
    remove(path);

    /* 11. Two concurrent pads, disconnect, invalid input after loss, reconnect. */
    pr_headless_init(&h, store, sizeof store);
    assert(pr_headless_load_script(&h, "0 connect 1 pad\n0 connect 2 stick\n1 direction 1 3\n"
        "2 button 2 256 1\n3 disconnect 1\n4 direction 2 5\n5 disconnect 2\n"
        "6 connect 1 pad\n7 disconnect 1\n") == 9);
    {
        pr_event event;
        h.now_ms = 7;
        assert(h.input.poll_event(h.input.user, &event) && event.type == PR_EVENT_PAD_CONNECT &&
               event.device == 1);
        assert(h.input.poll_event(h.input.user, &event) && event.type == PR_EVENT_PAD_CONNECT &&
               event.device == 2 && event.pad_kind == PR_PAD_JOYSTICK);
        assert(h.input.poll_event(h.input.user, &event) && event.direction == PR_DIR_E);
        assert(h.input.poll_event(h.input.user, &event) && event.button == PR_PAD_RAW_BASE);
        assert(h.input.poll_event(h.input.user, &event) && event.type == PR_EVENT_PAD_DISCONNECT &&
               event.device == 1);
        assert(h.input.poll_event(h.input.user, &event) && event.direction == PR_DIR_S &&
               event.device == 2);
        assert(pr_headless_load_script(&h, "8 direction 1 5\n") == -1);
        assert(pr_headless_load_script(&h, "8 connect 0 pad\n") == -1);
        assert(h.input.poll_event(h.input.user, &event) && event.type == PR_EVENT_PAD_DISCONNECT &&
               event.device == 2);
        assert(h.input.poll_event(h.input.user, &event) && event.type == PR_EVENT_PAD_CONNECT &&
               event.device == 1);
        assert(h.input.poll_event(h.input.user, &event) && event.type == PR_EVENT_PAD_DISCONNECT &&
               event.device == 1);
        assert(!h.input.poll_event(h.input.user, &event));
    }

    /* 12. One mapping layer, with modifier and per-pad overrides, and a picker. */
    {
        const pr_input_binding b[] = {
            {.event = PR_EVENT_KEY, .control = 'x', .mods_mask = PR_MOD_CTRL,
             .mods_value = PR_MOD_CTRL, .action = 3},
            {.event = PR_EVENT_KEY, .control = 'x', .action = 1},
            {.event = PR_EVENT_PAD_DIRECTION, .device = 2, .control = PR_DIR_E, .action = 2},
            {.event = PR_EVENT_PAD_DIRECTION, .control = PR_DIR_E, .action = 1},
            {.event = PR_EVENT_POINTER, .pointer = PR_POINTER_TOUCH, .control = 1,
             .area = {10, 20, 4, 4}, .action = 1},
            {.event = PR_EVENT_POINTER, .pointer = PR_POINTER_MOUSE, .control = 1, .action = 1},
        };
        const uint32_t glyphs[] = {'A', 'B', 0x00e9u};
        size_t selected = 0;
        pr_event event = {.type = PR_EVENT_KEY, .key = 'x', .mods = PR_MOD_CTRL, .down = 1};
        assert(pr_input_action(b, 6, &event) == 3);
        event.mods = 0;
        assert(pr_input_action(b, 6, &event) == 1);
        event.down = 0;
        assert(pr_input_action(b, 6, &event) == 0);
        event = (pr_event){.type = PR_EVENT_PAD_DIRECTION, .device = 2, .direction = PR_DIR_E};
        assert(pr_input_action(b, 6, &event) == 2);
        event.device = 1;
        assert(pr_input_action(b, 6, &event) == 1);
        event.type = PR_EVENT_PAD_DISCONNECT;
        assert(pr_input_action(b, 6, &event) == 0);
        event = (pr_event){.type = PR_EVENT_POINTER, .pointer = PR_POINTER_TOUCH,
                           .x = 10, .y = 20, .button = 1, .down = 1};
        assert(pr_input_action(b, 6, &event) == 1);
        event.x = 14;
        assert(pr_input_action(b, 6, &event) == 0);
        event.pointer = PR_POINTER_MOUSE;
        assert(pr_input_action(b, 6, &event) == 1);
        assert(pr_text_pick(glyphs, 3, &selected, PR_PICK_PREVIOUS) == 0);
        assert(pr_text_pick(glyphs, 3, &selected, PR_PICK_CHOOSE) == 0x00e9u);
        assert(pr_text_pick(glyphs, 3, &selected, PR_PICK_NEXT) == 0);
        assert(pr_text_pick(glyphs, 3, &selected, PR_PICK_CHOOSE) == 'A');
    }

    /* 13. Mix video from one state with time/input from another; omit audio,
     * storage and the blocking wait. The script still moves and exits. */
    {
        static pr_headless clock;
        pr_core *core;
        pr_wake wake;
        pr_headless_init(&h, store, sizeof store);
        pr_headless_init(&clock, NULL, 0);
        clock.time.wait = NULL;
        h.plat.time = &clock.time;
        h.plat.input = &clock.input;
        h.plat.audio = NULL;
        h.plat.storage = NULL;
        assert(pr_headless_load_script(&clock, "0 key RIGHT\n1 key s ctrl\n2 key ENTER\n"
                                             "3 key s\n4 key q\n") == 5);
        core = pr_core_init(core_memory, sizeof core_memory, &h.plat, &cfg);
        assert(core && pr_core_run(core) == PR_CORE_UNSUPPORTED);
        assert(pr_core_step(core, &wake) == PR_CORE_WAITING);
        assert(wake.flags == (PR_WAIT_INPUT | PR_WAIT_UNTIL) && wake.deadline_ms == 500u);
        assert(corner(1, 0, 1) == 15u && clock.frames == 0u);
        clock.now_ms = 4;
        assert(pr_core_step(core, &wake) == PR_CORE_EXIT);
        assert(h.errors == 0u && h.tone_changes == 0u && h.files_written == 0u);
    }

    remove_save();
    assert(rmdir(tmpdir) == 0);
    puts("headless platform tests passed");
    return 0;
}
