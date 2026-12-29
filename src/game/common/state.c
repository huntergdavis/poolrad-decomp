#include "runtime.h"
#include <stdlib.h>
#include <string.h>

struct game_state current_game;
/* 007D:03D5: (0x49C6 + i)*2 + 0x6E00 wraps to 0x18C + 2*i. */
uint16_t *const calendar_time_columns = &current_game.encounter.area.unknown_a[198];
struct game_state *game_state_ptr = &current_game;
struct game_state *game_state_current = &current_game;
struct ecl_vm current_vm = { .game = &current_game };
struct picture_set picture_scratch;
/* Host supplies the persistent seed before gameplay. */
uint32_t poolrad_random_seed;

struct ecl_vm *vm_for_game(struct game_state *game)
{
    current_vm.game = game;
    return &current_vm;
}

