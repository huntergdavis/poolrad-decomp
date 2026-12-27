/* Command line: run the demo core on the headless backend.
 *
 *   poolrad_headless_demo SCRIPT SAVE_DIR [OUT.bmp] [SCALE]
 *
 * Prints the final status, the frame count and every frame hash, and writes the last frame
 * as a BMP when OUT.bmp is given. Example script lines: "0 key RIGHT", "200 key s",
 * "900 key q" (see headless.h). */
#include <stdio.h>
#include <stdlib.h>

#include "headless.h"

static uint8_t store[1280u * 800u];
static uint64_t core_memory[(1280u * 800u + 65536u) / 8u];
static pr_headless h;
static char script[65536];

int main(int argc, char **argv)
{
    pr_core_config cfg = {.pixel_format = PR_PIXELS_INDEX8, .scale = 1};
    pr_core *core;
    pr_core_status s;
    FILE *f;
    size_t n;
    int added;
    uint32_t i;
    if (argc < 3 || argc > 5) {
        fprintf(stderr, "usage: %s SCRIPT SAVE_DIR [OUT.bmp] [SCALE]\n", argv[0]);
        return 2;
    }
    if (argc == 5)
        cfg.scale = (uint8_t)atoi(argv[4]);
    f = fopen(argv[1], "rb");
    if (!f) {
        perror(argv[1]);
        return 2;
    }
    n = fread(script, 1, sizeof script - 1u, f);
    fclose(f);
    script[n] = '\0';
    pr_headless_init(&h, store, sizeof store);
    h.video.pixel_formats = PR_CAN_INDEX8;
    if (pr_headless_set_dir(&h, PR_AREA_SAVE, argv[2]) != 0) {
        fputs("save folder path too long\n", stderr);
        return 2;
    }
    added = pr_headless_load_script(&h, script);
    if (added < 0) {
        fprintf(stderr, "%s: bad line %d\n", argv[1], -added);
        return 2;
    }
    core = pr_core_init(core_memory, sizeof core_memory, &h.plat, &cfg);
    if (!core) {
        fputs("pr_core_init refused the configuration\n", stderr);
        return 2;
    }
    s = pr_core_run(core);
    pr_headless_close_all(&h);
    printf("status %d, %u events, %u frames, %llu ms virtual, %u errors\n", (int)s, (unsigned)added,
           (unsigned)h.frames, (unsigned long long)h.now_ms, (unsigned)h.errors);
    for (i = 0; i < h.frames && i < PR_HL_MAX_HASHES; i++)
        printf("frame %u %016llx\n", (unsigned)i, (unsigned long long)h.hashes[i]);
    if (h.log_len)
        fputs(h.log, stdout);
    if (argc >= 4 && pr_headless_write_bmp(&h, argv[3]) != 0) {
        fprintf(stderr, "cannot write %s\n", argv[3]);
        return 1;
    }
    return h.errors || (s != PR_CORE_EXIT && s != PR_CORE_QUIT) ? 1 : 0;
}
