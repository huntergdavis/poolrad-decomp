#include "audio.h"
#include <string.h>

#define MONO_CAPACITY (2u * PR_LR_AUDIO_FRAME)

static void tones(void *user, const pr_tone *changes, uint16_t count)
{
    pr_lr_audio *s = user;
    unsigned i;
    for (i = 0; i < count; ++i) {
        const pr_tone *t = &changes[i];
        unsigned voice = t->voice;
        if (voice < PR_VOICE_COUNT) {
            s->freq[voice] = t->freq_hz_q8;
            s->volume[voice] = t->volume > 15u ? 15u : t->volume;
        }
    }
}

static size_t pcm(void *user, const int16_t *samples, size_t count)
{
    pr_lr_audio *s = user;
    size_t i;
    if (count > MONO_CAPACITY - s->queued)
        count = MONO_CAPACITY - s->queued;
    for (i = 0; i < count; ++i)
        s->mono[(s->read_at + s->queued + i) % MONO_CAPACITY] = samples[i];
    s->queued += count;
    return count;
}

void pr_lr_audio_reset(pr_lr_audio *s)
{
    memset(s, 0, sizeof *s);
    s->noise = 0xace1u;
    s->service = (pr_audio){.user = s, .pcm_rate = PR_LR_RATE,
        .pcm_chunk = PR_LR_AUDIO_FRAME, .pcm_queue = MONO_CAPACITY,
        .tones = tones, .pcm_write = pcm};
}

static int16_t mix(pr_lr_audio *s)
{
    const uint32_t period = (uint32_t)PR_LR_RATE << 8;
    int32_t sum = 0;
    unsigned voice;
    if (s->queued) {
        sum = s->mono[s->read_at];
        s->read_at = (s->read_at + 1u) % MONO_CAPACITY;
        --s->queued;
    }
    for (voice = 0; voice < PR_VOICE_COUNT; ++voice) {
        const int32_t amp = (int32_t)s->volume[voice] * 300;
        uint32_t hz = s->freq[voice];
        if (!hz || !amp)
            continue;
        if (voice == PR_VOICE_NOISE) {
            /* A simple synthetic demo noise, not a PSG register emulator. */
            s->phase[voice] += 4000u << 8;
            if (s->phase[voice] >= period) {
                s->phase[voice] -= period;
                s->noise = (uint16_t)((s->noise >> 1) ^ ((s->noise & 1u) ? 0xb400u : 0u));
            }
            sum += (s->noise & 1u) ? amp : -amp;
        } else {
            s->phase[voice] = (s->phase[voice] + hz % period) % period;
            sum += s->phase[voice] < period / 2u ? amp : -amp;
        }
    }
    return (int16_t)(sum > INT16_MAX ? INT16_MAX : sum < INT16_MIN ? INT16_MIN : sum);
}

void pr_lr_audio_frame(pr_lr_audio *s, retro_audio_sample_batch_t batch)
{
    size_t i, used, keep, total = s->pending + PR_LR_AUDIO_FRAME;
    if (!batch)
        return;
    for (i = s->pending; i < total; ++i) {
        const int16_t sample = mix(s);
        s->stereo[2u * i] = sample;
        s->stereo[2u * i + 1u] = sample;
    }
    used = batch(s->stereo, total);
    keep = used < total ? total - used : 0;
    if (keep > PR_LR_AUDIO_FRAME)
        keep = PR_LR_AUDIO_FRAME; /* Drop stale audio instead of blocking the frontend. */
    if (keep)
        memmove(s->stereo, s->stereo + 2u * (total - keep), 2u * keep * sizeof *s->stereo);
    s->pending = keep;
}
