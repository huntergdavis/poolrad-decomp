#include "common/runtime.h"

#include <stdint.h>
#include <string.h>

/* Saved-game window offsets described in docs/formats/DOS_SAVGAM.md. */
static uint16_t read_u16_le(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static void write_u16_le(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)(v >> 8);
}

/* Decode world metadata from window buffers 0 and 1.
 * Astra: save/world.c owns restoring all projected world/clock words into current_game. */
void read_saved_world_header(const void *buf0, const void *buf1, struct saved_world_header *out)
{
    const uint8_t *w = (const uint8_t *)buf0;
    const uint8_t *v = (const uint8_t *)buf1;
    memset(out, 0, sizeof(*out));
    if (!w || !v)
        return;

    out->delay_calibration = w[0x1F8];
    out->music_enabled = w[0x1FE] & 1u;
    out->picture_enabled = (uint8_t)(w[0x1FE] >> 1);
    out->script_pending_word = read_u16_le(v + 0x67C);
    out->saved_resource_file = v[0x624];
    out->map_id = w[0x18A];
    out->anim_trigger = read_u16_le(w + 0x344);
    for (int j = 1; j <= 3; j++) {
        for (int x = 0; x < 2; x++)
            out->wall_pairs[j][x] = (int16_t)read_u16_le(w + 0x3F2 + 2 * j + 6 * x);
    }
}

/* Encode world metadata back into window buffers 0 and 1. */
void write_saved_world_header(void *buf0, void *buf1, const struct saved_world_header *in)
{
    uint8_t *w = (uint8_t *)buf0;
    uint8_t *v = (uint8_t *)buf1;
    if (!w || !v || !in)
        return;

    write_u16_le(v + 0x67C, in->script_pending_word);
    write_u16_le(w + 0x1F8, in->delay_calibration);
    write_u16_le(w + 0x1FE, (uint16_t)(in->music_enabled + 2u * in->picture_enabled));
    write_u16_le(v + 0x624, in->saved_resource_file);
    for (int j = 1; j <= 3; j++) {
        for (int x = 0; x < 2; x++)
            write_u16_le(w + 0x3F2 + 2 * j + 6 * x, (uint16_t)in->wall_pairs[j][x]);
    }
}
