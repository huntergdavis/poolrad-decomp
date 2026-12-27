#include "sdl_host.h"

#include <string.h>

static int try_pcm(pr_sdl_sound *s)
{
#if defined(PR_USE_SDL3)
    return SDL_TryLockMutex(s->pcm_mutex);
#else
    return SDL_TryLockMutex(s->pcm_mutex) == 0;
#endif
}

/* Keep PCM independent of SDL's blocking device/stream lock. Neither ring
 * endpoint waits: a busy writer accepts zero, and a busy reader leaves the
 * queue alone for the next pull. Only ring metadata and samples are locked. */
static size_t pcm_read(pr_sdl_sound *s, int16_t *samples, size_t count)
{
    size_t i;
    if (!count || !try_pcm(s))
        return 0;
    if (count > s->queued)
        count = s->queued;
    for (i = 0; i < count; ++i)
        samples[i] = s->pcm[(s->read_at + (unsigned)i) % PR_SDL_AUDIO_QUEUE];
    s->read_at = (s->read_at + (unsigned)count) % PR_SDL_AUDIO_QUEUE;
    s->queued -= (unsigned)count;
    SDL_UnlockMutex(s->pcm_mutex);
    return count;
}

/* The device callback owns synthesis and mixing; it never calls the core.
 * Immediate demo tone changes take effect at the next pull. */
static void render_audio(pr_sdl_sound *s, int16_t *samples, size_t count)
{
    const uint32_t period = (uint32_t)PR_SDL_AUDIO_RATE << 8;
    size_t i, pcm_count = pcm_read(s, samples, count);
    for (i = 0; i < count; ++i) {
        int32_t mix = i < pcm_count ? samples[i] : 0;
        unsigned v;
        for (v = 0; v < PR_VOICE_COUNT; ++v) {
            int32_t amp = (int32_t)s->volume[v] * 300;
            if (!amp || !s->freq[v])
                continue;
            if (v == PR_VOICE_NOISE) {
                s->phase[v] += 4000u << 8; /* simple demo noise, not a chip emulator */
                if (s->phase[v] >= period) {
                    s->phase[v] -= period;
                    s->lfsr = (uint16_t)((s->lfsr >> 1) ^ (-(s->lfsr & 1u) & 0xb400u));
                }
                mix += (s->lfsr & 1u) ? amp : -amp;
            } else {
                s->phase[v] += s->freq[v] % period;
                if (s->phase[v] >= period)
                    s->phase[v] -= period;
                mix += s->phase[v] < period / 2u ? amp : -amp;
            }
        }
        samples[i] = (int16_t)(mix > INT16_MAX ? INT16_MAX : mix < INT16_MIN ? INT16_MIN : mix);
    }
}

#if defined(PR_USE_SDL3)
static void SDLCALL fill_stream(void *user, SDL_AudioStream *stream, int bytes, int total)
{
    int16_t chunk[PR_SDL_AUDIO_CHUNK];
    (void)total;
    while (bytes > 0) {
        size_t n = ((size_t)bytes + sizeof *chunk - 1u) / sizeof *chunk;
        int put;
        if (n > PR_SDL_AUDIO_CHUNK)
            n = PR_SDL_AUDIO_CHUNK;
        render_audio(user, chunk, n);
        put = (int)(n * sizeof *chunk);
        if (!SDL_PutAudioStreamData(stream, chunk, put))
            break;
        bytes -= put;
    }
}

static int lock_sound(pr_sdl_sound *s) { return SDL_LockAudioStream(s->device); }
static void unlock_sound(pr_sdl_sound *s) { SDL_UnlockAudioStream(s->device); }
#else
static void SDLCALL fill_device(void *user, Uint8 *bytes, int len)
{
    render_audio(user, (int16_t *)(void *)bytes, (size_t)len / sizeof(int16_t));
}

static int lock_sound(pr_sdl_sound *s) { SDL_LockAudioDevice(s->device); return 1; }
static void unlock_sound(pr_sdl_sound *s) { SDL_UnlockAudioDevice(s->device); }
#endif

static void tones(void *user, const pr_tone *tones_in, uint16_t n)
{
    pr_sdl_sound *s = user;
    unsigned i;
    if (!lock_sound(s))
        return;
    for (i = 0; i < n; ++i) {
        unsigned v = tones_in[i].voice;
        if (v < PR_VOICE_COUNT) {
            s->freq[v] = tones_in[i].freq_hz_q8;
            s->volume[v] = tones_in[i].volume > 15u ? 15u : tones_in[i].volume;
        }
    }
    unlock_sound(s);
}

static size_t pcm_write(void *user, const int16_t *samples, size_t count)
{
    pr_sdl_sound *s = user;
    size_t i;
    if (!count || !try_pcm(s))
        return 0;
    if (count > PR_SDL_AUDIO_QUEUE - s->queued)
        count = PR_SDL_AUDIO_QUEUE - s->queued;
    for (i = 0; i < count; ++i)
        s->pcm[(s->read_at + s->queued + (unsigned)i) % PR_SDL_AUDIO_QUEUE] = samples[i];
    s->queued += (unsigned)count;
    SDL_UnlockMutex(s->pcm_mutex);
    return count;
}

int pr_sdl_audio_open(pr_sdl_sound *s, pr_audio *service)
{
    SDL_AudioSpec spec;
    memset(s, 0, sizeof *s);
    memset(&spec, 0, sizeof spec);
    s->pcm_mutex = SDL_CreateMutex();
    if (!s->pcm_mutex)
        return 0;
    s->lfsr = 0xace1u;
    spec.freq = PR_SDL_AUDIO_RATE;
    spec.channels = 1;
#if defined(PR_USE_SDL3)
    spec.format = SDL_AUDIO_S16;
    s->device = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, fill_stream, s);
    if (s->device && !SDL_ResumeAudioStreamDevice(s->device))
        goto fail;
#else
    spec.format = AUDIO_S16SYS;
    spec.samples = PR_SDL_AUDIO_CHUNK;
    spec.callback = fill_device;
    spec.userdata = s;
    s->device = SDL_OpenAudioDevice(NULL, 0, &spec, NULL, 0);
    if (s->device)
        SDL_PauseAudioDevice(s->device, 0);
#endif
    if (!s->device)
        goto fail;
    *service = (pr_audio){.user = s, .pcm_rate = PR_SDL_AUDIO_RATE, .pcm_chunk = PR_SDL_AUDIO_CHUNK,
                          .pcm_queue = PR_SDL_AUDIO_QUEUE, .tones = tones, .pcm_write = pcm_write};
    return 1;
fail:
    pr_sdl_audio_close(s);
    return 0;
}

void pr_sdl_audio_close(pr_sdl_sound *s)
{
    if (s->device) {
#if defined(PR_USE_SDL3)
        SDL_DestroyAudioStream(s->device);
#else
        SDL_CloseAudioDevice(s->device);
#endif
        s->device = 0;
    }
    if (s->pcm_mutex) {
        SDL_DestroyMutex(s->pcm_mutex);
        s->pcm_mutex = NULL;
    }
}
