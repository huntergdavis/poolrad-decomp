#include "../common/runtime.h"

#include <string.h>

enum {
    STREAM_CMD_RESET_FIELDS = 0xFA,
    STREAM_CMD_RESUME = 0xFB,
    STREAM_CMD_CALL = 0xFC,
    STREAM_CMD_SELECT_AND_RESET = 0xFD,
    STREAM_CMD_COUNTED_JUMP = 0xFE,
    STREAM_CMD_SET_FIELD = 0xFF,

    STREAM_NOTE_SILENT = 0x7F,
    STREAM_GROUP_END_BIT = 0x80,
    STREAM_CHANNEL_SHIFT = 5,
    STREAM_CHANNEL_SIZE = 48,

    NOTES_PER_OCTAVE = 12,
    ENVELOPE_JUMP_TAG = UINT16_MAX,
    ENVELOPE_RELOAD_POS = 16,
    ENVELOPE_ENTRY_SIZE = 4,

    SPEAKER_TIMER_PORT = 0x42,
    SPEAKER_CONTROL_PORT = 0x61,
    SPEAKER_GATE_MASK = 0x03,
    SPEAKER_PORT_KEEP_BITS = 0xFC,

    PSG_PORT = 0xC0,
    PSG_LATCH_STEP = 0x20,
    PSG_NOISE_LATCH = 0xE0,
    PSG_ATTENUATION_BIT = 0x10,
    PSG_MUTE_CH0 = 0x9F,
    PSG_MUTE_CH1 = 0xBF,
    PSG_MUTE_CH2 = 0xDF,
    PSG_MUTE_CH3 = 0xFF,

    MAX_STREAM_FIELD = 18
};

/* Byte offsets used by stream bytecode commands inside a channel record. */
enum channel_field_code {
    FIELD_TICKS = 0,
    FIELD_STREAM_POS = 2,
    FIELD_PITCH_BASE = 4,
    FIELD_PITCH_STEP = 6,
    FIELD_OUTPUT_PITCH = 8,
    FIELD_VOLUME = 10,
    FIELD_VOLUME_STEP = 12,
    FIELD_TICK_MULTIPLIER = 14,
    FIELD_UNKNOWN_10 = 16,
    FIELD_INDEX_BIAS = 18,
    FIELD_SECOND_TICKS = 20,
    FIELD_ENVELOPE_TABLE = 22,
    FIELD_ENVELOPE_POS = 24,
    FIELD_ENVELOPE_COUNTDOWN = 26,
    FIELD_MOD_TABLE = 28,
    FIELD_MOD_POS = 30,
    FIELD_MOD_STEP = 32,
    FIELD_MOD_DEPTH = 34,
    FIELD_MOD_LIMIT = 36
};

struct sound_driver_state sound_driver = {
    .chain_divider = 13
};

/* Read a 16-bit little-endian word from the sound stream buffer. */
static uint16_t read_stream_u16(uint16_t pos)
{
    uint16_t lo = sound_stream_data[pos];
    uint16_t hi = sound_stream_data[(uint16_t)(pos + 1u)];
    return (uint16_t)(lo | (uint16_t)(hi << 8));
}

/* Read a channel field addressed by its record field code. */
static uint16_t read_channel_field(const struct sound_channel *ch, uint8_t field_code)
{
    switch (field_code) {
    case FIELD_TICKS: return ch->ticks;
    case FIELD_STREAM_POS: return ch->stream_pos;
    case FIELD_PITCH_BASE: return ch->pitch_base;
    case FIELD_PITCH_STEP: return ch->pitch_step;
    case FIELD_OUTPUT_PITCH: return ch->output_pitch;
    case FIELD_VOLUME: return ch->volume;
    case FIELD_VOLUME_STEP: return ch->volume_step;
    case FIELD_TICK_MULTIPLIER: return ch->tick_multiplier;
    case FIELD_UNKNOWN_10: return ch->unknown_10;
    case FIELD_INDEX_BIAS: return ch->index_bias;
    case FIELD_SECOND_TICKS: return ch->second_ticks;
    case FIELD_ENVELOPE_TABLE: return ch->envelope_table;
    case FIELD_ENVELOPE_POS: return ch->envelope_pos;
    case FIELD_ENVELOPE_COUNTDOWN: return ch->envelope_countdown;
    case FIELD_MOD_TABLE: return ch->mod_table;
    case FIELD_MOD_POS: return ch->mod_pos;
    case FIELD_MOD_STEP: return ch->mod_step;
    case FIELD_MOD_DEPTH: return ch->mod_depth;
    case FIELD_MOD_LIMIT: return ch->mod_limit;
    default: return 0;
    }
}

