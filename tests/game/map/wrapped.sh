#!/bin/sh
set -eu
out=${1:?external scratch directory}
build() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered \
        "$@" src/game/map/wrapped_step.c src/game/map/map_wall_nibble.c \
        src/game/map/lookup_geo_quarter2_cell_byte.c
}
build tests/game/map/wrapped.c src/recovered/overlay_u68_coordinate_writer.c -o "$out/wrapped"
"$out/wrapped"
if [ "${2:-}" = --original ]; then
    build -shared -fPIC tests/game/map/wrapped_frame.c -o "$out/wrapped.so"
    build -shared -fPIC -DPAIR_PHYSICAL tests/game/map/wrapped_frame.c -o "$out/wrapped_bus.so"
    python3 -B tests/game/map/pair_original.py "$out" wrapped
fi
