#ifndef POOLRAD_SDL_HOST_H
#define POOLRAD_SDL_HOST_H

#if defined(PR_USE_SDL3)
#include <SDL3/SDL.h>
#define PR_SDLEV(sdl2, sdl3) SDL_EVENT_##sdl3
#define PR_PAD_ENUM(name, legacy) SDL_GAMEPAD_##name
#else
#include <SDL.h>
#define PR_SDLEV(sdl2, sdl3) SDL_##sdl2
#define PR_PAD_ENUM(name, legacy) SDL_CONTROLLER_##legacy
#endif
#include "poolrad/platform.h"

typedef struct pr_sdl_pad pr_sdl_pad;

/* Translate at most one neutral event. No game bindings. */
int pr_sdl_pad_event(pr_sdl_pad **pads, const SDL_Event *event, pr_event *out);
void pr_sdl_pad_close_all(pr_sdl_pad **pads);

#define PR_SDL_AUDIO_RATE 48000
#define PR_SDL_AUDIO_CHUNK 256u
#define PR_SDL_AUDIO_QUEUE 1024u

typedef struct {
#if defined(PR_USE_SDL3)
    SDL_AudioStream *device;
    SDL_Mutex *pcm_mutex;
#else
    SDL_AudioDeviceID device;
    SDL_mutex *pcm_mutex;
#endif
    uint32_t freq[PR_VOICE_COUNT], phase[PR_VOICE_COUNT];
    uint8_t volume[PR_VOICE_COUNT];
    uint16_t lfsr;
    /* Only the PCM ring is protected by pcm_mutex; tones use the SDL device lock. */
    int16_t pcm[PR_SDL_AUDIO_QUEUE];
    unsigned read_at, queued;
} pr_sdl_sound;

int pr_sdl_audio_open(pr_sdl_sound *sound, pr_audio *service);
void pr_sdl_audio_close(pr_sdl_sound *sound);
#endif
