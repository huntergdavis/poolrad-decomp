# Batch 10a (`pr_vm` Factory): `RES_0A40_02FD` with a declared INT 16h environment

Evidence-only lift and live Unicorn differential verification via
`tools/overlay/lift_unit_vm.py` and `tools/overlay/batch10a_vm_cpu_audit.py`.
Zero credit or accounting changes.

## The INT shim this batch adds

`pr_vm` had no way to execute a lifted body that reaches a software interrupt:
`lift_unit_vm.py` refused `INT nn` as an unsupported instruction, so every body
downstream of one was un-liftable, and `resolve_transitive_strict_deps` could not
close any caller of them. Two changes lift that block, both environment-only:

- `pr_vm_int(vm, intno)` (`src/vm/pr_vm.c`): charges one step and hands the
  interrupt to an optional `pr_vm_int_fn` service installed as `vm.on_int`. With
  no service installed it refuses with `PR_VM_ERR_UNSUPPORTED`; a service that
  refuses yields `PR_VM_ERR_ARG`. It never runs a handler and never touches RAM
  itself. The service sees the CPU at the INT (IP past the 2-byte instruction,
  SP unchanged - exactly what Unicorn's `UC_HOOK_INTR` sees) and returns the
  completed state, as IRET would leave it.
- `lift_unit_vm.py` emits `pr_vm_int` for `INT nn` (and pops the caller's frame
  for a literal `IRET`), recording the site in the manifest row's `ints` list.

`verify_unicorn_vm.py` plays the same stub in the Unicorn oracle through
`UC_HOOK_INTR` and in the C oracle through `pr_vm_harness_exec`'s new
`int_service_opt`/`int_service_ctx` arguments, and `verify_manifest` accepts an
`int_service_fn(intno, before) -> after|None`. The stub is register-only: it
cannot mask a RAM or register mismatch, and a body that reached an undeclared
vector fails loudly in both oracles.

## Target function (1)

| Original ID | Segment:Offset | Code bytes | Reachable starts | Conditional sites | INT sites | C source |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| `RES_0A40_02FD` | `0x0A40:0x02FD` | 18 | 8 | 2 | 1 (`INT 16h`) | `src/recovered/batch10a/vm_res_0a40_02fd_cpu.c` |

`RES_0A40_02FD` is Turbo Pascal `Crt.KeyPressed`: it prefers the buffered
extended-key byte at `DS:0x8501`, else issues `INT 16h` AH=01h and returns
`AL=1` when a key is pending. The declared INT 16h stub answers AH=00h/01h with
`AX := 0x1E61` and, for AH=01h, `ZF := 0`. The directed case `buffered_41`
(`DS:0x8501 = 41`) closes the taken outcome at `0x0302`, giving 8/8 reachable
instruction starts and 4/4 conditional branch outcomes.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch10a_manifest.json` -> `EMIT_CHECK OK (5 files)`.
- **Compile-only check:** `python3 -B tools/overlay/batch10a_vm_cpu_audit.py --compile-only` -> `CHECKER_BUILD_OK`.
- **`pr_vm` unit test:** `tests/vm/test_pr_vm.c` covers INT refusal without a service, dispatch through one, and a refusing service -> `pr_vm unit tests passed`.
- **Live Unicorn 1 MiB + EGA differential replay:** `python3 -B tools/overlay/batch10a_vm_cpu_audit.py --unicorn --workers 1` -> `ROW_EXECUTED RES_0A40_02FD PASS` (`UNICORN_VM_FIXTURES_AGREE: 1 functions, 17 cases`), 100% reachable instruction starts and 100% conditional branch outcomes, zero mismatches.

## Limits

- Supplied-state Unicorn 2.1.4 differential experiments only; no native DOSBox gameplay claim.
- The INT stub is a declared environment: the real BIOS keyboard service and its handler are not modelled, and the differential proves only the CRT body around the INT.
- `RES_0A40_02FD` stays a declared CRT boundary (`docs/re/DECLARED_BOUNDARY_0A40_02FD.md`); this does not grant it strict credit.
- The other rows the INT support unblocks (`RNEAR_09E5C`, `RNEAR_09E91` - the timer-install/restore pair whose bodies write their own relocated code words through CS) are not registered here: their Unicorn differential mismatches on CS-relative self-writes, which the generic fixture does not model. They are left unregistered rather than forced.
- `RES_0464_00FF` remains blocked: its callee `RES_0464_00CF` further calls `0A32:000B` (`Dos.Intr`), which is not in the VM catalog.
- Evidence commit only; no identity promotion or strict credit grant in this commit.
