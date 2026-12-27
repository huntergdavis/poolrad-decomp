#ifndef POOLRAD_LIBRETRO_INPUT_H
#define POOLRAD_LIBRETRO_INPUT_H

#include "poolrad/platform.h"
#include <libretro.h>

typedef struct pr_lr_pad pr_lr_pad;

typedef struct {
    pr_input service;
    pr_lr_pad *pads;
    pr_event *events;
    size_t count, next, capacity;
    int failed;
} pr_lr_input;

int pr_lr_input_default(pr_lr_input *s);
int pr_lr_input_select(pr_lr_input *s, unsigned port, unsigned device);
void pr_lr_input_sample(pr_lr_input *s, retro_input_state_t state);
void pr_lr_input_key(pr_lr_input *s, bool down, unsigned key, uint32_t text, uint16_t mods);
void pr_lr_input_reset(pr_lr_input *s);
void pr_lr_input_close(pr_lr_input *s);

#endif