/* Write a channel field addressed by its record field code. */
static void write_channel_field(struct sound_channel *ch, uint8_t field_code, uint16_t value)
{
    switch (field_code) {
    case FIELD_TICKS: ch->ticks = value; break;
    case FIELD_STREAM_POS: ch->stream_pos = value; break;
    case FIELD_PITCH_BASE: ch->pitch_base = value; break;
    case FIELD_PITCH_STEP: ch->pitch_step = value; break;
    case FIELD_OUTPUT_PITCH: ch->output_pitch = value; break;
    case FIELD_VOLUME: ch->volume = value; break;
    case FIELD_VOLUME_STEP: ch->volume_step = value; break;
    case FIELD_TICK_MULTIPLIER: ch->tick_multiplier = value; break;
    case FIELD_UNKNOWN_10: ch->unknown_10 = value; break;
    case FIELD_INDEX_BIAS: ch->index_bias = value; break;
    case FIELD_SECOND_TICKS: ch->second_ticks = value; break;
    case FIELD_ENVELOPE_TABLE: ch->envelope_table = value; break;
    case FIELD_ENVELOPE_POS: ch->envelope_pos = value; break;
    case FIELD_ENVELOPE_COUNTDOWN: ch->envelope_countdown = value; break;
    case FIELD_MOD_TABLE: ch->mod_table = value; break;
    case FIELD_MOD_POS: ch->mod_pos = value; break;
    case FIELD_MOD_STEP: ch->mod_step = value; break;
    case FIELD_MOD_DEPTH: ch->mod_depth = value; break;
    case FIELD_MOD_LIMIT: ch->mod_limit = value; break;
    default: break;
    }
}

/* Zero all playback fields except ticks, stream position, tick multiplier, and second ticks. */
static void reset_channel_fields(struct sound_channel *ch)
{
    ch->pitch_base = 0;
    ch->pitch_step = 0;
    ch->output_pitch = 0;
    ch->volume = 0;
    ch->volume_step = 0;
    ch->unknown_10 = 0;
    ch->index_bias = 0;
    ch->envelope_table = 0;
    ch->envelope_pos = 0;
    ch->envelope_countdown = 0;
    ch->mod_table = 0;
    ch->mod_pos = 0;
    ch->mod_step = 0;
    ch->mod_depth = 0;
    ch->mod_limit = 0;
}

/* Return the base array of four channels for either the PSG or PC speaker bank. */
static struct sound_channel *channel_bank(bool use_psg)
{
    return use_psg ? sound_driver.psg_channels : sound_driver.speaker_channels;
}

/* Mute all four PSG channels. */
static void mute_psg_channels(void)
{
    port_write_u8(PSG_PORT, PSG_MUTE_CH0);
    port_write_u8(PSG_PORT, PSG_MUTE_CH1);
    port_write_u8(PSG_PORT, PSG_MUTE_CH2);
    port_write_u8(PSG_PORT, PSG_MUTE_CH3);
}

/* Convert a biased note index into a shifted divider and store it in the target channel. */
static void apply_note_pitch(struct sound_channel *target, uint16_t raw_note)
{
    uint16_t biased = (uint16_t)(raw_note + target->index_bias);
    uint8_t octave = 0;
    while (biased >= NOTES_PER_OCTAVE) {
        biased = (uint16_t)(biased - NOTES_PER_OCTAVE);
        octave++;
    }
    uint16_t divider = (octave >= 16) ? 0u : (uint16_t)(sound_note_dividers[biased] >> octave);
    target->pitch_base = divider;
    target->output_pitch = divider;
}

