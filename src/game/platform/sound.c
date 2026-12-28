#include "platform.h"
#include "../common/texts.h"

#include <string.h>

enum {
    SOUND_MODE_PSG = 0,
    SOUND_MODE_PC_SPEAKER = 1,
    SOUND_MODE_DISABLED = 2,

    SOUND_CMD_SILENCE_AND_MUTE = 0,
    SOUND_CMD_ENABLE_GATE = 1,
    SOUND_CMD_STOP_STREAMS = 255,

    SOUND_PREVIEW_WAIT_HUNDREDTHS = 10,

    TIMER_IRQ_VECTOR = 8,
    PIT_COMMAND_PORT = 0x43,
    PIT_CHANNEL_0_PORT = 0x40,
    PIT_MODE_SQUARE_WAVE = 0xB6,
    SOUND_TIMER_DIVISOR = 5041,
    DEFAULT_TIMER_DIVISOR = UINT16_MAX,
    TIMER_CHAIN_RELOAD = 13,

    PIC_COMMAND_PORT = 0x20,
    PIC_END_OF_INTERRUPT = 0x20,

    SPEAKER_CONTROL_PORT = 0x61,
    SPEAKER_PORT_KEEP_BITS = 0xFC,

    PSG_PORT = 0xC0,
    PSG_MUTE_CH0 = 0x9F,
    PSG_MUTE_CH1 = 0xBF,
    PSG_MUTE_CH2 = 0xDF,
    PSG_MUTE_CH3 = 0xFF,

    WATCHDOG_EXIT_CODE = 255
};

/* Stop both the PSG and PC speaker channel banks. */
static void stop_all_streams(void)
{
    load_sound_streams(true, 0);
    load_sound_streams(false, 0);
}

/* Display the original watchdog banner decoded at startup, and exit. */
static void expire_sound_watchdog(void)
{
    const char *banner = game_text(TEXT_DRIVER_WATCHDOG_BANNER);
    dos_clear_screen_and_print_exit(banner, strlen(banner), WATCHDOG_EXIT_CODE);
}

/* Dispatch a sound command (silence, enable gate, stop streams, or start a song index). */
void dispatch_sound_command(uint16_t command)
{
    if (sound_mode == SOUND_MODE_DISABLED) {
        return;
    }

    if (sound_active_state > 0) {
        install_sound_timer();
    }

    if (command == SOUND_CMD_SILENCE_AND_MUTE) {
        stop_all_streams();
        set_sound_gate(0);
    } else if (command == SOUND_CMD_ENABLE_GATE) {
        set_sound_gate(1);
    } else if (command == SOUND_CMD_STOP_STREAMS) {
        stop_all_streams();
    } else if (sound_mode == SOUND_MODE_PC_SPEAKER) {
        load_sound_streams(false, (uint16_t)(command - 1u));
    } else if (sound_mode == SOUND_MODE_PSG) {
        load_sound_streams(true, (uint16_t)(command - 1u));
    }

    if (sound_active_state > 0) {
        wait_driver_clock_interval(SOUND_PREVIEW_WAIT_HUNDREDTHS);
        stop_all_streams();
        restore_sound_timer_and_silence();
    }
}

/* Save the current sound mode and silence the driver when sound is enabled. */
void save_sound_mode_and_silence(void)
{
    saved_sound_mode = sound_mode;
    if (sound_mode != SOUND_MODE_DISABLED) {
        install_sound_timer();
        /* Original stops speaker before PSG here (opposite order from stop_all_streams). */
        load_sound_streams(false, 0);
        load_sound_streams(true, 0);
        restore_sound_timer_and_silence();
    }
}

/* Change the driver active state, installing or restoring the timer interrupt as needed. */
void set_sound_active_state(uint16_t active_state)
{
    if (sound_mode == SOUND_MODE_DISABLED) {
        return;
    }

    /* Original flag polarity is inverted: nonzero restores/silences when previously 0, zero installs. */
    if (active_state > 0) {
        if (sound_active_state == 0) {
            restore_sound_timer_and_silence();
        }
    } else {
        install_sound_timer();
    }
    sound_active_state = active_state;
}

/* Save the current timer interrupt vector, install the sound handler, and speed up the timer. */
void install_sound_timer(void)
{
    sound_driver.saved_timer_vector = dos_get_interrupt_vector(TIMER_IRQ_VECTOR);
    dos_set_interrupt_vector(TIMER_IRQ_VECTOR, sound_timer_interrupt_handler);

    port_write_u8(PIT_COMMAND_PORT, PIT_MODE_SQUARE_WAVE);
    port_write_u8(PIT_CHANNEL_0_PORT, (uint8_t)(SOUND_TIMER_DIVISOR & 0xFFu));
    port_write_u8(PIT_CHANNEL_0_PORT, (uint8_t)(SOUND_TIMER_DIVISOR >> 8));
}

/* Restore the original timer interrupt vector, reset the timer rate, and silence speaker and PSG. */
void restore_sound_timer_and_silence(void)
{
    dos_set_interrupt_vector(TIMER_IRQ_VECTOR, sound_driver.saved_timer_vector);

    port_write_u8(PIT_CHANNEL_0_PORT, (uint8_t)(DEFAULT_TIMER_DIVISOR & 0xFFu));
    port_write_u8(PIT_CHANNEL_0_PORT, (uint8_t)(DEFAULT_TIMER_DIVISOR >> 8));

    uint8_t speaker = port_read_u8(SPEAKER_CONTROL_PORT);
    port_write_u8(SPEAKER_CONTROL_PORT, (uint8_t)(speaker & SPEAKER_PORT_KEEP_BITS));

    port_write_u8(PSG_PORT, PSG_MUTE_CH0);
    port_write_u8(PSG_PORT, PSG_MUTE_CH1);
    port_write_u8(PSG_PORT, PSG_MUTE_CH2);
    port_write_u8(PSG_PORT, PSG_MUTE_CH3);
}

/* Run on each timer tick to handle the watchdog, update sound channels, and chain the old timer. */
void sound_timer_interrupt_handler(void)
{
    if (sound_driver.watchdog_countdown != 0) {
        sound_driver.watchdog_countdown = (uint16_t)(sound_driver.watchdog_countdown - 1u);
        if (sound_driver.watchdog_countdown == 0) {
            expire_sound_watchdog();
            return;
        }
    }

    if (!sound_driver.busy) {
        sound_driver.busy = true;
        update_speaker_channels();
        update_psg_channels();
        sound_driver.busy = false;
    }

    sound_driver.chain_divider--;
    if (sound_driver.chain_divider == 0) {
        sound_driver.chain_divider = TIMER_CHAIN_RELOAD;
        dos_chain_interrupt(sound_driver.saved_timer_vector);
        return;
    }

    port_write_u8(PIC_COMMAND_PORT, PIC_END_OF_INTERRUPT);
}

/* Set the driver output gate byte (zero mutes output without stopping streams). */
void set_sound_gate(uint8_t enabled)
{
    sound_driver.gate_enabled = enabled;
}
