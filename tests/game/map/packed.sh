#!/bin/sh
# Run from the root with an empty scratch directory as argument.
set -eu
out=${1:?scratch directory}
cc_test() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered "$@"
}
cc_test -Dmain=nibble_suite -Dpr_u3bd_entry2=check_wall -c \
    tests/recovered/test_overlay_u3bd_nibble.c -o "$out/nibble.o"
cc_test -Dmain=field_suite -Dpr_u3bd_entry3=check_field -c \
    tests/recovered/test_overlay_u3bd_field.c -o "$out/field.o"
cc_test tests/game/map/packed.c src/game/map/typed_geometry.c src/game/map/queries.c \
    src/game/map/map_effective_door_state.c src/game/map/map_wall_nibble.c \
    src/recovered/overlay_u3bd_lookup_fullstate.c src/recovered/overlay_u3bd_in_grid_031f.c \
    "$out/nibble.o" "$out/field.o" -o "$out/packed"
"$out/packed"
