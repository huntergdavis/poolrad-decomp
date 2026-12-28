#!/usr/bin/env bash
set -euo pipefail
case ${1:-} in
    O2) flags=(-O2) ;;
    O2-NDEBUG) flags=(-O2 -DNDEBUG) ;;
    *) echo 'usage: plain.sh O2|O2-NDEBUG' >&2; exit 2 ;;
esac
cd "$(dirname -- "$0")/../../.."
mkdir -p resources
work=$(mktemp -d resources/pack-f-plain.XXXXXXXX)
trap 'rm -rf -- "$work"' EXIT
src=src/experimental/spells_pack_f
tests=tests/experimental/spells_pack_f
cc -std=c11 -Wall -Wextra -Wpedantic -Werror "${flags[@]}" -I "$src" "$src"/*.c \
   "$tests/test_contract.c" -o "$work/contract"
"$work/contract"
python3 -B "$tests/sample.py"
python3 -B "$tests/controls.py"
