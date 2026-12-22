# U2F routine: readable handler at +0000h

`pr_u2f_handler_0000` is a hand-written translation of the 122 bound bytes at U2F `[0000h,007Ah)` (122 code bytes, reachable end 007Ah, RETF 0000h). Identity and credit: see the Identity argument and Credit evidence sections. The machine lift `pr_vm_body_ovl_002f_0000` (`src/recovered/batch16a/vm_ovl_002f_0000_cpu.c`, registered in `src/recovered/batch16a_vm_reg.c:67`) is the oracle, not the credited body.

The routine is a far proc (RETF 0000h, no argument cleanup). It allocates 6 local bytes (`SUB SP,0006h`). It has one conditional branch (JZ at 000Dh) and four far calls. The 0006h-003Fh path is a loop (000Dh not taken enters the body; 003Fh jumps back to 0006h). The 0041h path is the exit (000Dh taken).

## Premise gate (read-only, origin/main 75c73d704ffbe331489bb17888a6b40c010fb275)

- `git ls-tree -r --name-only origin/main | grep -i -E "002f|u2f[_.]"`: `docs/re/U2F_BANDAGE_0FFF_CPU.md`, `docs/re/U2F_PARTY_PICK_0131.md`, `docs/re/U2F_RECORD_LINK_CLEAR_122B.md`, `docs/re/U2F_SPEED_10F6_CPU.md`, `include/poolrad/recovered/overlay_u2f_bandage_0fff_cpu.h`, `include/poolrad/recovered/overlay_u2f_party_pick_0131.h`, `include/poolrad/recovered/overlay_u2f_record_link_clear_122b.h`, `include/poolrad/recovered/overlay_u2f_speed_10f6_cpu.h`, `src/recovered/batch16a/vm_ovl_002f_0000_cpu.c` (lift only), `src/recovered/batch16a/vm_ovl_002f_007a_cpu.c` (lift, different routine), other 002F lifts, `src/recovered/overlay_u2f_bandage_0fff_cpu.c`, `src/recovered/overlay_u2f_party_pick_0131.c`, `src/recovered/overlay_u2f_record_link_clear_122b.c`, `src/recovered/overlay_u2f_speed_10f6_cpu.c`, and U2F 122B tests/tools. No hand file for 002F:0000.
- `git grep -n -i -E "u2f[a-z_0-9]*_0000|002f[:_ ]*0?0000" origin/main -- src include tests ':!src/recovered/batch*' ':!include/poolrad/batch*'`: no matches (exit 1). No hand model of 002F:0000 outside the batch lift.
- `git branch -a | grep -i -E "u2f|002f"`: `pm/account-u2f-122b` only. `git diff --name-only $(git merge-base pm/account-u2f-122b origin/main) pm/account-u2f-122b` is empty (branch is merged; no 0000 files). No remote branch matches. No `free/u2f-0000` branch existed.
- Credit tables: `docs/re/function_backlog_reconciliation.csv:126` is `OVL_002F_0000,overlay,0x2f:0x0000,0x2f:0x0000,callable,...,near_called=1,game_evidenced,unknown,disassembled,...,0,B,near_called=1` (no model, no credit). `docs/re/credit_evidence_kind.csv` has only `OVL_002F_0131` and `OVL_002F_122B` for unit 002F. `docs/re/strict_full_c_addresses.csv` and `docs/re/reviewed_function_identities.csv` have no 002F:0000 row.
- `gh pr list -R huntergdavis/poolrad-decomp --state all --search "002f 0000"`: #2264 and #2265 (batch/lift tooling, MERGED), plus unrelated #402/#1510/#870/#847/#1199. No hand-model PR for 002F:0000.

## Open point (1): return kind

The backlog row says `near_called=1` (the only caller is `src/recovered/batch16a/vm_ovl_002f_007a_cpu.c:266`: `pr_vm_call_near(vm, 0x012Du, 0x0000u)` at case 012Ah). The 007A caller pushes `CS` at 0129h (`pr_vm_push16(vm, vm->cpu.cs);`, same file line 260-262) before the near call. `pr_vm_call_near` (`src/vm/pr_vm.c:828-843`) pushes only the return IP (`pr_vm_push16(vm, return_ip)`) and does not push CS. The stack at 002F:0000 entry is therefore `[caller CS, return IP 012Dh]` (2 words, 4 bytes of linkage), with no argument bytes.

