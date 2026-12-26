**46 of 46 complete trees run end to end.**

# Complete call trees run end to end through the dispatcher

**Generated** by `tools/integration/trees.py --write`; do not edit by hand. The run is `tests/integration/run_trees.c`, one process per root and scenario. Data: [trees_results.json](trees_results.json). Context: [CALLS.md](CALLS.md).

## What the number says

- **46 of 46** (the headline): a tree is complete when every routine it can reach is a credited routine with shared-machine C, or a Turbo Pascal runtime routine with a pr_vm body (infrastructure, not verified, no credit) whose own calls stay inside those bodies. Of the 29 trees that need no runtime body at all, 29 are in the set and 29 ran.
- **28 of 28** of the roots that call something at all ran end to end; the other 18 are leaves.
- **33 of 46** ran with every routine of the static tree actually called in at least one scenario (the union of the scenarios that returned). This is the stronger number: the rest took a short path and left part of their tree unused.
- **Correction to the 47 of earlier reports** (47 with the runtime bodies registered): 1 of them touches a runtime body that jumps or calls out of the 50 bodies, so their tree is not complete. They were run too and are listed last. `OVL_006C_0000` reaches `RES_0AF8_0254`: jump out of the body to 0AF8:00E2.
- "Ran end to end" means: in at least one of the scenarios the root returned through the dispatcher, and every nested call came back to its pushed CS:IP with the caller's BP and SP past the return address and the RETF argument bytes. It shows that the entry table, the load map, the stub resolution and the call and return conventions hold together. **It does not show that the values are right.**

## Inputs (what was NOT reused)

- Each root ran in 4 scenarios on 1 MiB of synthetic memory: scenario 0 all zeroes with all-zero registers; scenarios 1 to 3 fill all memory and the registers from a fixed xorshift seed. DS and SS are fixed, the stack is clean, the return address is a fixed far address. No game data.
- **Recorded cases were not reused.** Only 3 of the roots (`RES_00BA_08EF`, `RES_00BA_10AD`, `RES_0464_007B`) have a case file in `tests/recovered/dos16_cases`. Those cases hold seeds and pokes only; the checker builds the rest from the original code image and compares with an emulator on it, so they cannot be replayed on synthetic memory without the game. The other roots (pr_vm) have per-routine tests with their own harness, but no shared case format.
- Because the inputs are garbage, many routines take one short path. The table lists the callees each root actually called against the static tree. A better input set (per root) is the next step to make "ran" mean "ran meaningfully".

## Table

Columns: **Static nodes / depth**: routines reachable in the tree and its longest chain (root = 1; `cycle` when calls recurse). **Scen.**: scenarios that returned of those run. **Calls / depth**: the most calls and the deepest nesting seen in one returned scenario. **Callees**: distinct routines called in a returned scenario, of the static tree. **RT**: the tree calls the runtime (calls to unverified bodies in the best run).

