# Calls between recovered routines: inventory and first dispatcher trial

**Status:** trial, 2026-12-24. No strict credit. Nothing under `src/recovered`, `include/poolrad/recovered`, the
accounting, the counts or their tools was changed. All counts below come from
`tools/integration/calls_inventory.py` at `cb3fcc9e7` plus this branch. The script reads only tracked text and needs
no game media. The per-ID rows are in [calls_inventory.tsv](calls_inventory.tsv).

```
python3 tools/integration/calls_inventory.py --json --details --tsv docs/integration/calls_inventory.tsv
```

## Short answer

- **A trial call tree runs end to end through the dispatcher.** The tree is `OVL_0086_2217` → overlay stub `00B0:006B` →
  `OVL_009E_1081` → `RES_00BA_2199`. It runs on synthetic memory in all 8 combinations of the interfaces those routines
  have, and every combination ends with the same registers and the same 1 MiB.
- **One common interface connects 234 of the 545 (43%).** These are the routines with a DOS16 handler (157) or a pr_vm
  body (214); 137 have both. DOS16 and pr_vm share one register layout, so the bridge between them is about 40 lines.
- **Only 29 of the 545 have a complete recovered call tree today, and 18 of those are leaves.** The runtime is the
  biggest gap: 153 of the 234 call the Turbo Pascal runtime at `0AF8`. A runtime body in pr_vm form already exists for
  338 of the 345 library call sites, so registering those bodies would raise the 29 to 47.
  (The first draft said 23 and 36. Credited resident callees had been looked up under their image ID, which undercounted
  them; this is corrected.)
- **Done since the first draft:** the entry table for all 234, generated, plus the 50 runtime bodies registered as
  unverified infrastructure (section 2a). Also the ranked list of uncredited callees,
  [NEXT_CALLEES.md](NEXT_CALLEES.md).
- **Run, not counted (third step):** **46 of 46 complete trees run end to end** through the dispatcher on synthetic
  memory, and 33 of them call every routine of their tree in at least one scenario ([TREES.md](TREES.md)). The 47 of the
  step before was one too many: a runtime body that jumps out of the 50 bodies makes `OVL_006C_0000` incomplete.
  The call graph as data, with the largest group of routines that can already call each other (258 with the runtime, 158
  credited routines without it), is [graph.json](graph.json), written by `tools/integration/graph.py`.
- **Conversion help for the 77 that block trees** ([CONVERT.md](CONVERT.md)): ranked list, a recipe, one routine converted
  as the sample (`OVL_03BD_0155`, `src/integration/convert/`), and a tool that runs an old model and its DOS16 form on the same
  inputs (`tests/integration/compare/`, with planted errors as the control). Converting all 77 alone moves the complete
  trees from 47 to 52; they also wait on the 76 uncredited callees. `tools/integration/refresh.py` recomputes TREES.md and
  graph.json after a merge, with no model turn.
- **The other 311 cannot be connected by one adapter.** They use 334 private register structs and 296 call shapes. 198
  of them call other credited models directly in C, which a dispatcher cannot see or route.

## What existed before this trial

- **The hybrid executor runs credited C inside the game, in DOSBox-X.**
  - Sources: `docs/HYBRID_DISPATCH_0104.md`, and `docs/HYBRID_GLUE_BATCH*.md` up to 160 model entries and 171 dispatch
    rows in batch 15.
  - At each credited entry, our C runs in place of the original bytes. Its callees, though, are the original code in
    the emulator.
  - C calling C exists there only where one model calls another model in C. The stub census
    (`docs/HYBRID_STUB_PRECONDITION_CENSUS.md`) found that this goes wrong when the callee's overlay unit is not
    loaded.
- **pr_vm already has a registry-based dispatch for pr_vm bodies.**
  - It has `pr_vm_call_far` with a registry lookup, plus 404 stub trampolines and 50 runtime bodies in
    `src/vm/pr_borland_rtl.c`.
  - The batch audits load it but compare each callee at its entry only (for example `docs/re/BATCH16C_VM_INSN.md`).
  - It does not reach DOS16 or private-struct models, and it does not check returns.

