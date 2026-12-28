#!/bin/sh
# Run from the root with an empty scratch directory as argument.
set -eu
out=${1:?scratch directory}
cc_test() {
    cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude -Isrc/game/map -Isrc/recovered "$@"
}
cc_test -Dmain=cell_suite -Dpr_u3bd_entry4=check_cell -c \
    tests/recovered/test_overlay_u3bd_cell.c -o "$out/cell.o"
cc_test tests/game/map/cell.c src/game/map/typed_geometry.c src/game/map/queries.c \
    src/game/map/lookup_geo_quarter2_cell_byte.c "$out/cell.o" -o "$out/cell"
"$out/cell"
