# U3B9 routine: readable handler at +04F9h

`pr_overlay_u3b9_handler_04f9` is a hand-written translation of the 214 code bytes at U3B9 `[04F9h,05CFh)` (214 code bytes within a 224-byte bound; lift header `src/recovered/batch16d/vm_ovl_03b9_04f9_cpu.c:3` states `reachable_end=0x05CF (214 code B, 224 bound B)`). Identity and credit: see the Identity argument and Credit evidence sections. No claim is made about its six callees.

The machine lift `pr_vm_body_ovl_03b9_04f9` (`src/recovered/batch16d/vm_ovl_03b9_04f9_cpu.c`, registered in `src/recovered/batch16d_vm_reg.c:60`) is the oracle, not the credited body.

The routine is a far proc (RETF 0000h, 0 arg words). Two conditional jumps gate a main body. The body reads a far pointer at `DS:5D92h`, checks two byte fields of the object it points at (`+0BBh`, `+0BCh`), and when both are nonzero builds a stack string through SYSTEM calls and forwards it. "Object" below is a structural description of the far pointer at `DS:5D92h`, not an identity claim.

## Code vs data boundary

| Field | Value |
|---|---|
| Entry | 04F9h |
| Reachable end (lift header) | 05CFh |
| Last instruction | RETF 0000h at 05CEh (1 byte; ends at 05CFh) |
| Code byte count | 214 bytes (05CFh - 04F9h) |
| Instruction count | 92 (`docs/re/BATCH16D_VM_INSN.md:80`, `docs/re/vm_batch16d_manifest.json` `instruction_count`) |
| Bound | 224 bytes (registration row `src/recovered/batch16d_vm_reg.c:60`, cleanup 0) |
| Code <= bound | 214 <= 224 (yes) |
| Body span digest (code) | `2e59f8da68989b26ba5cb1eecdc1d9a5b481fcb9d81b95411e10edbdfeb17c57` (`docs/re/vm_batch16d_manifest.json` `code_sha256`) |
| Bound span digest | `72f15d7ea8bfc3d48a682ec3b09fedbfacf6f0d6ece6463b1a89e80d8e39156c` (`docs/re/vm_batch16d_manifest.json` `bound_sha256`) |
| Lift cases past return | none (last case is 05CEh RETF; no case >= 05CFh) |
| Call return IPs inside routine | 053Bh, 0540h, 0571h, 0598h, 05BEh, 05CBh (each has a lift case) |
| Next routine in unit 03B9 | 03B9:05D9 (`src/recovered/overlay_u3b9_entry6_05d9_cpu.c`, doc `docs/re/OVL_03B9_05D9_CPU.md`) |
| 04F9h + 224 bytes | 05D9h (reaches next routine exactly) |

The code ends before the 224-byte bound (214 code bytes; 10 bytes from 05CFh to 05D9h remain inside the bound but after the reachable return). Nothing past the return is modelled. The rest of the bound is not characterised.

## Lift oracle

Single lift copy on origin/main: `src/recovered/batch16d/vm_ovl_03b9_04f9_cpu.c`. Registration: `src/recovered/batch16d_vm_reg.c:60` `{ "OVL_03B9_04F9", 0x03B9u, 0x04F9u, 224u, 0u, pr_vm_body_ovl_03b9_04f9 }`. Manifest: `docs/re/vm_batch16d_manifest.json` (`canonical_seg 0x03B9`, `offset 0x04F9`, `code_bytes 214`, `instruction_count 92`, `retf_pop 0`, `global_far_ptr_ds_offsets [23954]` = 0x5D92h).

## Premise gate (read-only, origin/main 9e8a4133ed5c25d811150af94cab2808e7f3a209)

- `git fetch origin`; `git rev-parse origin/main` = `9e8a4133ed5c25d811150af94cab2808e7f3a209`.
- `git ls-tree -r --name-only origin/main | grep -i -E "03b9|u3b9"`: includes the lift `src/recovered/batch16d/vm_ovl_03b9_04f9_cpu.c` and other 03B9 lifts/docs/models (0000/0050/0070/00A2/05D9/0697/0708/07C0/048F). No hand model for 04F9.
- `git show origin/main:docs/re/credit_evidence_kind.csv | grep -i 04f9`: no row (no credit).
- `git show origin/main:docs/re/strict_full_c_addresses.csv | grep -i 04f9`: no row.
- `git show origin/main:docs/re/function_backlog_reconciliation.csv | grep -i OVL_03B9_04F9`: backlog row present at line 615, `...game_evidenced,unknown,disassembled,...` (no model, no credit).
- Off-main `git log --all --not origin/main --name-only --format= | sort -u | grep -i handler_04f9`: none.

