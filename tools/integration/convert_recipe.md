## Recipe: old model to DOS16 form

The credit of these routines rests on an older model (a private register struct, or typed C). The task is **not** decompilation: the
behaviour is known and verified. The task is to write the same behaviour on the shared machine (`src/recovered/dos16.h`: 1 MiB flat RAM,
`pr_dos16_cpu`, a call callback), so a dispatcher can run it with the routines around it. The old model is the specification **and** the
first comparison; the original bytes stay the final one.

**Finished example, `OVL_03BD_0155`** (31 bytes, a leaf with one caller; rank 64 of 77 in the table above; it is not in a Helium queue as far as the
repository shows, which I cannot see; the queues are not in the tree):

| Part | File |
| --- | --- |
| old model (verified against the original) | `src/recovered/overlay_u3bd_entry1_0155_cpu.c`, `docs/re/OVL_03BD_0155_CPU.md`, `tools/overlay/ovl_03bd_0155_cpu_audit.py` |
| new DOS16 form (written for this sample) | `src/integration/convert/overlay_u3bd_handler_0155_dos16.c`, 42 lines with comments, 14 statements in the body |
| comparison pair | `tests/integration/compare/pairs.c`, block `OVL_03BD_0155` |

It is under `src/integration/convert/`, not in `src/recovered`, because this work does not touch `src/recovered`. Adopting it moves the
file (step 7).

### Steps

1. **Read the three things that already exist**: the old model's C (every statement carries its address and mnemonic in a comment,
   for example `/* 0158 MOV AL,[BP+0C] */`), its evidence document `docs/re/<ID>_CPU.md` (disassembly listing, frame layout,
   which calls it makes and what they pass) and the audit script (what inputs were covered). The listing is the source for the new file.
2. **Write the handler** as `src/recovered/overlay_u<unit>_handler_<off>_dos16.c` (resident: `resident_<seg>_<off>_dos16.c`):
   - `#include "dos16.h"`; one `DOS16_CALL_FAR(seg, off)` per far call target and `DOS16_CALL_NEAR(off)` per `PUSH CS; CALL near`;
   - one `static bool body(machine *m, cpu *c)` that follows the listing instruction by instruction, keeping the address as a comment;
   - end with `DOS16_HANDLER(pr_ovl_<unit>_<off>, 0x<off>, body)` (resident: `pr_res_<seg>_<off>`).
3. **Translate with this table** (old model → DOS16 form):

   | Old model | DOS16 form |
   | --- | --- |
   | `STEP(); ...` and the `budget` | dropped: the DOS16 form has no budget |
   | `push(ram, c, v)` / `pop(ram, c)` | `push16(m, c, v)` / `pop16(m, c)` |
   | `rd8/rd16/wr8/wr16(ram, seg, off)` | `rd8/rd16/wr8/wr16(m, seg, off)` |
   | `mov_al(c, v)`, `(uint8_t)c->ax` | `set_al(c, v)`, `get_al(c)` (also `ah`, `cl`, `dl`) |
   | hand-written flag code | `add16 sub16 cmp16 and16 or16 xor16 inc16 dec16 shl16 shr16 ...` (they set the flags like the instruction) |
   | `ret_ip`/`ret_cs` read at entry and compared after RETF (status TRANSFER) | `retf(m, c, n)`; no check in the handler: the dispatcher checks every return |
   | the old call callback, with its own target type | `if (!call_<seg>_<off>(m, c, 0x<return ip>)) return false;` after pushing the arguments |
   | status ARGUMENT (IP, SP or RAM-size check) | the `DOS16_HANDLER` wrapper checks IP and RAM size; the SP range check is not reproduced |
   | `LIMIT`, `CALLEE_STOP` | none: a refused call returns false and the wrapper reports `PR_DOS16_CALL_ABORT` |

   Rules the existing handlers follow: after a call keep going only if it returned with the caller's BP (`call_*` does the check); read
   every operand from RAM again where the original does (stores can overlap the frame); the loaded segment word of a far call is
   read from the code image at `CS:(return IP - 2)`, so a handler with far calls needs the code image in RAM when it runs in the dispatcher.
