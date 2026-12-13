# OVL_001C_13D7 · composed nested store procedure of +1435

U1C +1435 calls +13D7 three times with PUSH BP, PUSH CS and a near CALL (+1532, +15A8, +1622).
The private GAME.OVR span [13D7,1435) contains 94 bytes and 32 instructions through RETF 2 at +1432.
SHA-256 `4557b520d71ca57dcc67d14a3f92549dd275dfc0ac4307e95b202c7f7f06c7dc`.
[The bounded store-four model](U1C_STORE_FOUR_13D7.md) remains unchanged.

`tools/overlay/emit_ovl001c_13d7.py` generates `src/recovered/overlay_u1c_store_frame_13d7_cpu.c`
and its header. The entry `pr_u1c_store_frame_13d7_cpu` works directly on CPU14 and live RAM.

* The one argument at [BP+6] is the caller's BP (a Pascal static link). Through SS:[link−k] the body
  makes four 002B:0052 → U25:0C77 store calls, each pushing a destination word and then a value:
  (word −13h, byte −11h), (word −15h, byte −10h), (word −17h, byte −0Fh), zero-extended, and
  (word −19h, byte −0Ah) sign-extended by CBW.
* The existing 0C77 classifier and class-1 0A74 hook run on live state. RETF 2 drops the link.

## Contract and limits

The entry models loaded far jumps with immutable code and ordinary 1 MiB A20-off RAM.
All pointers, including indirect windows, exclude the EGA aperture.
CS, DS and SS start outside 9001h..AFFFh. SS:SP addresses the return IP, CS and the static link.
SP in [0C5Ah,FFFCh] leaves the store's 0C50h minimum after saved BP, the two 0C77 arguments and
its four-byte far frame. Bad entry arguments are rejected atomically. An unexpected loaded jump
yields CALLEE. Nested transfers and wrong returns yield TRANSFER. Store EXIT and RUNERROR
propagate. A stopped call retains the live CPU and RAM and its continuation and native status
when available. RETF 2 clears the site.

## Reproduction

```sh
python3 -B tools/overlay/emit_ovl001c_13d7.py --check
python3 -B tools/overlay/check_checker_builds.py --require-current-main --execute OVL_001C_13D7
```

`tools/overlay/ovl001c_13d7_cpu_audit.py` uses `u1c_store_oracle.py` and the 0234 fixture ABI.
Two oracle functions are local copies with stated changes only: the source check accepts the three
nested PUSH CS / CALL sites and the final RETF 2, and the C-only loader-budget probe (13D7 makes no
loader call) is replaced by a loaded-stub refusal probe on the first 0C77 call. The shared module is unchanged.
The checker verifies both media digests, extent, callers, stub entries and relocation words.
It compares original relocated code with composed C, including stop, CPU14 and raw FLAGS,
1 MiB RAM including all stack bytes, file state and ordered file and environment logs.
Original store arguments are checked in order against an independent restatement, including
sign extension of the fourth value, aliased destinations, all store classes, a distant and a
wrapped static link, FLAGS and the stack endpoints.
Loaded jumps replace overlay loading. This supplied-state experiment does not establish
native gameplay or EGA.

15 RETURN cases agree on the supplied states. Coverage reached 32/32 instruction starts (the body
has no conditional branch) with 60 real composed calls, zero flag masks and zero AF splits.
Five atomic refusal probes and one loaded-stub refusal probe are C-only checks.
Filtered runs do not print a full row PASS marker.

## Identity under the two-factor standard (batch 3, FORM 2)

Drafted by the Researcher (2026-12-13T02:41Z); added by the batch-3 integrator. Every file:line citation below was
re-checked at main `66b7db8cc2777922b69d6e19f66869020b7607b5`; the batch grant appends rows, so they do not move.

This uses the standard in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md#identity-standard-two-factor-adopted-2026-10-20)
(`docs/re/REVIEW_LANE_HANDOFF.md:56-64`). That standard asks for a call site inside game code, and a subject that is
documented game state.

