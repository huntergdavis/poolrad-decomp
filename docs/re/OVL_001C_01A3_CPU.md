# OVL_001C_01A3 · composed ECL arithmetic handler (ADD, SUBTRACT, DIVIDE, MULTIPLY)

U1C +2F70 calls +01A3 with PUSH CS and a near CALL. The private GAME.OVR span
[01A3,0234) contains 145 bytes and 57 instructions through RETF at +0233. SHA-256
`32f04c0374596652b532b94da3cd8eddfaa90108b8b3b7ed9f754c7591aa7707`.
[The bounded arithmetic model](U1C_ARITH_01A3.md) remains unchanged.

`tools/overlay/emit_ovl001c_01a3.py` generates `src/recovered/overlay_u1c_arith_01a3_cpu.c`
and its header. The entry `pr_u1c_arith_01a3_cpu` works directly on CPU14 and live RAM.

* At 01AC the loaded 002B:002A jump leads to U25:0000 to load three operands.
* Calls at 01BE (twice, loop counter [BP-7] = 1, 2) use 002B:0025 → U25:0136 for the full
  16-bit slot values, stored at [BP-6] and [BP-4].
* At 01DE 002B:004D → U25:06AF returns the destination word from DS:7088 and DS:7048.
* The opcode latch DS:6F7F selects 4 ADD (v1 + v2), 5 SUBTRACT (v2 − v1), 6 DIVIDE (v1 / v2,
  DX = 0, unsigned) or 7 MULTIPLY (AX of v1 × v2). Any other latch stores the never-written
  stack word [BP-9].
* At 022B 002B:0052 → U25:0C77 stores the result through the existing 0C77 classifier and class-1
  0A74 hook on live state.
* A zero divisor raises #DE at the DIV (+0210). The original vectors INT 0 to runtime error 200;
  the C reports DIVIDE with CS:IP at the DIV, the CPU and RAM as they are, and no store.

DIV is emitted by the `DivEmitter` subclass in the emitter, after the emit_ovl03bd_0e08.py precedent.
Flags are kept on DIV and on #DE, which the original matches on every case. The undefined-flag
report is pinned: SHL at 01CB (A, never observed), MUL at 021F (SZAP, live into the 0C77 call;
`mul16` pins the Unicorn MULW result as for 0234) and DIV at 0210 (all six, live into the 0C77 call).

## Contract and limits

The entry models loaded far jumps with immutable code and ordinary 1 MiB A20-off RAM.
All pointers, including indirect windows, exclude the EGA aperture.
CS, DS and SS start outside 9001h..AFFFh. SS:SP addresses the return IP followed by CS.
SP in [0C64h,FFFCh] leaves the store's 0C50h minimum after saved BP, ten local bytes,
four argument bytes and a four-byte far frame. Bad entry arguments are rejected atomically.
An unexpected loaded jump or loader budget stop yields CALLEE. Nested transfers and wrong
returns yield TRANSFER. Store EXIT and RUNERROR propagate. A stopped call retains the
live CPU and RAM and its continuation and native status when available. RETF clears the site.
DIVIDE does not model the runtime-error-200 halt that follows the original INT 0.

## Reproduction

```sh
python3 -B tools/overlay/emit_ovl001c_01a3.py --check
python3 -B tools/overlay/check_checker_builds.py --require-current-main --execute OVL_001C_01A3
```

`tools/overlay/ovl001c_01a3_cpu_audit.py` uses `u1c_store_oracle.py` and the 0234 fixture ABI.
The checker verifies both media digests, extent, caller, stub entries and relocation words.
It compares original relocated code with composed C, including stop, CPU14 and raw FLAGS,
1 MiB RAM including all stack bytes, file state and ordered file and environment logs.
Original store arguments are checked against an independent restatement of the arithmetic:
all four operations on seven boundary pairs (wrap, v2 − v1 order, unsigned divide, low-word
multiply), zero divisors, four out-of-range latches with a planted [BP-9] word, byte literals,
variable operands, a destination aliasing an operand, all store classes, FLAGS and the stack endpoints.
Loaded jumps replace overlay loading. This supplied-state experiment does not establish
native gameplay, EGA, or the runtime-error-200 halt after #DE.

52 cases agree on the supplied states: 50 RETURN and 2 DIVIDE. Coverage reached 57/57 instruction
starts and 10/10 conditional outcomes with 258 real composed calls, zero flag masks and
zero AF splits. Five atomic refusal probes and one loader budget stop are C-only checks.
Filtered runs do not print a full row PASS marker.