The lift ends at case 0079h (`src/recovered/batch16a/vm_ovl_002f_0000_cpu.c:176-179`): `pr_vm_retf(vm, 0x0000u); return PR_VM_OK;`. `pr_vm_retf` (`src/vm/pr_vm.c:909-915`) pops IP then CS then adds `pop_bytes` (0000h) to SP. This consumes exactly the 2-word far-style return address the caller constructed. The caller pushes 0 argument bytes; the pushed CS is linkage for the RETF, not an argument. The final return sees the caller's return address (012Dh, caller CS).

## Open point (2): callee cleanup (callee own return, file:line)

| Callee | Own return (evidence) | Cleanup | Call site 1 (loop, 002Dh -> 0032h) | Call site 2 (exit, 004Dh -> 0052h) |
|---|---|---:|---|---|
| `0AF8h:0254h` | `src/vm/pr_borland_rtl.c:565` case 0265h ends `pr_vm_retf(vm, 0x0006u);` in `pr_vm_body_res_0af8_0254` (body 521-583, entry 0254h, reachable_end 026Eh, 26 code B). Registered `src/vm/pr_borland_rtl.c:5991` as `{ "RES_0AF8_0254", 0x0AF8u, 0x0254u, 26u, 6u, pr_vm_body_res_0af8_0254 }`. Callee reads arg word at `[BP+6]` and far ptr at `[BP+8]` (LES CX,off / ES,seg) then calls near 03D3h. | 6 bytes (3 words) | pushes `[6DBDh]` (seg), `[6DBBh]` (off), `0013h` (imm) then CALL FAR; callee pops arg=`0013h` at `[BP+6]`, far ptr off=`[6DBBh]` at `[BP+8]`, far ptr seg=`[6DBDh]` at `[BP+Ah]` | pushes `[6718h]` (seg), `[6716h]` (off), `04E9h` (imm) then CALL FAR; callee pops arg=`04E9h` at `[BP+6]`, far ptr off=`[6716h]` at `[BP+8]`, far ptr seg=`[6718h]` at `[BP+Ah]` |

| Callee | Own return (evidence) | Cleanup | Call site (005Fh -> 0064h) |
|---|---|---:|---|
| `0464h:2595h` | `include/poolrad/recovered/resident_0464_bitmap_release_2595_cpu.h:14` states "Original [2595,2632): far Pascal pointer-to-pointer argument, RETF4." Model `src/recovered/resident_0464_bitmap_release_2595_cpu.c:96-99` ends with `mov sp,bp; pop bp;` then reads far return and sets `sp += 8u` (RETF 4). No VM-lift registration row for `0464u,2595u` was found (`git grep -n -i -E "0464[_:]2595|res_0464_2595|0x2595" origin/main -- src include docs/re tools` shows docs/model/header/manifests, no `*_reg.c` VM entry); the hand model is the callee evidence. | 4 bytes (1 far ptr) | pushes `DS` (seg), `DI=6E36h` (off) then CALL FAR; callee pops far ptr off at `[BP+6]`, far ptr seg at `[BP+8]` |

| Callee | Own return (evidence) | Cleanup | Call site (0064h -> 0069h) |
|---|---|---:|---|
| `03E0h:002Fh` (stub -> `03C6h:0105h`) | `src/vm/pr_borland_rtl.c:395` maps `{ 0x03E0u, 0x002Fu, 0x03C6u, 0x0105u }`. Target model `src/recovered/overlay_u3c6_0105_cpu.c:322-325` ends `c->bp = pop16(&m); return retf(&m, 0u, 0x0126u); /* +0126 retf */` (RETF 0000h). | 0 bytes | CALL FAR 03E0h:002Fh with no args pushed |

None of these callees reads or writes the globals stored by this routine (`6DBBh`, `6DBDh`, `6716h`, `6718h`, `6B84h`, `6B86h`) by those addresses in their own code on main (checked: `pr_vm_body_res_0af8_0254` body, `resident_0464_bitmap_release_2595_cpu.c`, `overlay_u3c6_0105_cpu.c`).

## Stack balance

Entry SP is `SP0` (caller far return frame at `[SS:SP0]` = ret IP, `[SS:SP0+2]` = ret CS, placed by 007A `PUSH CS` + near call).

- 0000h PUSH BP: SP = SP0-2.
- 0001h MOV BP,SP: BP = SP0-2.
- 0003h SUB SP,0006h: SP = SP0-8 (6-byte local frame, BP-6..BP-1).