This trial is the first run where recovered routines of different interfaces call each other through one dispatcher,
with no emulator.

## 1. Inventory

### Interfaces

These four kinds are found by script: from the headers, the pr_vm registration tables, the crediting checker
(`docs/re/credit_evidence_kind.csv`) and the C entry names.

| Interface | What it is | How it reports a call | Available for | Credited through it |
| --- | --- | --- | ---: | ---: |
| DOS16 (`dos16_handlers.h`, `src/recovered/dos16.h`) | 1 MiB flat RAM, the 14-word `pr_dos16_cpu`, a `pr_dos16_call` callback | `call(ctx, seg, off, ram, cpu)` after pushing CS:IP. `seg:off` is the original's call target (a resident file segment, an overlay **stub** segment, or `0AF8`). A near call inside the unit is `PUSH CS; CALL near` and reports `seg = 0`. On return the C checks CS:IP and BP | 157 | 157 |
| VM (`include/poolrad/vm.h`, `batch*_vm.h`) | `pr_vm` on `pr_bus` (the same 1 MiB), `pr_cpu` = same 14 words | `pr_vm_call_far(vm, ret, canonical_seg, off)`, `pr_vm_call_near`, `pr_vm_call_far_ptr`. Each looks in the **global** pr_vm registry, then calls `on_unmapped_call`. The body continues at whatever IP comes back; it checks nothing | 214 | 29 |
| RAW (private struct) | `(uint8_t *ram, size_t, X_cpu *, ...)`, one struct type per model | Callbacks with model-specific types (51 routines have one), or a **direct C call** to another model | 416 | 310 |
| SEM (semantic C) | Typed C arguments, no register state | Direct C calls or callbacks | 122 | 44 |

Five rows are credited through checkers whose C entry the matcher did not find. All five have a VM body
(`OVL_03C6_0BE7/0C0F/0C37/0C5F`, `RES_0464_1B52`).

- **Shared machine (DOS16 or VM): 234.**
  - Of these, the credit itself rests on the DOS16 or VM code for 186: 157 DOS16 and 29 VM.
  - For the other 48, a VM body exists and has its own batch audit, but the credit rests on a RAW, SEM or unmatched
    checker.
- **No shared-machine entry: 311.** That is 268 RAW-only and 43 SEM-only.
  - 203 of the 268 RAW-only models use a struct with the canonical 14-word layout.
  - The 334 private struct types include 219 with that layout.

### Calls made by the 234 shared-machine routines

Counted from their DOS16 source, or from the VM source when there is no DOS16 one. Each call site is classed by its
target:

| Target | Call sites | Routines | Notes |
| --- | ---: | ---: | --- |
| Turbo Pascal SYSTEM runtime `0AF8` | 340 | 153 | 29 distinct library targets in all. `0AF8:0B0B` (Pascal string load) alone is 172 sites; then `0B25` 40, `0B98` 32, `16A8` FillChar 18, `1685` Move 17 |
| CRT `0A40` / DOS unit `0A32` | 4 / 1 | 4 / 1 | |
| Overlay stub → credited | 217 | 100 | Resolved with the stub routes: ledger slot `memory_segment:(0x20 + 5*slot)`, or the backlog's `STUB_` alias |
| Overlay stub → counted, not credited | 82 | 56 | One of them through a `+0x800` alias route (below) |
| Far resident → credited / counted, not credited | 182 / 73 | 96 / 56 | |
| Near → credited / counted, not credited | 127 / 95 | 77 / 72 | |
| Outside the 771 and not library | 0 | 0 | Each resident target maps to one of the 771, through an alias or its image offset |
| Indirect, through a DS cell | 0 | 0 | No `pr_vm_call_far_ptr`, no direct `dos16_enter`. The ledger's `indirect` column is 0 for all 461 credited overlay rows |
| Port I/O (VM) | 19 | 4 | Needs a port environment |

For comparison, the ledger counts the original code's calls for the 461 credited overlay rows: 538 runtime call sites
in 199 routines, 497 overlay sites, 365 resident sites and 392 near sites.

### What the 771 do not cover, and how often the credited routines need it

