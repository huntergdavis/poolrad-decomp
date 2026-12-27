/* Focused regressions for the platform review, selectable individually for mutation checks. */
#include "demo_actions.h"
#include "headless.h"
#include "poolrad/input_map.h"

#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>

static pr_headless h;
static uint8_t pixels[320u * 200u];
static uint64_t memory[(320u * 200u + 65536u) / 8u];
static const pr_core_config base = {.pixel_format = PR_PIXELS_INDEX8, .scale = 1};

static uint32_t ticks(void) { return h.time.ticks_ms(h.time.user); }
static void wait_for(uint32_t deadline, unsigned flags) { h.time.wait(h.time.user, deadline, flags); }
static int poll(pr_event *e) { return h.input.poll_event(h.input.user, e); }

static void init(const char *script)
{
    pr_headless_init(&h, pixels, sizeof pixels);
    assert(pr_headless_load_script(&h, script) >= 0);
}

static pr_core *start(const pr_core_config *config)
{
    pr_core *core = pr_core_init(memory, sizeof memory, &h.plat, config);
    assert(core);
    return core;
}

static pr_core_status step(pr_core *core, uint32_t at)
{
    pr_wake wake;
    h.now_ms = at;
    return pr_core_step(core, &wake);
}

static uint32_t corner(unsigned x, unsigned y)
{
    return pr_headless_pixel(&h, 20u * x, 25u * y);
}

static void deadline_reached(void)
{
    pr_event e;
    init("100 key q\n");
    h.now_ms = 10;
    wait_for(10, PR_WAIT_INPUT | PR_WAIT_UNTIL);
    assert(ticks() == 10u && !poll(&e));
    wait_for(9, PR_WAIT_INPUT | PR_WAIT_UNTIL);
    assert(ticks() == 10u && !poll(&e));
    wait_for(100, PR_WAIT_INPUT | PR_WAIT_UNTIL);
    assert(ticks() == 100u && poll(&e) && e.key == 'q');
}

static void deadline_wrap(void)
{
    pr_event e;
    pr_clock local;
    init("4294967288 key RIGHT\n");
    h.now_ms = UINT32_C(0xfffffff0);
    h.idle_quit_ms = 20;
    wait_for(0x10u, PR_WAIT_UNTIL);
    assert(ticks() == 0x10u);
    wait_for(0, PR_WAIT_INPUT);
    assert(ticks() == 0x10u && poll(&e) && e.key == PR_KEY_RIGHT);
    assert(pr_headless_load_script(&h, "4294967314 key q\n") == 1); /* epoch 1, tick 18 */
    wait_for(0x10u, PR_WAIT_INPUT | PR_WAIT_UNTIL);
    assert(ticks() == 0x10u && !poll(&e));
    wait_for(0x0fu, PR_WAIT_INPUT | PR_WAIT_UNTIL);
    assert(ticks() == 0x10u && !poll(&e));
    wait_for(0, PR_WAIT_INPUT);
    assert(ticks() == 18u && poll(&e) && e.key == 'q');
    h.time.local_time(h.time.user, &local);
    assert(local.hour == 5u && local.minute == 2u && local.second == 47u && local.hundredths == 31u);
    wait_for(0, PR_WAIT_INPUT);
    assert(ticks() == 38u && poll(&e) && e.type == PR_EVENT_QUIT && !poll(&e));

    init("4294967288 key RIGHT\n");
    h.now_ms = UINT32_C(0xfffffff0);
    h.idle_quit_ms = 20;
    wait_for(0, PR_WAIT_INPUT);
    assert(ticks() == UINT32_C(0xfffffff8) && poll(&e) && e.key == PR_KEY_RIGHT);
    wait_for(0, PR_WAIT_INPUT);
    assert(ticks() == 12u && poll(&e) && e.type == PR_EVENT_QUIT);
}

static void input_far(void)
{
    pr_event e;
    init("2147483648 key q\n");
    wait_for(1, PR_WAIT_INPUT); /* deadline is irrelevant; this event is beyond half-range */
    assert(ticks() == UINT32_C(0x80000000) && poll(&e) && e.key == 'q');
}