## Control flow and flag/register effects

| Lift offset | Instruction (from lift) | Flags / register effect |
|---|---|---|
| 04F9h | PUSH BP | SP -= 2; word at SS:SP = BP; no flags |
| 04FAh | MOV BP,SP | BP = SP; no flags |
| 04FCh | SUB SP,000Ch | SP -= 0x0C; CF/OF/AF/SF/ZF/PF set by 16-bit sub; overwritten at 0503h |
| 04FFh | LES DI,[DS:5D92h] | ES = word at DS:5D94h; DI = word at DS:5D92h; no flags |
| 0503h | CMP byte [ES:DI+0BBh],00h | CF/OF/AF=0; SF/ZF/PF per byte; ZF=1 iff byte==0 |
| 0509h | JE 0517h | taken iff ZF (object.+0BB == 0) |
| 050Bh | LES DI,[DS:5D92h] | as 04FFh |
| 050Fh | CMP byte [ES:DI+0BCh],00h | ZF=1 iff byte==0 |
| 0515h | JNE 051Ah | taken iff !ZF (object.+0BC != 0); else fall to 0517h |
| 0517h | JMP 05CBh | unconditional exit |
| 051Ah..052Bh | MOV AL,imm; PUSH AX (x6) | pushes 1Ch,01h,26h,0Bh,00h,00h; no flags |
| 052Ch..0535h | LEA DI,[BP-9]; PUSH SS; PUSH DI; MOV DI,04F8h; PUSH CS; PUSH DI | dest far ptr SS:BP-9, src far ptr CS:04F8h; no flags |
| 0536h | CALL FAR 0AF8h:0B0Bh | far call (push CS, push 053Bh) |
| 053Bh | CALL FAR 03F1h:02E8h | far call (push CS, push 0540h) |
| 0540h..0547h | LES DI,[DS:5D92h]; MOV [BP-0Ch],DI; MOV [BP-0Ah],ES | saves object far ptr in locals; no flags |
| 054Ah..055Ah | LES DI,[SS:BP-0Ch]; MOV AL,[ES:DI+0BBh]; XOR AH,AH; MOV DI,AX; MOV AL,[DS:DI+286Fh]; XOR AH,AH | byte index = object.+0BB, zero-extended; table lookup; XOR sets flags |
| 055Ch..056Bh | XOR DX,DX; PUSH DX; PUSH AX; XOR AX,AX; PUSH AX; LEA DI,[BP-4]; PUSH SS; PUSH DI; MOV AX,0003h; PUSH AX | 6 arg words (dx=0, table value, ax=0, ss:BP-4, 3); XOR sets flags |
| 056Ch | CALL FAR 0AF8h:1366h | far call (push CS, push 0571h) |
| 0571h..0581h | LES DI,[SS:BP-0Ch]; MOV AL,[ES:DI+0BCh]; XOR AH,AH; MOV DI,AX; MOV AL,[DS:DI+287Dh]; XOR AH,AH | byte index = object.+0BC, zero-extended; table lookup |
| 0583h..0592h | XOR DX,DX; PUSH DX; PUSH AX; XOR AX,AX; PUSH AX; LEA DI,[BP-8]; PUSH SS; PUSH DI; MOV AX,0003h; PUSH AX | 6 arg words (dx=0, table value, ax=0, ss:BP-8, 3) |
| 0593h | CALL FAR 0AF8h:1366h | far call (push CS, push 0598h) |
| 0598h..05A8h | LES DI,[SS:BP-0Ch]; MOV AL,[ES:DI+0BBh]; XOR AH,AH; MOV DI,AX; MOV AL,[DS:DI+286Fh]; PUSH AX | push table value (object.+0BB index) |
| 05A9h..05B9h | LES DI,[SS:BP-0Ch]; MOV AL,[ES:DI+0BCh]; XOR AH,AH; MOV DI,AX; MOV AL,[DS:DI+287Dh]; PUSH AX | push table value (object.+0BC index) |
| 05BAh..05BBh | PUSH CS; CALL NEAR 05D9h | near call with far frame (push CS, push 05BEh) |
| 05BEh..05C6h | MOV AL,1Ch; PUSH AX; MOV AL,01h; PUSH AX; MOV AL,01h; PUSH AX | pushes 1Ch,01h,01h |
| 05C7h..05C8h | PUSH CS; CALL NEAR 0697h | near call with far frame (push CS, push 05CBh) |
| 05CBh..05CEh | MOV SP,BP; POP BP; RETF 0000h | exit |

