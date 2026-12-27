#!/bin/sh
set -eu
out=${1:?external scratch directory}
build() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered "$@"
}
# Same composed dependencies as u68_roll_gate_0294_cpu_audit.py.
set -- "${2:-}" src/game/map/bash_scan.c src/game/map/map_effective_door_state.c \
    src/game/map/map_wall_nibble.c src/game/map/set_door_state_to_one.c \
    src/recovered/overlay_u68_roll_gate_0294.c src/recovered/overlay_u68_map_update_0109_cpu.c \
    src/recovered/overlay_u3bd_lookup_fullstate.c src/recovered/overlay_u3bd_in_grid_031f.c \
    src/recovered/overlay_u9e_entry8_fullstate_compose_0de3.c \
    src/recovered/overlay_u9e_entry8_fullstate_prefix_0de3.c \
    src/recovered/overlay_u9e_entry8_fullstate_loop_0e05.c \
    src/recovered/overlay_u9e_entry8_fullstate_postcall_0e13.c \
    src/recovered/overlay_u9e_entry8_fullstate_tail_0e1f.c \
    src/recovered/overlay_u9e_entry8_system_call_0e0e.c \
    src/recovered/system_random_fullstate_11c0.c src/recovered/system_seed_fullstate_120f.c
mode=$1
shift
build -shared -fPIC -DPAIR_PHYSICAL tests/game/map/bash_frame.c "$@" -o "$out/bash_bus.so"
build tests/game/map/bash.c "$out/bash_bus.so" -o "$out/bash_host"
"$out/bash_host"
for fn in pr_u68_roll_gate_0294_cpu typed_bash_cpu; do
    build -Dpr_u68_roll_gate_0294_cpu="$fn" tests/recovered/test_u68_roll_gate_0294_cpu.c \
        "$out/bash_bus.so" -o "$out/bash_cpu"
    "$out/bash_cpu"
done
if [ "$mode" = --original ]; then
    build -shared -fPIC tests/game/map/bash_frame.c src/game/map/bash_scan.c \
        src/game/map/map_effective_door_state.c src/game/map/map_wall_nibble.c -o "$out/bash.so"
    python3 -B tests/game/map/bash_original.py "$out"
fi
