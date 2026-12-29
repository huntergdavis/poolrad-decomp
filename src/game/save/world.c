#include "../common/runtime.h"

/* Save windows are serialized ECL words. Native struct order differs, and
 * the party-size word in window 1 belongs to the party, not the VM. */
static uint16_t load_word(const uint8_t *p)
{
    return (uint16_t)(p[0] | (uint16_t)p[1] << 8);
}

static void store_word(uint8_t *p, uint16_t word)
{
    p[0] = (uint8_t)word;
    p[1] = (uint8_t)(word >> 8);
}

void restore_world_words(struct game_state *game, const uint8_t area[2048], const uint8_t vars[2048])
{
    for (uint16_t i = 0; i < 1024; ++i) {
        *ecl_area_word_slot(&game->encounter.area, i) = load_word(area + 2*i);
        *ecl_vars_word_slot(game, i) = load_word(vars + 2*i);
    }
}

void store_world_words(struct game_state *game, uint8_t area[2048], uint8_t vars[2048])
{
    for (uint16_t i = 0; i < 1024; ++i) {
        store_word(area + 2*i, *ecl_area_word_slot(&game->encounter.area, i));
        store_word(vars + 2*i, *ecl_vars_word_slot(game, i));
    }
}
