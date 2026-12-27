#include "internal.h"
#include <assert.h>

static pr_u68_0818_status compare_tile(pr_u68_0818_state *, pr_u68_0818_report *);
#define main tile_suite
#define pr_u68_0818_run compare_tile
#include "../../recovered/test_overlay_u68_tile_step_0818.c"
#undef pr_u68_0818_run
#undef main

static unsigned comparisons;

static pr_u68_0818_status compare_tile(pr_u68_0818_state *s, pr_u68_0818_report *report)
{
    H initial, recorded;
    uint8_t before[W0], after[W0];
    pr_u68_0818_report got;
    if (s) memcpy(&initial, s->ctx, sizeof initial);
    memcpy(before, win0, W0);
    pr_u68_0818_status status = map_try_tile_map_step(s, report ? &got : NULL);
    memcpy(after, win0, W0);
    memcpy(win0, before, W0);
    if (s) {
        memcpy(&recorded, s->ctx, sizeof recorded);
        memcpy(s->ctx, &initial, sizeof initial);
    }
    pr_u68_0818_status expected = pr_u68_0818_run(s, report);
    assert(status == expected && !memcmp(win0, after, W0));
    if (report) assert(!memcmp(&got, report, sizeof got));
    if (s) assert(!memcmp(s->ctx, &recorded, sizeof recorded));
    ++comparisons;
    return expected;
}

int main(void)
{
    assert(!tile_suite());
    pr_u68_0818_state state;
    pr_u68_0818_report report;
    H log;
    setup(&state, &log);
    memset(tab, 0, sizeof tab);
    put_words(0, 35, 0);
    ds_image[0x3c76] = 127;
    state.ds_size = 0x3c77; /* selector valid, tile beyond end */
    assert(compare_tile(&state, &report) == PR_U68_0818_ARGUMENT);
    state.ds_size = sizeof ds_image;
    for (unsigned i = 0; i < 256; ++i) {
        put_words(7, 35, 0);
        ds_image[0x3c76] = (uint8_t)i;
        assert(compare_tile(&state, NULL) == PR_U68_0818_OK);
    }
    printf("0818 portable: %u comparisons\n", comparisons);
}
