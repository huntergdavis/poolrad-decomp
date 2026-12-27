# Readable C, batches 8 and 9

Adds 19 readable DOS16 implementations for existing credited identities (13 A, 6 A-LIMITED). If merged, readability would move from 752 to 771 of the same 771 counted routines. No strict-credit, identity, denominator or Step 2 naming change.

Exact base `72e745306a9046396ee5faf15505cf68717f16c7`. The [combined five-gate record](readable_batch_8_9_gates.csv) binds exact sources, fixtures, measured scope and independent readings.

472/472 matching approved full-state and access-order cases on the combined package (316 returned, 156 stopped); 3271/3291 starts, 441/452 directions, 115/118 refusal sites. Registered stock and the ordered runner checked the same approved fixture bytes. The new `1435` comments were bound separately by removing them and recovering the exact measured source bytes.

| Row | Scope | Cases | Starts | Directions | Refusals |
|---|---|---:|---:|---:|---:|
| `OVL_001C_12C6` | A | 4 | 100/100 | 6/6 | 3/3 |
| `OVL_001C_1435` | A-LIMITED (nonfaulting only) | 47 | 177/177 | 26/26 | 12/12 |
| `OVL_001C_1629` | A | 6 | 55/55 | 6/6 | 5/5 |
| `OVL_0025_1FB1` | A | 32 | 74/74 | 10/10 | 2/2 |
| `OVL_002F_0131` | A | 11 | 68/68 | 10/10 | 1/1 |
| `OVL_0033_0000` | A | 15 | 123/123 | 28/28 | 3/3 |
| `OVL_0033_0D13` | A | 23 | 163/163 | 26/26 | 10/10 |
| `OVL_0033_0E9E` | A | 30 | 323/323 | 36/36 | 12/12 |
| `OVL_0038_0CC3` | A | 20 | 266/266 | 42/42 | 3/3 |
| `OVL_0038_12B2` | A | 60 | 28/28 | 2/2 | 1/1 |
| `OVL_006A_0000` | A | 14 | 121/121 | 24/24 | 1/1 |
| `OVL_006A_1601` | A | 7 | 84/84 | 18/18 | 0/0 |
| `OVL_007F_0294` | A | 46 | 188/188 | 20/20 | 17/17 |
| `OVL_0086_028D` | A | 17 | 165/165 | 10/10 | 9/9 |
| `RES_0464_02A5` | A-LIMITED | 55 | 600/604 | 76/80 | 9/9 |
| `RES_0709_00B7` | A-LIMITED | 14 | 89/89 | 3/4 | 8/8 |
| `RES_0709_01DF` | A-LIMITED | 34 | 403/403 | 51/52 | 4/4 |
| `RES_0709_0768` | A-LIMITED | 36 | 237/246 | 47/50 | 15/16 |
| `RES_0899_0104` | A-LIMITED (entry only) | 1 | 7/14 | 0/2 | 0/2 |

## Exact limits

### RES_0464_02A5 — 600/604 starts, 76/80 directions, 9/9 refusals

| Gap | Scope reason |
|---|---|
| start `0300` | Not reached by this argument: `02F9 XOR AX,AX` and the fresh unsigned compare at `02FB` make `02FE JBE` take `0303`, rather than fall through to the jump at `0300`. |
| start `031D` | Not reached by this argument: `0316 XOR AX,AX` and the fresh unsigned compare at `0318` make `031B JBE` take `0320`, rather than fall through to the jump at `031D`. |
| start `0623` | Not reached by this argument: `061C XOR AX,AX` and the fresh unsigned compare at `061E` make `0621 JBE` take `0626`, rather than fall through to the jump at `0623`. |
| start `0640` | Not reached by this argument: `0639 XOR AX,AX` and the fresh unsigned compare at `063B` make `063E JBE` take `0643`, rather than fall through to the jump at `0640`. |
| direction `02FE:fallthrough` | Not reached by this argument: unsigned zero is at most the word read by `02FB CMP`, so `02FE` takes the branch to `0303`. |
| direction `031B:fallthrough` | Not reached by this argument: unsigned zero is at most the word read by `0318 CMP`, so `031B` takes the branch to `0320`. |
| direction `0621:fallthrough` | Not reached by this argument: unsigned zero is at most the word read by `061E CMP`, so `0621` takes the branch to `0626`. |
| direction `063E:fallthrough` | Not reached by this argument: unsigned zero is at most the word read by `063B CMP`, so `063E` takes the branch to `0643`. |

No missing refusal; both `counted-27` generic coverage failure and the exact proposed named starts remain separate.

### RES_0709_0768 — 237/246 starts, 47/50 directions, 15/16 refusals

The pinned entry-path argument uses `0914 JG` as the sole ingress to `0919`. `0939 CMP` repeats the signed comparison with all four values unchanged, so `093B JNE` goes to `0955`. There is no intervening write, push, callback or changed base, and no other ingress into the listed block through `0952` in the reviewed body.

