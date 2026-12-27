/* Headless platform backend: implements include/poolrad/platform.h without a window or SDL.
 *
 * Purpose: prove the interface and run cores in tests and CI.
 *   - Input comes from a script of timed key, pointer and quit events.
 *   - Time is virtual: ticks_ms only moves inside wait(), which jumps straight to the
 *     deadline or to the next scripted event, so runs are fast and repeat exactly.
 *   - Every presented frame is copied (indexed or truecolour) and hashed (FNV-1a 64);
 *     the last one can be written as a BMP file.
 *   - Files: the game and asset areas are read-only folders, the save area is a writable
 *     folder (a test passes a temporary one).
 *   - Tones and music commands are counted and the last one is kept.
 *
 * The backend uses C99 and stdio; it allocates nothing: the caller owns the struct and the
 * frame store. Not thread-safe (nor needs to be: pr_plat is single-threaded). */
#ifndef POOLRAD_PLATFORM_HEADLESS_H
#define POOLRAD_PLATFORM_HEADLESS_H

#include <stddef.h>
#include <stdint.h>

#include "poolrad/platform.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PR_HL_MAX_EVENTS 256u
#define PR_HL_MAX_FILES 8u
#define PR_HL_MAX_HASHES 256u
#define PR_HL_PATH_MAX 512u
#define PR_HL_LOG_MAX 2048u
/* After this many waits without the core ending, the backend sends PR_EVENT_QUIT and
 * reports a runaway, so a broken core cannot hang a test. */
#define PR_HL_MAX_WAITS 1000000u
/* Default for pr_headless.idle_quit_ms. */
#define PR_HL_DEFAULT_IDLE_QUIT_MS 10000u

typedef struct {
    uint64_t at_ms; /* elapsed script time, not a modular tick */
    pr_event event;
} pr_hl_scripted;

typedef struct {
    pr_plat plat; /* initialized tables point into this instance; do not move it */
    pr_video video;
    pr_input input;
    pr_audio audio;
    pr_storage storage;
    pr_time time;

    /* Unwrapped elapsed time; only the platform ticks callback truncates it. */
    uint64_t now_ms;
    pr_clock clock_at_zero; /* local_time() = this + now_ms */
    uint32_t waits;

    /* scripted input */
    pr_hl_scripted script[PR_HL_MAX_EVENTS];
    uint16_t script_count;
    uint16_t script_next;
    uint32_t idle_quit_ms; /* after the last scripted event, a core waiting for input gets
                              PR_EVENT_QUIT once this much virtual time has passed */
    uint8_t quit_pending; /* script used up and idle tail over (or runaway) */
    uint8_t quit_sent;
    uint8_t runaway;      /* PR_HL_MAX_WAITS reached */

    /* frames */
    uint8_t *store;       /* caller's buffer for the last frame's pixels */
    size_t store_size;
    uint16_t width, height;
    uint8_t format;       /* pr_pixel_format of the last frame */
    uint16_t palette_count;
    pr_rgb palette[PR_PALETTE_MAX];
    uint32_t frames;      /* presents accepted */
    uint64_t last_hash;
    uint64_t hashes[PR_HL_MAX_HASHES]; /* first PR_HL_MAX_HASHES frame hashes */
    uint32_t dirty_rects; /* total over all presents */
    uint32_t full_frames; /* presents with dirty_count 0 */

    /* sound */
    uint32_t tone_changes;
    pr_tone last_tone;
    uint32_t music_commands;
    pr_music last_music;
    char last_music_file[64];

    /* files: "" means the area is not available */
    char dir[3][PR_HL_PATH_MAX]; /* indexed by pr_file_area */
    void *files[PR_HL_MAX_FILES];
    uint8_t file_area[PR_HL_MAX_FILES];
    uint32_t files_written; /* successful closes of write handles */

    /* diagnostics */
    uint32_t errors;      /* interface misuse detected (bad frame, bad handle, ...) */
    char log[PR_HL_LOG_MAX];
    size_t log_len;
} pr_headless;

/* Sets up every service. `store` receives the last frame and must hold the largest frame
 * the core will present (width * height * 1 for INDEX8, * 4 for XRGB8888). The clock
 * starts at 0 ms, which local_time() reports as 12:00:00.00; idle_quit_ms is 10 s. */
void pr_headless_init(pr_headless *h, uint8_t *store, size_t store_size);

/* Folders for the three file areas; NULL or "" leaves an area unavailable. Returns 0, or
 * -1 if a path is too long. */
int pr_headless_set_dir(pr_headless *h, unsigned area, const char *path);

/* Adds an event at elapsed `at_ms` in script order. Returns 0, or -1 on rejection. */
int pr_headless_add_event(pr_headless *h, uint64_t at_ms, const pr_event *event);
int pr_headless_add_key(pr_headless *h, uint64_t at_ms, uint16_t key, uint8_t mods);

/* Parses a script, one event per line. `<ms>` is unwrapped elapsed time:
 *     <ms> key <NAME|char> [shift] [ctrl] [alt]
 *     <ms> touch|mouse <x> <y>   (primary press and release at the same time)
 *     <ms> connect <id> pad|stick
 *     <ms> disconnect <id>
 *     <ms> direction <id> <0..8> (pr_direction)
 *     <ms> button <id> <code> <0|1> (pr_pad_button, numeric)
 *     <ms> quit
 * NAME is one of UP DOWN LEFT RIGHT HOME END PGUP PGDN INS DEL ENTER ESC BKSP TAB SPACE
 * KP5 F1..F10; a single printable character stands for itself. '#' starts a comment.
 * Returns the number of events added, or -(line number) of the first bad line. */
int pr_headless_load_script(pr_headless *h, const char *text);

/* FNV-1a 64 over width, height, format, the palette entries in use and the visible pixel
 * bytes (row padding excluded; XRGB8888 words serialized low byte first).
 * Same logical frame, same hash, on every host. */
uint64_t pr_headless_hash_frame(const pr_frame *frame);

/* Writes the last frame as an uncompressed BMP: 8-bit indexed with its palette for INDEX8,
 * 32-bit for XRGB8888. 0, or -1 (no frame yet, or a file error). */
int pr_headless_write_bmp(const pr_headless *h, const char *path);

/* Index or 0x00RRGGBB value of one pixel of the last frame (0 outside it). */
uint32_t pr_headless_pixel(const pr_headless *h, unsigned x, unsigned y);

/* Closes any file the core left open. */
void pr_headless_close_all(pr_headless *h);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_PLATFORM_HEADLESS_H */
