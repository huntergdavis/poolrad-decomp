#!/bin/sh
# Run from the root with an empty scratch directory as argument.
set -eu
out=${1:?scratch directory}
cc_test() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered "$@"
}
cc_test -Dmain=clear_suite -Dpr_u68_0000=check_clear -c \
    tests/recovered/test_overlay_u68_field_clear_0000.c -o "$out/clear.o"
cc_test -Dmain=set_suite -Dpr_u68_map_update=check_set -c \
    tests/recovered/test_overlay_u68_map_update.c -o "$out/set.o"
cc_test tests/game/map/doors.c src/game/map/door_effects.c src/game/map/typed_geometry.c \
    src/game/map/clear_door_direction_field.c src/game/map/set_door_state_to_one.c \
    src/game/map/map_effective_door_state.c src/game/map/map_wall_nibble.c \
    "$out/clear.o" "$out/set.o" -o "$out/doors"
"$out/doors"
