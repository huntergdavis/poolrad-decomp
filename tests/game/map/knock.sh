#!/bin/sh
set -eu
out=${1:?scratch directory}
cc_test() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered "$@"
}
cc_test -Dmain=knock_suite -Dpr_u68_record_clear=check_knock -c tests/recovered/test_overlay_u68_record_clear.c -o "$out/knock.o"
build() {
    cc_test src/game/map/knock_slot.c src/game/map/consume_knock_slot_for_door_k_action.c \
        src/game/map/find_first_linked_record_with_matching_byte.c src/game/map/find_byte_index_in_twenty_one_record_slots.c "$@"
}
build tests/game/map/knock.c "$out/knock.o" -o "$out/knock"
"$out/knock"
if [ "${2:-}" = --original ]; then
    build -shared -fPIC tests/game/map/knock_cpu.c -o "$out/knock.so"
    python3 -B tests/game/map/knock_original.py "$out"
fi
