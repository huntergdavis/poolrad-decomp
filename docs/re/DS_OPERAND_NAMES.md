# Naming DS operands in the registered DOS16 handlers

This change names **589 C uses of 50 distinct offsets** in 208 readable
handlers. The [catalogue](../readable/names.csv) supplies the names, types,
instruction witnesses and qualifications. Only previously reviewed `proven`
keys were eligible. The [private header](../../src/recovered/ds_names.h)
adds the existing `PR_` prefix. These are addresses or indexed displacements,
not the contents of memory. No public symbol, call target, register operation,
case, credit, or accounting rule changes.

## Which occurrences count?

An operand must belong to the right routine **and** use the right segment,
width and addressing form. The script matched direct `rd8`, `wr8`, `rd16` and
`wr16` arguments, tracing local enum references to their declarations. For
indexed forms it checked the index expression, including the four
`ds_table_index` results in `OVL_005E_3389`. It preserved unsigned addition
where an indexed literal had a `u` suffix. It did not substitute in strings,
comments, return IPs or unrelated address calculations. The new identifiers
and guard did not collide with existing C or header tokens.

The 50 keys have 741 explicit memory operands across 249 routines in the
original instruction inventory. Reader and writer sets, including both roles
of a read-modify-write, were checked against the per-site records and the
reviewed meanings. Of these, 104 operands in 33 other readable routines and
nine in five machine rows are outside the registered readable scope. The
[case registry](../../tests/recovered/check_dos16_handlers.py) has 690
entries. For the 211 registered routines with selected keys, decoding the
hash-checked, unrelocated bodies gave 628 matches by routine, instruction,
operand number, access, width and fixed or DI-indexed DS form. Another 15
memory operands in those bodies had a matching displacement but a different
form. Three mixed-base routines below were left untouched, leaving **619
original operands in 357 routine/key groups** in the changed handlers. No
dynamic-coverage or one-to-one C/instruction claim follows from those counts.

The **589** count is of C identifier uses, not declarations, comments or
original instructions. Count tokens matching the header's 50 enumerators
in the changed C files, excluding comments and strings. Of these, 303 replace literals and
286 replace local aliases. The 177 removed local enum entries are not counted
again. There are 563 direct accessor arguments and 26
bindings through helpers or tables. For example:

* `OVL_0068_073B` passes each fixed coordinate to `add_step` and
  `wrap_coordinate`; the step table remains a separate argument. Raw facing
  can differ from a cardinal direction index: `OVL_0025_0C77:0D9D` begins
  stores of 0, 2, 4 and 6, while `OVL_0025_0E0C` reads raw and halved values.
  `6AB0` caches the facing lookup; `6AB1` caches the X/Y cell lookup.
* `OVL_001C_0B52` reads equality and inequality through two predicate
  entries; `OVL_001C_2CCF` tests and clears the picture request via element
  zero of `flag_slots`. A request is not proof of a displayed picture:
  `OVL_0025_054E:0636` sets it before testing the sentinel. Likewise,
  `OVL_0068_0989:0D22` **skips** a repeated clear when `84E4` is set.
* In `OVL_005E_0712`, `0772` reads the old X and `0829` writes stepped X;
  `OVL_005E_08B2` applies deltas through `dst_base`. These are four-byte
  slots, not the seven-byte markers. `OVL_005E_2DFA:3013` reads the marker
  segment; the subsequent store at `301A` goes to the stack. The spell
  selection at `6DB5/6DB7` is distinct from its copy at `6C95/6C97`.
* `OVL_0086_0729` reads the spell row at stride 16. It multiplies the
  `31FD` coefficient by the level factor or six, adds `31FC`, then uses
  `3200` in the zero case. Neither these columns nor the item columns
  establish table lengths. `OVL_0038_25BC:25EB` masks the item byte with
  `81h` before halving pending damage; the byte is not a damage multiplier.
* `OVL_009E_0D63` tests a saving throw with natural-roll handling and a
  category-dependent comparison. The **other** roll at `6822` is not
  combat-only: `OVL_001C_2775:2998` uses a check for script damage.
  In `OVL_005E_0191`, the unsigned comparison with zero branches past the
  store at `01D9`; that inventory site does not generate an extra C use.

## Counts and original witnesses

