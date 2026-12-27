#!/bin/sh
set -eu
out=${1:?scratch directory}
cc_test() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered "$@"
}
# Run after step.sh --original, up.sh --original and pick.sh in the same directory.
suite() {
    unit=$1 symbol=$2 name=$3
    src=tests/recovered/test_overlay_"$unit".c
    lib="$out/$name.so"
    cc_test "$src" src/recovered/overlay_"$unit".c "$lib" -o "$out/$name-ref"
    "$out/$name-ref"
    cc_test -D"$symbol=typed_${name}_cpu" "$src" "$lib" -o "$out/$name-typed"
    "$out/$name-typed"
}
suite u25_move_19db_cpu pr_u25_move_19db_cpu step
suite u68_up_preflight_068d_cpu pr_u68_up_preflight_068d_cpu up
suite u68_movement_flag_04df_cpu pr_u68_movement_flag_04df_cpu pick
