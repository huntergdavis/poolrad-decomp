/* Pool of Radiance (DOS v1.3) core <-> host platform interface.
 *
 * DRAFT, API version 1. This header does not connect the recovered game.
 * The reasons for every choice are in docs/integration/PLATFORM_API.md, and what the
 * original program needs from its machine is in docs/integration/PLATFORM_NEEDS.md.
 *
 * Two directions:
 *   - pr_plat: independently supplied video, input, audio, storage and time
 *     services. Each table has its own opaque `user` pointer.
 *   - pr_core_*: the few entry points the backend's main() calls.
 *
 * Rules that every implementation keeps:
 *   - C99 and only <stddef.h>/<stdint.h>. The core includes no platform header, no SDL.
 *   - The core never allocates. It runs inside one caller-supplied memory block.
 *   - The core starts no threads. Services run on the thread of the calling core
 *     entry point. Host callbacks may run elsewhere but may not re-enter the core.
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

#define PR_PLAT_API_VERSION 1u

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

/* Bits of pr_video.pixel_formats. Every non-NULL video service supports INDEX8. */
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

/* Shortcut key codes: 0x20..0x7e are printable ASCII key identities where the
 * host can supply them. Shift/Ctrl/Alt are independent flags. Use committed
 * PR_EVENT_TEXT (not key events) for layout/IME text and name composition. */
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
    PR_EVENT_KEY,            /* key, down, mods */
    PR_EVENT_POINTER,        /* pointer, x, y, buttons; button and down on edges */
    PR_EVENT_QUIT,
    PR_EVENT_PAD_CONNECT,    /* device, pad_kind */
    PR_EVENT_PAD_DISCONNECT, /* device; implicitly releases all controls */
    PR_EVENT_PAD_BUTTON,     /* device, button, down */
    PR_EVENT_PAD_DIRECTION,  /* device, direction (including neutral) */
    PR_EVENT_TEXT            /* codepoint: committed Unicode scalar, not a key */
} pr_event_type;

typedef enum { PR_POINTER_MOUSE = 0, PR_POINTER_TOUCH } pr_pointer_kind;
typedef enum { PR_PAD_GAMEPAD = 0, PR_PAD_JOYSTICK } pr_pad_kind;

typedef enum {
    PR_PAD_SOUTH = 1, PR_PAD_EAST, PR_PAD_WEST, PR_PAD_NORTH,
    PR_PAD_L, PR_PAD_R, PR_PAD_LT, PR_PAD_RT, PR_PAD_SELECT, PR_PAD_START,
    PR_PAD_L_STICK, PR_PAD_R_STICK, PR_PAD_GUIDE,
    PR_PAD_RAW_BASE = 0x100 /* unmapped joystick buttons: base + zero-based index */
} pr_pad_button;

typedef enum {
    PR_DIR_NEUTRAL = 0, PR_DIR_N, PR_DIR_NE, PR_DIR_E, PR_DIR_SE,
    PR_DIR_S, PR_DIR_SW, PR_DIR_W, PR_DIR_NW
} pr_direction;

typedef struct {
    uint8_t type;       /* pr_event_type; zero unused fields */
    uint8_t down;       /* press/repeat = 1; release = 0 */
    uint8_t mods;       /* KEY: PR_MOD_* */
    uint8_t buttons;    /* POINTER: current button mask (1 primary, 2 secondary, 4 middle) */
    uint16_t key;       /* KEY: pr_key or printable ASCII */
    uint16_t button;    /* POINTER: changed button mask, 0 for motion; PAD: pr_pad_button */
    int16_t x, y;       /* POINTER: logical frame pixels; may lie outside the frame */
    uint8_t pointer;    /* pr_pointer_kind */
    uint8_t pad_kind;   /* pr_pad_kind */
    uint8_t direction;  /* pr_direction: one primary stick/hat/D-pad per pad */
    uint32_t device;    /* pad ID: nonzero and distinct until disconnected */
    uint32_t codepoint; /* PR_EVENT_TEXT only */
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
 * whose format the backend declared in pr_audio.music_formats and passes that file; the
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
    PR_AREA_GAME = 0, /* user-supplied game files, read only */
    PR_AREA_SAVE = 1, /* writable and separate */
    PR_AREA_ASSETS = 2 /* user-supplied art/sound sets, read only; relative ASCII paths,
                         '/' separated, at most 63 bytes excluding the terminator */
} pr_file_area;