The last column is the catalogue's instruction witness, which may be outside
the edited handlers. The middle columns count distinct changed handlers and
C tokens respectively. All offsets are hexadecimal.

| DS form | Catalogue name | Handlers | C uses | Witness |
| --- | --- | ---: | ---: | --- |
| `4435` | `LOADED_MONSTER_COUNT` | 2 | 7 | `OVL_001C_0450:059B` |
| `4846` | `READIED_ITEM_WEIGHT` | 1 | 5 | `RES_00BA_0BB8:0C6F` |
| `49F3` | `GAME_MODE` | 44 | 76 | `OVL_001C_32F8:3317` |
| `4A00` | `IS_GLYPH_DELAY_ENABLED` | 5 | 7 | `OVL_001C_0A09:0A1D` |
| `5376` | `RESOURCE_FILE_NUMBER` | 22 | 24 | `OVL_006F_1602:1BCA` |
| `6804` | `POOLED_COINS_PLATINUM_LOW` | 2 | 4 | `OVL_0077_1CEE:1E83` |
| `6806` | `POOLED_COINS_PLATINUM_HIGH` | 2 | 4 | `OVL_0077_1CEE:1E87` |
| `6816` | `SAVING_THROW_ROLL` | 4 | 9 | `OVL_009E_0D63:0D73` |
| `6817` | `PENDING_EFFECT_ID` | 3 | 5 | `OVL_009E_1656:1672` |
| `6818` | `PENDING_DAMAGE` | 14 | 37 | `OVL_009E_1344:134E` |
| `6819` | `DAMAGE_EFFECT_FLAGS` | 17 | 24 | `OVL_0038_27D9:27DC` |
| `681B` | `CURRENT_SPELL_ID` | 47 | 63 | `OVL_0086_0C20:0EAF` |
| `681C` | `DAMAGE_DICE_COUNT` | 3 | 5 | `OVL_009E_0E2E:0E37` |
| `681E` | `IS_TARGET_VETOED` | 2 | 4 | `OVL_005E_1085:10C3` |
| `6821` | `IS_CHARACTER_VIEW_REDRAW_PENDING` | 4 | 6 | `OVL_0077_0EF8:1242` |
| `6822` | `MODIFIED_CHECK_ROLL` | 9 | 24 | `OVL_009E_0C4F:0C63` |
| `6825` | `MORALE_SCORE` | 2 | 10 | `OVL_0031_10D7:1154` |
| `682A` | `SAVING_THROW_CATEGORY` | 3 | 3 | `OVL_009E_0D63:0DAD` |
| `6AAD` | `PARTY_MAP_X` | 19 | 36 | `OVL_001C_32F8:3473` |
| `6AAE` | `PARTY_MAP_Y` | 20 | 37 | `OVL_0025_0E0C:0F0D` |
| `6AAF` | `PARTY_FACING` | 20 | 46 | `OVL_0025_0C77:0D9D` |
| `6AB0` | `FACING_MAP_NIBBLE` | 4 | 4 | `OVL_0068_0989:0AE3` |
| `6AB1` | `PARTY_MAP_CELL_BYTE` | 5 | 6 | `OVL_001C_2CCF:2D0B` |
| `6DB5` | `SPELL_TARGET_OFF` | 4 | 7 | `OVL_0086_0A91:0A97` |
| `6DB7` | `SPELL_TARGET_SEG` | 4 | 7 | `OVL_0086_0A91:0A9A` |
| `6DDF` | `IS_LOCK_PICKING_AVAILABLE` | 2 | 4 | `OVL_0068_0D6D:0DD3` |
| `6F78` | `IS_COMPARISON_EQUAL` | 3 | 3 | `OVL_001C_0AED:0B42` |
| `6F79` | `IS_COMPARISON_UNEQUAL` | 3 | 4 | `OVL_001C_0AED:0B49` |
| `6F83` | `MONSTER_PICTURE_SLOT` | 4 | 9 | `OVL_001C_0450:052E` |
| `84D2` | `HAS_CHARACTER_REFRESH_ZERO_STORE` | 3 | 4 | `OVL_0025_0A74:0B99` |
| `84D3` | `HAS_PARTY_REFRESH_ZERO_STORE` | 3 | 4 | `OVL_0025_0A74:0A91` |
| `84DE` | `IS_SCRIPT_BOX_CLEARED` | 4 | 4 | `OVL_001C_2B14:2B2C` |
| `84E0` | `HAS_SCRIPT_PICTURE_REQUEST` | 12 | 14 | `OVL_0025_054E:0636` |
| `84E2` | `IS_EXIT_BOX_REDRAW_PENDING` | 3 | 4 | `OVL_001C_0001:0007` |
| `84E4` | `IS_MESSAGE_AREA_CLEARED` | 4 | 5 | `OVL_0068_0989:0D22` |
| `84E7` | `HAS_MONSTER_LOAD_SINCE_RESET` | 3 | 3 | `OVL_001C_0450:0801` |
| `2747 + DI` | `COMBAT_TILE_CODE` | 3 | 3 | `OVL_03C6_052B:0675` |
| `31FC + DI` | `SPELL_BASE_RANGE_TILES` | 2 | 3 | `OVL_0086_0729:0763` |
| `31FD + DI` | `SPELL_RANGE_PER_LEVEL_TILES` | 1 | 2 | `OVL_0086_0729:074E` |
| `3200 + DI` | `SPELL_TARGET_MODE` | 2 | 2 | `OVL_005E_20C3:2105` |
| `3C7C + DI` | `CLASS_LEVEL_ATTACK_RATINGS` | 2 | 3 | `OVL_009B_0000:003B` |
| `3D3B + DI` | `THIEF_SKILL_RACE_MODIFIERS` | 1 | 2 | `OVL_009B_0329:0358` |
| `5583 + DI` | `ITEM_HANDS_REQUIRED` | 3 | 3 | `OVL_0077_14D0:155E` |
| `5589 + DI` | `ITEM_EFFECT_HALVING_FLAGS` | 2 | 2 | `OVL_0038_25BC:25EB` |
| `5590 + DI` | `ITEM_TYPE_FLAGS` | 2 | 7 | `OVL_0031_13CA:1524` |
| `5F27 + DI` | `COMBAT_SLOT_X` | 10 | 13 | `OVL_005E_0712:0772` |
| `5F28 + DI` | `COMBAT_SLOT_Y` | 10 | 13 | `OVL_005E_08B2:0953` |
| `66D6 + DI` | `MARKER_CHARACTER_OFF` | 4 | 6 | `OVL_005E_1BF8:1D64` |
| `66D8 + DI` | `MARKER_CHARACTER_SEG` | 4 | 6 | `OVL_005E_2DFA:3013` |
| `6814 + DI` | `SIDE_ACTIVE_CHARACTER_COUNT` | 5 | 6 | `RES_00BA_23DB:2416` |

