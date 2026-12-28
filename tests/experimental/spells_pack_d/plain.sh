#!/usr/bin/env bash
set -euo pipefail
case ${1:-} in
  O2) flags=(-O2) ;;
  O2-NDEBUG) flags=(-O2 -DNDEBUG) ;;
  *) echo 'usage: plain.sh O2|O2-NDEBUG' >&2; exit 2 ;;
esac
cd "$(dirname -- "$0")/../../.."
mkdir -p resources
work=$(mktemp -d resources/spells-pack-d-plain.XXXXXXXX)
trap 'rm -rf -- "$work"' EXIT
src=src/experimental/spells_pack_d
cc -std=c11 -Wall -Wextra -Wpedantic -Werror "${flags[@]}" -I "$src" "$src"/*.c \
    tests/experimental/spells_pack_d/test_contract.c -o "$work/contract"
"$work/contract"
python3 -B tests/experimental/spells_pack_d/sample.py

python3 -B tests/experimental/spells_pack_d/controls/bridge_controls.py