4. **Compare with the old model**, on the same inputs. Add a block to `tests/integration/compare/pairs.c`: an entry builder (RAM,
   registers, return address; add directed layouts, such as DS = SS so a store lands on the frame), an old-side adapter (copy the 14 registers
   into the old struct, run, map the status), a new-side adapter, the callee table (outside targets and their RETF argument bytes) and
   one line in `cmp_all_pairs`. Then:
   ```
   cmake --build <build> --target poolrad_integration_compare_models -j1
   <build>/poolrad_integration_compare_models --pair <ID> --cases 500
   ```
   It compares all 14 registers, all of RAM, every outside call (order, target, registers and SP at the call), and says which side refused an
   input. **Pass: 0 differences.** Known interface differences are not differences: the old model refuses an SP outside `[2, FFF4]`
   (the input is then skipped and counted); `LIMIT` does not exist in the new form.
   **Control:** `compare_models --selftest` plants six errors in the new side's result; each must be found. A converted routine has
   not passed unless the selftest finds all of them too (it runs for the registered pairs in `ctest`).
5. **What the comparison proves and what not.** It shows that the new form behaves like the old model on thousands of seeded inputs
   including the directed ones. The old model is verified against the original, so a pass is strong evidence, not a proof: inputs are
   sampled, and any old-model gap carries over. Cases that matter are the ones the old audit named (for the sample: DS = SS aliasing).
6. **Verify against the original bytes** (needs the game files under `resources/`, which this repository does not hold):
   add `tests/recovered/dos16_cases/<ID>.json` (`id`, `source`, `symbol`, `unit` or `segment`, `start`, `end`, `sha256`, `calls` with
   `seg off far load args`, `fixups`, `cases`) and the ID to `CHECKER_ROWS` in `tests/recovered/check_dos16_handlers.py`; run
   `python3 tests/recovered/check_dos16_handlers.py <ID>`. Reuse the old audit's directed cases as `cases`.
7. **Adopt** (changes `src/recovered`; the lane that owns the routine does this): move the file; add `pr_dos16_handler pr_ovl_..;` to
   `include/poolrad/recovered/dos16_handlers.h`; add the source to `CMakeLists.txt`; a row `<file>,flat,no,no` to
   `docs/re/aperture_observability.csv`; a row in `tests/recovered/test_dos16_handlers.c` (ID, handler, entry, ..); the workflow file
   list in `.github/workflows/repository-hygiene.yml`; one line about the new form in `docs/re/<ID>_CPU.md`. Credit is unchanged: the
   routine is already credited; the new form is for the shared machine.
8. **Connect** (generated, no hand work): `python3 tools/integration/gen_entry_table.py` adds it to the dispatcher table;
   `python3 tools/integration/refresh.py` rebuilds and rewrites TREES.md and graph.json.

### Effort measured on the sample

`OVL_03BD_0155`: 12 instructions, no calls. Writing the handler from the old model's commented statements took one pass; the 14 lines of
code are a line-by-line translation (table above). Most of the time went into the comparison tool, which is written once. A
routine with calls needs the callee table and the code-image words; `OVL_001C_2DD3` (4 calls, in `src/recovered` already, old model and
DOS16 form) is compared by the same tool as a worked pair with calls: 2,996 outside calls, 0 differences.
The measured effort for the other 76 is **not** known; one sample of 12 instructions says nothing about a 900-byte routine
(`RES_0464_15C7`, `OVL_006F_0EC4`). Expect work to scale with instructions and calls.

### What I did not do

No conversion of the ranked routines; no run against the original bytes (no game files here); the sample is not in
`src/recovered`; the Helium queues are not visible from the repository, so the choice of the sample could overlap one.