Loop body (each iteration, when JZ not taken):
- 0021h PUSH [6DBDh], 0025h PUSH [6DBBh], 002Ch PUSH AX: SP = SP0-14.
- 002Dh CALL FAR pushes CS,IP: SP = SP0-18. 0AF8:0254 RETF 6 pops CS,IP and 6 arg bytes: SP = SP0-8.
- 0038h/003Bh store to globals, 003Fh JMP 0006h: SP remains SP0-8.

Exit path (JZ taken):
- 0041h PUSH [6718h], 0045h PUSH [6716h], 004Ch PUSH AX: SP = SP0-14.
- 004Dh CALL FAR pushes CS,IP: SP = SP0-18. 0AF8:0254 RETF 6: SP = SP0-8.
- 005Dh PUSH DS, 005Eh PUSH DI: SP = SP0-12.
- 005Fh CALL FAR pushes CS,IP: SP = SP0-16. 0464:2595 RETF 4: SP = SP0-8.
- 0064h CALL FAR pushes CS,IP: SP = SP0-12. 03E0:002F RETF 0: SP = SP0-8.

- 0076h MOV SP,BP: SP = BP = SP0-2.
- 0078h POP BP: SP = SP0, BP restored.
- 0079h RETF 0000h: pops ret IP and ret CS. SP = SP0+4.

Final state: CS:IP = caller return, SP = SP0+4. The stack is balanced.

## Branch coverage

| Branch | Lift evidence | Direction / pass | Case | OR arithmetic (offset [6DBBh] OR segment [6DBDh] = result, ZF) | Calls / what pins it |
|---|---|---|---|---|---|
| 000Dh JZ 0041h (`pr_cc_e(&vm->cpu) ? 0x0041u : 0x000Fu`, lift case 000Dh) | ZF from OR AX,[6DBDh] at 0009h (lift case 0006h loads AX=[6DBBh], case 0009h ORs AX with [6DBDh]) | taken (ptr null) | `zero_ptr_exit_jz_taken` | pass 1: 0000h OR 0000h = 0000h, ZF=1, JZ taken | 3 calls (exit path only: 0AF8:0254 exit, 0464:2595, 03E0:002F); no loop 0AF8:0254 call recorded. |
| 000Dh JZ 0041h (`pr_cc_e(&vm->cpu) ? 0x0041u : 0x000Fu`, lift case 000Dh) | ZF from OR AX,[6DBDh] at 0009h | not taken, not taken, taken | `two_iterations_then_exit_jz_not_taken_then_taken` | pass 1: 1000h OR 2000h = 3000h, ZF=0, JZ not taken; pass 2: 3000h OR 4000h = 7000h, ZF=0, JZ not taken; pass 3: 0000h OR 0000h = 0000h, ZF=1, JZ taken | 5 calls (2 loop 0AF8:0254 + 0AF8:0254 exit + 0464:2595 + 03E0:002F); call[0] sees args `0013h,1000h,2000h` and locals `3000h,4000h`; call[1] sees args `0013h,3000h,4000h` and locals `0000h,0000h`; call[2] sees `6DBB=0000h 6DBD=0000h`. |
| 000Dh JZ 0041h (`pr_cc_e(&vm->cpu) ? 0x0041u : 0x000Fu`, lift case 000Dh) | ZF from OR AX,[6DBDh] at 0009h | not taken (offset zero, segment nonzero), then taken | `offset_zero_seg_nonzero_jz_not_taken` | pass 1: 0000h OR 2000h = 2000h, ZF=0, JZ not taken; pass 2: 0000h OR 0000h = 0000h, ZF=1, JZ taken | 4 calls (1 loop 0AF8:0254 + 0AF8:0254 exit + 0464:2595 + 03E0:002F); pins that a zero offset with a nonzero segment is not treated as null (segment word must be ORed). |
| 000Dh JZ 0041h (`pr_cc_e(&vm->cpu) ? 0x0041u : 0x000Fu`, lift case 000Dh) | ZF from OR AX,[6DBDh] at 0009h | not taken (offset nonzero, segment zero), then taken | `offset_nonzero_seg_zero_jz_not_taken` | pass 1: 0600h OR 0000h = 0600h, ZF=0, JZ not taken; pass 2: 0000h OR 0000h = 0000h, ZF=1, JZ taken | 4 calls (1 loop 0AF8:0254 + 0AF8:0254 exit + 0464:2595 + 03E0:002F); pins that a nonzero offset with a zero segment is not treated as null (offset word must be ORed). Node is at 0000h:0600h (phys 000600h), next-pointer words at 0000h:0604h/0606h (phys 000604h-000607h), above the real-mode IVT (000000h-0003FFh) and below DS globals (016716h-016DBDh, DS=1000h) and SS stack (0301F0h-030224h, SS=3000h, SP=0220h); no overlap with IVT, stack, globals, or code on the model side (explicit phys() addressing) or lift side (pr_vm_rd16/pr_vm_wr16 linear addressing; lift executes as C switch, not RAM). |
| 000Dh JZ 0041h (`pr_cc_e(&vm->cpu) ? 0x0041u : 0x000Fu`, lift case 000Dh) | ZF from OR AX,[6DBDh] at 0009h | not taken (both nonzero), then taken | `one_iteration_both_nonzero_jz_not_taken` | pass 1: 0200h OR 5000h = 5200h, ZF=0, JZ not taken; pass 2: 0000h OR 0000h = 0000h, ZF=1, JZ taken | 4 calls (1 loop 0AF8:0254 + 0AF8:0254 exit + 0464:2595 + 03E0:002F); one-iteration case with both pointer words nonzero and a null next pointer, values different from `two_iterations_then_exit_jz_not_taken_then_taken`. |
| 000Dh JZ 0041h (`pr_cc_e(&vm->cpu) ? 0x0041u : 0x000Fu`, lift case 000Dh) | ZF from OR AX,[6DBDh] at 0009h | not taken, not taken (offset zero, segment nonzero next pointer), taken | `second_pass_offset_zero_seg_nonzero` | pass 1: 0100h OR 2000h = 2100h, ZF=0, JZ not taken; pass 2: 0000h OR 5000h = 5000h, ZF=0, JZ not taken; pass 3: 0000h OR 0000h = 0000h, ZF=1, JZ taken | 5 calls (2 loop 0AF8:0254 + 0AF8:0254 exit + 0464:2595 + 03E0:002F); node A next pointer is 5000h:0000h (segment 5000h, offset 0000h) so the second pass must loop again, ending at node B next pointer 0000h:0000h. |

