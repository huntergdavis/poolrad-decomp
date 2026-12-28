#!/bin/sh
# Run from the root with an empty external scratch directory.
set -eu
out=${1:?scratch directory}
sh tests/game/map/cell.sh "$out"
sh tests/game/map/packed.sh "$out"
if [ "${2:-}" = --original ]; then
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map \
        -Isrc/recovered -fPIC -shared src/game/map/typed_geometry.c src/game/map/queries.c \
        src/game/map/door_effects.c tests/game/map/leaf_abi.c tests/game/map/query_abi.c \
        -o "$out/queries.so"
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -fPIC -shared \
        src/recovered/overlay_u3bd_cell_057a_cpu.c src/recovered/overlay_u3bd_in_grid_031f.c \
        src/recovered/overlay_u3bd_lookup_fullstate.c src/recovered/memory_bus.c \
        src/recovered/ega_hw.c -o "$out/reference.so"
    python3 -B tests/game/map/query_original.py "$out/queries.so"
fi