| Root | RT | Static nodes | Static depth | Scen. | Calls | Depth | Callees | Result |
| --- | :-: | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| `OVL_0025_06FB` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `OVL_0025_12FB` | yes (0) | 5 | 2 | 3/4 | 2 | 2 | 1/5 | ran through; scenario 1 stopped: STOP: OVL_0025_12FB (pr_vm) returned status 2 at 2300:133D. Call chain: root > OVL_0025_12FB. |
| `OVL_007D_02F2` | - | 0 | 1 | 2/4 | 1 | 1 | 0/0 | ran through; scenario 2 stopped: STOP: OVL_007D_02F2 (pr_vm) returned status 2 at 2E00:0387. Call chain: root > OVL_007D_02F2. |
| `OVL_009E_0DE3` | yes (494) | 2 | 3 | 4/4 | 495 | 3 | 2/2 | ran through |
| `OVL_03C2_0000` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `OVL_03C2_002E` | yes (6441) | 1 | 2 | 2/4 | 6442 | 2 | 1/1 | ran through; scenario 1 stopped: STOP: OVL_03C2_002E (pr_vm) returned status 2 at 3500:00B1. Call chain: root > OVL_03C2_002E. |
| `OVL_03C2_01A0` | - | 1 | 2 | 4/4 | 3 | 2 | 1/1 | ran through |
| `OVL_03C2_02CC` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `OVL_03C2_0422` | - | 3 | 3 | 4/4 | 363 | 3 | 3/3 | ran through |
| `OVL_03C2_057B` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `OVL_03C2_0909` | yes (0) | 8 | 4 | 4/4 | 906 | 2 | 3/8 | ran through |
| `OVL_03C6_0000` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `OVL_03C6_0068` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `OVL_03C6_04BE` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `OVL_03C6_06E9` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `OVL_03C6_0BE7` | - | 1 | 2 | 4/4 | 2 | 2 | 1/1 | ran through |
| `OVL_03C6_0C0F` | - | 1 | 2 | 4/4 | 2 | 2 | 1/1 | ran through |
| `OVL_03C6_0C37` | - | 1 | 2 | 4/4 | 2 | 2 | 1/1 | ran through |
| `OVL_03C6_0C5F` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `OVL_03CE_00F1` | yes (0) | 2 | 3 | 3/4 | 2 | 2 | 1/2 | ran through; scenario 0 stopped: STOP: RES_0464_08D4 (pr_vm) returned status 2 at 0464:0AE0. Call chain: root > OVL_03CE_00F1 > RES_0464_08D4. |
| `RES_00BA_0000` | - | 4 | 3 | 4/4 | 5 | 3 | 4/4 | ran through |
| `RES_00BA_01FB` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `RES_00BA_0282` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `RES_00BA_03A0` | - | 2 | 3 | 4/4 | 3 | 3 | 2/2 | ran through |
| `RES_00BA_08EF` | yes (8) | 9 | 4 | 3/4 | 11 | 4 | 7/9 | ran through; scenario 0 stopped: STOP: RES_0AF8_1254 (pr_vm) returned status 2 at 0AF8:1288. Call chain: root > RES_00BA_08EF > RES_00BA_1037 > RES_0AF8_1366 (infrastructure |
| `RES_00BA_0973` | yes (4) | 7 | 4 | 3/4 | 7 | 4 | 5/7 | ran through; scenario 0 stopped: STOP: RES_0AF8_1254 (pr_vm) returned status 2 at 0AF8:1288. Call chain: root > RES_00BA_0973 > RES_00BA_1037 > RES_0AF8_1366 (infrastructure |
| `RES_00BA_0BB8` | - | 10 | 4 | 1/4 | 10 | 4 | 7/10 | ran through; scenario 1 stopped: STOP: RES_00BA_0BB8 (pr_vm) returned status 2 at 00BA:0C89. Call chain: root > RES_00BA_0BB8. |
| `RES_00BA_1037` | yes (3) | 3 | 3 | 3/4 | 4 | 3 | 3/3 | ran through; scenario 0 stopped: STOP: RES_0AF8_1254 (pr_vm) returned status 2 at 0AF8:1288. Call chain: root > RES_00BA_1037 > RES_0AF8_1366 (infrastructure, not verified)  |
| `RES_00BA_10AD` | yes (3) | 3 | 3 | 3/4 | 4 | 3 | 3/3 | ran through; scenario 0 stopped: STOP: RES_0AF8_1254 (pr_vm) returned status 2 at 0AF8:1288. Call chain: root > RES_00BA_10AD > RES_0AF8_1366 (infrastructure, not verified)  |
| `RES_00BA_10E6` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `RES_00BA_1168` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `RES_00BA_11EA` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `RES_00BA_1282` | - | 1 | 2 | 4/4 | 2 | 2 | 1/1 | ran through |
| `RES_00BA_1325` | - | 1 | 2 | 4/4 | 2 | 2 | 1/1 | ran through |
| `RES_00BA_13AB` | - | 1 | 2 | 4/4 | 2 | 2 | 1/1 | ran through |
| `RES_00BA_1816` | yes (1) | 5 | 4 | 1/4 | 3 | 3 | 2/5 | ran through; scenario 1 stopped: STOP: bad return. RES_00BA_1816 came back to DA22:09FC BP=3565 SP=FF0A; the original returns to 7000:0100 BP=1234 SP=FF0A. Call chain: root  |
| `RES_00BA_2199` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `RES_00BA_2E03` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `RES_0464_007B` | yes (1) | 1 | 2 | 4/4 | 2 | 2 | 1/1 | ran through |
| `RES_0464_08D4` | yes (0) | 1 | 2 | 3/4 | 1 | 1 | 0/1 | ran through; scenario 0 stopped: STOP: RES_0464_08D4 (pr_vm) returned status 2 at 0464:0AE0. Call chain: root > RES_0464_08D4. |
| `RES_0464_0D71` | yes (2) | 2 | 2 | 4/4 | 3 | 2 | 1/2 | ran through |
| `RES_0464_1951` | yes (0) | 1 | 2 | 4/4 | 1 | 1 | 0/1 | ran through |
| `RES_0464_1B52` | yes (3) | 2 | 2 | 4/4 | 4 | 2 | 1/2 | ran through |
| `RES_0709_00A0` | - | 0 | 1 | 4/4 | 1 | 1 | 0/0 | ran through |
| `RES_0709_01DF` | yes (0) | 1 | 2 | 4/4 | 1 | 1 | 0/1 | ran through |
| `RES_0709_0626` | yes (1) | 3 | 3 | 4/4 | 2 | 2 | 1/3 | ran through |
| `OVL_006C_0000` (not complete) | yes (0) | 4 | 4 | 0/4 | 0 | 0 | 0/4 | STOPPED: STOP: unknown target. RES_0AF8_0254 jumped (tail jump, no return to it; the original returns to 2B00:00D4) to 0AF8:00E2, Turbo Pascal SYSTEM runtime (library, outside the 771); no recovered C routine  |

## Stops

All 188 runs (roots x scenarios): bad-return 3, callee-failed 14, returned 167, unknown-target 4.

Why the others stopped (counted per run, not per root):

- 14 x step budget of 1,048,576 ran out (a loop on garbage data)
- 4 x jump out of a runtime body to an address with no routine
- 3 x bad return (stack or BP changed; garbage pointer writes are the likely cause, not examined)

Roots that never returned in any scenario, by kind: unknown-target 1.
