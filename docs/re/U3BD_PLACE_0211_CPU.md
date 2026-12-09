# U3BD +0211: view-piece placement composed with the real U40C +015D

`pr_u3bd_place_0211_bus_cpu`
([source](../../src/recovered/overlay_u3bd_place_0211_cpu.c),
[contract](../../include/poolrad/recovered/overlay_u3bd_place_0211_cpu.h))
runs the existing raw caller model ([U3BD_PLACE_0211.md](U3BD_PLACE_0211.md),
whose callback API is unchanged) with a fixed private adapter that executes
the strict tile callee [OVL_040C_015D](OVL_040C_015D_CPU.md) on the same bus,
CPU and RAM. No caller callback is accepted, so no callee result is guessed.

## Original span

| Item | Value |
| --- | --- |
| Span | U3BD `[0211,031F)`, GAME.OVR file `[2EB08,2EC16)` |
| Size | 270 bytes, 108 instructions, sole exit `+031C RETF 8` |
| SHA-256 | `b4b09f211e63b7db646d1ba6c81681fd7111fec7955ab99c01db3d3a91397e03` |
| Call | `+02FB LCALL 0428:002A`, the only call; its segment word is the unit's only fixup in the span |
| Callers | 18 in-unit `PUSH CS; CALL +0211` sites (pinned by the audit) |

The helper reads view, piece slice, y and x origins (low bytes) at
`SS:[BP+6..+0C]`; the view indexes DS tables `0C8C` (piece cursor), `0C96`
(columns) and `0CA0` (rows). Two nested Pascal `for` loops run y and x over
the signed origins plus counts; each cell clips both coordinates to signed
0..10, reads the piece byte at `[DS:6A58] + slice*156 + cursor - 156`, and on
a nonzero piece calls the tile routine with `(x+2, y+2, piece, 1, 1)`. The
byte cursor advances on every cell, clipped or not.

## Composition and callee branch

At `+02FB` the live LCALL operands name the loaded stub `0428:002A`; the
adapter requires its `EA` target to be entry 015D and runs
`pr_ovl040c_015d_cpu`. The caller model then requires the return at `+0300`
after 015D's `RETF 0Ah` cleanup.

From this caller 015D always takes its **08D4 compositor branch**: the
pushed `[BP+8]` byte is 1. The piece is a nonzero byte (01h..FFh), always
inside 015D's bands and below 11Fh, so **015D's error branch** (video-mode
restore, Write, ReadKey, QUIT) **is unreachable from 0211**. 015D's own
domain, statuses and FRAME guard apply unchanged.

## Termination and preservation

The loop bounds (`BP-0Bh`, `BP-0Dh`), the loop variables (`BP-6`, `BP-8`)
and the cursor (`BP-9`) live in this helper's frame and are reread live, as
the original does. Each count is a byte, so each loop runs at most 255 times
**provided the frame is preserved** across each tile call. Preservation is
a stated domain obligation: this frame `[SP-10h, SP+0Ch)` must be disjoint
from every byte 015D and its callees write (DS objects, the 08D4 metadata
and 015D's own frame, which lies below). This is the frame-disjoint
argument used for U77 +050D; no producer invariant on live lists is needed,
because 0211 walks none.

## Domain

- Exactly 1 MiB A20-off RAM on the bus; IP 0211; entry SP `021Eh..FFF4h`.
  The lower bound places every 015D entry at SP−1Eh inside 015D's credited
  comparison window `0200h..FFF1h`; the upper bound keeps the 12-byte entry
  frame contiguous. Outside it, ARGUMENT with nothing changed.
- Immutable loaded code and stub; DS tables, piece array, tile sets,
  objects and metadata valid for 015D's contract; frame/data disjointness
  as above.
- Stops: CALLEE (015D did not return; diagnostic gives its status and
  site), TRANSFER (the stub is not `EA 015D`, or a return other than
  `+0300`). Reached state is retained.

## Evidence

[`ovl_03bd_0211_cpu_audit.py`](../../tools/overlay/ovl_03bd_0211_cpu_audit.py)
(`--unicorn`) runs the original U3BD body, the loaded stub and every byte of
015D's closure under 015D's declared environment
([ovl040c_015d_cpu_audit.py](../../tools/overlay/ovl040c_015d_cpu_audit.py)),
and compares C on CPU14 with unmasked FLAGS, the full 1 MiB, the ordered
environment log, the stop and each reached 015D entry SP, return frame and
argument words. Coverage must reach all 108 starts and both outcomes of every
conditional branch. Cases cover empty row and column counts, single and
zero pieces, a 3×3 grid across all four reachable bands, clipping at both
edges, cursor wrap, slice and view variants, sign-extended origins, SP
endpoints, FLAGS patterns, an unloaded stub (`INT 3Fh`, TRANSFER at the stub
on both sides) and atomic refusals at SP 021Dh and FFF5h.

The private saved slot-A captures used by
[U3BD_PLACE_0211_SAVED_RETURN.md](U3BD_PLACE_0211_SAVED_RETURN.md) are not
part of this evidence; no native claim is made.

At evidence pin `33ab85ddcf48fd3ba32e094d12f12da5c2ae1bdf` on `e7970fca`,
registered FIFO ticket **588** returned **AGREE**:

- 17 cases: **14 full original returns**, one unloaded-stub stop matched at
  the stub (C TRANSFER, original at `INT 3Fh`), and two atomic C refusals
  (SP 021Dh, FFF5h) with CPU, RAM and environment log unchanged;
- **108/108** starts and **18/18** conditional outcomes;
- **40** real 015D executions, each entry SP, return frame `0300h:U3BD` and
  five argument words checked; CPU14 with unmasked FLAGS, the full 1 MiB
  and the ordered environment log matched at every stop.

Comparison SHA-256
`afbfcd87289bf19797461cf057e24d4bd5c6d7f235ccc332d293cb94a91e1921`;
registered receipt SHA-256
`feff34db88fc1f13b2dc0544da7c7d03c6974c8deb799fc1c13a72bdc87aa251`.
Source provenance: PR #587 (`32a93037`), the caller model.

## Accounting

No accounting is changed by the evidence commits.
