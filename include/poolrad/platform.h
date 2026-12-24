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
 *   - The core composes one finished picture (original EGA art plus any enhanced art from
 *     the chosen art set); the backend only scales, crops or splits it for its screen (the
 *     Nintendo DS has 256x192 screens). The size is 320x200 for the original look and may
 *     be larger for an art set; it is fixed for one run (pr_core_config).
 *   - Art and sound sets change only what is shown and heard, never game state or saves.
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

/* All three adapters the original supports (EGA 0Dh, Tandy 09h, CGA 04h) are 320x200.
 * The EGA colours occupy palette entries 0..15; an art set's images get other entries. */
#define PR_FRAME_ORIGINAL_WIDTH 320u
#define PR_FRAME_ORIGINAL_HEIGHT 200u
#define PR_FRAME_MAX_WIDTH 1280u
#define PR_FRAME_MAX_HEIGHT 800u
#define PR_PALETTE_MAX 256u

typedef enum {
    PR_PIXELS_INDEX8 = 0,  /* one byte per pixel indexing pr_frame.palette (up to 256 entries) */
    PR_PIXELS_XRGB8888 = 1 /* truecolour: one uint32_t per pixel, 0x00RRGGBB; no palette */
} pr_pixel_format;

/* Bits of pr_plat.pixel_formats. INDEX8 is required of every backend. */
enum {
    PR_CAN_INDEX8 = 1u << PR_PIXELS_INDEX8,
    PR_CAN_XRGB8888 = 1u << PR_PIXELS_XRGB8888
};

typedef struct {
    uint8_t r, g, b; /* 0..255 */
} pr_rgb;

typedef struct {
    uint16_t x, y, w, h; /* in frame pixels */
} pr_rect;

typedef struct {
    const void *pixels;      /* top row first; uint8_t (INDEX8) or uint32_t (XRGB8888) */
    uint16_t width;          /* fixed for the run; 320 for the original look */
    uint16_t height;         /* fixed for the run; 200 for the original look */
    uint32_t pitch;          /* bytes per row */
    uint8_t format;          /* pr_pixel_format, fixed for the run */
    uint8_t reserved0;       /* 0 */
    uint16_t palette_count;  /* INDEX8: entries in use, 1..256; XRGB8888: 0 */
    const pr_rgb *palette;   /* INDEX8: palette_count entries; NULL for XRGB8888 */
    uint16_t palette_first;  /* first entry changed since the previous present */
    uint16_t palette_changed;/* number of changed entries from palette_first; 0: none */
    const pr_rect *dirty;    /* areas changed since the previous present */
    uint16_t dirty_count;    /* 0: treat the whole frame as changed */
    uint16_t reserved1;      /* 0 */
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
    int16_t x, y;    /* POINTER: frame pixels; may lie outside the frame */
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

/* Music and enhanced sound effects come from a sound set (docs/integration/ASSET_SETS.md).
 * The core only names a cue ('title', 'battle_start', ...); the set's manifest says which
 * file answers it, in which format, with alternatives. The core picks the first alternative
 * whose format the backend declared in pr_plat.music_formats and passes that file; the
 * backend plays it with whatever its platform has (maxmod on a DS, a module or Ogg player
 * elsewhere). A cue no set answers stays silent, or keeps the original tones. */
typedef enum {
    PR_MUSIC_PCM_WAV = 0,   /* uncompressed or IMA-ADPCM .wav */
    PR_MUSIC_OGG = 1,       /* Ogg Vorbis or Opus recording */
    PR_MUSIC_MODULE = 2,    /* tracker module: MOD, XM, S3M, IT */
    PR_MUSIC_SID = 3,       /* C64 SID tune (PSID/RSID): needs a SID emulator */
    PR_MUSIC_NSF = 4,       /* NES sound file: needs a 2A03 emulator */
    PR_MUSIC_VGM = 5,       /* chip register log (e.g. YM2203 for PC-98): needs that chip */
    PR_MUSIC_FORMAT_COUNT = 6
} pr_music_format;

typedef enum {
    PR_MUSIC_PLAY = 0, /* start `file` (stopping what plays), from the start */
    PR_MUSIC_STOP = 1  /* stop, fading over fade_ms */
} pr_music_action;

typedef struct {
    uint8_t action;      /* pr_music_action */
    uint8_t format;      /* pr_music_format of `file` */
    uint8_t loop;        /* 1: repeat until stopped */
    uint8_t volume;      /* 0..255 */
    uint16_t track;      /* sub-tune for SID, NSF and multi-song modules; else 0 */
    uint16_t fade_ms;    /* fade-in for PLAY, fade-out for STOP */
    const char *cue;     /* cue name, for logs only */
    const char *file;    /* PLAY: name in PR_AREA_ASSETS; NULL for STOP */
} pr_music;

/* ------------------------------------------------------------------ files */

typedef enum {
    PR_AREA_GAME = 0, /* the owner's original files, read-only: START.EXE, GAME.OVR, *.DAX,
                         ITEMS, POOL.CFG */
    PR_AREA_SAVE = 1, /* writable and separate: SAVGAM?.DAT, CHRDAT??.SAV/.ITM/.SPC */
    PR_AREA_ASSETS = 2 /* read only: art and sound sets that the owner's extractor made from
                          other versions' media; names are relative paths such as
                          "amiga/manifest.txt" (ASCII, '/' separated, at most 63 bytes) */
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
    uint8_t pixel_formats; /* PR_CAN_* the backend can present; must include PR_CAN_INDEX8 */
    uint8_t reserved0;
    uint16_t pcm_rate;     /* samples per second for pcm_write; 0 when pcm_write is NULL */
    uint32_t music_formats;/* bit (1u << pr_music_format) for each format `music` plays */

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
    /* Music cues, optional (NULL, or music_formats 0: no music). Returns 0 when accepted;
     * < 0 when the file cannot be played, and the core then tries the next alternative. */
    int (*music)(void *user, const pr_music *command);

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

/* Choices fixed for one run. Set names are directories in PR_AREA_ASSETS; an empty list
 * means the original look and sound only. Each item missing from a set falls back to the
 * next set in the list and finally to the original, so an incomplete set still works. */
#define PR_SET_MAX 4u
typedef struct {
    const char *art_sets[PR_SET_MAX];   /* NULL-terminated if shorter, e.g. {"amiga", NULL} */
    const char *sound_sets[PR_SET_MAX]; /* e.g. {"nes", "amiga", NULL} */
    uint8_t pixel_format;   /* PR_PIXELS_INDEX8 unless an art set needs truecolour */
    uint8_t scale;          /* frame = 320x200 times scale (1, 2, 3 or 4); 1 = original */
    uint16_t reserved;      /* 0 */
} pr_core_config;

/* Size and alignment of the one memory block the core runs in. The size depends on the
 * configuration: about 1.4 MiB for the original look (the 1 MiB DOS image, EGA planes and
 * a 64,000-byte frame), plus the frame and art-set budget for larger choices. */
size_t pr_core_memory_size(const pr_core_config *config);
size_t pr_core_memory_align(void);

/* Prepares the core in `memory`. `plat` and `config` must stay valid until the core is
 * finished. Returns NULL if the arguments are wrong (including a pixel format or scale
 * the backend did not declare). Reads no file yet. */
pr_core *pr_core_init(void *memory, size_t size, const pr_plat *plat,
                      const pr_core_config *config);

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
