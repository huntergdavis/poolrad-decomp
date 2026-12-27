/* Standalone API regression: ordered borrowed asset lists are not capped at four. */
#include "poolrad/platform.h"

#undef NDEBUG
#include <assert.h>

int main(void)
{
    const char *const art[] = {"a", "b", "c", "d", "e", "f"};
    const char *const sound[] = {"g", "h", "i", "j", "k"};
    const pr_core_config cfg = {
        .art_sets = art, .art_set_count = sizeof art / sizeof art[0],
        .sound_sets = sound, .sound_set_count = sizeof sound / sizeof sound[0],
        .pixel_format = PR_PIXELS_INDEX8, .scale = 1,
    };
    assert(cfg.art_sets == art && cfg.art_set_count == 6u && cfg.art_sets[5][0] == 'f');
    assert(cfg.sound_sets == sound && cfg.sound_set_count == 5u && cfg.sound_sets[4][0] == 'k');
    assert(PR_CLOSE_COMPLETE == 0 && PR_CLOSE_QUEUED > 0);
    return 0;
}