No signed compare and no sign extension appear (byte loads are zero-extended via XOR AH,AH; the only branches are JE/JNE on ZF). All six callee effects remain host boundaries.

## Callee boundaries (six calls)

| Site | Kind | Target | Arg words pushed by routine | Cleanup (callee return) | Evidence for cleanup |
|---|---|---|---:|---|---|
| 0536h | far | 0AF8:0B0B | 10 (6 scalar + dest SS:BP-9 + src CS:04F8) | RETF 4 (2 words) | `src/recovered/system_string_leaves_cpu.c:50` "MOV DS,DX; RETF 4"; `close_frame` sp += 4 (ip,cs) + 4 |
| 053Bh | far | 03F1:02E8 | 0 new (8 left from 0B0B) | RETF 10h (8 words) | `docs/re/RES_03F1_02E8_IDENTITY.md` "RETF 10h starts at 0364" |
| 056Ch | far | 0AF8:1366 | 6 (dx=0, table value, ax=0, ss:BP-4, 3) | RETF 0Ch (6 words) | `src/recovered/system_str_1366_cpu.c:179` "POP DS; MOV SP,BP; POP BP; RETF 0Ch" |
| 0593h | far | 0AF8:1366 | 6 (dx=0, table value, ax=0, ss:BP-8, 3) | RETF 0Ch (6 words) | same |
| 05BBh | near (far frame) | 03B9:05D9 | 2 (table values from +0BB/+0BC) | RETF 4 (2 words) | `src/recovered/overlay_u3b9_entry6_05d9_cpu.c:180` case 0x0694 `retf 4` |
| 05C8h | near (far frame) | 03B9:0697 | 3 (1Ch,01h,01h) | RETF 6 (3 words) | `src/recovered/batch4c/vm_ovl_03b9_0697_cpu.c:154` `pr_vm_retf(vm, 0x0006u)` |

The 0AF8:0B0B + 03F1:02E8 pair is the SYSTEM string-copy + resident-selector sequence: 0B0B consumes its source pointer (2 words) and leaves the destination pointer plus the six scalar words (8 words) for 02E8. Each of the four other calls cleans its own argument words.

## Paths and call counts

| Path | Condition | Calls |
|---|---|---|
| P1 exit | object.+0BB == 0 (JE taken) | 0 |
| P2 exit | object.+0BB != 0 and object.+0BC == 0 (JNE not taken) | 0 |
| P3 body | object.+0BB != 0 and object.+0BC != 0 (JNE taken) | 6: 0AF8:0B0B, 03F1:02E8, 0AF8:1366, 0AF8:1366, 03B9:05D9, 03B9:0697 |

## Stack balance (body path)

| Point | SP relative to entry (SP0), decimal bytes |
|---|---:|
| entry | SP0 (frame: [SP0]=ret_ip, [SP0+2]=ret_cs) |
| after 04F9h PUSH BP | SP0-2 |
| after 04FAh MOV BP,SP / 04FCh SUB SP,000Ch | SP0-14 (BP = SP0-2) |
| after 052Bh (6 scalar pushes) | SP0-26 |
| after 0535h (dest+src ptr pushes) | SP0-34 |
| at 0536h CALL FAR (after push CS,IP) | SP0-38 |
| after 0B0B RETF 4 | SP0-30 (8 words remain) |
| at 053Bh CALL FAR (after push CS,IP) | SP0-34 |
| after 02E8 RETF 10h | SP0-14 |
| after 056Bh (6 pushes) | SP0-26 |
| at 056Ch CALL FAR (after push CS,IP) | SP0-30 |
| after 1366 RETF 0Ch | SP0-14 |
| after 0592h (6 pushes) | SP0-26 |
| at 0593h CALL FAR | SP0-30 |
| after 1366 RETF 0Ch | SP0-14 |
| after 05B9h (2 pushes) | SP0-18 |
| after 05BAh PUSH CS / 05BBh CALL NEAR (push IP) | SP0-22 |
| after 05D9 RETF 4 | SP0-14 |
| after 05C6h (3 pushes) | SP0-20 |
| after 05C7h PUSH CS / 05C8h CALL NEAR | SP0-24 |
| after 0697 RETF 6 | SP0-14 |
| after 05CBh MOV SP,BP / 05CDh POP BP | SP0 |
| after 05CEh RETF 0000h | SP0+4 |

## Case coverage

The test (`tests/recovered/test_overlay_u3b9_handler_04f9.c`) runs model and lift on identical state with identical callee stubs and compares all 14 CPU fields, full 1 MiB RAM, and the call record (target, CS, IP, SP, all regs, FLAGS, 16 stack words). Cases:

