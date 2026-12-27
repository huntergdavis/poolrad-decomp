#ifndef POOLRAD_LIBRETRO_FILES_H
#define POOLRAD_LIBRETRO_FILES_H

#include "poolrad/platform.h"
#include <stdio.h>

typedef struct {
    pr_storage service;
    char *game_root, *save_root;
    FILE **handles;
    size_t count;
} pr_lr_files;

/* Read a one-line content marker and resolve its existing directory. Caller frees it. */
char *pr_lr_content_root(const char *marker);
int pr_lr_is_dir(const char *path);
/* Takes ownership of game_root. Copies a usable save directory, if present. */
int pr_lr_files_open(pr_lr_files *files, char *game_root, const char *save_root);
int pr_lr_files_close(pr_lr_files *files);

#endif
