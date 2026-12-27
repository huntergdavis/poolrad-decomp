#ifndef POOLRAD_LIBRETRO_AUDIO_H
#define POOLRAD_LIBRETRO_AUDIO_H

#include "poolrad/platform.h"
#include <libretro.h>

enum { PR_LR_FPS = 60, PR_LR_RATE = 48000, PR_LR_AUDIO_FRAME = PR_LR_RATE / PR_LR_FPS };

typedef struct {
    pr_audio service;
    uint32_t freq[PR_VOICE_COUNT], phase[PR_VOICE_COUNT];
    uint8_t volume[PR_VOICE_COUNT];
    uint16_t noise;
    int16_t mono[2u * PR_LR_AUDIO_FRAME];
    size_t read_at, queued;
    int16_t stereo[4u * PR_LR_AUDIO_FRAME];
    size_t pending;
} pr_lr_audio;

void pr_lr_audio_reset(pr_lr_audio *s);
void pr_lr_audio_frame(pr_lr_audio *s, retro_audio_sample_batch_t batch);

#endif