- **The library.** The 771 leave out the Turbo Pascal SYSTEM runtime (`0AF8`), CRT (`0A40`), the DOS unit (`0A32`) and
  the overlay manager (`0AA2`) (`docs/re/FUNCTION_CEILING_CENSUS.md`).
  - Calls into them come from 153 of the 234, at 345 sites.
  - `src/vm/pr_borland_rtl.c` already has pr_vm bodies for 50 runtime routines. They carry no credit, and I did not
    establish their verification status.
  - Those bodies cover 24 of the 29 targets and **338 of the 345 sites**.
  - The 5 targets without a body: `0A40:02FD` (3 sites), and one site each to `0A40:029C`, `0A32:00A2`, `0AF8:0A76` and
    `0AF8:16BC`. Each of these has a private-struct model in `src/recovered`
    (`crt_keypressed_02fd_cpu.c`, `resident_a40_delay_029c_cpu.c`, `dos_gettime_00a2_cpu.c`, `system_longdiv_0a76_cpu.c`,
    `system_paramstr_16bc_cpu.c`).
- **Driver code** (the `08AE` timer driver; `docs/re/driver_internal_models.csv`). None of the 234 calls it directly.
- **Entry and overlay loading.**
  - No credited routine calls the overlay manager directly.
  - Every overlay call goes through a stub. In the game, the stub is an `INT 3Fh` that the manager rewrites into a far
    jump once the unit is loaded.
  - The dispatcher resolves stubs statically and assumes every unit is resident. Program entry and unit initialisation
    are not modelled.
  - `src/integration/overlay_stubs.c` (generated) has all 404 stub routes. They come from the backlog's `STUB_`
    aliases, and the generator checks them against the 399 slotted ledger routes, which all agree.
  - The other 5 are the ledger's `entry_alias` rows. Their stub word carries `+0x800`, and the route goes to
    `word - 0x800` (`docs/re/ABSOLUTE_CENSUS_GAP_AUDIT.md` section 3).
  - **Discrepancy, not changed:** `src/vm/pr_borland_rtl.c`'s `g_overlay_stubs` routes the same 5 stubs to the
    unshifted word. For example, it sends `0035:0025` to `002F:087A`, where the backlog says `002F:007A`.
  - Recovered code calls 3 of those 5 stubs (`0035:0025`, `0038:0025`, `03EE:0025`). The callers are the credited
    `OVL_001C_179B` and the pr_vm bodies `OVL_002F_01F6`, `OVL_002F_031A` and `OVL_0038_2122`.
  - The other 399 routes are identical in both tables.

### Closure: whole call trees that are recovered

| | Routines |
| --- | ---: |
| Shared-machine routines whose calls the census can see | 234 |
| Leaves: no call, no port | 18 |
| Every direct callee credited | 28 |
| Whole tree credited and on the shared machine | **29** (11 with calls: `OVL_03C2_01A0`, `OVL_03C2_0422`, `OVL_03C6_0BE7/0C0F/0C37`, `RES_00BA_0000`, `RES_00BA_03A0`, `RES_00BA_0BB8`, `RES_00BA_1282`, `RES_00BA_1325`, `RES_00BA_13AB`) |
| Same, if the 50 pr_vm runtime bodies are registered | **47** |
| Every direct callee credited or library | 41 |

## 2. Dispatcher (`src/integration/`)

`dispatcher.h` / `dispatcher.c` (about 410 lines together), and `overlay_stubs.c` (generated by
`tools/integration/gen_overlay_stubs.py`; `--check` compares it with its sources).

- **Shared machine.** One 1 MiB RAM and the DOS16 register file. Static asserts check that `pr_dos16_cpu` and `pr_cpu`
  have the same layout.
- **Entry table.** Each entry is an ID, its canonical `seg:off`, its RETF/RETN argument bytes, and one of three kinds:
  - a DOS16 handler;
  - a pr_vm body;
  - a hand adapter, for any other interface.
- **Resolution.** An overlay stub address resolves to its unit entry. A DOS16 near call (`seg = 0`) resolves to the
  unit of the running routine. A pr_vm near call arrives with its canonical segment, through the runtime-CS bindings
  the dispatcher sets. CS is then set to the target's run-time segment, from the trial's load map.
