#include "internal.h"
#include <assert.h>
#include <stdio.h>

int step_suite(void);
static unsigned calls;

pr_u25_move_status check_step(pr_u25_move_state *s)
{
    pr_u25_move_state other;
    if (s) other = *s;
    pr_u25_move_status got = map_step_party_and_refresh_geo_cache(s ? &other : NULL);
    pr_u25_move_status want = pr_u25_entry19(s);
    assert(want == got);
    if (s) {
        assert(s->x == other.x && s->y == other.y && s->facing == other.facing);
        assert(s->cell == other.cell && s->nibble == other.nibble);
        assert(s->map_buffer == other.map_buffer && s->map_id == other.map_id &&
               s->nibble_frame_residue == other.nibble_frame_residue);
    }
    ++calls;
    return want;
}

int main(void)
{
    assert(!step_suite());
    uint8_t pages[1024];
    for (unsigned i = 0; i < sizeof pages; ++i) pages[i] = (uint8_t)(i * 29 + 7);
    for (unsigned x = 0; x < 256; ++x)
        for (unsigned f = 0; f < 256; ++f) {
            pr_u25_move_state s = {x, 255 - x, f, 0xa5, 0x55, 1, pages, x};
            check_step(&s);
        }
    printf("19DB portable: %u comparisons\n", calls);
}