/* Apply one note/duration entry from a stream entry group. */
static void apply_stream_entry(struct sound_channel *channel, bool use_psg,
                               uint8_t tag, uint16_t entry_pos)
{
    uint8_t target_index = (uint8_t)(tag >> STREAM_CHANNEL_SHIFT);
    uint8_t note_byte = sound_stream_data[entry_pos];
    uint8_t duration = sound_stream_data[(uint16_t)(entry_pos + 1u)];
    uint8_t multiplier = (uint8_t)(channel->tick_multiplier & 0xFFu);

    channel->ticks = (multiplier <= 1u)
        ? (uint16_t)duration
        : (uint16_t)((uint16_t)multiplier * (uint16_t)duration);

    uint8_t note_index = (uint8_t)(note_byte & STREAM_NOTE_SILENT);
    if (note_index != STREAM_NOTE_SILENT && target_index == 0) {
        struct sound_channel *target = &channel_bank(use_psg)[target_index];
        target->ticks = channel->ticks;
        target->second_ticks = channel->ticks;
        target->envelope_pos = 0;
        target->envelope_countdown = 1;
        apply_note_pitch(target, note_index);
    }
}

/* Jump to the stream target unless a nonzero counter field decrements to zero. */
static uint16_t run_counted_jump(struct sound_channel *channel, uint16_t stream_pos)
{
    uint8_t field_code = sound_stream_data[stream_pos++];
    uint16_t target = read_stream_u16(stream_pos);
    stream_pos = (uint16_t)(stream_pos + 2u);

    uint16_t count = read_channel_field(channel, field_code);
    if (count != 0) {
        count = (uint16_t)(count - 1u);
        write_channel_field(channel, field_code, count);
        if (count == 0) {
            return stream_pos;
        }
    }
    return target;
}

/* Save the updated stream cursor and clear the channel's active flag when ticks hit zero. */
static void save_stream_cursor(struct sound_channel *saved_channel, uint16_t stream_pos)
{
    if (saved_channel->ticks == 0) {
        uint8_t slot = (uint8_t)(SOUND_CHANNELS_PER_BANK - sound_driver.channels_left);
        if (slot < SOUND_CHANNELS_PER_BANK) {
            sound_driver.channel_enabled[slot] = 0;
        }
        stream_pos = 0;
    }
    saved_channel->stream_pos = stream_pos;
}

/* Compute the signed high word produced by channel vibrato/modulation. */
static uint16_t compute_modulation_offset(struct sound_channel *channel)
{
    uint16_t sum = (uint16_t)(channel->mod_pos + channel->mod_step);
    if (sum == 0) {
        return 0;
    }
    if (sum >= channel->mod_limit) {
        sum = (uint16_t)(sum - channel->mod_limit);
    }
    channel->mod_pos = sum;

    int16_t table_index = (int16_t)sum >> 4;
    uint16_t addr = (uint16_t)((uint16_t)table_index + channel->mod_table);
    int16_t sample = (int16_t)((uint16_t)sound_stream_data[addr] << 8);
    int32_t product = (int32_t)sample * (int32_t)(int16_t)channel->mod_depth;
    return (uint16_t)((uint32_t)product >> 16);
}

/* Advance through any instant envelope jump entries and load the next volume step. */
static void advance_envelope(struct sound_channel *channel)
{
    uint16_t pos = (uint16_t)(channel->envelope_table + channel->envelope_pos);
    for (;;) {
        uint16_t value = read_stream_u16(pos);
        uint16_t duration = read_stream_u16((uint16_t)(pos + 2u));
        if (duration != ENVELOPE_JUMP_TAG) {
            channel->volume_step = value;
            channel->envelope_countdown = duration;
            channel->envelope_pos = (uint16_t)(channel->envelope_pos + ENVELOPE_ENTRY_SIZE);
            return;
        }
        channel->volume = value;
        if (value == 0) {
            channel->volume_step = 0;
        }
        channel->envelope_pos = (uint16_t)(channel->envelope_pos + ENVELOPE_ENTRY_SIZE);
        pos = (uint16_t)(channel->envelope_table + channel->envelope_pos);
    }
}

