# Batch 15a (`pr_vm` Factory): INT-unlock probe and five fully covered rows

Evidence-only lift and live Unicorn 2.1.4 + EGA differential verification via
`tools/overlay/lift_unit_vm.py` and `tools/overlay/batch15a_vm_cpu_audit.py`.
Zero credit or accounting changes.

## Scope and filtering

Every candidate was filtered before it was lifted: it is not in
`docs/re/credit_evidence_kind.csv` and it is not returned by
`check_checker_builds.discover(Path('.'))`. That left 349 canonical
`OVL_xxxx_yyyy` / `RES_xxxx_yyyy` rows across 37 units, the same pool Batch 14
swept (Batch 14 saw 350 because one more row was unregistered then).

## The INT blocker, measured

Batch 14 reported undeclared software INT as the top blocker (82 rows). This
batch re-ran the sweep with an INT probe installed - a register-only service
function passed through `verify_manifest(int_service_fn=...)`, so every reached
INT is recorded even when the stub is permissive - under a 60 s per-function
timeout:

- 349 rows swept: 23 execute to the return sentinel, 9 stop for a mapped
  reason, 317 exceed the 60 s timeout.
- Only 4 of the swept rows reached a software INT at all:
  `OVL_0038_0B1B` (INT 21h AH=25h/35h/44h/4Ch/06h), `OVL_03B0_0D9A`
  (INT 16h AH=01h, INT 21h AH=2Ch), `OVL_0038_23A4` and `OVL_0038_23C2`
  (INT 00h/08h, which are CPU exceptions, not software INTs).
- So on this pool the dominant cost is execution time, not an undeclared INT:
  most rows are long functions that the differential sweep does not finish in
  a minute. Adding an INT service function does not unblock them, and a stub
  that pretends to answer DOS would hide the very behaviour the differential
  is supposed to compare, so none of the INT rows above is claimed here.

## Target functions (5)

Each selected row reaches 100% of its reachable instruction starts and 100% of
its conditional branch outcomes, live Unicorn 2.1.4 + EGA, zero C/Unicorn
mismatches, in the documented default run. The checker defaults to `--trials 1`,
so it supplies one random trial per selected target, and `--auto-cover 250` is
also a default. The measured run reports five `PASS` rows and 49 compared cases.

| Original ID | Segment:Offset | Code bytes | Instructions | Starts | Branch outcomes | C source |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| `OVL_0038_165D` | `0x0038:0x165D` | 20 | 10 | 10/10 | 0/0 | `src/recovered/batch15a/vm_ovl_0038_165d_cpu.c` |
| `OVL_0038_1671` | `0x0038:0x1671` | 20 | 10 | 10/10 | 0/0 | `src/recovered/batch15a/vm_ovl_0038_1671_cpu.c` |
| `OVL_0038_1685` | `0x0038:0x1685` | 20 | 10 | 10/10 | 0/0 | `src/recovered/batch15a/vm_ovl_0038_1685_cpu.c` |
| `OVL_0038_170B` | `0x0038:0x170B` | 20 | 10 | 10/10 | 0/0 | `src/recovered/batch15a/vm_ovl_0038_170b_cpu.c` |
| `OVL_009E_0D63` | `0x009E:0x0D63` | 128 | 53 | 53/53 | 6/6 | `src/recovered/batch15a/vm_ovl_009e_0d63_cpu.c` |

The four `OVL_0038` rows are the `INT 3Fh` dispatch trampolines of the resident
`0x1545` entry: push the word arguments, push `AX`, push `CS`, near-call into
the resident dispatcher, pop `BP`, `retf 0xA`. `OVL_009E_0D63` is a 128-byte
table walker whose starts split across a DS record and a DS table read.

### Dependency-body coverage gap

The registry contains 23 bodies: the five selected targets above and 18 runtime
dependency bodies. The checker's `CHECKER_ROWS` and
`target_ids=set(CHECKER_ROWS)` select only those five targets. Consequently,
the following 18 dependency bodies are **not verified by this checker**, even
though they are compiled into its shared object and may execute as callees:

| Dependency body | Registry line (`src/recovered/batch15a_vm_reg.c`) |
| --- | ---: |
| `OVL_0038_0058` | 7 |
| `OVL_0038_1545` | 8 |
| `OVL_009E_0160` | 13 |
| `OVL_009E_02FA` | 14 |
| `OVL_009E_0DE3` | 16 |
| `RES_00BA_0767` | 17 |
| `RES_00BA_0973` | 18 |
| `RES_00BA_1037` | 19 |
| `RES_00BA_17E3` | 20 |
| `RES_00BA_1816` | 21 |
| `RES_00BA_2199` | 22 |
| `RES_03F1_0137` | 23 |
| `RES_0709_00A0` | 24 |
| `RES_0709_00B7` | 25 |
| `RES_0709_01DF` | 26 |
| `RES_0709_0626` | 27 |
| `RES_0709_0DBE` | 28 |
| `RES_0A40_029C` | 29 |

Tracked follow-up [#2279](https://github.com/huntergdavis/poolrad-decomp/issues/2279)
owns this dependency-coverage gap. None of these functions gets credit until
that gap is closed. This remains a zero-credit batch, and no existing strict
credit depends on this checker.

## Default trial and auto-cover behavior

Without an explicit flag, the checker uses its `--auto-cover` default of 250
and passes that value to `verify_manifest` as `auto_cover_budget`. This
mutation budget supplements the single random trial for each selected target.
The full-coverage requirement and the reported `PASS` results apply only to the
five selected targets, not to the dependency bodies listed above.

`OVL_0086_232F` (9/9 starts) was also lifted in an earlier revision of this
batch, but it only completes when its far callee
`0x00B0:0x006B` is mapped, and that segment is not in the VM catalog, so it is
not claimed here.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch15a_manifest.json` -> `EMIT_CHECK OK (25 files)`.
- **Live differential:** `python3 -B tools/overlay/batch15a_vm_cpu_audit.py --unicorn` ->
  five `ROW_EXECUTED ... PASS` lines, `UNICORN_VM_FIXTURES_AGREE: 5 functions, 49 cases`, zero mismatches.
- Only `docs/re/vm_borland_rtl_manifest.json` and `docs/re/vm_batch15a_manifest.json` are loaded together.

## Contract and limits

Every reached segment is resident behind an `EA` stub in the same 1 MiB RAM
image. EGA state is initialized per case and compared on the same trace. No
case asserts a claim about code that was never executed: `EMIT_CHECK` compares
every lifted byte against the original image, and a row passes only when the
original and the C model agree on CPU, RAM, EGA and device events. No credit
is claimed for any row here.