- **Return check.** After each routine, the dispatcher checks it came back as the original does:
  - to the pushed CS:IP;
  - with the caller's BP;
  - with SP past the return address plus the argument bytes.

  Any difference stops the run with `PR_IX_BAD_RETURN`. pr_vm bodies do not check this themselves.
- **Unknown target.** The run stops with `PR_IX_UNKNOWN_TARGET` and a report naming the caller, its return address, the
  target and what the target is (library, overlay stub of a known entry, or nothing known), plus the call chain. Each
  DOS16 caller then gives up as documented (`PR_DOS16_CALL_ABORT`); pr_vm callers get `PR_VM_ERR_UNMAPPED_CALL`.
  Nothing runs after a stop.
- **pr_vm registry.** The dispatcher refuses to run while the global pr_vm registry is non-empty, because pr_vm would
  dispatch registered bodies itself and skip the return checks.

### Things in the recovered code that got in the way (written down, not changed)

1. **DOS16 far calls read the callee's segment from code bytes.** `dos16.h` `DOS16_CALL_FAR` sets the callee's CS to
   the word at `CS:(ret_ip-2)`, the call instruction's operand in RAM. With no code image, that is whatever is in RAM.
   The dispatcher overwrites CS with the target's run-time segment before running it. Every DOS16 far call site has
   this dependency.
2. **Constants in code segments.** 97 DOS16 and 44 VM routines read memory relative to CS, mostly a `PUSH CS; PUSH
   offset` of a Pascal string constant for `0AF8:0B0B`. A connected program needs those constants at the unit's run-time
   CS. The trial plants three synthetic bytes at `4000:1078`.
3. **pr_vm bodies do not check returns.** They continue at `vm->cpu.ip`, whatever it is. The dispatcher does the check.
4. **The pr_vm registry is one global table.** Registered bodies bypass any hook, so the dispatcher needs it empty.
5. **The same body is defined twice.** 14 credited IDs have their VM body defined, identically, in two batch sources:
   `batch15a` and `batch15b` both define `pr_vm_body_res_00ba_2199`. All batches cannot be linked into one program; the
   trial links `batch15a` only.
6. **Hard-wired composition.** 198 of the 311 RAW/SEM-only routines call the C entry of another credited routine
   directly. That is 552 edges, counted only where the callee's name maps to exactly one ID. Those calls skip any
   dispatcher and any overlay stub (`docs/HYBRID_STUB_PRECONDITION_CENSUS.md`).
7. **Two stub tables disagree on 5 routes.** `pr_borland_rtl.c` does not remove the `+0x800` from the 5 alias routes
   (see section 1). Under pr_vm's own trampoline, such a call would look up the wrong offset.
8. **No common call shape for RAW models.** There are 296 distinct parameter shapes, including loop limits, budgets,
   diagnostics and callbacks, so each RAW model needs its own adapter. The trial's adapter for
   `pr_res_00ba_2199_cpu` is 15 lines.

## 2a. Generated entry tables (VP decision 2026-12-24)

`tools/integration/gen_entry_table.py` (with `--check`) writes three files:

- `src/integration/entries_generated.c`: all **234** credited routines with shared-machine C. 157 run as DOS16 and 77
  as pr_vm. Both symbols are listed when both exist.
  - The interface run is the one the credit rests on when that is DOS16 or VM. Otherwise it is the pr_vm body.
  - Return bytes come from the pr_vm registration and the DOS16 RETF. For the 137 routines that have both, all agree.
    No routine is left without return bytes (`PR_IX_RET_UNKNOWN` would skip the SP check).
- `src/integration/runtime_entries.c`: the **50** pr_vm runtime bodies, with return bytes from
  `docs/re/vm_borland_rtl_manifest.json`.
  - Each carries `PR_IX_FLAG_INFRA_UNVERIFIED`: infrastructure, **not verified**, no credit, never part of the 771.
  - The dispatcher counts every call to one (`unverified_calls`) and marks such an entry in a report's call chain.
- `cmake/integration_entries.cmake`: the 371 sources those tables link. The CMake library `poolrad_integration_all`
  links them all into one program, with no duplicate symbol.
