#include "internal.h"
#include <assert.h>

static pr_u3bd_wallset_status compare_load(pr_u3bd_wallset_state *, uint8_t,
                                           const pr_u3bd_wallset_callouts *, pr_u3bd_wallset_report *);
#define main loader_suite
#define pr_u3bd_entry7 compare_load
#include "../../recovered/test_overlay_u3bd_wallset.c"
#undef pr_u3bd_entry7
#undef main

static unsigned comparisons;

static pr_u3bd_wallset_status compare_load(pr_u3bd_wallset_state *state, uint8_t id,
                                           const pr_u3bd_wallset_callouts *calls,
                                           pr_u3bd_wallset_report *report)
{
    capture *log = calls ? calls->ctx : NULL;
    capture initial, observed;
    pr_u3bd_wallset_report got;
    uint8_t before[1024], after[1024];
    uint8_t *buffer = state ? state->buffer : NULL;
    uint16_t word = state ? state->window0_word_c5 : 0;
    if (log) memcpy(&initial, log, sizeof initial);
    if (buffer) memcpy(before, buffer, sizeof before);
    pr_u3bd_wallset_status status = map_load_3d_map_geometry(state, id, calls, report ? &got : NULL);
    uint16_t saved = state ? state->window0_word_c5 : 0;
    if (state) state->window0_word_c5 = word;
    if (buffer) {
        memcpy(after, buffer, sizeof after);
        memcpy(buffer, before, sizeof before);
    }
    if (log) {
        memcpy(&observed, log, sizeof observed);
        memcpy(log, &initial, sizeof initial);
    }
    pr_u3bd_wallset_status expected = pr_u3bd_entry7(state, id, calls, report);
    assert(status == expected);
    if (report) assert(!memcmp(report, &got, sizeof got));
    if (state) assert(saved == state->window0_word_c5);
    if (buffer) assert(!memcmp(buffer, after, sizeof after));
    if (log) assert(!memcmp(log, &observed, sizeof observed));
    ++comparisons;
    return expected;
}

int main(void)
{
    assert(!loader_suite());
    pr_u3bd_wallset_state state;
    pr_u3bd_wallset_report report;
    capture log;
    uint8_t buffer[1024];
    pr_u3bd_wallset_callouts hooks = all(&log);
    for (unsigned i = 0; i < 65536; ++i) {
        setup(&state, buffer, &log, (uint16_t)i);
        state.file_number = i >> 8;
        compare_load(&state, (uint8_t)i, &hooks, &report);
        setup(&state, buffer, &log, 0x402);
        state.file_number = i >> 8;
        log.block[2 + (i & 1023)] ^= 0x3c;
        compare_load(&state, (uint8_t)i, &hooks, &report);
    }
    printf("10C7 portable: %u comparisons\n", comparisons);
}
