#include "internal.h"
#include <assert.h>

static pr_u68_step_status compare_step(pr_u68_step_state *, pr_u68_step_report *);
/* Keep the retained suite's private hook recorder and all its assertions. */
#define main wrapped_suite
#define pr_u68_step_coordinate_writer compare_step
#include "../../recovered/test_overlay_u68_coordinate_writer.c"
#undef pr_u68_step_coordinate_writer
#undef main

static unsigned comparisons;

static pr_u68_step_status compare_step(pr_u68_step_state *s, pr_u68_step_report *report)
{
    pr_u68_step_state before, after;
    rec initial, recorded;
    rec *log = s && s->hooks ? s->hooks->ctx : NULL;
    if (log) memcpy(&initial, log, sizeof initial);
    if (s) memcpy(&before, s, sizeof before);
    pr_u68_step_report got;
    pr_u68_step_status status = map_commit_wrapped_party_step(s, report ? &got : NULL);
    if (s) {
        memcpy(&after, s, sizeof after);
        memcpy(s, &before, sizeof before);
    }
    if (log) {
        memcpy(&recorded, log, sizeof recorded);
        memcpy(log, &initial, sizeof initial);
    }
    pr_u68_step_status expected = pr_u68_step_coordinate_writer(s, report);
    assert(status == expected);
    if (s) assert(!memcmp(&after, s, sizeof after));
    if (log) assert(!memcmp(&recorded, log, sizeof recorded));
    if (report) assert(!memcmp(&got, report, sizeof got));
    ++comparisons;
    return expected;
}

int main(void)
{
    assert(!wrapped_suite());
    uint8_t buffer[BUF_SIZE], tab[TABLE_SIZE], window[WIN1_SIZE];
    fill_buffer(buffer);
    pr_u68_step_state state;
    pr_u68_step_hooks hooks;
    pr_u68_step_report report;
    rec log;
    for (unsigned i = 0; i < 65536; ++i) {
        setup_staged(&state, &hooks, &log, window, tab, buffer);
        state.facing = (uint8_t)i;
        state.party_x = (uint8_t)(i >> 8);
        state.party_y = 255 - state.party_x;
        tab[state.facing] = (uint8_t)i;
        tab[state.facing + 9] = (uint8_t)(i * 37);
        compare_step(&state, &report);
    }
    setup_staged(&state, &hooks, &log, window, tab, buffer);
    state.direction_table_size = 7;
    tab[6] = 2;
    assert(compare_step(&state, NULL) == PR_U68_STEP_ARGUMENT && state.party_x == 17);
    printf("073B portable: %u comparisons\n", comparisons);
}
