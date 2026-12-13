# OVL_001C_16C9 · composed SURPRISE handler

The private PUSH CS / CALL at U1C +3073 enters GAME.OVR unit 1Ch at +16C9. The executable
extent is [16C9,178F), 198 bytes, 84 instructions through the RETF at +178E. SHA-256
`85c9d34635ee54fac2bcf25953df145e1ba558d9531a88da6375f0f1c1e1b6d8`.
The 210-byte ledger interval includes 12 bytes of Pascal string data up to +179B.
[The bounded model](U1C_SURPRISE_16C9.md) and its tests remain unchanged.

`tools/overlay/emit_ovl001c_16c9.py` generates `src/recovered/overlay_u1c_surprise_16c9_cpu.c`
and its header. The entry `pr_u1c_surprise_16c9_cpu` executes on CPU14 and caller-owned RAM.
Each call pushes the real far return frame, reads its live segment operand and follows a
loaded far JMP. The checker verifies the two media digests, extent, private call, fixups,
stub entries and U9E dice body. The overlay manager itself is outside the fixture.

| Site | Loaded destination | Effect |
|---|---|---|
| 16D2 | 002B:002A → U25:0000 | Load four ECL operands |
| 16E8 | 002B:0025 → U25:0136 | Read the low byte of each slot, in order |
| 172B, 1739 | 00B0:0048 → U9E:0DE3 | Roll 1d6 twice via SYSTEM 11C0 and 120F on live RandSeed |
| 1786 | 002B:0052 → U25:0C77 | Store one word to 6DCB through class 1 and hook 0A74 |

Thresholds are the signed low bytes of s4 + 2 − s1 and s2 + 2 − s3. The second successful
comparison stores 2 even when the first also succeeds and an intermediate assignment wrote 3.
Otherwise the first success stores 1 and neither stores 0. Seed zero rolls 1 then 5.
The wrapped thresholds in the wrap fixture are both 1, so equality gives 1.

## Contract

The same 1 MiB of A20-off RAM carries the loader, slot, dice, store and caller state.
Original code and loaded jumps are immutable. This flat model excludes EGA aperture access
including all indirect pointers. CS, DS and SS initially lie outside 9001h..AFFFh.
SS:SP points at return IP followed by CS. Entry SP ranges from 0C64h to FFFCh inclusive.
The store arrives 14h bytes below entry (saved BP, ten locals, four argument bytes, four
return bytes), so its 0C50h minimum binds. The slot loop makes exactly three backward jumps
on the ordinary disjoint stack and data fixtures. Both dice sites use a count of one.

Null arguments other than the optional diagnostic, wrong size, wrong entry IP and invalid
SP or segment windows are rejected before mutation. Loader budget stops and unexpected
stub entries yield CALLEE. A nested transfer or wrong return CS or IP yields TRANSFER.
Store EXIT and RUNERROR propagate. Stops retain live state, expected continuation and
native status when available. The successful outer RETF clears both site fields.
The constant destination never selects the wall-load route in these cases. The observed
outcomes below do not establish an original EXIT, RUNERROR or nested transfer at this row.

## Reproduction and scope

```sh
python3 -B tools/overlay/emit_ovl001c_16c9.py --check
python3 -B tools/overlay/check_checker_builds.py --require-current-main --execute OVL_001C_16C9
```

`tools/overlay/ovl001c_16c9_cpu_audit.py` uses the shared `u1c_store_oracle.py` service hooks
and the 0234 substrate and C ABI. The original runs relocated U1C, U25, U9E and SYSTEM
instructions. C composes their recovered entries without doubles. The audit traces the
original call count and store arguments, compares final CPU14 including FLAGS, every RAM
byte including stack residue, file state and ordered file and environment logs.
The inherited 3BD:1091 AF rule does not fire here.

25 RETURN cases cover all 84 starts and 8 conditional outcomes, 200 composed calls,
zero flag masks and zero AF splits. Cases include both signs, byte wrap, equality and the
overwritten result, varied seeds, tags and a well-formed string, incoming FLAGS, minimum,
odd and maximum SP. Five atomic refusal checks and a loader-budget stop are C-only probes.
The checker emits its row PASS marker only for a full differential. These supplied states
do not demonstrate arbitrary aliases, malformed strings, native gameplay or device parity.
