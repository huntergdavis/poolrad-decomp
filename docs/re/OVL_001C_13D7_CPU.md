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
