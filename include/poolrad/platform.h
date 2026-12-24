/* Pool of Radiance (DOS v1.3) core <-> host platform interface.
 *
 * DRAFT, API version 0. Nothing implements this header yet: no core, no backend.
 * The reasons for every choice are in docs/integration/PLATFORM_API.md, and what the
 * original program needs from its machine is in docs/integration/PLATFORM_NEEDS.md.
 *
 * Two directions:
 *   - pr_plat: services a backend (SDL, libretro, BlocksDS, a test harness, ...) gives
 *     to the core. Plain function pointers plus one opaque `user` pointer.
 *   - pr_core_*: the few entry points the backend's main() calls.
 *
 * Rules that every implementation keeps:
 *   - C99 and only <stddef.h>/<stdint.h>. The core includes no platform header, no SDL.
 *   - The core never allocates. It runs inside one caller-supplied memory block.
 *   - No threads. Every pr_plat function is called on the thread that called pr_core_run,
 *     and only from inside pr_core_run.
 *   - No floating point anywhere in this interface.
 *   - The game's picture is always the logical 320x200 frame below; the backend scales,
 *     crops or splits it for its screen (the Nintendo DS has 256x192 screens).
 *   - Pointers the core passes are valid only during the call. A backend copies what it
 *     needs to keep.
 */
#ifndef POOLRAD_PLATFORM_H
#define POOLRAD_PLATFORM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PR_PLAT_API_VERSION 0u

/* ------------------------------------------------------------------ video */

/* All three adapters the game supports (EGA 0Dh, Tandy 09h, CGA 04h) are 320x200. */
#define PR_FRAME_WIDTH 320u
#define PR_FRAME_HEIGHT 200u
#define PR_PALETTE_MAX 16u

typedef enum {
    PR_PIXELS_INDEX8 = 0, /* one byte per pixel, values 0..palette_count-1; pitch 320 */
    PR_PIXELS_INDEX4 = 1  /* two pixels per byte, left pixel in the high nibble; pitch 160 */
} pr_pixel_format;

typedef struct {
    uint8_t r, g, b; /* 0..255 */
} pr_rgb;

typedef struct {
    uint16_t x, y, w, h; /* in frame pixels; x and w are multiples of 8 */
} pr_rect;

typedef struct {
    const uint8_t *pixels;   /* top row first */
    uint16_t width;          /* PR_FRAME_WIDTH */
    uint16_t height;         /* PR_FRAME_HEIGHT */
    uint16_t pitch;          /* bytes per row */
    uint8_t format;          /* pr_pixel_format, as requested in pr_plat.pixel_format */
    uint8_t palette_count;   /* 16 (EGA, Tandy) or 4 (CGA) */
    const pr_rgb *palette;   /* palette_count entries */
    uint32_t palette_serial; /* changes whenever any palette entry changed */
    const pr_rect *dirty;    /* areas changed since the previous present */
    uint16_t dirty_count;    /* 0: treat the whole frame as changed */
    uint16_t reserved;       /* 0 */
} pr_frame;

/* ------------------------------------------------------------------ input */

/* Key codes. 0x20..0x7E are printable ASCII after the host's keyboard layout and Shift
 * (so 'A' and 'a' differ). Ctrl and Alt combinations arrive as the plain character plus
 * the modifier bit; the core builds the DOS key word (for example Ctrl+S = 13h, which the
 * game uses to toggle sound). */
typedef enum {
    PR_KEY_NONE = 0x000,
    PR_KEY_BACKSPACE = 0x008,
    PR_KEY_TAB = 0x009,
    PR_KEY_ENTER = 0x00D,
    PR_KEY_ESCAPE = 0x01B,
    PR_KEY_UP = 0x100,
    PR_KEY_DOWN,
    PR_KEY_LEFT,
    PR_KEY_RIGHT,
    PR_KEY_HOME,
    PR_KEY_END,
    PR_KEY_PAGE_UP,
    PR_KEY_PAGE_DOWN,
    PR_KEY_INSERT,
    PR_KEY_DELETE,
    PR_KEY_KEYPAD_CENTER, /* keypad 5 without Num Lock */
    PR_KEY_F1 = 0x120,    /* PR_KEY_F1 + n - 1 for F1..F10 */
    PR_KEY_F10 = 0x129
} pr_key;