static void default_pad(void)
{
    pr_core *core;
    init("0 connect 7 pad\n1 direction 7 3\n2 disconnect 7\n3 connect 7 pad\n"
         "4 direction 7 3\n5 button 7 10 1\n");
    core = start(&base);
    assert(step(core, 0) == PR_CORE_WAITING && corner(0, 0) == 15u);
    assert(step(core, 1) == PR_CORE_WAITING && corner(1, 0) == 15u && corner(0, 0) == 0u);
    assert(step(core, 3) == PR_CORE_WAITING && corner(1, 0) == 15u);
    assert(step(core, 4) == PR_CORE_WAITING && corner(2, 0) == 15u && corner(1, 0) == 1u);
    assert(step(core, 5) == PR_CORE_EXIT && h.script_next == h.script_count);
}

static void configured_pad(void)
{
    const pr_input_binding bindings[] = {
        {.event = PR_EVENT_PAD_DIRECTION, .device = 7, .control = PR_DIR_E, .action = DEMO_DOWN},
        {.event = PR_EVENT_PAD_BUTTON, .device = 7, .control = PR_PAD_START, .action = DEMO_EXIT},
    };
    pr_core_config config = base;
    pr_core *core;
    config.bindings = bindings;
    config.binding_count = sizeof bindings / sizeof bindings[0];
    init("0 connect 7 pad\n0 connect 8 stick\n1 direction 8 3\n2 direction 7 3\n"
         "3 disconnect 7\n4 button 8 10 1\n5 connect 7 pad\n6 direction 7 3\n"
         "7 disconnect 8\n8 button 7 10 1\n");
    core = start(&config);
    assert(step(core, 1) == PR_CORE_WAITING && corner(0, 0) == 15u && corner(1, 0) == 1u);
    assert(step(core, 2) == PR_CORE_WAITING && corner(0, 1) == 15u && corner(0, 0) == 0u);
    assert(step(core, 5) == PR_CORE_WAITING && corner(0, 1) == 15u);
    assert(step(core, 6) == PR_CORE_WAITING && corner(0, 2) == 15u && corner(0, 1) == 0u);
    assert(step(core, 8) == PR_CORE_EXIT && h.script_next == h.script_count);
}

static void parser_extra(void)
{
    init("");
    assert(pr_headless_load_script(&h, "0 key q shift ctrl alt shift ctrl invalid\n") == -1);
    assert(h.script_count == 0u);
    assert(pr_headless_load_script(&h, "0 key q shift ctrl alt   # comment\n") == 1);
}

static void frame_pitch(void)
{
    const uint32_t padded[] = {0x00112233u, 0x00ff00ffu, 0x00445566u, 0x0000ff00u};
    const uint32_t tight[] = {0x00112233u, 0x00445566u};
    const pr_frame f = {.pixels = padded, .width = 1, .height = 2, .pitch = 8,
                        .format = PR_PIXELS_XRGB8888};
    pr_frame same = f;
    same.pixels = tight;
    same.pitch = 4;
    init("");
    assert(pr_headless_hash_frame(&f) == pr_headless_hash_frame(&same));
    h.video.present(h.video.user, &f);
    assert(h.errors == 0u && h.frames == 1u);
    assert(pr_headless_pixel(&h, 0, 0) == tight[0]);
    assert(pr_headless_pixel(&h, 0, 1) == tight[1]);
}

static void first_tone(void)
{
    pr_core *core;
    init("10 key s ctrl\n20 key q\n");
    core = start(&base);
    assert(step(core, 10) == PR_CORE_WAITING);
    assert(h.tone_changes == 1u && h.last_tone.tick_ms == 10u &&
           h.last_tone.voice == PR_VOICE_SPEAKER && h.last_tone.freq_hz_q8 == (440u << 8) &&
           h.last_tone.volume == 15u);
    assert(step(core, 20) == PR_CORE_EXIT && h.tone_changes == 2u && h.last_tone.freq_hz_q8 == 0u);
}