| Gap | Scope reason |
|---|---|
| start `093D` | Not reached by this argument: the fresh comparison at `0939` is unequal after taking `0914 JG`, so `093B` does not fall through to the load at `093D`. |
| start `0941` | Not reached by this argument: the `093B` fallthrough to `093D` is not reached, so its successor at `0941` does not clear AH on this path. |
| start `0943` | Not reached by this argument: the skipped `093D` path cannot proceed through `0941` to the `DI` index copy at `0943`. |
| start `0945` | Not reached by this argument: `093B` takes `0955`, so the skipped index copy at `0943` does not lead to the byte comparison at `0945`. |
| start `094A` | Not reached by this argument: the byte comparison at `0945` belongs to the skipped `093B` fallthrough, so the second conditional at `094A` is not reached. |
| start `094C` | Not reached by this argument: `094A` is on the skipped block, so its space-case fallthrough cannot reach `094C` to decrement the end index. |
| start `0950` | Not reached by this argument: the skipped `094C` decrement cannot flow into the `PUSH BP` at `0950`. |
| start `0951` | Not reached by this argument: the skipped `0950 PUSH BP` does not lead to `0951 PUSH CS`. |
| start `0952` | Not reached by this argument: the skipped argument and segment pushes at `0950/0951` do not reach the `06A7` call at `0952`. |
| direction `093B:fallthrough` | Not reached by this argument: the strict greater comparison required by `0914` stays unequal at the fresh `0939 CMP`, so `093B JNE` takes `0955`. |
| direction `094A:taken` | Not reached by this argument: `094A` itself is not reached, so its hypothetical nonspace branch to `0955` remains unobserved. |
| direction `094A:fallthrough` | Not reached by this argument: `094A` itself is not reached, so its hypothetical space-case fallthrough to `094C` remains unobserved. |
| call `0952` | Not reached by this argument: the original `06A7` call at `0952` is inside the skipped path after `093B`; observed `06A7` calls at other sites do not cover it. |
| refusal `0952` | Not reached by this argument: there is no event at `0952` in this scope to request a refusal, so neither a successful call nor refusal there is measured. |

Keep the original `text-union-27` generic OPEN receipt and the older invalid input outside the approved fixture. No claim about other entries, asynchronous mutations, real callees, or composed rendering.

### RES_0899_0104 — entry only

From entry 0899:0104, after frame setup, the unconditional jump at 010A transfers to 011E, skipping the block at 010C–011D on this path.

Unrun starts: `010C 0111 0113 0115 0116 0119 011C`. Neither `0113:fallthrough` nor `0113:taken` ran; both calls and refusals `010C` and `0116` stay open. Both call encodings remain declared in the full fixture. No proof about other entries, exemption, or generic full-body coverage claim.

### OVL_001C_1435 — nonfaulting domain only

There are no missing conditional directions (26/26). At both selector calls the comments disclose: “divisor 0 (empty party): original raises the divide error, C continues; not modelled, see dos16.h”. The existing shared DIV warning remains.

- `6BA7` reaches `DIV CX` at `15A1`; with `CX=0`, original raises divide error, while C would continue to write MEAN and attempt `13D7` at `15A8`.
- `6C1B` reaches `DIV CX` at `161B`; with `CX=0`, original raises divide error, while C would continue to write MEAN and attempt `13D7` at `1622`.

The compared domain excludes **all** `CX=0` at either DIV, including an empty party and byte-count wrap to zero. No fault parity, invented open direction or logic change. The explicit `domain_exclusion` is retained in both ledgers. Fault fidelity is tracked by #2449.

### Common-original hand comparisons

For the hand rows, legacy machine C and readable C each matched the **same original on identical cases and observation boundaries**. This is not a direct comparison of the two C implementations. Both models used flat RAM and stubbed call/port effects; no composed-callee or real EGA hardware parity.

- `00B7:011A:taken` remains open. The reading explains the unsigned zero comparison; that is not an execution claim.
- `01DF:0595:taken` remains open on the stock fixture; the synthetic stack-alias observation is not stock coverage.

## Inputs, verification and review

Only the three approved grid fixtures use the existing per-fixture 30,000-instruction `long_run` allowance, each with its original reason. No global limit, checker behavior or proved-unreachable table changed.

12B2 includes the 60 retained archived matches; old ordinals 9, 19, 29, 39, 49 and 59 requested a stop on a no-call path, and 40 encountered an original unmapped read. Those cases and both 0899 metadata negatives stay archived, not added or retested. The invalid 0768 archived negative and the two older 1FB1 inputs also stay separate. No additional cases or game media are included.

For the three named rows the exact returning-path scope passes; generic, partial, extra, stale, and mixed-proved-unreachable variants reject. No generic receipt is reclassified as full coverage.

Local checks: per-row registered stock and ordered comparisons, named-scope controls, DOS16 forms and checker unit tests, readable-count and UNKNOWN-name unit tests, all regenerated table checks, and CMake configuration with one object rule per new source. UNKNOWN names were regenerated from the post-#2448 base. Scoped reads are evidence, not the two independent PR reviews. No full build, hosted CI result, live gameplay, composed runtime or credit award is claimed.
