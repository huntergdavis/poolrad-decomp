# Per-instruction differential for `pr_vm` Factory bodies (`verify_insn_vm.py`)

Zero credit or accounting changes. This adds one checker tool, its test-only header and its unit tests. It changes
no lifter output, no `src/vm` code and no committed generated body.

## Why

`tools/overlay/verify_unicorn_vm.py` runs a lifted function from its entry to its return and passes a row only when
those runs reach every instruction start and both outcomes of every conditional branch. That needs inputs that drive
the whole function, and finding them is what stalled the Factory: the Batch 15a sweep recorded 317 of 349 rows
exceeding a 60 s limit ([BATCH15A_VM_CPU.md](BATCH15A_VM_CPU.md)).

A `lift_unit_vm.py` body is a chain of one-instruction steps: `switch (pc)`, one `case` per original instruction, each
ending in the next `pc`. `tools/overlay/verify_insn_vm.py` checks each link of that chain directly.

## What one case compares

For every decoded instruction start of a row, the checker injects a CPU state at that instruction, executes exactly
one original instruction in Unicorn 2.1.4 (`UC_MODE_16`) on the original bytes, and exactly one step of the committed
lifted body in `pr_vm`. It then requires equality of:

- all 13 16-bit registers, including the next `CS:IP`;
- `FLAGS` under the row's `flags_mask` (one exception, below);
- every byte of the 1 MiB RAM image;
- the ordered port events of `IN` and `OUT`, and the EGA model state they leave.

Conditional branches get directed states, so both outcomes are exercised by construction: all 32 combinations of
CF/PF/ZF/SF/OF for a `Jcc`; CX in 0, 1, 2 with ZF both ways for `LOOP`, `LOOPE`, `LOOPNE` and `JCXZ`. Every instruction
also gets `--states` random states (default 6) mixing edge words (0, 1, 0x7FFF, 0x8000, 0xFFFF, ...) with random words.

A row is `PASS` only when every start agrees on every state, both outcomes of every conditional branch were observed,
and no instruction was left unprobed. `FAIL` means a start disagreed. `INCOMPLETE` means nothing disagreed but an
instruction was not probed or an outcome was not seen; the CLI exits 2 for it unless `--allow-incomplete` is given, and
exits 1 for any `FAIL`.

## How the committed body is entered mid-function

The committed `.c` file is compiled **unmodified**, through a three-line wrapper that includes `poolrad/vm.h`, then
`tools/overlay/vm_insn_probe.h`, then the body. The header redefines the body's dispatch-loop `pr_vm_tick` so that:

1. on the first tick of a run the body's local `pc` is loaded from `cpu.ip` (the injected instruction);
2. when the step budget stops the run, `cpu.ip` receives the next instruction's address.

Every instruction case, every helper and `pr_vm` itself are the product code. The checker refuses a target source that
is not a dispatch body (its tick count must equal its `switch (pc)` count).

## Limits

- `INT`, `INS`/`OUTS`, `HLT` and `IRET` are not probed. A row containing one is `INCOMPLETE`, never `PASS`.
- `IN` reads 0 on both sides, the same harness convention as `verify_unicorn_vm.py`. No device input is modelled.
- DS, ES and SS keep the trial world's fixed segments, so no step reaches the EGA aperture. The VRAM path of `pr_bus`
  is not exercised by this checker.
- OF is architecturally undefined after a shift or rotate whose count is above 1. It is masked for exactly those cases
  and the masked-case count is reported per row.
- When the original raises a divide error, the checker requires that the C side also reports a divide error. It does
  not compare the fault state.
- A far `CALL` that lands on an overlay-manager `EA` stub is followed through that one `JMP FAR`, because the lifted
  call resolves through the stub in the same step.
- A callee is compared at its entry only: the target `CS:IP` and the pushed return address. Its body is checked as its
  own row.
