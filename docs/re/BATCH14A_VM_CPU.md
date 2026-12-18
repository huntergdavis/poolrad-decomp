# Batch 14a (`pr_vm` Factory): `OVL_03C6_07D4`

Evidence-only lift and live Unicorn 2.1.4 + EGA differential verification via
`tools/overlay/lift_unit_vm.py` and `tools/overlay/batch14a_vm_cpu_audit.py`.
Zero credit or accounting changes.

## Scope and filtering

Every candidate was filtered before it was lifted: it is not in
`docs/re/credit_evidence_kind.csv` and it is not returned by
`check_checker_builds.discover(Path('.'))`. That left 350 canonical
`OVL_xxxx_yyyy` / `RES_xxxx_yyyy` rows across 37 units. Each unit was lifted as
its own batch with `--include-strict-deps` and replayed one row at a time with
`verify_unicorn_vm.py --allow-partial-coverage --trials 16`, under a 30 s
per-function timeout so a non-terminating function cannot stall the sweep.

278 rows were swept (an additional 72 rows belong to units `OVL_007D` and
`OVL_0086`, which were sampled earlier and did not produce a closing row).
44 rows execute to the return sentinel with zero C/Unicorn mismatches; the
other 234 stop for a reason outside this batch's reach (below). Of the 44,
only `OVL_03C6_07D4` reaches 100% reachable instruction starts; its
conditional branch coverage is 34/40, not complete.

## Target function (1)

| Original ID | Segment:Offset | Code bytes | Instructions | Directed cases | C source |
| --- | --- | ---: | ---: | ---: | --- |
| `OVL_03C6_07D4` | `0x03C6:0x07D4` | 450 | 167 | 4 | `src/recovered/batch14a/vm_ovl_03c6_07d4_cpu.c` |

Runtime dependencies lifted in the same batch, zero credit and no coverage
claim: `OVL_03CE_00F1`, `OVL_03C6_0068`, `RES_0464_08D4`.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch14a_manifest.json` -> `EMIT_CHECK OK (6 files)`.
- **Live differential:** `python3 -B tools/overlay/batch14a_vm_cpu_audit.py --unicorn` ->
  `ROW_EXECUTED OVL_03C6_07D4 PASS`, `UNICORN_VM_FIXTURES_AGREE: 1 functions, 20 cases`, zero mismatches.
- `OVL_03C6_07D4`: 167/167 reachable instruction starts and 34/40 conditional
  branch outcomes.

The six missing branch outcomes are all **taken** (the fall-through direction
was observed), in `src/recovered/batch14a/vm_ovl_03c6_07d4_cpu.c:240-393`:

- `0x0868`: taken missing.
- `0x0870`: taken missing.
- `0x0898`: taken missing.
- `0x08A6`: taken missing.
- `0x08BB`: taken missing.
- `0x08D8`: taken missing.

**Checker gap:** `tools/overlay/verify_unicorn_vm.py:1196-1220` records missing
branch outcomes in its row summary but does not fail on them, so the checker
can print `PASS` with 34/40 outcomes. Follow-up
[#2278](https://github.com/huntergdavis/poolrad-decomp/issues/2278) tracks this
gap. The function gets **NO strict credit** until that gap is fixed.

Only `docs/re/vm_borland_rtl_manifest.json` and `docs/re/vm_batch14a_manifest.json` are loaded together.

## Directed cases

`OVL_03C6_07D4` reads two bytes of the far record at `DS:6716` into `[BP-7]` /
`[BP-8]`, then clamps them against the byte arguments at `[BP+6]`, `[BP+8]`
and `[BP+0A]`:

- `arg_ff` (`[BP+6] = 0xFF`) is a directed case; the branch paths it
  drives are not described here.
- `dec_min` (`[BP+6] = 0x10`, `[BP+8] = 0`, `[BP+0A] = 0`) is a directed
  case; the `0x0870` branch it drives is not described further here.
- `inc_max` (`[BP+6] = 0`, `[BP+8] = 0x20`, `[BP+0A] = 0`, record byte
  `ES:0x102 = 0`) is a directed case; the loop paths it drives are not
  described here.
- `loop_ge` (`[BP+6] = 0`, `[BP+8] = 0`, `[BP+0A] = 0x20`, record bytes
  `ES:0x102 = 0x05`, `ES:0x103 = 0x00`) is a directed case; the loop paths
  it drives are not described here.

Without the directed cases the 16 random trials reach 141/167 starts and
18/40 branch outcomes; with them all starts and 34/40 outcomes are observed.

## Survey limits (rows that did not reach 100%)

Across the 278 swept rows: 82 hit an undeclared software interrupt (e.g.
`INT 0x21`), 68 call a callee outside the VM catalog, 49 decode an invalid
instruction in Unicorn, and 35 run past the per-function timeout. Rows that do
execute but stay below 100% (e.g. `OVL_005E_08B2` 27/331 starts,
`OVL_0077_0EF8` 31/566 starts) need directed cases that were not built. A
`--auto-cover 250` pass over the 42 rows that verified without it reached all
instruction starts for `OVL_03C6_07D4` but left the six branch outcomes above
unobserved, and reached full coverage for no other row; the exported mutation seeds for
`OVL_009E_0D63` were replayed and rejected (mutation cases reached an unmapped
callee), so no seed was committed. `OVL_009E_0C4F` stays at 40/41 starts
(`0x0C74`, the `0x6822 == 0x14` rewrite): the RTL `Random(n)` wrapper
(`RES_0AF8_11C0`) is a real near call that can overwrite the caller's
registers, so seeding `DS:6822`, the stack argument, or `AX` before entry did
not reach it.

## Contract and limits

Every reached segment is resident behind an `EA` stub in the same 1 MiB RAM
image. EGA state is initialized per case and compared on the same trace. No
case asserts a claim about code that was never executed: `EMIT_CHECK` compares
every lifted byte against the original image. For each executed case the
verifier compares final registers, masked flags, RAM and EGA state, plus ordered
device and call traces (`tools/overlay/verify_unicorn_vm.py:853-930`). It does
**not** compare C and Unicorn state after each instruction.
