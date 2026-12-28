#!/bin/sh
set -eu
out=${1:?scratch directory}
cc_test() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered "$@"
}
cc_test -Dmain=step_suite -Dpr_u25_entry19=check_step -c tests/recovered/test_overlay_u25_move.c -o "$out/step.o"
cc_test tests/game/map/step.c "$out/step.o" src/game/map/party_step.c src/game/map/queries.c \
    src/game/map/typed_geometry.c src/game/map/step_party_and_refresh_geo_cache.c \
    src/game/map/lookup_geo_quarter2_cell_byte.c src/game/map/map_wall_nibble.c -o "$out/step"
"$out/step"
if [ "${2:-}" = --original ]; then
    cc_test -shared -fPIC -Dpr_u25_entry19=map_step_party_and_refresh_geo_cache \
        tools/overlay/u25_move_original_shim.c src/game/map/party_step.c src/game/map/queries.c \
        src/game/map/typed_geometry.c tests/game/map/step_cpu.c src/recovered/overlay_u3bd_cell_057a_cpu.c \
        src/recovered/overlay_u3bd_in_grid_031f.c src/recovered/overlay_u3bd_lookup_fullstate.c \
        src/recovered/memory_bus.c src/recovered/ega_hw.c -o "$out/step.so"
    python3 -B tests/game/map/step_original.py "$out"
fi