typedef enum {
    PR_OPEN_READ = 0,  /* existing file, read only */
    PR_OPEN_WRITE = 1, /* create, or truncate an existing file; write only (PR_AREA_SAVE) */
    PR_OPEN_UPDATE = 2 /* existing file, read and write (PR_AREA_SAVE) */
} pr_open_mode;

/* A handle is >= 0; a negative value is an error (for example: not found). */
typedef int32_t pr_file;

typedef enum {
    PR_CLOSE_COMPLETE = 0, /* synchronous close (including any required save flush) completed */
    PR_CLOSE_QUEUED = 1    /* handle closed; save persistence accepted for later completion */
} pr_close_result;         /* negative file_close results are errors */

/* ------------------------------------------------------------------ time */

typedef struct {
    uint8_t hour, minute, second, hundredths; /* local wall clock */
} pr_clock;

enum {
    PR_WAIT_INPUT = 1u << 0, /* return as soon as an event is pending */
    PR_WAIT_UNTIL = 1u << 1  /* return when ticks_ms() reaches deadline_ms */
};

typedef struct {
    uint32_t deadline_ms; /* meaningful only when PR_WAIT_UNTIL is set */
    unsigned flags;       /* at least one PR_WAIT_* bit when returning WAITING */
} pr_wake;

/* ------------------------------------------------------------------ services */

/* The full frame (including the current palette) is valid at every present.
 * Dirty/palette ranges are optional hints; the host owns all screen transforms. */
typedef struct {
    void *user;
    uint8_t pixel_formats; /* PR_CAN_* */
    uint16_t max_width, max_height; /* 0: no additional bound beyond PR_FRAME_MAX_* */
    void (*present)(void *user, const pr_frame *frame);
} pr_video;

typedef struct {
    void *user;
    /* Nonblocking: 1 fills out, 0 means empty. CONNECT precedes controls;
     * after DISCONNECT no more controls for that connection. Existing pads
     * also emit CONNECT on startup. No game bindings belong here. */
    int (*poll_event)(void *user, pr_event *out);
    /* Optional: enter/leave text capture (including system IME if offered).
     * Nonzero: accepted request, not a guarantee of onscreen keyboard support.
     * A caller can always expose its own selectable character grid. */
    int (*text_input)(void *user, int enabled);
} pr_input;

typedef struct {
    void *user;
    uint32_t pcm_rate;       /* mono S16 input frames/sec; 0 without pcm_write */
    uint16_t pcm_chunk;      /* preferred write in frames; 0: no preference */
    uint16_t pcm_queue;      /* target queued frames, not a latency guarantee; 0: unknown */
    uint32_t music_formats;  /* bit (1u << pr_music_format) per supported cue format */
    /* All three outputs are independently optional. The audio service mixes
     * its lanes (or delegates to hardware). Tones share the core clock epoch. */
    void (*tones)(void *user, const pr_tone *changes, uint16_t count);
    /* Nonblocking; copies and returns an accepted prefix, possibly zero. */
    size_t (*pcm_write)(void *user, const int16_t *samples, size_t count);
    /* 0 accepted; <0 lets the core try the next cue alternative. */
    int (*music)(void *user, const pr_music *command);
} pr_audio;

typedef struct {
    void *user;
    /* GAME/SAVE names are uppercase DOS 8.3; ASSETS names follow PR_AREA_ASSETS.
     * A read-only service may omit file_write, and must reject writable opens.
     * Storage calls may block for local I/O. A step host must supply storage
     * that fits its execution context (e.g. preloaded data and queued saves on web).
     * Reads/writes return a count in 0..INT32_MAX (never more than requested)
     * or a negative error; split larger transfers or return an accepted prefix. */
    pr_file (*file_open)(void *user, unsigned area, const char *name, unsigned mode);
    int32_t (*file_read)(void *user, pr_file file, void *buffer, uint32_t size);
    int32_t (*file_write)(void *user, pr_file file, const void *buffer, uint32_t size);
    int32_t (*file_seek)(void *user, pr_file file, uint32_t offset); /* absolute; 0 or < 0 */
    int32_t (*file_size)(void *user, pr_file file); /* 0..INT32_MAX, else negative error */
    /* Consumes the handle even on error. COMPLETE means closed and any required
     * synchronous flush succeeded, to the storage system's documented guarantees
     * (not necessarily power-loss durability). QUEUED means the service owns the
     * data needed to finish saving and did not wait for the deferred flush. A late
     * failure must be surfaced to the user via the host's diagnostics or save-status
     * path, outside the core; never re-enter the core from an async callback. */
    int32_t (*file_close)(void *user, pr_file file);
} pr_storage;

