/* Exercise the actual SDL callback with a dummy playback device. */
#include "sdl_host.h"
#if defined(PR_USE_SDL3)
#include <SDL3/SDL_main.h>
typedef SDL_Semaphore test_semaphore;
#else
typedef SDL_sem test_semaphore;
#endif

#undef NDEBUG
#include <assert.h>
#include <stdio.h>

typedef struct {
    const pr_audio *audio;
    const int16_t *samples;
    size_t count;
    test_semaphore *finished;
} write_job;

static int SDLCALL writer(void *user)
{
    write_job *job = user;
    size_t wrote = job->audio->pcm_write(job->audio->user, job->samples, job->count);
#if defined(PR_USE_SDL3)
    SDL_SignalSemaphore(job->finished);
#else
    assert(SDL_SemPost(job->finished) == 0);
#endif
    return (int)wrote;
}

static void pause_device(pr_sdl_sound *s, int pause)
{
#if defined(PR_USE_SDL3)
    assert(pause ? SDL_PauseAudioStreamDevice(s->device) : SDL_ResumeAudioStreamDevice(s->device));
#else
    SDL_PauseAudioDevice(s->device, pause);
#endif
}

static void lock_pcm(pr_sdl_sound *s)
{
#if defined(PR_USE_SDL3)
    SDL_LockMutex(s->pcm_mutex);
#else
    assert(SDL_LockMutex(s->pcm_mutex) == 0);
#endif
}

/* The writer must finish while a DIFFERENT thread still owns the lock. If it
 * waits, release the lock before joining so the regression fails cleanly. */
static void check_contention(pr_sdl_sound *s, const pr_audio *audio,
                             const int16_t *samples, int hold_device)
{
    write_job job = {audio, samples, 17u, SDL_CreateSemaphore(0)};
    SDL_Thread *thread;
    int returned, wrote;
    assert(job.finished);
    if (hold_device) {
#if defined(PR_USE_SDL3)
        assert(SDL_LockAudioStream(s->device));
#else
        SDL_LockAudioDevice(s->device);
#endif
    } else {
        lock_pcm(s);
    }
    thread = SDL_CreateThread(writer, "pcm writer", &job);
    assert(thread);
#if defined(PR_USE_SDL3)
    returned = SDL_WaitSemaphoreTimeout(job.finished, 1000);
#else
    returned = SDL_SemWaitTimeout(job.finished, 1000) == 0;
#endif
    if (hold_device) {
#if defined(PR_USE_SDL3)
        SDL_UnlockAudioStream(s->device);
#else
        SDL_UnlockAudioDevice(s->device);
#endif
    } else {
        SDL_UnlockMutex(s->pcm_mutex);
    }
    SDL_WaitThread(thread, &wrote);
    SDL_DestroySemaphore(job.finished);
    assert(returned && "PCM returned only after a held lock was released");
    assert(wrote == (hold_device ? 17 : 0));
}

static void drain(pr_sdl_sound *s, unsigned expected_read_at)
{
    const uint32_t start = (uint32_t)SDL_GetTicks();
    pause_device(s, 0);
    for (;;) {
        unsigned queued, read_at;
        lock_pcm(s);
        queued = s->queued;
        read_at = s->read_at;
        SDL_UnlockMutex(s->pcm_mutex);
        if (!queued) {
            assert(read_at == expected_read_at);
            break;
        }
        assert((uint32_t)SDL_GetTicks() - start < 2000u && "dummy device did not drain PCM");
        SDL_Delay(5);
    }
    pause_device(s, 1);
}

int main(int argc, char **argv)
{
    pr_sdl_sound sound;
    pr_audio audio;
    int16_t samples[PR_SDL_AUDIO_QUEUE + 8u];
    size_t i;
    (void)argc;
    (void)argv;
#if defined(PR_USE_SDL3)
    assert(SDL_Init(SDL_INIT_AUDIO));
#else
    assert(SDL_Init(SDL_INIT_AUDIO) == 0);
#endif
    assert(SDL_GetCurrentAudioDriver() && SDL_strcmp(SDL_GetCurrentAudioDriver(), "dummy") == 0);
    assert(pr_sdl_audio_open(&sound, &audio));
    assert(audio.pcm_queue == PR_SDL_AUDIO_QUEUE);
    pause_device(&sound, 1);
    for (i = 0; i < sizeof samples / sizeof *samples; ++i)
        samples[i] = (int16_t)(i + 1u);

    check_contention(&sound, &audio, samples, 1);
    check_contention(&sound, &audio, samples, 0);
    lock_pcm(&sound);
    assert(sound.queued == 17u && sound.read_at == 0u);
    SDL_UnlockMutex(sound.pcm_mutex);
    drain(&sound, 17u);

    assert(audio.pcm_write(audio.user, NULL, 0) == 0u);
    assert(audio.pcm_write(audio.user, samples, PR_SDL_AUDIO_QUEUE - 3u) == PR_SDL_AUDIO_QUEUE - 3u);
    assert(audio.pcm_write(audio.user, samples + PR_SDL_AUDIO_QUEUE - 3u, 9u) == 3u);
    assert(audio.pcm_write(audio.user, samples, 1u) == 0u);
    lock_pcm(&sound);
    assert(sound.queued == PR_SDL_AUDIO_QUEUE && sound.read_at == 17u);
    for (i = 0; i < PR_SDL_AUDIO_QUEUE; ++i)
        assert(sound.pcm[(sound.read_at + i) % PR_SDL_AUDIO_QUEUE] == samples[i]);
    SDL_UnlockMutex(sound.pcm_mutex);
    drain(&sound, 17u);
    assert(audio.pcm_write(audio.user, samples, 1u) == 1u);
    drain(&sound, 18u);

    pr_sdl_audio_close(&sound);
    assert(!sound.device && !sound.pcm_mutex);
    SDL_Quit();
    puts("dummy SDL PCM: device and queue contention, zero, short/full prefix, wrap and drain passed");
    return 0;
}