## Boundaries and index

* Do not transfer fixed names to indexed `6AAE`, `6AB0`, or `6822`, or the
  indexed count name to fixed `6814`. In particular, the indexed word
  stores in `OVL_0036_002D` are not party position updates. The same
  distinction leaves the indexed word stores in `OVL_001C_0C74` and the
  fixed byte reads in `OVL_002F_0880` outside the patch.
* `OVL_0020_0000` passes a combined low/high base to `mul_and_add`.
  `OVL_03C2_0909` derives X, Y **and shape** from a shared record base.
  The newly registered `OVL_005E_1BF8` uses one `RECORD_POINTER` base for
  both halves of a marker pointer and a whole-pointer LES. It reads words
  at `1D4E/1D52` and `1DE5/1DE9`, but `1D64` loads **both** words.
  All five operands stay out: a single offset-half label would misdescribe
  the combined load. None of these three files changed. Elsewhere,
  `OVL_0077_1CEE:1E83/1E87` adds to `6804` and carries into `6806`.
* Six-byte flag fills, the five-byte map block, save/load block arguments,
  and the three-byte door fills retain their original expressions. The two
  `DS_6F78` fill aliases and `OVL_006F_1602`'s `DS_5376` block alias remain
  local. Neither the address of the spell target pair in `OVL_0086_0A91`
  nor the marker address arithmetic in `OVL_03C6_10A7` is a direct access.
  `6DDF` gates a lock-picking option, not success or the adjacent bash flag:
  `OVL_0068_04DF:0545` clears it even on failure.