/* Advance all PC speaker channels and update the speaker timer and gate bits. */
void update_speaker_channels(void)
{
    /* A stopped song or an empty selection clears both speaker control bits. */
    uint8_t gate_bits = 0;

    if (sound_driver.active_song != 0) {
        sound_driver.speaker_selected_index = 0;
        sound_driver.channels_left = SOUND_CHANNELS_PER_BANK;

        for (uint8_t i = 0; i < SOUND_CHANNELS_PER_BANK; i++) {
            struct sound_channel *ch = &sound_driver.speaker_channels[i];
            if (ch->ticks != 0) {
                tick_sound_channel(ch, false);
                /* Pick the first channel that remains active with nonzero volume/gate bits. */
                if (sound_driver.speaker_selected_index == 0 &&
                    ch->volume != 0 && ch->ticks != 0) {
                    sound_driver.speaker_selected_index = (uint16_t)(i + 1u);
                }
            }
            sound_driver.channels_left--;
        }

        if (sound_driver.gate_enabled != 0 && sound_driver.speaker_selected_index != 0) {
            const struct sound_channel *ch =
                &sound_driver.speaker_channels[sound_driver.speaker_selected_index - 1u];
            port_write_u8(SPEAKER_TIMER_PORT, (uint8_t)(ch->output_pitch & 0xFFu));
            port_write_u8(SPEAKER_TIMER_PORT, (uint8_t)(ch->output_pitch >> 8));
            gate_bits = (uint8_t)(ch->volume & SPEAKER_GATE_MASK);
        }
    }

    uint8_t control = port_read_u8(SPEAKER_CONTROL_PORT);
    control = (uint8_t)((control & SPEAKER_PORT_KEEP_BITS) | gate_bits);
    port_write_u8(SPEAKER_CONTROL_PORT, control);
}

/* Advance all PSG channels and write their frequency and attenuation registers, or mute them. */
void update_psg_channels(void)
{
    if (sound_driver.active_song != 0) {
        sound_driver.channels_left = SOUND_CHANNELS_PER_BANK;
        for (uint8_t i = 0; i < SOUND_CHANNELS_PER_BANK; i++) {
            struct sound_channel *ch = &sound_driver.psg_channels[i];
            if (ch->ticks != 0) {
                tick_sound_channel(ch, true);
            }
            sound_driver.channels_left--;
        }

        if (sound_driver.gate_enabled != 0) {
            uint8_t latch = 0x80;
            for (uint8_t i = 0; i < SOUND_CHANNELS_PER_BANK; i++) {
                const struct sound_channel *ch = &sound_driver.psg_channels[i];
                uint16_t divider = (uint16_t)(ch->output_pitch >> 2);
                uint8_t low_nibble = (uint8_t)(((divider & 0xFFu) >> 4) ^ latch);
                port_write_u8(PSG_PORT, low_nibble);
                if (latch != PSG_NOISE_LATCH) {
                    port_write_u8(PSG_PORT, (uint8_t)(divider >> 8));
                }

                uint8_t atten = (uint8_t)(((uint16_t)(UINT16_MAX - ch->volume) >> 12) ^ latch);
                port_write_u8(PSG_PORT, (uint8_t)(atten + PSG_ATTENUATION_BIT));
                latch = (uint8_t)(latch + PSG_LATCH_STEP);
            }
            return;
        }
    }

    mute_psg_channels();
}

