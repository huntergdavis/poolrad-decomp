# Door and map source locations

The names come from the proven routine rows of the [catalogue](../readable/names.csv).
These are the same 16 translation units as at `7a496cb2b938b8022c2b7a8ea26f331605832714`,
not a second set of implementations. Only project includes changed inside them.
The [readable ledger](readable_c.csv) still maps each stable ID to its existing
symbol. Old names below are relative to `src/recovered/`; links are current.
The [earlier call-site comparison](DOOR_MAP_CALL_NAMES.md) uses its own pinned trees.

| ID and evidence | Previous file | Current file | Existing symbol |
|---|---|---|---|
| [`OVL_0025_19DB`](U25_MOVE_ENTRY19.md) | `overlay_u25_move.c` | [`step_party_and_refresh_geo_cache.c`](../../src/game/map/step_party_and_refresh_geo_cache.c) | `pr_u25_entry19` |
| [`OVL_0068_0000`](U68_FIELD_CLEAR_0000.md) | `overlay_u68_field_clear_0000.c` | [`clear_door_direction_field.c`](../../src/game/map/clear_door_direction_field.c) | `pr_u68_0000` |
| [`OVL_0068_0109`](U68_MAP_UPDATE_0109.md) | `overlay_u68_map_update.c` | [`set_door_state_to_one.c`](../../src/game/map/set_door_state_to_one.c) | `pr_u68_map_update` |
| [`OVL_0068_0294`](U_MIXED_7B7_IDENTITIES.md) | `overlay_u68_handler_0294_dos16.c` | [`bash_door.c`](../../src/game/map/bash_door.c) | `pr_ovl_0068_0294` |
| [`OVL_0068_04DF`](U68_MOVEMENT_FLAG_04DF_CPU.md) | `overlay_u68_handler_04df_dos16.c` | [`try_door_p_action.c`](../../src/game/map/try_door_p_action.c) | `pr_ovl_0068_04df` |
| [`OVL_0068_0648`](U68_RECORD_CLEAR_0648.md) | `overlay_u68_record_clear.c` | [`consume_knock_slot_for_door_k_action.c`](../../src/game/map/consume_knock_slot_for_door_k_action.c) | `pr_u68_record_clear` |
| [`OVL_0068_068D`](U68_UP_PREFLIGHT_068D.md) | `overlay_u68_up_preflight.c` | [`preflight_up_grid_boundary.c`](../../src/game/map/preflight_up_grid_boundary.c) | `pr_u68_up_preflight` |
| [`OVL_0068_073B`](U_MIXED_HELIUM_1_IDENTITIES.md) | `overlay_u68_handler_073b_dos16.c` | [`commit_wrapped_party_step.c`](../../src/game/map/commit_wrapped_party_step.c) | `pr_ovl_0068_073b` |
| [`OVL_0068_0818`](U_MIXED_HELIUM_3_IDENTITIES.md) | `overlay_u68_handler_0818_dos16.c` | [`try_tile_map_step.c`](../../src/game/map/try_tile_map_step.c) | `pr_ovl_0068_0818` |
| [`OVL_0068_0989`](U_MIXED_7B5_IDENTITIES.md) | `overlay_u68_handler_0989_dos16.c` | [`dispatch_exploration_map_keys.c`](../../src/game/map/dispatch_exploration_map_keys.c) | `pr_ovl_0068_0989` |
| [`OVL_0068_0D6D`](U_MIXED_7B7_IDENTITIES.md) | `overlay_u68_handler_0d6d_dos16.c` | [`dispatch_map_move_and_obstacle.c`](../../src/game/map/dispatch_map_move_and_obstacle.c) | `pr_ovl_0068_0d6d` |
| [`OVL_03BD_031F`](U3BD_IN_GRID_031F.md) | `overlay_u3bd_handler_031f_dos16.c` | [`is_in_map_grid.c`](../../src/game/map/is_in_map_grid.c) | `pr_ovl_03bd_031f` |
| [`OVL_03BD_0350`](U3BD_FIELD_ENTRY3.md) | `overlay_u3bd_field.c` | [`map_effective_door_state.c`](../../src/game/map/map_effective_door_state.c) | `pr_u3bd_entry3` |
| [`OVL_03BD_047B`](U3BD_NIBBLE_ENTRY2.md) | `overlay_u3bd_nibble.c` | [`map_wall_nibble.c`](../../src/game/map/map_wall_nibble.c) | `pr_u3bd_entry2` |
| [`OVL_03BD_057A`](U3BD_CELL_ENTRY4.md) | `overlay_u3bd_cell.c` | [`lookup_geo_quarter2_cell_byte.c`](../../src/game/map/lookup_geo_quarter2_cell_byte.c) | `pr_u3bd_entry4` |
| [`OVL_03BD_10C7`](U_MIXED_HELIUM_1_IDENTITIES.md) | `overlay_u3bd_handler_10c7_dos16.c` | [`load_3d_map_geometry.c`](../../src/game/map/load_3d_map_geometry.c) | `pr_ovl_03bd_10c7` |

