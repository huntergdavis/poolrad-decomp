# Door and map call names in nine DOS16 handlers

This is a naming change, not a new recovery or a credit decision. The
[call catalogue](../readable/names.csv) supplies six `proven` routine names
and one fixed byte name. Each alias still calls its original wrapper with
the same return IP. Handler symbols, declarations, addresses, case files and
public headers are unchanged. Credit delta: zero.

## From original calls to C uses

The table lists **instruction offsets** in each caller, in hex, not offsets
of the callee or of the following instruction. The 31 direct calls were
matched by form and target against the registered call sets, then by return
IP against the handlers. A near call returns at the listed offset + 3; a far
call returns at + 5. One C expression can represent several sites. For
example, `draw_layer2_sweep` receives `06E7` and `0808` as its two grid-check
return IPs, and `roll_and_check` forwards its caller's return IP.

| Caller | Translation unit | Calls by name and original offset |
| --- | --- | --- |
| `OVL_001C_2CCF` | `src/recovered/overlay_u1c_handler_2ccf_dos16.c` | wall: 2DC7 |
| `OVL_0025_0482` | `src/recovered/overlay_u25_handler_0482_dos16.c` | wall: 04C9 |
| `OVL_0033_012B` | `src/recovered/overlay_u33_handler_012b_dos16.c` | state: 0155; wall: 0170 |
| `OVL_0068_0294` | `src/recovered/overlay_u68_handler_0294_dos16.c` | state: 02D4; dice: 0300 0319 033D 035A 0373 038C 03C2 03E0 03FD 0425 0442 045B; set: 0491 04CF |
| `OVL_0068_04DF` | `src/recovered/overlay_u68_handler_04df_dos16.c` | dice: 0513; set: 055D 059B |
| `OVL_0068_073B` | `src/recovered/overlay_u68_handler_073b_dos16.c` | wall: 07A1 |
| `OVL_0068_0989` | `src/recovered/overlay_u68_handler_0989_dos16.c` | wall: 0ADE 0B25 0B6A |
| `OVL_0068_0D6D` | `src/recovered/overlay_u68_handler_0d6d_dos16.c` | state: 0D9E; bash: 0ECA 1009 |
| `OVL_03BD_05FD` | `src/recovered/overlay_u3bd_handler_05fd_dos16.c` | grid: 06E4 0805 |

The audit scanned the 679 case files registered by
`tests/recovered/check_dos16_handlers.py` for direct callers. The table covers
all registered callers of the five selected non-dice forms, **not** every
way of reaching the underlying functions.

- **wall** (7) is far `03D5:002A` → `map_wall_nibble` (`OVL_03BD_047B`);
  **state** (3) is far `03D5:002F` → `map_effective_door_state`
  (`OVL_03BD_0350`). They are not interchangeable: the [nibble lookup](U3BD_NIBBLE_ENTRY2.md)
  can return frame residue, while the [effective state](U3BD_FIELD_ENTRY3.md)
  can retain its default of one. The far binding does not rename near `047B`.
- **bash** (2) and **set** (4) are near calls within unit `0068` to
  `0294` (`bash_door`) and `0109` (`set_door_state_to_one`). A pair of
  [update requests](U68_MAP_UPDATE_0109.md) need not cause two writes:
  coordinates and selector gate the update. **grid** (2) is near `031F`
  within `03BD` ([`is_in_map_grid`](U3BD_IN_GRID_031F.md)). These aliases
  stay in their callers; near `0294` in unit `007F` is unrelated.
- **dice** (13) reuses `call_roll_dice` for far `00B0:0048` in the two
  unit-`0068` callers only. The other 50 registered callers are out of scope.

## Four direct byte operands, not a success flag

`PR_IS_BASH_MENU_OPTION_ENABLED` names the catalogue's `DS:6DDE` byte.
`OVL_0068_0D6D` reads it at `0DB9` and `0EF8` through `init_menu_prefix`:
nonzero includes the option. `OVL_0068_0294` clears it at `0328` and `03A5`.
One member can cause a clear before another succeeds. The result returned
in AL is distinct. The three-byte fills whose addresses are loaded at
`OVL_0036_002D:0342` and `OVL_0068_073B:07A9` are not single-byte accesses.
Neither fill nor the separate `DS:6DDF` byte is renamed.

