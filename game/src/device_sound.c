#include "device.h"

#include <string.h>

enum {
    PIC_COMMAND_PORT = 0x20,
    PIT_CH0_PORT = 0x40,
    PIT_CH2_PORT = 0x42,
    PIT_CMD_PORT = 0x43,
    SPEAKER_PORT = 0x61,
    PSG_PORT = 0xC0,
    PSG_CLOCK_HZ = 3579545,
    SPEAKER_GATE_BITS = 0x03,
    SPEAKER_AMPLITUDE = 4000,
    PSG_BASE_AMPLITUDE = 2000
};

/* Reset PIT, PC speaker, and Tandy SN76489 PSG emulation state. */
void dev_audio_reset(void)
{
    memset(&g_dev.audio, 0, sizeof(g_dev.audio));
    g_dev.audio.pit_channel0_divisor = DEV_DEFAULT_PIT_DIVISOR;
    g_dev.audio.pit_channel2_divisor = 0;
    g_dev.audio.psg_lfsr = 0xACE1u;
    for (int i = 0; i < 4; i++)
        g_dev.audio.psg_atten[i] = 15;
}

/* Read an emulated I/O port used by the sound driver. */
uint8_t dev_port_read(uint16_t port)
{
    if (port == SPEAKER_PORT)
        return g_dev.audio.speaker_port;
    return 0;
}

/* Write a latch/data byte to the Tandy SN76489 PSG port. */
static void psg_write_byte(uint8_t value)
{
    struct dev_audio_state *a = &g_dev.audio;
    if ((value & 0x80u) != 0) {
        a->psg_latch_reg = (uint8_t)((value >> 4) & 0x07u);
        uint8_t data = value & 0x0Fu;
        switch (a->psg_latch_reg) {
        case 0: a->psg_tone[0] = (uint16_t)((a->psg_tone[0] & 0x3F0u) | data); break;
        case 2: a->psg_tone[1] = (uint16_t)((a->psg_tone[1] & 0x3F0u) | data); break;
        case 4: a->psg_tone[2] = (uint16_t)((a->psg_tone[2] & 0x3F0u) | data); break;
        case 6: a->psg_noise = data; break;
        case 1: a->psg_atten[0] = data; break;
        case 3: a->psg_atten[1] = data; break;
        case 5: a->psg_atten[2] = data; break;
        case 7: a->psg_atten[3] = data; break;
        default: break;
        }
        return;
    }

    uint8_t data6 = value & 0x3Fu;
    switch (a->psg_latch_reg) {
    case 0: a->psg_tone[0] = (uint16_t)((a->psg_tone[0] & 0x0Fu) | ((uint16_t)data6 << 4)); break;
    case 2: a->psg_tone[1] = (uint16_t)((a->psg_tone[1] & 0x0Fu) | ((uint16_t)data6 << 4)); break;
    case 4: a->psg_tone[2] = (uint16_t)((a->psg_tone[2] & 0x0Fu) | ((uint16_t)data6 << 4)); break;
    default: break;
    }
}

/* Write an emulated I/O port used by the sound driver. */
void dev_port_write(uint16_t port, uint8_t value)
{
    struct dev_audio_state *a = &g_dev.audio;

    switch (port) {
    case PIC_COMMAND_PORT:
        break;
    case PIT_CMD_PORT:
        if ((value & 0xC0u) == 0x00u)
            a->pit_channel0_expect_high = false;
        else if ((value & 0xC0u) == 0x80u)
            a->pit_channel2_expect_high = false;
        break;
    case PIT_CH0_PORT:
        if (!a->pit_channel0_expect_high) {
            a->pit_channel0_latch = value;
            a->pit_channel0_expect_high = true;
        } else {
            a->pit_channel0_divisor = (uint16_t)(a->pit_channel0_latch | ((uint16_t)value << 8));
            a->pit_channel0_expect_high = false;
        }
        break;
    case PIT_CH2_PORT:
        if (!a->pit_channel2_expect_high) {
            a->pit_channel2_latch = value;
            a->pit_channel2_expect_high = true;
        } else {
            a->pit_channel2_divisor = (uint16_t)(a->pit_channel2_latch | ((uint16_t)value << 8));
            a->pit_channel2_expect_high = false;
        }
        break;
    case SPEAKER_PORT:
        a->speaker_port = value;
        break;
    case PSG_PORT:
        psg_write_byte(value);
        break;
    default:
        break;
    }
}