- `tests/integration/test_dispatcher_tables.c` checks:
  - 284 entries, one routine per address, every address equal to its ID, every symbol present;
  - the trial tree through the generated tables. The not-found path returns OK. The found path runs `0AF8:0B0B` as
    unverified infrastructure and stops at `00BA:16EC`.

## 3. Trial (`tests/integration/test_dispatcher_trial.c`)

The test runs on synthetic memory (a list of two nodes), with no game data. `OVL_0086_2217` reads the far pointer at
`DS:6C95` and passes it with the byte `21h` through stub `00B0:006B` to `OVL_009E_1081`. That routine passes them, with
a cursor cell in its frame, to `RES_00BA_2199`, the list search.

1. **All interfaces, same result.** 2217 runs as DOS16 or VM, 1081 as DOS16 or VM, and 2199 as VM or through the adapter
   over its private-struct model: 8 combinations. All 8 must:
   - return OK;
   - record the calls root → 2217 → 1081 → 2199;
   - match the expected end state;
   - produce identical registers and identical 1 MiB of RAM.

   The expected end state is written down from each routine's documented behaviour, not taken from a run. It covers all
   14 registers, the cursor cell, 1081's result byte and the key 2217 pushed.
2. **Fails if a callee returns something else.**
   - A 2199 that returns another DX: the expected state differs by exactly DX.
   - A 2199 that returns AL=1: 1081 goes on into the runtime and the run stops.
   - A 2199 that returns one byte off: `PR_IX_BAD_RETURN`, with a report.
3. **An unknown target stops the run.** When node 2 has the key, 2199 returns AL=1 and 1081 calls `0AF8:0B0B`. The run
   stops with this report, and nothing runs after it:
   `OVL_009E_1081 (returns to 4000:10B8) called 0AF8:0B0B, Turbo Pascal SYSTEM runtime (library, outside the 771); no
   recovered C routine is registered for it. Call chain: root > OVL_0086_2217 > OVL_009E_1081.`
   If 1081 is not registered, the stub call is reported as "the overlay stub of OVL_009E_1081".
4. **A runtime body extends the tree.** With pr_vm's `0AF8:0B0B` registered (RETF 4), the found path copies the
   synthetic string from `CS:1078` into 1081's frame, then stops at `00BA:16EC`, which has no registered routine.

Build: the target `poolrad_integration_dispatcher_trial_tests` uses its own small library, `poolrad_integration_trial`
(12 sources), so it builds without `poolrad_recovered`.

## 3a. Running the complete trees (third step)

`tools/integration/trees.py` runs every complete tree through `tests/integration/run_trees.c`, one child process per root
and scenario, on 1 MiB of synthetic memory, and writes [TREES.md](TREES.md) and `trees_results.json`. The scenarios are
zeroed memory and three seeded fillings. Recorded cases were not reused: only 3 roots have case files and those need the
original code bytes (see TREES.md). The run found three things in the dispatcher or around it; the first two are fixed
in `src/integration/` only.

- **Frame kind comes from the callee.** A pr_vm body writes a far call to a routine in its own unit as `push cs` and then
  `pr_vm_call_near`; the hook sees "near" but the frame is far. The dispatcher now takes the frame kind from the callee's
  return (`PR_IX_FLAG_NEAR_RET` for the 16 near-returning runtime bodies, set by the generator). Before this, 3 of the first 5 trees tried
  failed with SP 2 bytes off.
