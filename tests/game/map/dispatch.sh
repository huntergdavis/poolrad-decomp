#!/bin/sh
set -eu
out=${1:?scratch directory}
g=src/game/map
t=tests/game/map
cc_map() { cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered "$@"; }
frames() {
    cc_map -fPIC -shared "$t"/"$1"_frame.c "$g"/"$2".c -o "$out/$1.so"
    cc_map -fPIC -shared -DPAIR_PHYSICAL "$t"/"$1"_frame.c "$g"/"$2".c -o "$out/$1"_bus.so
}
cc_map "$t/dispatch_keys.c" "$g/exploration_keys.c" src/recovered/overlay_u68_entry2_up.c \
    "$g/preflight_up_grid_boundary.c" "$g/map_effective_door_state.c" "$g/map_wall_nibble.c" -o "$out/hostkeys"
"$out/hostkeys"
cc_map "$t/dispatch_move.c" "$g/movement_menu.c" src/recovered/overlay_u68_entry1.c \
    "$g/map_effective_door_state.c" "$g/map_wall_nibble.c" -o "$out/hostmove"
"$out/hostmove"
if [ "${2:-}" = --original ]; then
    frames keys exploration_keys
    frames move movement_menu
    python3 -B "$t/dispatch_original.py" "$out" keys
    python3 -B "$t/dispatch_original.py" "$out" move
fi
