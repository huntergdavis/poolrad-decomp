#define _POSIX_C_SOURCE 200809L
#include "device.h"
#include "common/texts.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Core instance lives inside caller-supplied memory per poolrad/platform.h. */
struct pr_core {
    const pr_plat *plat;
    pr_core_config config;
    struct dev_options opts;
};

static struct dev_options g_pending_opts;
static bool g_has_pending_opts;

/* Configure options that main.c passes before calling pr_core_init. */
void poolrad_core_set_options(const struct dev_options *opts)
{
    if (opts) {
        g_pending_opts = *opts;
        g_has_pending_opts = true;
    } else {
        memset(&g_pending_opts, 0, sizeof(g_pending_opts));
        g_has_pending_opts = false;
    }
}

/* Return required memory block size for the caller-owned core state. */
size_t pr_core_memory_size(const pr_core_config *config)
{
    (void)config;
    return sizeof(struct pr_core) + 65536u;
}

/* Return required alignment for the caller-owned core memory block. */
size_t pr_core_memory_align(void)
{
    return 16u;
}

/* Initialize the core inside caller-supplied memory without performing file I/O. */
pr_core *pr_core_init(void *memory, size_t size, const pr_plat *plat,
                      const pr_core_config *config)
{
    if (!memory || size < pr_core_memory_size(config) || !plat ||
        plat->api_version != PR_PLAT_API_VERSION || !plat->time || !plat->time->ticks_ms) {
        return NULL;
    }

    struct pr_core *core = (struct pr_core *)memory;
    memset(core, 0, sizeof(*core));
    core->plat = plat;
    if (config)
        core->config = *config;
    if (g_has_pending_opts)
        core->opts = g_pending_opts;
    return core;
}

/* Run the game core to completion, yielding only through plat->time->wait. */
pr_core_status pr_core_run(pr_core *core)
{
    if (!core || !core->plat || !core->plat->time || !core->plat->time->wait)
        return PR_CORE_UNSUPPORTED;

    if (core->opts.game_dir[0] && chdir(core->opts.game_dir) != 0) {
        fprintf(stderr, "Cannot enter game directory: %s\n", core->opts.game_dir);
        return PR_CORE_ERROR;
    }

    if (!dev_init(core->plat, &core->opts)) {
        fprintf(stderr, "Cannot load the required game tables. Check START.EXE, GAME.OVR and ITEMS.\n");
        return PR_CORE_ERROR;
    }

    /* Ensure the shared text catalog is loaded before initialize_startup_config(). */
    extern int game_texts_load(const char *start_exe, const char *game_ovr);
    if (game_texts_load("START.EXE", "GAME.OVR") != 0) {
        fprintf(stderr, "game_texts_load failed for START.EXE / GAME.OVR\n");
        dev_shutdown();
        return PR_CORE_ERROR;
    }

    if (g_dev.opts.skip_title)
        snprintf(g_dev.opts.arg1, sizeof g_dev.opts.arg1, "%s", game_text(TEXT_STARTUP_SKIP_TITLE_ARG));

    /* Preload UI border (8X8D1.DAX 202 -> slot 4) and common wall (203 -> slot 0) sets. */
    extern void load_symbol_set(uint8_t slot, uint8_t index);
    load_symbol_set(0, 203);
    load_symbol_set(4, 202);

    /* Run the real Pool of Radiance startup and main entry point. */
    initialize_startup_config();
    enter_main_program();

    dev_shutdown();
    return g_dev.quit_requested ? PR_CORE_QUIT : PR_CORE_EXIT;
}

/* Resumable step entry point (not yet supported by the blocking DOS loop). */
pr_core_status pr_core_step(pr_core *core, pr_wake *wake)
{
    (void)core;
    (void)wake;
    return PR_CORE_UNSUPPORTED;
}