## Per-call coverage

| Call | Lift offsets (args/call) | Callee | Pushed words (stack at callee entry) | Case(s) and captured call-boundary values that pin this call |
|---|---|---|---|---|
| 1 (loop) | 0021h push [6DBDh], 0025h push [6DBBh], 0029h-002Ch AX=0013h push, 002Dh CALL FAR 0AF8:0254 ret 0032h | 0AF8h:0254h RETF 6 | `[SP+0]=0032h [SP+2]=caller CS [SP+4]=0013h [SP+6]=ptr off [SP+8]=ptr seg` | `two_iterations_then_exit_jz_not_taken_then_taken` call[0]: sees `0013h,1000h,2000h`, globals `6DBB=1000h 6DBD=2000h`, locals `BP-4=3000h BP-2=4000h` (node A next). call[1]: sees `0013h,3000h,4000h`, globals `6DBB=3000h 6DBD=4000h` (stored after call[0]), locals `BP-4=0000h BP-2=0000h`. Distinct args/locals pin each iteration and the 0038h/003Bh stores. |
| 2 (exit) | 0041h push [6718h], 0045h push [6716h], 0049h-004Ch AX=04E9h push, 004Dh CALL FAR 0AF8:0254 ret 0052h | 0AF8h:0254h RETF 6 | `[SP+0]=0052h [SP+2]=caller CS [SP+4]=04E9h [SP+6]=6716h value [SP+8]=6718h value` | `zero_ptr_exit_jz_taken` call[0]: sees `04E9h,1234h,5678h`, globals `6716=1234h 6718=5678h`. `two_iterations_then_exit_jz_not_taken_then_taken` call[2]: sees `04E9h,AA02h,BB02h` (the values call[1]'s stub wrote to 6716h/6718h over the initial `4321h,8765h`), globals `6DBB=0000h 6DBD=0000h` proving loop stores completed. |
| 3 (exit) | 005Ah DI=6E36h, 005Dh PUSH DS, 005Eh PUSH DI, 005Fh CALL FAR 0464:2595 ret 0064h | 0464h:2595h RETF 4 | `[SP+0]=0064h [SP+2]=caller CS [SP+4]=6E36h [SP+6]=DS` | `zero_ptr_exit_jz_taken` call[1]: sees `6E36h,1000h`, globals `6716=0000h 6718=0000h` proving 0054h/0057h stores happened after call[0]. `two_iterations_then_exit_jz_not_taken_then_taken` call[3]: sees `6E36h,1000h`, globals `6716=0000h 6718=0000h`. |
| 4 (exit) | 0064h CALL FAR 03E0:002F ret 0069h | 03E0h:002Fh RETF 0 (stub -> 03C6h:0105h) | `[SP+0]=0069h [SP+2]=caller CS` (no args) | `zero_ptr_exit_jz_taken` call[2]: sees no args, globals `6B84=1111h 6B86=2222h` (stub scribble from call[1], proving 006Fh/0072h not yet stored). `two_iterations_then_exit_jz_not_taken_then_taken` call[4]: sees no args, globals `6B84=1111h 6B86=2222h` (stub scribble from call[3]). Full RAM compare pins final `6B84h=0034h, 6B86h=0096h+load_base`. |

## Every-store placement

- `[BP-4]` / `[BP-2]` (001Bh/001Eh): stored before each loop call from `ES:[DI+4]` / `ES:[DI+6]`; read after the call at 0032h/0035h. Initial RAM fill is A5h so locals start as A5A5h (different from stored values). Case 2 records locals at call[0] as `3000h,4000h` and at call[1] as `0000h,0000h`.
- `[6DBBh]` / `[6DBDh]` (0038h/003Bh): stored after each loop call from locals. Call[0] stub scribbles them to `DEADh/BEEFh`; call[1] entry records `3000h/4000h` proving the store happened. Call[1] stub scribbles to `CAFEh/BABEh`; call[2] entry records `0000h/0000h`.
- `[6716h]` / `[6718h]` (0054h/0057h): stored after exit call 0AF8:0254 with XOR-zeroed AX. Initial values are nonzero (`1234h/5678h`, `4321h/8765h`). The exit 0AF8:0254 stub scribbles them to `AAAAh/BBBBh`; the next call record shows `0000h/0000h`.
- `[6B84h]` / `[6B86h]` (006Fh/0072h): stored after 03E0:002F. The 03E0:002F stub scribbles them to `3333h/4444h`; final full RAM compare requires `0034h` and `0096h+load_base`.

## Byte-argument / signed-boundary notes

- Byte-argument rule: no `MOV AL,imm; PUSH AX` pattern exists in this routine. The pushed immediate args are full-word loads (`MOV AX,0013h` at 0029h; `MOV AX,04E9h` at 0049h).
- Signed-boundary rule: no signed compare and no sign extension exist in this routine. The only conditional branch is JZ (000Dh) after OR (unsigned zero test). No CBW/CWD/IMUL/IDIV/SAR/JL/JG.

## Test

`tests/recovered/test_overlay_u2f_handler_0000.c` runs the model and the lift on identical RAM/CPU state with the same callee stubs and compares all registers, FLAGS, SP, full 1 MiB RAM, and the call sequence (target, CS, IP, SP, AX, DX, FLAGS, 8 stack words, globals, locals) on both sides. 6 cases.

- `zero_ptr_exit_jz_taken`: `6DBBh/6DBDh` null, JZ taken immediately, 3 exit-path calls.
- `two_iterations_then_exit_jz_not_taken_then_taken`: two-node chain (`2000h:1000h` -> `4000h:3000h` -> `0000h:0000h`), JZ not taken twice then taken, 5 calls.
- `offset_zero_seg_nonzero_jz_not_taken`: `6DBBh=0000h`, `6DBDh=2000h`, node at 2000h:0000h with null next pointer, 1 loop call + 3 exit calls (4 calls). OR pass 1: 0000h OR 2000h = 2000h, ZF=0.
- `offset_nonzero_seg_zero_jz_not_taken`: `6DBBh=0600h`, `6DBDh=0000h`, node at 0000h:0600h with null next pointer, 1 loop call + 3 exit calls (4 calls). OR pass 1: 0600h OR 0000h = 0600h, ZF=0. Node placed at phys 000600h (above IVT 000000h-0003FFh, below globals/stack) as documented in the coverage table.
- `one_iteration_both_nonzero_jz_not_taken`: `6DBBh=0200h`, `6DBDh=5000h`, node at 5000h:0200h with null next pointer, 1 loop call + 3 exit calls (4 calls). OR pass 1: 0200h OR 5000h = 5200h, ZF=0.
- `second_pass_offset_zero_seg_nonzero`: `6DBBh=0100h`, `6DBDh=2000h`, node A at 2000h:0100h with next pointer 5000h:0000h (segment 5000h, offset 0000h), node B at 5000h:0000h with null next pointer, 2 loop calls + 3 exit calls (5 calls). OR pass 1: 0100h OR 2000h = 2100h, ZF=0; pass 2: 0000h OR 5000h = 5000h, ZF=0.

## Identity argument (accepted by the VP on PR #2327, 2026-12-22)

Standard: [two-factor identity](REVIEW_LANE_HANDOFF.md#identity-standard-two-factor-adopted-2026-10-20). Body: unit 0x2F `[0000h,007Ah)`, 122 bytes, 41 instructions, SHA-256 `fdce1e6abc47a3a33254aa35f5dfa90b48ea6d3f115226c55fd7dc50c5241249` (GAME.OVR file offset 9807h).

**Factor 1, reached from game code.** `OVL_002F_007A` makes the call: `PUSH CS` at +0129h, then a near `CALL 0000h` at +012Ah. The site is inside that caller's extent `[007Ah,0131h)` (183 bytes, 66 instructions, contiguous decode). `docs/re/function_backlog_reconciliation.csv` classes `OVL_002F_007A` as `game_evidenced`. The call is near, so it has no segment word to relocate.

**Factor 2, operates on documented game state.** The body releases the map grid and clears its pointer:

| Step | Evidence |
|---|---|
| The grid is allocated and its pointer stored | Unit 0x33 +12A1h..+12ADh: `MOV AX,04E9h`, `PUSH AX`, `CALL FAR 0AF8:023F`, then AX to `DS:6716h` and DX to `DS:6718h` |
| The structure is documented | [U33_CLIPPED_WRITER_0221.md](U33_CLIPPED_WRITER_0221.md), the evidence document of credited `OVL_0033_0221`: 1,257 (`04E9h`) bytes, seven header bytes plus 50*25 cells, game-owned. Credited `OVL_0033_0E9E` reads the same grid ([U33_GRID_BANDS_0E9E.md](U33_GRID_BANDS_0E9E.md)) |
| This body releases the same allocation | +0041h..+004Dh pushes `[6718h]`, `[6716h]` and the same size `04E9h`, then calls `0AF8:0254` (SYSTEM FreeMem, `system_freemem_0254_cpu`) |
| This body then clears the pointer | +0052h..+0057h stores zero to `DS:6716h` and `DS:6718h` |

The body itself reads and writes the documented pointer; it does not only forward an argument.

Supporting only, not relied on: the loop at +0006h..+003Fh frees 13h-byte nodes from the list at `DS:6DBBh`, following the link at node +4. [OVL_0038_0CC3_CPU.md](OVL_0038_0CC3_CPU.md) edits the same list, but no document defines it.

Limits: this argument is static. It names the grid only as the cited documents do. It makes no claim about the callees `0464:2595` and `03E0:002F`, or about the procedure pointer stored at `DS:6B84h`.

## Limits

Round 1 missed that the null test OR was not pinned: the two original cases used an all-zero pointer and a both-nonzero pointer, so a mutant that tested only the offset word (or only the segment word) passed both. Round 2 fixes this with half-zero pointer cases (offset zero/segment nonzero and offset nonzero/segment zero, on the first pass and on a next-pointer pass) that force the OR to consume both words.

No other routine is claimed. The lift is the oracle. Scope against `origin/main`: this row adds the model, its header, the parity test, this document and the CMakeLists entries for them. It does not change the lift or any credit/accounting table.

## Credit evidence

The strict credit for `OVL_002F_0000` rests on the readable-C parity test `poolrad_overlay_u2f_handler_0000_tests` (6 cases against the generated lift, comparing registers, FLAGS, 1 MiB of RAM and the call record). Four mutants built in review all failed it. The generated `checker` label in `docs/re/credit_evidence_kind.csv` reads `batch16a_vm_insn_audit.py` because that is what the checker registry finds for this id. That audit checks the generated lift against the original instructions. It does not check this hand-written C, so it backs the test's reference and is not itself the backing for this credit.