enum {
    PR_MOD_SHIFT = 1u << 0,
    PR_MOD_CTRL = 1u << 1,
    PR_MOD_ALT = 1u << 2
};

typedef enum {
    PR_EVENT_NONE = 0,
    PR_EVENT_KEY = 1,     /* key, down, mods */
    PR_EVENT_POINTER = 2, /* x, y, buttons; optional (mouse, touch screen) */
    PR_EVENT_QUIT = 3     /* the user closed the program */
} pr_event_type;

typedef struct {
    uint8_t type;    /* pr_event_type */
    uint8_t down;    /* KEY: 1 press or auto-repeat, 0 release */
    uint8_t mods;    /* KEY: PR_MOD_* */
    uint8_t buttons; /* POINTER: bit 0 primary (touch contact), bit 1 secondary */
    uint16_t key;    /* KEY: pr_key or printable ASCII */
    int16_t x, y;    /* POINTER: frame pixels; may lie outside 0..319 / 0..199 */
} pr_event;

/* ------------------------------------------------------------------ sound */

/* The game drives a PC speaker (one square wave) or a Tandy 3-voice PSG plus noise.
 * The core turns that into tone changes; the backend synthesises them or maps them to
 * hardware channels (the DS has square-wave PSG channels). */
enum {
    PR_VOICE_SPEAKER = 0,
    PR_VOICE_PSG1 = 1,
    PR_VOICE_PSG2 = 2,
    PR_VOICE_PSG3 = 3,
    PR_VOICE_NOISE = 4,
    PR_VOICE_COUNT = 5
};

typedef struct {
    uint32_t tick_ms;     /* ticks_ms() time the change belongs to; may be slightly past */
    uint32_t freq_hz_q8;  /* frequency in Hz * 256; 0 = silent. NOISE: the PSG noise control
                             value (0..7) in the low byte */
    uint8_t voice;        /* PR_VOICE_* */
    uint8_t volume;       /* 0 silent .. 15 loudest */
    uint16_t reserved;    /* 0 */
} pr_tone;

/* ------------------------------------------------------------------ files */

typedef enum {
    PR_AREA_GAME = 0, /* the owner's original files, read-only: START.EXE, GAME.OVR, *.DAX,
                         ITEMS, POOL.CFG */
    PR_AREA_SAVE = 1  /* writable and separate: SAVGAM?.DAT, CHRDAT??.SAV/.ITM/.SPC */
} pr_file_area;

typedef enum {
    PR_OPEN_READ = 0,  /* existing file, read only */
    PR_OPEN_WRITE = 1, /* create, or truncate an existing file; write only (PR_AREA_SAVE) */
    PR_OPEN_UPDATE = 2 /* existing file, read and write (PR_AREA_SAVE) */
} pr_open_mode;

/* A handle is >= 0; a negative value is an error (for example: not found). */
typedef int32_t pr_file;

/* ------------------------------------------------------------------ time */

typedef struct {
    uint8_t hour, minute, second, hundredths; /* local wall clock */
} pr_clock;

enum {
    PR_WAIT_INPUT = 1u << 0, /* return as soon as an event is pending */
    PR_WAIT_UNTIL = 1u << 1  /* return when ticks_ms() reaches deadline_ms */
};

/* ------------------------------------------------------------------ the services */

