#!/bin/sh
set -eu
out=${1:?external scratch directory}
build() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered \
        "$@" src/game/map/geometry_loader.c
}
build tests/game/map/loader.c src/recovered/overlay_u3bd_wallset.c -o "$out/loader"
"$out/loader"
if [ "${2:-}" = --original ]; then
    build -shared -fPIC tests/game/map/loader_frame.c -o "$out/loader.so"
    build -shared -fPIC -DPAIR_PHYSICAL tests/game/map/loader_frame.c -o "$out/loader_bus.so"
    python3 -B tests/game/map/loader_original.py "$out"
fi