1. **Reached from game code: three near calls inside a game_verified caller's verified extent.**
   - All three callers are in `OVL_001C_1435`, which `docs/re/overlay_classification.csv:36` classifies as
     `game_verified` (`verified`, globals `party;slot_hi;slot_lo;slot_tag`).
   - Its ledger extent is `[1435,1629)`, a bound of 500 bytes and 177 instructions ending in `retf`
     (`docs/re/overlay_function_ledger.csv:36`).
   - The three sites are `PUSH BP; PUSH CS; CALL 13D7` at +1530/+1531/+1532, +15A6/+15A7/+15A8 and +1620/+1621/+1622.
     All of them lie inside that extent.
   - `docs/re/overlay_function_ledger.csv:35` records `near_called = 3` for `0x1c:0x13d7` and no other caller. The
     standard's near-call clause applies: a near call has no segment word, and the site must lie inside the caller's
     verified extent (`REVIEW_LANE_HANDOFF.md:60-62`, ruling i19576).
   - This basis is the caller's **classification**, not a credit. `OVL_001C_1435` is strict-credited on main
     (batch 2, PR #2234; evidence `0d2990db`, `docs/re/strict_full_c_addresses.csv:354`).
   - The checker's local `_source_nested` re-derives all three call sites from the original bytes. Run
     `ovl001c_13d7_cpu_audit.py` at `2fc37a19` and it checks
     `callers == [0x1532, 0x15A8, 0x1622]`.

2. **Operates on documented game state.** The pushed static link is 1435's BP. 13D7 dereferences it, at
   `SS:[link-13h..-0Ah]`, to read the caller's four destination words and four result bytes
   (`docs/re/OVL_001C_13D7_CPU.md:11-13` at `2fc37a19`). It then **writes** them into the ECL variable store
   through the credited ECL store word `OVL_0025_0C77`:
   - `docs/re/strict_full_c_addresses.csv:342`;
   - `docs/re/OVL_0025_0C77_CPU.md:1-6`: "ECL store word", called with (address `[BP+8]`, value `[BP+6]`) and
     far-called from 35 sites, among them the U1C ECL interpreter.
   - The destination words come from the credited `OVL_0025_06AF` (`docs/re/strict_full_c_addresses.csv:23`).
     1435 obtained them from operands 3 to 6.
   - The values are aggregates over the party chain:
     - the chain is headed at `DS:5D96`, the party head (`docs/re/DRIVER_INTERNAL_CLASS.md:161`;
       `docs/re/U1C_PARTY_STRENGTH_12C6.md:17`);
     - it is linked through character `+104/+106`, which is VERIFIED as `next_character_pointer`
       (`docs/formats/DOS_CHARACTER_EDITOR_LAYOUT.csv:31`);
     - on the selector-0 path the result comes from the character `+7F/+81` sidecar pointer, VERIFIED as
       `runtime_pointer_07f` (`docs/formats/DOS_CHARACTER_EDITOR_LAYOUT.csv:12`), through the credited
       `RES_00BA_2199` (`docs/re/strict_full_c_addresses.csv:281`; `docs/re/RESIDENT_SIDECAR_LOOKUP.md`).
   - So the body's subject is the ECL variable store, which is game state, and the values it writes are documented
     party-record aggregates.
   - The body *uses* the passed state: it dereferences the static link and performs the store. It does not just
     forward a pointer.

What is not argued:
- the meaning of the four statistics, or of character bytes +79 and +11C. +11C is `unknown_11c_11c` in
  `DOS_CHARACTER_EDITOR_LAYOUT.csv:40`, and +79 has no layout row.
- 13D7's identity apart from its one caller.
- That a caller other than 1435 could reach it. The census, `function_backlog_reconciliation.csv:35`, lists
  `near_called=3`, and those three are all in 1435.

Grant shape (batch 3):
- a `reviewed_function_identities.csv` row for `OVL_001C_13D7` with `evidence_doc` `docs/re/OVL_001C_13D7_CPU.md`;
- `review_pr` = the batch-3 PR, whose two exact-SHA reviewers judge this argument (the evidence itself merged in #2234);
- `reviewed_commit` = the batch-3 commit that adds this section (form 2);
- body SHA-256 `4557b520d71ca57dcc67d14a3f92549dd275dfc0ac4307e95b202c7f7f06c7dc`, 94 bytes;
- 1435 is strict on main (batch 2), so the strict row lands in the same grant: strict +1 and identities +1.