/* Convert a 4-bit SN76489 attenuation value (0 loud..15 silent) to linear amplitude. */
static int32_t psg_amplitude(uint8_t atten)
{
    static const uint16_t gain_table[16] = {
        256, 203, 161, 128, 102, 81, 64, 51, 41, 32, 26, 20, 16, 13, 10, 0
    };
    return (PSG_BASE_AMPLITUDE * gain_table[atten & 0x0Fu]) / 256;
}

/* Render PC speaker and Tandy PSG state into mono 16-bit PCM and push to pr_plat->audio. */
void dev_audio_render_for_ms(uint32_t elapsed_ms)
{
    if (!g_dev.plat || !g_dev.plat->audio || !g_dev.plat->audio->pcm_write)
        return;

    uint32_t rate = g_dev.plat->audio->pcm_rate ? g_dev.plat->audio->pcm_rate : DEV_AUDIO_RATE;
    size_t total = ((size_t)rate * elapsed_ms) / 1000u;
    if (total == 0)
        return;

    struct dev_audio_state *a = &g_dev.audio;
    bool spk_on = (a->speaker_port & SPEAKER_GATE_BITS) == SPEAKER_GATE_BITS &&
                  a->pit_channel2_divisor > 0;
    uint32_t spk_freq = spk_on ? (DEV_PIT_CLOCK_HZ / a->pit_channel2_divisor) : 0;

    int16_t buf[DEV_AUDIO_CHUNK];
    while (total > 0) {
        size_t n = total > DEV_AUDIO_CHUNK ? DEV_AUDIO_CHUNK : total;
        for (size_t i = 0; i < n; i++) {
            int32_t mix = 0;
            if (spk_on && spk_freq > 0) {
                a->speaker_phase = (a->speaker_phase + spk_freq) % rate;
                mix += (a->speaker_phase < rate / 2u) ? SPEAKER_AMPLITUDE : -SPEAKER_AMPLITUDE;
            }
            for (int v = 0; v < 3; v++) {
                int32_t amp = psg_amplitude(a->psg_atten[v]);
                if (amp == 0 || a->psg_tone[v] == 0)
                    continue;
                uint32_t freq = PSG_CLOCK_HZ / (32u * a->psg_tone[v]);
                a->psg_phase[v] = (a->psg_phase[v] + freq) % rate;
                mix += (a->psg_phase[v] < rate / 2u) ? amp : -amp;
            }
            int32_t namp = psg_amplitude(a->psg_atten[3]);
            if (namp > 0) {
                a->psg_phase[3] = (a->psg_phase[3] + 4000u) % rate;
                if (a->psg_phase[3] < 4000u)
                    a->psg_lfsr = (uint16_t)((a->psg_lfsr >> 1) ^ (-(a->psg_lfsr & 1u) & 0xB400u));
                mix += (a->psg_lfsr & 1u) ? namp : -namp;
            }
            if (mix > INT16_MAX) mix = INT16_MAX;
            if (mix < INT16_MIN) mix = INT16_MIN;
            buf[i] = (int16_t)mix;
        }
        g_dev.plat->audio->pcm_write(g_dev.plat->audio->user, buf, n);
        total -= n;
    }
}

/* Platform port read callback. */
uint8_t port_read_u8(uint16_t port)
{
    return dev_port_read(port);
}

/* Platform port write callback. */
void port_write_u8(uint16_t port, uint8_t value)
{
    dev_port_write(port, value);
}

/* Trigger a numbered sound effect through the platform sound driver. */
void play_sound_effect(uint8_t sound_id)
{
    if (sound_mode != 2)
        dispatch_sound_command(sound_id);
}

/* Stop an active sound effect through the platform sound driver. */
void sound_effect_stop(uint8_t sound_id)
{
    (void)sound_id;
    if (sound_mode != 2)
        dispatch_sound_command(startup_sound_command);
}
