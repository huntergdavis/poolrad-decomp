# Resident 0464:15C7 bitmap and mask mirror

The independently entered routine occupies loaded offsets `[15C7,1951)`, with 340 decoded instructions and an outer `RETF 8` at `194E`. The corresponding owner-media extent is `START.EXE [5C40,5FCA)`, SHA-256 `fe2f8cb886b0d49c54e3de46eb0db3aa01fda4a9b42c5cb3d9b39038ad5294f7`. See [near-only identity](NEAR_ONLY_GAME_SEGMENT_IDENTITY.md#res_0464_15c7) for game ownership and ingress. Sheep Recall 37482 records the earlier translation precedent. This implementation uses the pinned owner media and existing raw-CPU emitter pattern.

The loaded far frame holds IP, CS, destination offset and segment, and source offset and segment. The model uses ordinary 1 MiB A20-off RAM with EGA detached. Callers supply a compatible loaded code image, valid object and stack windows, and a loop budget. SYSTEM Move uses the recovered `1685` frame interface, and the bit-reversal branch uses the recovered `1484` frame interface. Near calls into `1509` and `1596` execute private instruction translations with their original far-shaped frames.

Twelve owner-host Unicorn comparisons run the original through its outer
`RETF 8` with modes 0, 1 and 2 and masks absent and present, null source
or destination, the unsupported-mode return, and zero-width objects in
each supported mode. The checker pins the outer return address and
stack cleanup and compares all 14 modeled CPU words, raw FLAGS, and
every byte of 1 MiB RAM. Per-case guards verify early-return
instructions and original dependency counts. The oracle runs original
Move and transform bodies, with no synthetic returns or masked bits.

The checker disassembles the pinned parent and requires the exact set of
339 reachable starts out of 340. The sole exclusion is +165B. At +1654,
`XOR AX,AX` sets AX to zero. At +1656, the original compares AX with an
unsigned word. The `JBE` at +1659 always takes the branch because zero
is at most any unsigned word. The fall-through +165B is unreachable.

The fixtures use immutable loaded code, disjoint off-screen records, and
ordinary nonwrapping stack windows. They leave native activation, planar
aperture behavior, intermediate FLAGS, and other stack or object alias
configurations unverified.

Run the registered proof with `python3 tools/overlay/res0464_mirror_15c7_cpu_audit.py --unicorn`. The same six-source build and public symbol binding run without media under `--compile-only`. The per-target call counts are checked for recovered `1484`, private `1509`, private `1596` and SYSTEM Move.

The configured project maintainer placeholder represents the sole Writer lane pending verification of author attribution before release. The two private transforms carry zero separate credit. Accounting and census remain parked.
