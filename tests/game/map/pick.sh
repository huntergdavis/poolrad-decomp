#!/bin/sh
set -eu
out=${1:?scratch directory}
cc_test() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered "$@"
}
cc_test tests/game/map/stack_operands.c -o "$out/stack-operands"
"$out/stack-operands"
cc_test -fPIC -shared -DDOS16_SHIFT_AF=0 src/game/map/pick_door.c tests/game/map/pick_cpu.c \
    src/recovered/overlay_u68_map_update_0109_cpu.c \
    src/recovered/overlay_u9e_entry8_fullstate_compose_0de3.c \
    src/recovered/overlay_u9e_entry8_fullstate_prefix_0de3.c \
    src/recovered/overlay_u9e_entry8_fullstate_loop_0e05.c \
    src/recovered/overlay_u9e_entry8_fullstate_postcall_0e13.c \
    src/recovered/overlay_u9e_entry8_fullstate_tail_0e1f.c \
    src/recovered/overlay_u9e_entry8_system_call_0e0e.c \
    src/recovered/system_random_fullstate_11c0.c src/recovered/system_seed_fullstate_120f.c \
    -o "$out/pick.so"
python3 -B tests/game/map/pick_original.py "$out"
