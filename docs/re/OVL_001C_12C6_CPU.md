# OVL_001C_12C6 · composed ECL PARTY STRENGTH handler

U1C +3038 calls +12C6 with PUSH CS and a near CALL. The private GAME.OVR span
[12C6,13D7) contains 273 bytes and 100 instructions through RETF at +13D6. SHA-256
`d05d638ad745ffead625d9983e1ad6751d0ce20254c40cef299403b7fad18058`.
[The bounded party-strength model](U1C_PARTY_STRENGTH_12C6.md) remains unchanged.

`tools/overlay/emit_ovl001c_12c6.py` generates `src/recovered/overlay_u1c_party_strength_12c6_cpu.c`
and its header. The entry `pr_u1c_party_strength_12c6_cpu` works directly on CPU14 and live RAM.

* At 12CF the loaded 002B:002A jump leads to U25:0000 to load the one operand.
* The head is the offset and segment at DS:5D96 and DS:5D98. Either nonzero word continues the walk.
  Each node reads bytes a = +11B, b = +111, c = +110, d = +9B and e = +96 through ES:DI.
  b above 3Ch becomes b − 3Ch, else 0; c above 27h becomes c − 27h, else 0 (unsigned `jbe`).
  w = 8d + 5c + 5b + a + 4e in 16 bits (at most 5370), then `cwd` and `div cx` with CX = 10.
  The low byte of the quotient is added to the byte sum [BP-6], which wraps.
  The links are words at +104 and +106. Each effective offset wraps at 16 bits.
* At 13BD 002B:004D → U25:06AF returns the destination word from DS:7086 and DS:7046.
* At 13CE 002B:0052 → U25:0C77 stores the zero-extended sum through the existing 0C77
  classifier and class-1 0A74 hook on live state.

DIV is emitted by the `DivEmitter` subclass, after the emit_ovl03bd_0e08.py precedent. With a
constant divisor of 10 and DX = 0 it cannot fault; the generated DIVIDE status is unreachable here.
The undefined-flag report is pinned: seven SHL producers and the DIV, none observed.

## Contract and limits

The original traversal has no cycle check. The chain must terminate for this call to return.
The entry models loaded far jumps with immutable code and ordinary 1 MiB A20-off RAM.
All pointers, including the party records and indirect windows, exclude the EGA aperture.
CS, DS and SS start outside 9001h..AFFFh. SS:SP addresses the return IP followed by CS.
SP in [0C66h,FFFCh] leaves the store's 0C50h minimum after saved BP, twelve local bytes,
four argument bytes and a four-byte far frame. Bad entry arguments are rejected atomically.
An unexpected loaded jump or loader budget stop yields CALLEE. Nested transfers and wrong
returns yield TRANSFER. Store EXIT and RUNERROR propagate. A stopped call retains the
live CPU and RAM and its continuation and native status when available. RETF clears the site.
The list walk's back-edge is bounded by the store environment's max_loopbacks (LIMIT).

## Reproduction

```sh
python3 -B tools/overlay/emit_ovl001c_12c6.py --check
python3 -B tools/overlay/check_checker_builds.py --require-current-main --execute OVL_001C_12C6
```

`tools/overlay/ovl001c_12c6_cpu_audit.py` uses `u1c_store_oracle.py` and the 0234 fixture ABI.
The checker verifies both media digests, extent, caller, stub entries and relocation words.
It compares original relocated code with composed C, including stop, CPU14 and raw FLAGS,
1 MiB RAM including all stack bytes, file state and ordered file and environment logs.
Original stores are checked against an independent restatement of the per-node formula:
empty and one-node lists, both thresholds on each side, single-field nodes, rounding, a sum
that wraps, a 32-node chain, zero offset, wrapped fields and links, all store classes,
FLAGS and the stack endpoints.
Loaded jumps replace overlay loading. This supplied-state experiment does not establish
native gameplay, EGA or cyclic termination.

30 RETURN cases agree on the supplied states. Coverage reached 100/100 instruction starts
and 6/6 conditional outcomes with 90 real composed calls, zero flag masks and zero AF splits.
Five atomic refusal probes are C-only checks. 12C6 loads one operand, so the shared loader-budget
probe (budget 1) cannot stop; the checker keeps a local copy of `u1c_store_oracle.differential`
that replaces only that probe with a loaded-stub refusal probe (corrupted 002B:002A stub: CALLEE,
one call, CS:IP at the stub, continuation after the first far call). The shared module is unchanged.
Filtered runs do not print a full row PASS marker.