- A state whose memory operand would span the 64 KiB offset boundary is redrawn, not compared. The 8086, and
  `pr_vm`, wrap to offset 0 of the same segment there; Unicorn keeps reading linearly, so the two differ for a reason
  that is not a lifting error (#2263). The redraw count is reported per row. An instruction whose operand always
  spans the boundary is reported as unprobed, which keeps its row `INCOMPLETE`.
- The injected states are random plus edge values. They are evidence, not a proof over all states.
- This checker does not run a function from entry to return. `verify_unicorn_vm.py` still does, and stays available as
  additional evidence wherever its runs complete.

## Decisions this rests on (owner, 2026-12-17)

- Per-instruction comparison is accepted as the coverage evidence for Factory rows: "yes, that makes sense. Once we
  have full coverage we can test in other ways and find our edge cases etc but we'll be in a much, much better place to
  do so."
- Machine-level C keeps counting as re-created in C, and a second number tracks readable C: "option C is a good idea
  let's do that."

Whether a given row's credit is granted remains with the two independent reviewers of its batch.

## Tests

`python3 -B -m unittest discover -s tools/overlay -p 'test_verify_insn_vm.py'` runs 18 media-free tests. The Python API
requires `states >= 1`, and an instruction with no executed plan is `UNPROBED`, never counted as agreeing:

- a synthetic branching function passes with 9/9 starts and 2/2 branch outcomes;
- a wrong value planted in a **mid-function** instruction is reported at that instruction's address;
- a wrong branch target is reported at the branch;
- all 16 `Jcc` plus `LOOP`, `JCXZ`, `LOOPNE` and `LOOPE` get 40/40 outcomes from the directed states alone;
- `IN`/`OUT` are probed, and a wrong port value is reported;
- an `INT` keeps its row `INCOMPLETE`;
- a relocated immediate is checked against the loaded image, with a binding of the same segment number present;
- operands spanning the 64 KiB wrap are recognised for far-pointer, word, string and `LEAVE` forms; a `LES` row
  passes with such states redrawn, and the same run fails when the redraw is switched off;
- one and two workers give identical output;
- a non-dispatch target source and an absent target id are refused;
- direct API calls cover zero-state rejection, actual non-branch execution with one state, multi-iteration REP stepping,
  EA-stub following, matching divide faults, and the shift/rotate OF mask.

## Result on the Factory bodies already on main

Run at `84c3f417`, each batch manifest with `docs/re/vm_borland_rtl_manifest.json`, default seed and states,
`--workers 3`:

| Manifest | Rows | PASS | FAIL | INCOMPLETE | Starts agreeing | Branch outcomes |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `vm_batch4a` | 9 | 9 | 0 | 0 | 1316/1316 | 148/148 |
| `vm_batch4b` | 36 | 36 | 0 | 0 | 222/222 | 6/6 |
| `vm_batch4c` | 11 | 11 | 0 | 0 | 1831/1831 | 212/212 |
| `vm_batch5a` | 15 | 15 | 0 | 0 | 258/258 | 2/2 |
| `vm_batch5b` | 1 | 1 | 0 | 0 | 47/47 | 6/6 |
| `vm_batch6a` | 20 | 20 | 0 | 0 | 2265/2265 | 306/306 |
| `vm_batch7b` | 2 | 2 | 0 | 0 | 173/173 | 12/12 |
| `vm_batch8a` | 6 | 6 | 0 | 0 | 926/926 | 132/132 |
| `vm_batch10a` | 1 | 0 | 0 | 1 | 7/8 | 4/4 |
| `vm_batch12a` | 4 | 4 | 0 | 0 | 160/160 | 28/28 |
| `vm_batch13a` | 3 | 3 | 0 | 0 | 384/384 | 72/72 |
| `vm_batch14a` | 4 | 4 | 0 | 0 | 685/685 | 104/104 |
| `vm_batch15a` | 23 | 23 | 0 | 0 | 2389/2389 | 214/214 |
| **Total** | **135** | **134** | **0** | **1** | **10663/10664** | **1246/1246** |

Rows are counted per manifest, so a body lifted in two batches is counted twice. The one `INCOMPLETE` row is
`RES_0A40_02FD`, whose `INT` at `+0306` is not probed.

## Using it as a batch checker

```
python3 -B tools/overlay/verify_insn_vm.py \
    --manifest docs/re/vm_borland_rtl_manifest.json \
    --manifest docs/re/vm_<batch>_manifest.json \
    --target-id <ROW_ID> [--target-id ...] --workers 4
```

Standard output carries no timing and does not depend on `--workers`, so two runs at the same commit print the same
bytes. `--report-json` writes the per-row detail, including every disagreement's injected state.
