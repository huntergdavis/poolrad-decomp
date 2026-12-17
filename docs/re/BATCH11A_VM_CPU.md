# Batch 11a (`pr_vm` Factory): INT-unlock census and relocated-segment emitter fix

Evidence-only. Zero credit or accounting changes. This batch reports the
result of sweeping the INT/`Dos.Intr` unlock space opened by `pr_vm_int` +
`UC_HOOK_INTR` (base `origin/batch10/factory-crt-shims`) plus one genuine
lifter fix found while doing it.

## Census: no new row is claimable under the mandatory filter

A row is claimable only if it is neither strict-credited
(`docs/re/credit_evidence_kind.csv`, `docs/re/strict_full_c_addresses.csv`)
nor already covered by `check_checker_builds.discover(Path('.'))`. Mapping
every catalog row to its canonical `RES_/OVL_` id before the filter:

- Every catalog function that contains a software interrupt (`int`, and the
  `int3`/`into`/`int1` forms) is already credited or covered. The three rows
  are `RES_0A40_02FD` (`INT 16h`, batch10a), and `RES_08AE_137C` /
  `RES_08AE_13B1` (`INT 21h` timer install/restore, covered by
  `res08ae_vector_137c_cpu_audit.py` / `res08ae_vector_13b1_cpu_audit.py`).
- The Borland RTL manifest (50 rows) contains no INT-bearing row.
- A linear sweep of the resident image and the overlay blob finds no real INT
  site outside a catalog row (the two overlay `int1` hits are data-table bytes,
  not code).
- Rows that reach `Dos.Intr` (`0A32:000B`) by far call - `RES_0464_2A0D`,
  `RES_042B_00A4`, `RES_0709_0071` - cannot be closed: `Dos.Intr` is the
  resident IVT dispatcher and is not in the VM catalog, so the differential
  cascades into unmodelled system code (`0A32:00A2`, `INT 21h AH=2Ch`, ...).
  No existing verified VM manifest has ever included such a row.

Net newly 100%-complete functions in this batch: **none**.

## The lifter fix: relocated segment immediates

While lifting the two INT 21h rows I found a latent correctness bug in
`lift_unit_vm.py` unrelated to INT. A 16-bit immediate that sits on a loader
*relocation fixup* is a segment word: the binary stores the canonical segment
and the loader adds the load base at run time. The emitter wrote the canonical
literal, so the C body disagreed with the relocated image Unicorn executes
(e.g. `mov ax, 0x08AE` while the original runs `mov ax, 0x18AE`).

The fix records each resident function's relocation-fixup offsets in its
catalog span (`reloc_imm_offsets`) and makes `read_op` render such a 2-byte
immediate as `pr_vm_runtime_cs(vm, <canonical>)` - exactly the canonical ->
runtime resolution `lcall` already gets through `pr_vm_call_far`. This is
output-neutral for every existing manifest (all prior fixup immediates are
`lcall` segment operands, resolved at run time; verified `EMIT_CHECK OK` on
batch4a/7b/10a). With the fix, `RES_08AE_137C` and `RES_08AE_13B1` reach
`ROW_EXECUTED ... PASS` with full instruction and branch coverage, zero
mismatches - they remain unregistered here because they are already covered.

Regression test: `test_vm_factory_infra.VmFactoryInfraTest.test_relocation_segment_immediate_emits_runtime_cs`.

## Limits

- Supplied-state Unicorn 2.1.4 differential experiments only; no native DOSBox gameplay claim.
- No row is promoted or registered; this commit does not grant strict credit.
- `Dos.Intr` callers stay blocked until the dispatcher is modelled, which this batch does not attempt.