typedef struct {
    void *user;
    /* Monotonic modulo 2^32 ms; compare deadlines less than 2^31 ms away. */
    uint32_t (*ticks_ms)(void *user);
    void (*local_time)(void *user, pr_clock *out); /* optional; default midnight */
    /* Required for run(), unused by step(). May return early, but must yield
     * when blocking would otherwise busy-loop. Preserve a dequeued event for
     * poll_event. A mixed host can wake periodically instead of waiting on
     * another input service's device. */
    void (*wait)(void *user, uint32_t deadline_ms, unsigned flags);
} pr_time;

typedef struct pr_plat {
    uint32_t api_version; /* PR_PLAT_API_VERSION */
    const pr_video *video;     /* NULL: no presentation */
    const pr_input *input;     /* NULL: no host events */
    const pr_audio *audio;     /* NULL: silent */
    const pr_storage *storage; /* NULL: no files; a core needing files reports error */
    const pr_time *time;       /* required, including ticks_ms */
    void *log_user;
    void (*log)(void *user, unsigned level, const char *message); /* optional */
} pr_plat;

/* ------------------------------------------------------------------ the core */

typedef struct pr_core pr_core; /* opaque; lives inside the caller's memory block */
typedef struct pr_input_binding pr_input_binding; /* poolrad/input_map.h */

typedef enum {
    PR_CORE_OK = 0,
    PR_CORE_EXIT = 1,        /* the game ended normally */
    PR_CORE_QUIT = 2,        /* a PR_EVENT_QUIT ended it */
    PR_CORE_ERROR = 3,       /* bad arguments, a missing game file, or an unmodelled path */
    PR_CORE_WAITING = 4,     /* pr_core_step only: wake on pr_wake condition */
    PR_CORE_UNSUPPORTED = 5  /* pr_core_step on a core that cannot return mid-game */
} pr_core_status;

/* Choices fixed for one run. Art and sound are ordered, caller-owned counted lists
 * of directory names in PR_AREA_ASSETS. A zero count means original assets only;
 * otherwise the array and each named entry must be valid. No sentinel is read.
 * Try each set in order for an item, then fall back to the original. */
typedef struct {
    const char *const *art_sets;
    size_t art_set_count;
    const char *const *sound_sets;
    size_t sound_set_count;
    uint8_t pixel_format;   /* PR_PIXELS_INDEX8 unless an art set needs truecolour */
    uint8_t scale;          /* frame = 320x200 times scale (1, 2, 3 or 4); 1 = original */
    uint16_t reserved;      /* 0 */
    const pr_input_binding *bindings; /* NULL: use core defaults */
    size_t binding_count;
} pr_core_config;

/* Size and alignment of the one memory block the core runs in. The size depends on the
 * configuration: about 1.4 MiB for the original look (the 1 MiB DOS image, EGA planes and
 * a 64,000-byte frame), plus the frame and art-set budget for larger choices. */
size_t pr_core_memory_size(const pr_core_config *config);
size_t pr_core_memory_align(void);

/* Prepares the core in `memory`. `plat`, its tables and their contexts, `config`, both
 * set arrays and their strings, and the binding array are borrowed through the run.
 * The configuration, sets and bindings are immutable until reinit; host contexts may
 * be mutable. Returns NULL on bad arguments (e.g. unsupported format/scale). No file I/O. */
pr_core *pr_core_init(void *memory, size_t size, const pr_plat *plat,
                      const pr_core_config *config);

/* Runs the core to its end. Blocks; yields only through plat->time->wait.
 * Returns PR_CORE_UNSUPPORTED if wait is absent. */
pr_core_status pr_core_run(pr_core *core);

/* Resumable form for hosts that must not block: runs until the game waits, then returns
 * PR_CORE_WAITING with *wake filled. Never calls wait. A host may call again
 * every frame; a non-resumable core returns PR_CORE_UNSUPPORTED. */
pr_core_status pr_core_step(pr_core *core, pr_wake *wake);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_PLATFORM_H */
