#!/bin/sh
set -eu
out=${1:?scratch directory}
cc_test() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered "$@"
}
cc_test -Dmain=up_suite -Dpr_u68_up_preflight=check_up -c tests/recovered/test_overlay_u68_up_preflight.c -o "$out/up.o"
cc_test tests/game/map/up.c "$out/up.o" src/game/map/up_boundary.c src/game/map/preflight_up_grid_boundary.c \
    src/game/map/map_effective_door_state.c src/game/map/map_wall_nibble.c -o "$out/up"
"$out/up"
if [ "${2:-}" = --original ]; then
    cc_test -shared -fPIC tests/game/map/up_cpu.c src/game/map/up_boundary.c \
        src/game/map/map_effective_door_state.c src/game/map/map_wall_nibble.c \
        src/recovered/overlay_u3bd_in_grid_031f.c src/recovered/overlay_u3bd_lookup_fullstate.c \
        src/recovered/memory_bus.c src/recovered/ega_hw.c -o "$out/up.so"
    python3 -B tests/game/map/up_original.py "$out"
fi