The result local, selected-member strength and suffix accesses, signed X/Y
steps and other indexed or pointer-relative operands remain outside this
change. No name transfers merely because a displacement matches.

Only three citation fields in the `bash_door` and menu-byte catalogue rows
changed. All 282 populated evidence locations resolved. Regenerating
[the UNKNOWN index](unknown_names.csv) moved only the two `OVL_0033_012B`
locators (`03D5:002F` 55 → 56 and `03D5:002A` 64 → 65), preserving the
observations and all 16 Batch 6 additions. Reapplying the rename wrote
nothing. No UNKNOWN or A-LIMITED gap is closed.

## Reproduce the bounded object check

The base is `c5eaed8f39c419b922c02dba8f900559cb583cdf`; the code change is
`b4ca502af690dc44c4674ff3dae99e6373df25ea`. On GCC 15.2.0,
`x86_64-linux-gnu`, all nine pairs were **SAME** at C11 `-O2` (deciding)
and `-O0` (diagnostic). The check used separate source and include roots.
GCC dependency output confirmed no cross-tree or checkout includes.
Only the candidate has `src/recovered/door_map_names.h`, containing the two
map far aliases and the byte constant. Every row above except
`OVL_0068_04DF` and `OVL_03BD_05FD` includes it.

Run from the repository root with both commits available, GCC on PATH and
no external include overrides. This extracts just the nine changed C files,
their project headers, and each revision's comparator and assertion shim.
The extra CLI check uses the **base** tool for both inputs: each source
directory comes first, but the fallback include paths are shared. Those
fallback headers were unchanged; the CLI's nine `SAME` results alone are
not a test of two independent include environments.

```sh
python3 -B - <<'PY'
import json, runpy, subprocess, sys, tempfile
from pathlib import Path

def git(*args):
    return subprocess.check_output(["git", *args])

new = "b4ca502af690dc44c4674ff3dae99e6373df25ea"
old = new + "^"
sources = git("diff", "--name-only", old, new, "--", "src/recovered/*.c").decode().splitlines()
assert len(sources) == 9
tool = "tools/readable/same_code.py"
shared = [tool, "tools/readable/shim/assert.h", "src/recovered/dos16.h",
          "include/poolrad/recovered/dos16_handlers.h",
          "include/poolrad/readable/dos_helpers.h", "include/poolrad/recovered/names.h"]
private = "src/recovered/door_map_names.h"
with tempfile.TemporaryDirectory() as tmp:
    a, b = Path(tmp) / "base", Path(tmp) / "candidate"
    tools = {}
    for root, rev in [(a, old), (b, new)]:
        for path in sources + shared + ([private] if root == b else []):
            (root / path).parent.mkdir(parents=True, exist_ok=True)
            (root / path).write_bytes(git("show", rev + ":" + path))
        tools[root] = runpy.run_path(str(root / tool))
    assert all((a / p).read_bytes() == (b / p).read_bytes() for p in shared)
    for path in sources:
        for opt in ("-O2", "-O0"):
            models = []
            for root, sc in tools.items():
                work = root / opt / Path(path).stem
                obj, _ = sc["compile_one"]("gcc", str(root / path), str(work),
                                           opt, sc["DEFAULT_INCLUDES"])
                models.append(sc["normalise"](obj))
            assert models[0] == models[1], (path, opt)
        report = subprocess.check_output([sys.executable, "-B", str(a / tool),
            str(a / path), str(b / path), "--cc", "gcc", "--json", "--no-o0"])
        assert json.loads(report)["result"] == "SAME"
        print(path, "SAME (-O2, -O0, CLI)")
PY
```

On the candidate, also run `python3 tools/readable/names_tool.py --check`,
`python3 tools/readable/unknown_names.py --check` and
`python3 tools/readable/readable_count.py --check`.

**Controls and limits.** A synthetic rename of a file-local counter returned
`SAME` (CLI exit 0). In a disposable candidate copy, changing just the private
constant from `0x6DDE` to `0x6DDF` with identical `OVL_0068_0294` C produced
`DIFFERENT` at `.text+0x1F8D` in the isolated comparison and CLI (exit 1).
These controls exercise a local rename and a real header dependency, not
every possible mutation. The comparator checks normalized little-endian
ELF64 allocated sections, RELA relocations and non-local/undefined symbols;
it ignores local symbol names and debug metadata. This is not raw object
identity, general linker or ABI equivalence, a DOS replay or runtime parity.
