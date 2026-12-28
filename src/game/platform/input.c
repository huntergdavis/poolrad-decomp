#include "platform.h"
#include "../common/texts.h"

#include <string.h>

enum {
    KEY_CTRL_C = 3,
    KEY_CTRL_D = 4,
    KEY_CTRL_S = 19,

    SOUND_MODE_PSG = 0,
    SOUND_MODE_PC_SPEAKER = 1,
    SOUND_MODE_DISABLED = 2,

    HUNDREDTHS_PER_SECOND = 100,
    HUNDREDTHS_PER_MINUTE = 6000,
    HUNDREDTHS_PER_HOUR = 360000u,
    DELAY_FACTOR_MS = 225
};

/* Return the current time of day expressed in hundredths of a second since midnight. */
static uint32_t current_time_hundredths(void)
{
    uint16_t hour = 0;
    uint16_t minute = 0;
    uint16_t second = 0;
    uint16_t hundredths = 0;

    dos_get_time(&hour, &minute, &second, &hundredths);
    /* The original wraps the minute contribution to 16 bits before adding it. */
    return (uint32_t)hour * HUNDREDTHS_PER_HOUR +
           (uint16_t)((uint32_t)minute * HUNDREDTHS_PER_MINUTE) +
           (uint32_t)second * HUNDREDTHS_PER_SECOND +
           (uint32_t)hundredths;
}

/* Toggle sound off or restore a saved PSG/speaker mode on Ctrl-S. */
static void toggle_sound_hotkey(void)
{
    if (sound_mode != SOUND_MODE_DISABLED) {
        saved_sound_mode = sound_mode;
        dispatch_sound_command(startup_sound_command);
        sound_mode = SOUND_MODE_DISABLED;
    } else if (saved_sound_mode == SOUND_MODE_PSG || saved_sound_mode == SOUND_MODE_PC_SPEAKER) {
        sound_mode = saved_sound_mode;
        /* Original calls the save-and-silence routine when toggling sound back on. */
        save_sound_mode_and_silence();
    }
}

/* Compare a 32-bit deadline against current time using signed high word and unsigned low word. */
static bool reached_clock_deadline(uint32_t current, uint32_t deadline)
{
    int16_t cur_hi = (int16_t)(current >> 16);
    int16_t dl_hi = (int16_t)(deadline >> 16);
    if (cur_hi > dl_hi) {
        return true;
    }
    if (cur_hi < dl_hi) {
        return false;
    }
    return (uint16_t)current >= (uint16_t)deadline;
}

/* Read a key, handling sound toggle and debug hotkeys, then drain extra queued keys. */
uint8_t read_key_with_hotkeys(void)
{
    char arg1[256];
    uint8_t key = crt_read_key();

    if (key == KEY_CTRL_S) {
        toggle_sound_hotkey();
    }

    runtime_command_arg(1, arg1, sizeof(arg1));
    if (strcmp(arg1, game_text(TEXT_DEBUG_HOTKEY_ARG)) == 0) {
        if (key == KEY_CTRL_D) {
            debug_hotkey_flag = (debug_hotkey_flag == 0) ? 1 : 0;
        }
        if (key == KEY_CTRL_C) {
            restore_sound_and_video_then_quit();
        }
    }

    if (key != 0) {
        while (crt_key_pressed()) {
            key = crt_read_key();
        }
    }
    return key;
}

/* No-op stub retained where callers used to poll the keyboard. */
void return_without_key_poll(void)
{
}

/* If a key is waiting in the keyboard buffer, read and discard it through hotkey handling. */
void consume_pending_key(void)
{
    if (crt_key_pressed()) {
        (void)read_key_with_hotkeys();
    }
}

/* Poll until the given number of seconds elapses or a key becomes available. */
void wait_for_key_or_timeout(uint16_t seconds)
{
    uint32_t start = read_dos_clock_hundredths();
    /* The original wraps the timeout to 16 bits before adding it to the clock. */
    uint16_t timeout_hundredths = (uint16_t)((uint32_t)seconds * HUNDREDTHS_PER_SECOND);
    uint32_t deadline = start + timeout_hundredths;

    for (;;) {
        uint32_t now = read_dos_clock_hundredths();
        if (reached_clock_deadline(now, deadline)) {
            break;
        }
        if (crt_key_pressed()) {
            break;
        }
    }
    return_without_key_poll();
}

/* Read the DOS time of day as hundredths of a second since midnight. */
uint32_t read_dos_clock_hundredths(void)
{
    return current_time_hundredths();
}

/* Pause for 225 times the delay calibration byte in milliseconds. */
void delay_by_calibration(void)
{
    /* Original wraps the product to 16 bits. */
    uint16_t ms = (uint16_t)((uint16_t)delay_calibration * DELAY_FACTOR_MS);
    crt_delay_ms(ms);
}

/* Read the sound driver's time of day as hundredths of a second since midnight. */
uint32_t read_driver_time_of_day(void)
{
    return current_time_hundredths();
}

/* Busy-wait until the driver time of day advances by the given number of hundredths of a second. */
void wait_driver_clock_interval(uint16_t hundredths)
{
    uint32_t target = read_driver_time_of_day() + (uint32_t)hundredths;

    for (;;) {
        uint32_t current = read_driver_time_of_day();
        uint32_t remaining = target - current;
        int16_t rem_hi = (int16_t)(remaining >> 16);
        uint16_t rem_lo = (uint16_t)remaining;

        /* If the clock wrapped backward past midnight, treat the wait as complete. */
        if (rem_hi > 0 || (rem_hi == 0 && rem_lo > hundredths)) {
            current = target + 1u;
        }
        if (reached_clock_deadline(current, target)) {
            break;
        }
    }
}
