# verify_unicorn_vm.py: per-case execution caps (instruction cap and C step budget)

Tooling only. **Zero credit.** The named unlock, `OVL_0025_12FB`, is already strict on main
(`docs/re/strict_full_c_addresses.csv`; `credit_evidence_kind.csv` lists it as an `audit` row). So this change
moves no count. It only hardens the verifier.

## Problem

Neither side of the differential had a bound.
- The original (Unicorn) ran with no instruction limit.
- `_execute_and_compare_case` passed a step budget of `0` (unlimited) to `pr_vm_harness_exec`, although every lifted
  body already calls `pr_vm_tick(vm, 1u)` once per instruction (for example
  `src/recovered/batch16a/vm_ovl_0038_0233_cpu.c`).

A case whose code never returns therefore hung the run until an outer kill. The Batch 15b orphan sweep hit this on
`OVL_0025_12FB`.
- Its table walk (`+1327..+139E`) ends only at a zero entry, with a byte index.
- The auto-cover mutation `[BP+6] = CA98h` selected a window with no zero, so the original looped forever.
- The row was reported only as a 900 s TIMEOUT from the sweep's own `timeout`.

## Change

| Item | Behaviour |
| --- | --- |
| `DEFAULT_INSN_CAP = 20_000_000` | `ReusableUnicorn16`'s code hook counts original instructions per case. Past the cap it stops emulation. `_execute_and_compare_case` raises `ExecutionBudgetExhaustedError` (`TIMEOUT: original exceeded the instruction cap (N) ...`) before any C run or comparison. |
| `DEFAULT_C_STEP_BUDGET = 20_000_000` | Passed to `pr_vm_harness_exec` in place of `0`. `PR_VM_ERR_BUDGET` (status 2) raises `ExecutionBudgetExhaustedError` (`TIMEOUT: C model exceeded the step budget (N) after the original returned`). |
| `ExecutionBudgetExhaustedError(AssertionError)` | Deliberately **not** an `OriginalPreReturnStopError`, so the auto-cover pass cannot skip a capped candidate: the row FAILS. A capped case never PASSES, and its coverage is never committed. |
| Plumbing | `_verify_one_function(insn_cap=, c_step_budget=)`, `verify_manifest(insn_cap=, c_step_budget=)` on both the serial and the fork-worker paths, and `--insn-cap` / `--c-step-budget` on the CLI. `0` disables a cap, which restores the old behaviour. |

The defaults apply to every caller of `verify_manifest`, which includes all `batch*_vm_cpu_audit.py` checkers. A
case that finishes under 20 M original instructions behaves exactly as before.

## Evidence

- **Negative tests (zero media)**, `tools/overlay/test_verify_unicorn_vm_budget.py`:
  - a synthetic `jmp $` fails as TIMEOUT in a trial case;
  - the same code fails as TIMEOUT in an auto-cover case, instead of being skipped. No coverage is committed in either.
  - A lifted 104-instruction loop fails as TIMEOUT under `c_step_budget=50`, and under `insn_cap=50`.
  - With the default caps that loop PASSES with 5/5 starts. With both caps disabled (`0`), the summary is identical.
- **Real media, the named unlock's failure mode**:
  `verify_unicorn_vm.py --target-id OVL_0025_12FB --trials 16 --auto-cover 250`, on the Batch 15b sweep manifest.
  - Before: the case ran until the outer 900 s kill.
  - Now: `ExecutionBudgetExhaustedError: OVL_0025_12FB [autocover_37]: TIMEOUT: original exceeded the instruction cap
    (20000000) before the return sentinel; stopped at 1AF8:0B1E`, exit 1, after 8 min 42 s.
  - The row's passing evidence (directed cases, `--auto-cover 0`) is in PR #2267 and does not depend on this change.
- **Unchanged passing rows**: `batch15a_vm_cpu_audit.py --unicorn` on main's verifier and on this one prints the same
  five `ROW_EXECUTED ... PASS` lines and `UNICORN_VM_FIXTURES_AGREE: 5 functions, 49 cases`.
- **Existing tests**: `test_vm_factory_infra.py` (7 OK) and `test_verify_insn_vm.py` (12 OK).

## Limits

- 20 M instructions under the per-instruction Python hook takes minutes, so a capped case still costs time. It now ends
  as a stated TIMEOUT, not as an outer kill. `--insn-cap` can lower the cap.
- A row whose legitimate case needs more than 20 M original instructions would now FAIL where it used to pass. The
  batch15a re-run shows no such case there, but not every checker was re-run here.

## FOLLOW-UP (parked; not in this change)

1. **A20 alias.** `pr_vm` masks linear addresses to 1 MiB (`include/poolrad/vm.h:206`). Unicorn maps the 64 KiB above
   1 MiB as a seeded copy of low memory (`ReusableUnicorn16.run`) but does not alias writes back. A write above 1 MiB
   therefore diverges, and the comparison never sees it (Batch 15b `OVL_0077_0608`, `docs/re/BATCH15B_VM_CPU.md`).
2. **CS:IP sentinel.** A case "returns" when Unicorn reaches the sentinel's *linear* address. A wild jump that slides
   through zeroed memory into `0F0F0` is accepted as a return (Batch 15b `OVL_03BD_0174` before its fix). Comparing
   `CS:IP` against `SENTINEL_RET_CS:SENTINEL_RET_IP` would refuse it.

Both are parked by VP ruling because they unlock no credit.
