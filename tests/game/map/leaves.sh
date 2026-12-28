#!/bin/sh
# From root; pass an existing scratch directory. Original checks are opt-in.
set -eu
if [ "$#" -ne 1 ] && ! { [ "$#" -eq 2 ] && [ "$2" = --original ]; }; then
    echo "usage: $0 scratch-directory [--original]" >&2
    exit 2
fi
out=${1:?scratch directory}
sh tests/game/map/doors.sh "$out"
cc_test() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map \
        -Isrc/recovered -fPIC -shared "$@"
}
cc_test src/game/map/typed_geometry.c src/game/map/door_effects.c tests/game/map/leaf_abi.c \
    -o "$out/leaves.so"
cc_test src/recovered/overlay_u3bd_in_grid_031f.c \
    src/game/map/is_in_map_grid.c -o "$out/reference.so"
python3 -B tests/game/map/grid.py "$out/reference.so" "$out/leaves.so"
if [ "${2:-}" = --original ]; then
    python3 -B tests/game/map/leaf_original.py "$out/leaves.so"
fi