- **Tail jumps.** Runtime bodies and shared tails end in a JMP out of the body. pr_vm reports it as an unmapped call and
  sets `callee_seg/off`. The dispatcher now hands it over as a tail call (the stack is the routine's own, so the target
  returns to the routine's caller) and counts it (`tail_jumps`). When the target has no routine the report says "jumped".
- **Runtime bodies are not closed.** Eight of the 50 call a routine that has no body (`0AF8:05FD`, `07DC`, `07EB`) or go
  through a DS cell; two (`023F`, `0254`) jump to the RunError exit `0AF8:00E2`. `OVL_006C_0000` reaches `0254`, so it
  is not complete. The next runtime step is these three routines and the exit, not more trees.

## 4. Obstacles, largest first

1. **Uncredited callees.** 188 of the 234 shared-machine routines call at least one library or uncredited routine, and
   only 29 have a complete recovered tree. In the original, the credited overlay rows make 1,792 calls; 538 of them go
   to the runtime.
2. **The library.** 153 of the 234 call `0AF8`. pr_vm bodies exist for 338 of the 345 sites, but they carry no credit
   and their verification was not checked here. Someone has to decide whether they count as infrastructure.
3. **Interface split.** 311 of the 545 are RAW or SEM only: 296 call shapes, and 198 compose other models in C. A
   dispatcher cannot route their calls. Connecting them means either an adapter per model, used only as a leaf or as an
   opaque subtree, or a DOS16/VM form of each.
4. **Code image and load map.** CS-relative constants (141 routines), the DOS16 segment operand read from code bytes,
   run-time segments for units, and overlay residency. The trial makes all units resident at segments it chooses.
5. **Small fixes in shared code**, outside the recovered sources: the global pr_vm registry, duplicate batch
   definitions (14), unchecked pr_vm returns, and a port environment for 4 routines.

**How many one adapter connects: 234 of the 545.** That is DOS16 as the common interface plus the pr_vm bridge. A
second tier, one generated adapter each for the 203 RAW-only models with the canonical layout, would reach up to 437,
but those connect only as leaves or opaque subtrees.

## 5. Next step (approved 2026-12-24)

- **(a) and (b) are done** (section 2a).
- **(c) is done:** [NEXT_CALLEES.md](NEXT_CALLEES.md), generated by `tools/integration/next_callees.py`.
  - 76 uncredited routines are called directly by the 234.
  - `OVL_0086_08C3` alone would complete 18 trees.
  - In greedy order, 20 routines take the complete trees from 47 to 106.
  - The list also names 77 credited routines that block trees only because they have no shared-machine C.
- **Still open:**
  - The proposal for the 311 routines without a shared machine (VP item 4).
  - After that, drive one recorded route through the dispatcher. pr_vm's `on_unmapped_call` was designed for a
    Unicorn or DOSBox-X fallback, which could stand in for the unknown targets.

## 6. The graph as data

`python3 tools/integration/graph.py --write` writes [graph.json](graph.json): 771 routine nodes, 50 runtime nodes and 8
library targets with no body; 965 edges (517 with C on both ends). Each node has `credited`, `form` (DOS16, VM, BOTH,
none), `tree_complete`, `tree_run`, `uncredited_c` and `group`. `summary` holds the sizes. Edges exist only for the 234
routines whose C is known plus the runtime, so the graph shows what the tools can see, not the original's full graph.

- Largest connected group of routines that can already call each other: **258** (208 routines and the 50 runtime
  bodies); **158** among credited routines alone; the biggest group that actually ran together in TREES.md is 14. A group
  is linked by calls, it is not closed: most of its routines also call routines with no C.

## Checked, assumed, not run

- **Checked:**
  - The inventory script, one run at a time, about 12 s each.
  - The trial built with `cc -Wall -Wextra -Wpedantic`, with no warnings in the new files.
  - Both CMake targets, built with `-j1` in a scratch build, and their `ctest` (2/2 passed, Release build, so the
    checks do not depend on `assert`). `poolrad_integration_all` (371 sources) took about 18 minutes at `-j1` on the
    busy machine and linked with no warnings or duplicate symbols.
  - The generated stub table: 404 routes, the 399 slotted ones equal to the ledger, and 399 equal to
    `pr_borland_rtl.c`.
- **Assumed:**
  - The ledger's stub slot rule, the `+0x800` alias rule, and the library segment list from the census.
  - That the name, checker and doc matching finds the right C entry for RAW/SEM rows. It is heuristic; the DOS16 and VM
    matching is exact.
  - That "credited interface" equals the one the crediting checker names.
- **Not run:**
  - No full build, and no tests other than the new one.
  - No media, Unicorn, DOSBox-X or hybrid runs.
  - No check of the pr_vm runtime bodies or of the 48 VM bodies whose credit rests elsewhere.
  - The trial covers one tree of three routines, plus one runtime body.
