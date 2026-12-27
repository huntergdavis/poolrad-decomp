/* Linked only into native smoke targets. The real host main owns startup,
 * core stepping, pending-event delivery, and shutdown. */
#include "sdl_host.h"

#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int expired, saw_quit, with_audio;

void pr_sdl_test_ready(const pr_plat *plat)
{
    const char *mode = getenv("POOLRAD_TEST_AUDIO");
    assert(mode && (!strcmp(mode, "dummy") || !strcmp(mode, "absent")));
    with_audio = !strcmp(mode, "dummy");
    assert(plat->input && plat->input->poll_event && plat->time && plat->time->wait);
    assert(plat->storage && plat->storage->file_open);
    if (with_audio) {
        assert(plat->audio && plat->audio->tones && plat->audio->pcm_write);
        assert(plat->audio->pcm_rate == PR_SDL_AUDIO_RATE);
        assert(SDL_GetCurrentAudioDriver() && !strcmp(SDL_GetCurrentAudioDriver(), "dummy"));
    } else {
        assert(!plat->audio && !(SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO));
    }
}

int pr_sdl_test_wait_timeout(SDL_Event *event, int ms)
{
    uint32_t before;
    int got;
    assert(ms > 0 && !saw_quit);
    if (expired) {
        SDL_Event quit = {0};
        /* Queue the event only once the real timed wait has elapsed. Flush
         * unrelated dummy-driver events before queuing our single input. */
        SDL_PumpEvents();
        SDL_FlushEvents(PR_SDLEV(FIRSTEVENT, FIRST), PR_SDLEV(LASTEVENT, LAST));
        quit.type = PR_SDLEV(QUIT, QUIT);
        assert(SDL_PushEvent(&quit) == 1);
    }
    before = (uint32_t)SDL_GetTicks();
    SDL_ClearError();
    got = SDL_WaitEventTimeout(event, ms);
    if (expired) {
        assert(got && event->type == PR_SDLEV(QUIT, QUIT));
        saw_quit = 1;
    } else if (!got) {
        assert(!*SDL_GetError());
        /* SDL tick rounding can differ from the clock used by its waiter. */
        assert((uint32_t)SDL_GetTicks() - before + 1u >= (uint32_t)ms);
        expired = 1;
    }
    return got;
}

void pr_sdl_test_finished(pr_core_status status)
{
    assert(expired && saw_quit && status == PR_CORE_QUIT);
    assert(SDL_WasInit(0) == 0);
    printf("native SDL: deadline elapsed, queued quit reached core, SDL shut down; audio %s\n",
           with_audio ? "attached (dummy)" : "unavailable (optional fallback)");
}
