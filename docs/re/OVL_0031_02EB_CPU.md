# OVL_0031_02EB · composed candidate check over a target row

GAME.OVR unit 31h reaches +02EB from two PUSH CS / near CALL sites, +04EB and +062F. The private span [02EB,03E4) holds
249 bytes and 97 instructions through RETF 8 at +03E1. SHA-256
`c6410b03d993facb4cc30e6546eac412fdc2626170a39d262380ac69b856df0a`. Its three far calls carry the unit's relocations at
+0338, +0352 and +0358.

`tools/overlay/emit_ovl0031_02eb.py` generates `src/recovered/overlay_u31_candidate_any_02eb_cpu.c` and its header from the
original bytes. The flag helpers follow `emit_ovl001c_0234.py` verbatim, and `--check` compares byte for byte. The entry
`pr_u31_candidate_any_02eb_cpu` works directly on CPU14 and live RAM. It composes four merged callees:
- U5E +1BF8, through stub `0068:0061`;
- U86 +0729, through stub `0096:002F`;
- the resident RES_00BA:2433, by a direct far call;
- U31 +0255, at its PUSH BP / PUSH CS / near CALL.

* Row r = [BP+8] and level = [BP+6]. If `DS:[3207h+16r]` is below the level, the result is 0.
* If r = 3, U5E +1BF8 (neighbour selection) runs on the far record [BP+0Ah] into a stack local. A nonzero AL makes the
  result 1. Otherwise, for r ≠ 3, a zero `DS:[3208h+16r]` makes the result 1.
* Otherwise U86 +0729 (argument r) computes a value. RES_00BA:2433 is called with that value and the far record, and it
  publishes slot IDs at DS:6DE4; its count goes to [BP-6].
  - A count of 0 gives result 0.
  - A zero `DS:[3209h+16r]` gives result 1.
  - Otherwise, for each listed slot, U31 +0255 runs at that slot's `DS:5F27/5F28` cell. The first nonzero AL gives
    result 0, and all clear gives result 1.

## Proven infeasible outcome

**+0386 → +03D7 is unreachable.**
- +035D `CMP BYTE [BP-6],0` / +0361 `JBE 03DB` leaves only a nonzero count past +0361.
- +037B `MOV AL,[BP-6]` / +037E `MOV [BP-8],AL` copies it, and +0363..+037E write neither byte.
- So at +0381 `MOV AL,1` / +0383 `CMP AL,[BP-8]` / +0386 `JA 03D7`, "1 > [BP-8]" cannot hold.

The checker declares this one outcome, `INFEASIBLE` in `ovl0031_02eb_cpu_audit.py`, and checks two things standalone:
- the edge is never observed;
- every original arrival at +0386, 24 in the registered case set, has [BP-8] ≥ 1.

The VP accepted it subject to review (2026-12-13).

## Contract and limits

The entry models immutable loaded code and ordinary 1 MiB A20-off RAM. Every overlay unit it reaches is resident behind
an `EA` stub. The slot records, the far record argument and every callee's world exclude the EGA aperture. CS, DS and SS
start outside 9001h..AFFFh.

SS:SP addresses return IP and CS, then the level, the row and the far record. SP must lie in [00C4h,FFF4h]:
- RES_00BA:2433's 00B0h entry floor, 14h below entry, is the binding minimum;
- U31 +0255 needs 00BCh, and U5E +1BF8 needs 0040h;
- the twelve-byte entry frame must not wrap.

Bad entry arguments are rejected atomically. Stops:
- a callee stop or a malformed loaded stub is CALLEE;
- a nested transfer or a wrong return is TRANSFER;
- the back-edge is bounded by `max_loopbacks` (LIMIT).

## Reproduction

```sh
python3 -B tools/overlay/emit_ovl0031_02eb.py --check
python3 -B tools/overlay/check_checker_builds.py --require-current-main --execute OVL_0031_02EB
```

`tools/overlay/ovl0031_02eb_cpu_audit.py` builds on the registered U31 +0255 checker's world. That world loads the
original image at base 0, U31, U3C2 and U3C6, with the DS row tables and slot records. The checker adds U5E and U86 with
loaded `EA` stubs for every entry of U5E, U86, U3C2 and U3C6. The far record argument is slot 1's record. Row-3 cases
plant U5E +1BF8's object list, occupancy and slot fields, following that body's own checker fixture.

The checker verifies:
- both media digests, the body digest and extent;
- the calls and their relocations, the two near callers, and the stub entries.

It compares original relocated code with composed C:
- CPU14 including raw FLAGS;
- 1 MiB RAM including all stack bytes;
- the composed call count.

Fixtures cover:
- the level gate and the row flag;
- row-3 neighbour selection with and without a hit;
- 2433 with no slots, opposing slots and mixed slots;
- the zero-radius path, the +0255 early exit and the all-clear loop;
- FLAGS and the stack endpoints.

38 cases agree on the supplied states. Coverage is 97/97 instruction starts, and 19/19 conditional outcomes plus 1 proven
infeasible, with 103 composed calls and zero flag masks. C-only checks are five atomic refusal probes and a 2433 budget
probe. Filtered runs do not print a full row PASS marker.

## Identity under the two-factor standard

This uses the standard in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md#identity-standard-two-factor-adopted-2026-10-20).
Citations are file:line at fb442ec3.

1. **Reached from game code.** The near CALLs at +04EB and +062F lie inside the verified ledger extents of
   `OVL_0031_03E4` [03E4,0545) and `OVL_0031_0545` [0545,0675) (`overlay_function_ledger.csv:144-145`). Both are
   `game_evidenced` (`overlay_classification.csv:144-145`). The near-call clause is `REVIEW_LANE_HANDOFF.md:60-62`.
2. **Operates on documented game state.** The body reads:
   - the row table `DS:3207/3208/3209 + 16r`, whose `3209h` byte is documented by the credited `OVL_0031_0255`
     (`U31_CANDIDATE_CHECK_0255_CPU.md:56`; `strict_full_c_addresses.csv:42`);
   - the slot list `DS:6DE4` published by the credited RES_00BA_2433 (`RES_00BA_TARGET_FILTER_2433_CPU.md:19`;
     `strict_full_c_addresses.csv:326`);
   - the slot origin table `DS:5F27/5F28` (`U33_CELL_CLAIM_1434.md:30`).

   It passes the far record to the credited `OVL_005E_1BF8` and `OVL_0086_0729` (`strict_full_c_addresses.csv:138, 201`).

What is not argued: the meaning of the row table's 3207h and 3208h bytes, or the identity of 03E4 and 0545 beyond
their classification.