Use this table for earlier basenames in model and declaration comments,
including the superseded portable tile-step model. The original proof and
[backlog reconciliation](FUNCTION_BACKLOG_RECONCILIATION.md) snapshots keep
their own source names and hashes; they are not current build manifests.

The [public map header](../../include/poolrad/game/map.h) groups existing
declarations used across areas. The [private header](../../src/game/map/internal.h)
brings the existing shared DOS16 and naming headers into the eight handlers.
No declarations were retired. Near-call bindings remain local; callers outside
this area still use the shared far bindings. Encounter handling at `0025:0482`
and script cache/render work at `03B4:016D` stay outside. No caller, calling
convention, test oracle, credit or coverage exception moves between IDs.

## Check the locations

`python3 tools/readable/readable_count.py --check` checks the strict ID set,
then looks for each credited symbol's definition in the original and area
source trees. This is a source check for this project's C bodies and DOS16
handler declarations, not a C preprocessor. Filenames, prototypes, comments,
and separately named implementations are not definitions. The checker and
the [negative tests](../../tools/readable/test_readable_count.py) distinguish
missing, misplaced and repeated definitions, including duplicates in a file.
The CMake build has an explicit source list. Whole-model builds use the
original top-level models plus registered area sources, not unregistered
experiments or the nested VM evidence. The [source roots](../../tools/overlay/model_sources.py)
also apply to checker selection and evidence validation.

The eight [DOS16 manifests](../../tests/recovered/dos16_cases/) change only
their source paths: 624 stored cases within the 709-handler, 26,464-case
registry. Run `python3 tests/recovered/check_dos16_handlers.py all` with the
original inputs available. For the other eight use the existing CTest targets
matching `poolrad_overlay_(u25_move|u68_(field_clear_0000|map_update|record_clear|up_preflight)|u3bd_(field|nibble|cell))_tests`.
An alternate CPU model is not the test of a portable body. The
[UNKNOWN index](unknown_names.csv) still records the unresolved member
`FIELD_78` under `0068:04DF`; relocating it does not identify the field.

## Reproduce the object comparison

Run in the clean relocation checkout with GCC and the base commit available.
The original and new include trees must be independent. The comparison checks
normalized allocated sections, relocations and external symbols at `-O2`;
`-O0` is diagnostic. It is not a runtime, general ABI or gameplay proof.

```sh
set -eu
before=$(mktemp -d)
trap 'rm -rf "$before"' EXIT
git archive 7a496cb2b938b8022c2b7a8ea26f331605832714 \
    include src/recovered docs/re/readable_c.csv | tar -x -C "$before"
python3 -B - "$before" "$PWD" <<'PY'
import csv, hashlib, re, sys, tempfile
from pathlib import Path

old, new = (Path(arg).resolve() for arg in sys.argv[1:])
assert old != new and __debug__
sys.path.insert(0, str(new / "tools/readable"))
import same_code as sc


def ledger(root):
    with (root / "docs/re/readable_c.csv").open(newline="") as src:
        rows = list(csv.DictReader(src))
    assert len(rows) == 771 == len({row["id"] for row in rows})
    return {row.pop("id"): row for row in rows}


def body(path):
    return re.sub(rb'(?m)^#include "[^"]+"\n', b"", path.read_bytes())


def compile_at(root, path, destination, opt):
    includes = [root / "include", root / "src/recovered", new / "tools/readable/shim"]
    return sc.compile_one("gcc", str(root / path), str(destination), opt, list(map(str, includes)))[0]


before, after = ledger(old), ledger(new)
assert before.keys() == after.keys()
moved = 0
for rid in before:
    a, b = before[rid], after[rid]
    left, right = a.pop("credited_file"), b.pop("credited_file")
    assert a == b, rid
    if left == right:
        continue
    moved += 1
    assert not (new / left).exists()
    assert body(old / left) == body(new / right)
    results = []
    for opt in ("-O2", "-O0"):
        with tempfile.TemporaryDirectory() as work:
            obj_a = compile_at(old, left, Path(work) / "old", opt)
            obj_b = compile_at(new, right, Path(work) / "new", opt)
            model_a, model_b = sc.normalise(obj_a), sc.normalise(obj_b)
            delta = sc.first_difference(model_a, model_b, obj_a, obj_b)
            assert delta is None, (rid, opt, delta)
            assert a["credited_symbol"] in {s.name for s in model_b["exports"]}
            digest = hashlib.sha256(model_b["sections"][".text"][1]).hexdigest()
            results.append(f"{opt} SAME {digest}")
    print(rid, left, right, *results, flush=True)
assert moved == 16
print("16/16 SAME -O2 and -O0, no symbol or basis changes")
PY
```
