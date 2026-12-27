#ifndef POOLRAD_TARGET_VIDEO_H
#define POOLRAD_TARGET_VIDEO_H

#include "poolrad/platform.h"

/* Compile-only skeletons. The native presenter is the only implemented table.
 * Caller owns its storage and supplies all other services independently. */
typedef struct {
    pr_video service;
    unsigned selector, previous_mode;
} pr_dos_video;

int pr_dos_video_open(pr_dos_video *video);
void pr_dos_video_close(pr_dos_video *video);

typedef struct {
    pr_video service;
    int background;
} pr_nds_video;

int pr_nds_video_open(pr_nds_video *video);
#endif
