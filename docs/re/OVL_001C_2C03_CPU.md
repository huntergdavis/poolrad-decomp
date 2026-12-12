# OVL_001C_2C03 · composed party record search

A private PUSH CS / CALL at U1C +3158 enters GAME.OVR [2C03,2CCF). The 204 bytes
decode to 74 instructions ending at RETF +2CCE. SHA-256
`fcb6c2c304bd02708141d6cc162e03b0e8d911e240d9291b07f61f02f0067c5a`.

`tools/overlay/emit_ovl001c_2c03.py` generates `src/recovered/overlay_u1c_record_search_2c03_cpu.c`
and its header. The entry `pr_u1c_record_search_2c03_cpu` uses the following loaded U25 calls.

| Sites | Stub → destination | Original effect |
|---|---|---|
| 2C0C | 002B:002A → 0000 | Load three ECL operands |
| 2C14 | 002B:0025 → 0136 | Keep the low byte of slot 1 as key |
| 2C24, 2C34 | 002B:004D → 06AF | Read two destinations and keep only their low bytes |
| 2CB5, 2CC6 | 002B:0052 → 0C77 | Store the index then the number of records processed |

The original initializes the index to 1 and record counter to zero. The word pair at
DS:5D96 is a far list head. The byte at BP−8, or entry SS:[SP−10], is **read before
initialization**. A null head or a nonzero incoming byte skips the scan and stores 1 then 0.
The C model reads that byte directly from RAM.

With a non-null head and a zero byte, the inner loop compares record[17h + index] to
the key. It examines indices 1 through 52h inclusive. A first match preserves the index.
A miss at 52h changes it to FFh. Both exits set BP−8 to 1, follow the +104h/+106h far
link and increment the record count. Even with a non-null next link, the flag stops a
second scan. The result therefore reflects at most one record. Destination high bytes
are discarded before zero extension. Only class 4 is reachable, including B8h and B9h.
Aliased destinations see the second store last.

## Contract and limits

Original immutable code, loaded far JMPs, 1 MiB of ordinary A20-off RAM and no EGA
aperture access, including indirect pointers. CS, DS and SS start outside 9001h..AFFFh.
Return IP and CS start at SS:SP. Initial SP in [0C64h,FFFCh] leaves 0C50h for the first
store after saved BP, ten locals, four argument bytes and the far return. Bad entry arguments
are rejected atomically. A loader budget stop or wrong stub yields CALLEE. Nested transfers
and wrong returns yield TRANSFER. Store EXIT and RUNERROR propagate. Stops retain live
state with the continuation and native status when available. RETF clears the site.

## Reproduction

```sh
python3 -B tools/overlay/emit_ovl001c_2c03.py --check
python3 -B tools/overlay/check_checker_builds.py --require-current-main --execute OVL_001C_2C03
```

`tools/overlay/ovl001c_2c03_cpu_audit.py` checks the two media digests, body hash, caller,
fixups and loaded entries. Through `u1c_store_oracle.py` and the 0234 substrate it compares
the original against real composed C for CPU14 including raw FLAGS, all 1 MiB RAM including
stack bytes, stop, file state and ordered file and environment logs. Inputs include zero
and nonzero incoming stop bytes, null and non-null links, first and last hits, misses,
wrapped pointers, varied slot tags, aliased stores, FLAGS and stack endpoints.
Loaded jumps substitute for the overlay manager. The supplied states do not demonstrate
native gameplay, EGA, arbitrary aliasing or real execution of exceptional store stops.

25 RETURN cases agree on the supplied states. Coverage reached 74/74 instruction starts
and 10/10 conditional outcomes with 150 real composed calls, zero flag masks and
zero AF splits. Five atomic refusal probes and one loader budget stop are C-only checks.
Filtered runs do not print a full row PASS marker.