typedef struct {
    uint8_t saved[2];
    uint32_t read_at, write_at, chunk;
    int32_t write_close_result;
} fake_save;

static pr_file fake_open(void *user, unsigned area, const char *name, unsigned mode)
{
    (void)user;
    assert(area == PR_AREA_SAVE && !strcmp(name, "DEMO.SAV"));
    assert(mode == PR_OPEN_READ || mode == PR_OPEN_WRITE);
    return mode == PR_OPEN_READ ? 0 : 1;
}

static int32_t fake_read(void *user, pr_file f, void *data, uint32_t len)
{
    static const uint8_t initial[] = {3, 1};
    fake_save *s = user;
    assert(f == 0 && len <= 2u - s->read_at);
    if (len > s->chunk)
        len = s->chunk;
    memcpy(data, initial + s->read_at, len);
    s->read_at += len;
    return (int32_t)len;
}

static int32_t fake_write(void *user, pr_file f, const void *data, uint32_t len)
{
    fake_save *s = user;
    assert(f == 1 && len <= 2u - s->write_at);
    if (len > s->chunk)
        len = s->chunk;
    memcpy(s->saved + s->write_at, data, len);
    s->write_at += len;
    return (int32_t)len;
}

static int32_t fake_seek(void *user, pr_file f, uint32_t off)
{
    (void)user;
    (void)f;
    (void)off;
    return -1;
}

static int32_t fake_size(void *user, pr_file f)
{
    (void)user;
    (void)f;
    return 2;
}

static int32_t fake_close(void *user, pr_file f)
{
    fake_save *s = user;
    return f == 0 ? PR_CLOSE_COMPLETE : s->write_close_result;
}

static pr_storage mock_storage(fake_save *s)
{
    return (pr_storage){s, fake_open, fake_read, fake_write, fake_seek, fake_size, fake_close};
}

static void short_read(void)
{
    fake_save s = {.chunk = 1};
    const pr_storage p = mock_storage(&s);
    pr_core *core;
    init("");
    h.plat.storage = &p;
    core = start(&base);
    assert(step(core, 0) == PR_CORE_WAITING && s.read_at == 2u && corner(3, 1) == 15u);
}

static void short_write(void)
{
    fake_save s = {.chunk = 2, .write_close_result = PR_CLOSE_QUEUED};
    const pr_storage p = mock_storage(&s);
    pr_core *core;
    init("1 key s\n");
    h.plat.storage = &p;
    core = start(&base);
    assert(step(core, 0) == PR_CORE_WAITING);
    s.chunk = 1;
    assert(step(core, 1) == PR_CORE_WAITING && s.write_at == 2u);
    assert(s.saved[0] == 3u && s.saved[1] == 1u && !h.log_len);
}

static void failed_close(void)
{
    fake_save s = {.chunk = 2, .write_close_result = -1};
    const pr_storage p = mock_storage(&s);
    pr_core *core;
    init("1 key s\n");
    h.plat.storage = &p;
    core = start(&base);
    assert(step(core, 0) == PR_CORE_WAITING);
    assert(step(core, 1) == PR_CORE_WAITING && s.write_at == 2u);
    assert(strstr(h.log, "cannot close DEMO.SAV after writing") != NULL);
    assert(strstr(h.log, "short write") == NULL);
}

int main(int argc, char **argv)
{
    static const struct { const char *name; void (*run)(void); } cases[] = {
        {"deadline-reached", deadline_reached}, {"deadline-wrap", deadline_wrap},
        {"input-far", input_far}, {"default-pad", default_pad}, {"configured-pad", configured_pad},
        {"parser-extra", parser_extra}, {"frame-pitch", frame_pitch}, {"first-tone", first_tone},
        {"short-read", short_read}, {"short-write", short_write}, {"failed-close", failed_close},
    };
    size_t i;
    for (i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        if (argc == 1 || (argc == 2 && !strcmp(argv[1], cases[i].name))) {
            cases[i].run();
            puts(cases[i].name);
            if (argc == 2)
                return 0;
        }
    }
    return argc == 1 ? 0 : 2;
}
