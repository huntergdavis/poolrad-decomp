#!/bin/sh
set -eu
out=${1:?external scratch directory}
build() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered \
        "$@" src/game/map/tile_step.c
}
build tests/game/map/tile.c src/recovered/overlay_u68_tile_step_0818.c src/recovered/overlay_u7d_entry1.c -o "$out/tile"
"$out/tile"
if [ "${2:-}" = --original ]; then
    build -shared -fPIC tests/game/map/tile_frame.c -o "$out/tile.so"
    build -shared -fPIC -DPAIR_PHYSICAL tests/game/map/tile_frame.c -o "$out/tile_bus.so"
    python3 -B tests/game/map/pair_original.py "$out" tile
fi