/* Tick one channel's pitch/volume slides, modulation, stream decoder, and envelope table. */
void tick_sound_channel(struct sound_channel *channel, bool use_psg)
{
    channel->volume = (uint16_t)(channel->volume + channel->volume_step);
    channel->pitch_base = (uint16_t)(channel->pitch_base + channel->pitch_step);

    uint16_t mod_offset = compute_modulation_offset(channel);
    channel->output_pitch = (uint16_t)(mod_offset + channel->pitch_base);

    if (channel->second_ticks != 0) {
        channel->second_ticks = (uint16_t)(channel->second_ticks - 1u);
        if (channel->second_ticks == 0) {
            channel->envelope_pos = ENVELOPE_RELOAD_POS;
            channel->envelope_countdown = 1;
        }
    }

    channel->ticks = (uint16_t)(channel->ticks - 1u);
    if (channel->ticks == 0) {
        decode_channel_stream(channel, use_psg);
    }

    if (channel->envelope_countdown != 0) {
        channel->envelope_countdown = (uint16_t)(channel->envelope_countdown - 1u);
        if (channel->envelope_countdown == 0) {
            advance_envelope(channel);
        }
    }
}

/* Decode stream commands and note entries for one channel and store its next stream position. */
void decode_channel_stream(struct sound_channel *channel, bool use_psg)
{
    struct sound_channel *saved_channel = channel;
    uint16_t stream_pos = channel->stream_pos;
    if (stream_pos == 0) {
        return;
    }

    for (;;) {
        uint8_t tag = sound_stream_data[stream_pos++];
        if (tag < STREAM_CMD_RESET_FIELDS) {
            for (;;) {
                apply_stream_entry(channel, use_psg, tag, stream_pos);
                uint8_t note_byte = sound_stream_data[stream_pos];
                stream_pos = (uint16_t)(stream_pos + 2u);
                if ((note_byte & STREAM_GROUP_END_BIT) != 0) {
                    save_stream_cursor(saved_channel, stream_pos);
                    return;
                }
                tag = sound_stream_data[stream_pos++];
            }
        }

        switch (tag) {
        case STREAM_CMD_RESET_FIELDS:
            reset_channel_fields(channel);
            break;
        case STREAM_CMD_RESUME:
            stream_pos = sound_driver.return_stream_pos;
            break;
        case STREAM_CMD_CALL: {
            uint16_t target = read_stream_u16(stream_pos);
            sound_driver.return_stream_pos = (uint16_t)(stream_pos + 2u);
            stream_pos = target;
            break;
        }
        case STREAM_CMD_SELECT_AND_RESET: {
            uint16_t offset = read_stream_u16(stream_pos);
            stream_pos = (uint16_t)(stream_pos + 2u);
            uint8_t index = (uint8_t)(offset / STREAM_CHANNEL_SIZE);
            if (index < SOUND_CHANNELS_PER_BANK) {
                channel = &channel_bank(use_psg)[index];
            }
            reset_channel_fields(channel);
            break;
        }
        case STREAM_CMD_COUNTED_JUMP:
            stream_pos = run_counted_jump(channel, stream_pos);
            break;
        case STREAM_CMD_SET_FIELD: {
            uint8_t field_code = sound_stream_data[stream_pos++];
            uint16_t value = read_stream_u16(stream_pos);
            stream_pos = (uint16_t)(stream_pos + 2u);
            write_channel_field(channel, field_code, value);
            if (field_code == FIELD_TICKS) {
                save_stream_cursor(saved_channel, stream_pos);
                return;
            }
            break;
        }
        default:
            return;
        }
    }
}

/* Load up to four channel stream records for the given song from either the speaker or PSG table. */
void load_sound_streams(bool use_psg, uint16_t song_index)
{
    struct sound_channel *bank = channel_bank(use_psg);
    const uint16_t *streams = use_psg ? psg_song_streams[song_index] : speaker_song_streams[song_index];

    sound_driver.active_song = song_index;
    sound_driver.busy = true;

    for (uint8_t i = 0; i < SOUND_CHANNELS_PER_BANK; i++) {
        uint16_t stream_start = streams[i];
        if (stream_start != 0) {
            memset(&bank[i], 0, sizeof(bank[i]));
            bank[i].stream_pos = stream_start;
            sound_driver.channel_enabled[i] = (uint8_t)song_index;
            bank[i].ticks = 1;
        }
    }

    sound_driver.busy = false;
}