* No promotion of unknown record sources, unrelated fields, function
  purposes, or guesses. The script kept the observations for 76 resolved
  DS markers as ordinary comments. Rebuilding the [index](unknown_names.csv)
  left 455 rows with their meaning and order intact; only the line numbers
  changed for 154 of them. The base has 531 entries. The 40 observations
  added across the 11 Batch 7 files survive alongside all 415 retained by
  the earlier version of this rename. The 67 edits in 52 catalogue rows
  are quote updates only. When a declaration disappeared, its anchor was moved to
  a use in the same file. Four rows outside this batch cite code that uses
  the named combat coordinates. All 282 populated source/quote pairs
  resolve. A second application made no source edits.

## Bounded object comparison

Base: `947c197dc07a27c96f13b4e1d70834839be819f7`. Original inputs checked
locally (SHA-256): `GAME.OVR`
`872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`,
`START.EXE`
`d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`.
The C comparison needs no game files. In separate, disposable source
checks, the selector rejected wrong segments and widths, an unexpected
index register, fixed versus indexed substitutions, a block-fill argument
and a write changed to a read.

GCC 15.2.0 on x86_64-linux-gnu produced **208/208 SAME** at C11
`-O2` (deciding) and **208/208 SAME** at `-O0` (diagnostic). Dependency
output for each compilation verified independent project roots and the
private header on the candidate side only. These 208 changed files are all
its consumers. All comparisons were rerun with the Batch 7
`dos16_handlers.h` on **both** sides (SHA-256
`206f8d32a18145826119dcac1663c45366985180e3a96a731c85ca77d42343cc`).
The CLI also gave SAME (exit 0) for a synthetic local rename
and for the two real pairs used in the controls.

With the C held identical, changing **only** the new header in disposable
copies produced DIFFERENT both in the isolated comparison and via the CLI
(exit 1): `6DDF` to `6DDE` in `OVL_0068_04DF` at `.text+0x476`, and
`5F27` to `5F28` in `OVL_005E_0712` at `.text+0xD26`. These controls
test a fixed byte and an indexed displacement, not every possible mutation.

To repeat from the isolated change (set `new` to its revision if needed),
use GCC on PATH without include overrides. The two trees must not share the
new private header. The following uses the unchanged
[comparator](../../tools/readable/same_code.py) and assertion shim, with
the same flags, independent include roots and all changed translation units:

```sh
python3 -B - <<'PY'
from pathlib import Path
import runpy, subprocess, tempfile

def git(*args):
    return subprocess.check_output(["git", *args])

old, new = "947c197dc07a27c96f13b4e1d70834839be819f7", "HEAD"
files = git("diff", "--name-only", old, new, "--", "src/recovered/*.c").decode().splitlines()
header = "src/recovered/ds_names.h"
tool = "tools/readable/same_code.py"
common = [tool, "tools/readable/shim/assert.h", "src/recovered/dos16.h",
          "src/recovered/door_map_names.h", "include/poolrad/recovered/dos16_handlers.h",
          "include/poolrad/readable/dos_helpers.h", "include/poolrad/recovered/names.h"]
assert len(files) == 208
assert set(files) == set(git("grep", "-l", "ds_names.h", new, "--", "*.c", "*.h")
                         .decode().replace(new + ":", "").splitlines())
with tempfile.TemporaryDirectory() as tmp:
    trees = {}
    for rev, side in [(old, "base"), (new, "candidate")]:
        root = Path(tmp) / side
        for path in files + common + ([header] if rev == new else []):
            dest = root / path
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(git("show", rev + ":" + path))
        trees[root] = runpy.run_path(str(root / tool))
    a, b = trees
    assert all((a / p).read_bytes() == (b / p).read_bytes() for p in common)
    for path in files:
        assert b'#include "ds_names.h"' in (b / path).read_bytes()
        for opt in ("-O2", "-O0"):
            models = []
            for root, sc in trees.items():
                work = root / opt / Path(path).stem
                obj, _ = sc["compile_one"]("gcc", str(root / path), str(work),
                                           opt, sc["DEFAULT_INCLUDES"])
                models.append(sc["normalise"](obj))
            assert models[0] == models[1], (path, opt)
        print(path, "SAME")
PY
```

This compares normalized ELF64 allocated contents and section attributes,
RELA relocations, exports and undefined symbols, not debug metadata or local
symbol names. It is not byte identity of entire object files, general linker
equivalence, a new DOS replay or a new gameplay claim. A name still depends
on the cross-routine evidence, not on the object comparison.
