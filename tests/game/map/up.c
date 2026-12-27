#include "internal.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int up_suite(void);
static unsigned calls;

pr_u68_up_status check_up(pr_u68_up_state *s, pr_u68_up_report *report)
{
    pr_u68_up_state copy;
    pr_u68_up_report other;
    uint8_t window[0x800];
    if (s) {
        copy = *s;
        if (s->window1) {
            assert(s->window1_size <= sizeof window);
            memcpy(window, s->window1, s->window1_size);
            copy.window1 = window;
        }
    }
    pr_u68_up_status got = map_preflight_up_grid_boundary(s ? &copy : NULL, report ? &other : NULL);
    pr_u68_up_status want = pr_u68_up_preflight(s, report);
    assert(got == want);
    if (s) {
        assert(s->party_x == copy.party_x && s->party_y == copy.party_y && s->facing == copy.facing);
        if (s->window1) assert(!memcmp(window, s->window1, s->window1_size));
    }
    /* Both routines zero the whole report before any host guard. */
    if (report) assert(!memcmp(report, &other, sizeof other));
    ++calls;
    return want;
}

int main(void)
{
    assert(!up_suite());
    printf("068D portable: %u comparisons\n", calls);
}