typedef struct pr_plat {
    uint32_t api_version; /* PR_PLAT_API_VERSION */
    void *user;           /* passed back unchanged as the first argument */
    uint8_t pixel_format; /* pr_pixel_format the backend wants */
    uint8_t reserved0;
    uint16_t pcm_rate;    /* samples per second for pcm_write; 0 when pcm_write is NULL */

    /* Video. Called when the visible page changed and the core is about to wait. */
    void (*present)(void *user, const pr_frame *frame);

    /* Input. Non-blocking; 1 and *out filled when an event was taken, 0 when none. */
    int (*poll_event)(void *user, pr_event *out);

    /* Time. ticks_ms is monotonic and wraps after 2^32 ms. */
    uint32_t (*ticks_ms)(void *user);
    void (*local_time)(void *user, pr_clock *out);

    /* The only place the core gives up the processor. A blocking host sleeps here; a web
     * host suspends (Asyncify or JSPI); a libretro or DS host may switch to its own
     * coroutine. Spurious early returns are allowed. */
    void (*wait)(void *user, uint32_t deadline_ms, unsigned flags);

    /* Sound, both optional (NULL: silent). */
    void (*tones)(void *user, const pr_tone *changes, uint16_t count);
    /* Mono signed 16-bit samples at pcm_rate; returns how many frames were accepted. Only
     * needed if the timer-driven sound turns out to need sample output (see the docs). */
    size_t (*pcm_write)(void *user, const int16_t *samples, size_t count);

    /* Files. Names are DOS 8.3, upper case, without drive or directory; the core strips
     * the paths that POOL.CFG holds. Reads and writes may be short only at end of file. */
    pr_file (*file_open)(void *user, unsigned area, const char *name, unsigned mode);
    int32_t (*file_read)(void *user, pr_file file, void *buffer, uint32_t size);
    int32_t (*file_write)(void *user, pr_file file, const void *buffer, uint32_t size);
    int32_t (*file_seek)(void *user, pr_file file, uint32_t offset); /* absolute; 0 or < 0 */
    int32_t (*file_size)(void *user, pr_file file);
    /* After close returns, a written save is durable or queued to become durable (a web
     * host syncs IndexedDB here without blocking). 0 or < 0. */
    int32_t (*file_close)(void *user, pr_file file);

    /* Diagnostics, optional (NULL). level 0 error, 1 warning, 2 info. */
    void (*log)(void *user, unsigned level, const char *message);
} pr_plat;

/* ------------------------------------------------------------------ the core */

typedef struct pr_core pr_core; /* opaque; lives inside the caller's memory block */

typedef enum {
    PR_CORE_OK = 0,
    PR_CORE_EXIT = 1,        /* the game ended normally */
    PR_CORE_QUIT = 2,        /* a PR_EVENT_QUIT ended it */
    PR_CORE_ERROR = 3,       /* bad arguments, a missing game file, or an unmodelled path */
    PR_CORE_WAITING = 4,     /* pr_core_step only: call again at *wake_ms or on input */
    PR_CORE_UNSUPPORTED = 5  /* pr_core_step on a core that cannot return mid-game */
} pr_core_status;

/* Size and alignment of the one memory block the core runs in (fixed for a build;
 * about 1.4 MiB for the first core: the 1 MiB DOS image, EGA planes and the frame). */
size_t pr_core_memory_size(void);
size_t pr_core_memory_align(void);

/* Prepares the core in `memory`. `plat` must stay valid until the core is finished.
 * Returns NULL if the arguments are wrong. Reads no file yet. */
pr_core *pr_core_init(void *memory, size_t size, const pr_plat *plat);

/* Runs the game to its end. Blocks; yields only through plat->wait. */
pr_core_status pr_core_run(pr_core *core);

/* Resumable form for hosts that must not block: runs until the game waits, then returns
 * PR_CORE_WAITING with the wake-up time in *wake_ms. The first core cannot do this and
 * returns PR_CORE_UNSUPPORTED; it is declared now so that backends need no change later. */
pr_core_status pr_core_step(pr_core *core, uint32_t *wake_ms);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_PLATFORM_H */