| Case | +0BB | +0BC | FLAGS | Path | Calls |
|---|---|---|---|---|---|
| bb_zero_exit | 00h | 01h | 0202h | JE taken | 0 |
| bc_zero_exit | 01h | 00h | 0202h | JNE not taken | 0 |
| full_01_02 | 01h | 02h | 0202h | body | 6 |
| full_80_ff | 80h | FFh | 0002h | body (SF set) | 6 |
| full_ff_80_dirtyflags | FFh | 80h | 0AD7h | body (SF set, dirty FLAGS) | 6 |
| full_7f_7f | 7Fh | 7Fh | 0206h | body (SF clear boundary) | 6 |

Both sides of both conditional jumps are covered. The byte fields are read as bytes and used as table indexes; the DS lookup tables (`DS:286Fh+i`, `DS:287Dh+i`) are filled with a deterministic pattern so any index-dependent read is pinned by the full-RAM comparison.

## Identity argument (accepted by the VP on PR #2329, 2026-12-22)

Standard: [two-factor identity](REVIEW_LANE_HANDOFF.md#identity-standard-two-factor-adopted-2026-10-20). Body: unit 0x3B9 `[04F9h,05CFh)`, 214 bytes, 92 instructions, SHA-256 `2e59f8da68989b26ba5cb1eecdc1d9a5b481fcb9d81b95411e10edbdfeb17c57` (GAME.OVR file offset 2E5C7h).

**Factor 1, reached from game code.** The entry stub is `03D0:0034` (entry 4; stub offset `20h + 5*4`). Two far calls reach it, each inside a `game_evidenced` caller, and each segment word is in the calling unit's fixup table:

| Caller (`docs/re/function_backlog_reconciliation.csv`) | Caller extent | Call | Relocated segment word |
|---|---|---|---|
| `OVL_006C_33E7`, `game_evidenced` | [33E7h,34DFh) | +340Dh | +3410h |
| `OVL_0077_004A`, `game_evidenced` | [004Ah,050Dh) | +0504h | +0507h |

**Factor 2, operates on documented game state.** The body reads the active character's record itself. It receives no arguments.

| Step | Evidence |
|---|---|
| The pointer | `LES DI,[5D92h]` at +04FFh, +050Bh and +0540h |
| The pointer is documented | [OVL_0023_0239_CPU.md](OVL_0023_0239_CPU.md), the evidence document of credited `OVL_0023_0239`: `DS:[5D92]` is the far pointer to the active character record |
| The record is documented | [DOS_CHARACTER.md](../formats/DOS_CHARACTER.md): 285 bytes, offsets 0 to 11Ch |
| This body dereferences it | reads the bytes at record +0BBh and +0BCh: tests both for zero at +0503h and +050Fh and returns if either is zero, then uses them as indexes into the DS tables at 286Fh and 287Dh (+054Dh..+0581h and +059Bh..+05B5h) |

Supporting only, not relied on: the two table bytes are the arguments of the near call to `03B9:05D9` at +05BBh. Credited `OVL_03B9_05D9` is documented as the game's two-slot portrait bitmap cache loader ([OVL_03B9_05D9_CPU.md](OVL_03B9_05D9_CPU.md)).

Limits: this argument is static. No document names the record bytes +0BBh and +0BCh, and this one does not name them either.

## Limits

- The identity argument above makes no claim about the six callees beyond what their own cited documents say.
- The translation PR (#2329) edited no credit or accounting table. Credit was recorded separately; see Credit evidence.
- Not run on original DOS binaries. No replay evidence.
- All six callees are host stub boundaries in the model and test; their internal behavior is not re-proven here (only their cleanup count and call boundary are used).
- The lift is the oracle. The 10 bytes of the bound from 05CFh to 05D9h are not characterised.
- The bound-span digest is quoted from `docs/re/vm_batch16d_manifest.json`. The body-span digest was also recomputed from GAME.OVR. No original game bytes appear in this document.

## Credit evidence

The strict credit for `OVL_03B9_04F9` rests on the readable-C parity test `poolrad_overlay_u3b9_handler_04f9_tests` (6 cases against the generated lift, comparing registers, FLAGS, 1 MiB of RAM and the call record). Reviewers built ten mutants: nine failed it, and the tenth is equivalent, because it skips a FLAGS update that a later instruction overwrites before anything reads it. The generated `checker` label in `docs/re/credit_evidence_kind.csv` reads `batch16d_vm_insn_audit.py` because that is what the checker registry finds for this id. That audit checks the generated lift against the original instructions. It does not check this hand-written C, so it backs the test's reference and is not itself the backing for this credit.
