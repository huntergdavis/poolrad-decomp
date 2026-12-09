# OVL_040C_015D: tile placement by band (raw CPU, composed)

`pr_ovl040c_015d_cpu` is a raw-CPU, full-state model of GAME.OVR unit `40Ch`'s public entry `+015D`. Every one of its
eight far calls runs through a merged (or stacked) C model.

`RES_03F1_0000`'s overlay call binds this entry, and `RES_03F1_0000` holds the RES `00BA:16EC` keystone (see
[RES_00BA_16EC_PORT_HARNESS.md](RES_00BA_16EC_PORT_HARNESS.md)). With this model, every callee on that path is modelled.
The original 015D model landed in #1415. Its `0464:08D4` and SYSTEM
`0919`/`084A` dependencies landed separately. The restored video path uses
the full `0464:00FF → 00CF → Dos.Intr` model under the scripted BIOS ABI,
not a substitute for the game routine. 00FF receives no credit here.

This is one game-owned renderer, row 673 (ownership and ingress:
`sheep-recall:chunk:355167`). The eleven original calls to slot `0428:002A`
are U03BD `+010C/+0146/+02FB` and resident 03F1
`+0038/+0052/+006C/+0086/+00B9/+00D2/+010C/+0124`. Their segment
fixups resolve to this body. The five bands index the game tile-set
pointers and tile bases; both placement paths act on the game's
composition buffer or bitmap scratch, not merely a forwarded pointer.

## Exact original

| Item | Value |
| --- | --- |
| Span | unit `40Ch` `+[015D,02AD)`, 336 bytes, 127 instructions, `RETF 0Ah` |
| SHA-256 | `2a8a7826dcf35576b32a0aa02862f4d7bb43c985918f9b2cb170acf0cbe9df00` |
| Unit | 690 code bytes, entries `02AD`, `003B`, `015D`, 25 segment fixups |

The unit is found by `overlay_inventory.find_units`. The eight far-call segment words (`CS:01C8`, `01DA`, `01DF`,
`01E4`, `01EC`, `024C`, `028E`, `02A5`) are all fixups, and the model reads them live. `emit_ovl040c_015d.py`
generates the C from the bytes, one case per instruction; `--check` regenerates it byte-identically.

## Behaviour

**Band selection.** The tile number `[BP+0Ah]` selects a band, stored in `[BP-1]`:

| Number | Band |
| --- | --- |
| `1..2Dh` | 0 |
| `2Eh..73h` | 1 |
| `74h..B9h` | 2 |
| `BAh..FFh` | 3 |
| `100h..11Eh` | 4 |

**Error branch.** A number of 0, or `11Fh..7FFFh`, takes the error branch:

1. `0464:00FF` restores the video mode.
2. `Write(Output, CS:013A, 0)` writes the message in the unit's code segment. The message is game text and stays in
   `resources/`.
3. `Writeln(Output)`.
4. `0899:0059` ReadKey, with the key stored in `[BP-2]`.
5. `0899:0000` QUIT, which never returns.

**Stale band.** `8000h..FFFFh` passes no test and falls through with `[BP-1]` as it was on the stack. The model carries
that stale byte faithfully.

**Placement.** If the band's far pointer `DS:5E3A[band]` is null, the routine returns. Otherwise `[BP+0Ah] -=
DS:2722[band]`, then:

- **`[BP+8]` byte non-zero:** `0464:08D4(DS:4A20 object, tile set, flag [BP+6] in AL, item, sign-extended [BP+0Ch],
  [BP+0Eh])`. The pushed item word keeps AH from the preceding `CBW`.
- **`[BP+8]` byte zero:** `Move(tile set + 17h + item * row size (+11h), DS:5E4E object + 17h, row size)`. The `MUL`
  leaves DX = the high product. Then `0464:1951(DS:5E4E object, sign-extended [BP+0Ch], [BP+0Eh])`.

**Statuses.**

- `OK`: `RETF 0Ah` executed.
- `ARGUMENT`: nothing changed.
- `FRAME` (t24, NC2): `08D4`, Move or `1951` returned but changed this body's frame `[BP-6,BP+10h)` (locals, saved BP,
  return address and the five arguments, which `1951` still reads after Move). The model stops at that call site with
  `status -1` rather than continue on corrupted control state; the original CPU would continue. The synthetic C test
  requires it for a Move whose destination lands on `[BP+0Ch]`.
- `CALLEE`: a callee stopped; the diagnostic gives the site and the callee's own status.
- `TRANSFER`.
- `CONTRACT`: with EGA attached, the error branch stops at entry to
  `00FF` regardless of pointer values. On the placement path, a flat
  Move whose source or destination touches `A0000..AFFFF` is refused
  at Move entry. If that Move is inside `08D4` or `1951`, the parent
  reports `CALLEE` with the child's CONTRACT status. These are
  composition boundaries, not original process exits.
- `EXIT`: QUIT reached Halt, or ReadKey exited through its own QUIT (key 03 with `STING`) or the Crt Ctrl-Break path.

**Undefined flags.** `SHL` leaves AF undefined at `0235`/`0237`, and
it is live at the `08D4` input. The first flag producer in that child,
its prologue `SUB`, overwrites it. Do not interpret CPU14 comparisons at
later boundaries as a claim of architectural AF equality at those SHLs
or child ingress. Other undefined shift/MUL flags are overwritten on
the covered paths before observation; see the emitter's census check.

**Declared environment.** The video handler is the one `00FF` uses. The Text driver serves `Write`/`Writeln`. ReadKey's
environment (INT 16h, the 08AE driver, INT 21h `25h`/`35h`/`2Ch`, ports, QUIT's INT 10h handler) comes from the 0899
models. `max_loopbacks` is passed through to `08D4` and `1951`.

## Composed profile

Let `S` be the post-far-CALL entry SP. The body reserves eight bytes
including saved BP. The original direct child entries are:

| Caller site | Child entry | SP at entry |
| --- | --- | --- |
| 01C5 | 0464:00FF | `S−0Ch` |
| 01D7 | SYSTEM:0919 | `S−16h` |
| 01DC | SYSTEM:084A | `S−10h` |
| 01E1 | 0899:0059 | `S−0Ch` |
| 01E9 | 0899:0000 | `S−0Ch` |
| 0249 | 0464:08D4 | `S−1Ch` |
| 028B | SYSTEM:1685 | `S−16h` |
| 02A2 | 0464:1951 | `S−14h` |

Write leaves the four-byte Output pointer for Writeln. Outer `RETF
0Ah` adds `0Eh`, so the non-wrapping upper endpoint is `FFF1h`.
The local `0008h..FFF1h` guard is not the composed entry-SP window.
In particular, ReadKey's own lower bound `0112h` only protects its
own frame. At parent `011Eh`, the nested ParamStr enters at
`0004h`, outside its `0006h..FFF6h` profile. The admitted
comparison floor `0200h` is conservative, not a claim that every route
fails below it or that the production API refuses below it.

Use immutable relocated code, A20-off flat RAM, ordinary data and stack
frames that do not alias callee writes, and a sufficient host-loop budget
for ordinary execution. Attached EGA applies to placement with the
live stack, code and flat Move operands outside the aperture. The
diagnostic/exit path uses the detached model and the declared
video, text and keyboard environment; no physical video-mode,
display timing, or attached diagnostic exit claim. An original Halt
or Ctrl-Break is a non-return. A probe-induced stop matching a LIMIT,
FRAME, or CONTRACT boundary is not a DOS return or a DOS refusal.

## Validation

**Focused C test.** `test_overlay_u40c_tile_015d_cpu.c` runs under CTest with ASan/UBSan, and the sources compile with
`-Wconversion -Wsign-conversion -Wshadow -Werror`. It passes **17** hand-predicted checks:

- band 2's rebase and the Move row copy;
- a null band;
- the stale `[BP-1]` path with a wrapped row offset;
- `CONTRACT` at `00FF` with an EGA attached;
- `CONTRACT` at a Move into `A000`;
- the argument checks.

**Unicorn differential.** `tools/overlay/ovl040c_015d_cpu_audit.py --unicorn` loads the whole relocated loader image and
the unit's code with its fixups, then runs the original closure. That covers the body, `00FF` with `Dos.Intr`, SYSTEM
`Write`/`Writeln` with real-byte driver stubs, ReadKey with Crt/08AE/SYSTEM members, QUIT, `08D4`, Move and `1951`. It
compares all 14 CPU words, the whole 1 MiB and the ordered environment event log (INT 16h/21h, ports including the
`3C4h`/`3C5h` sequencer OUTs with no EGA attached), with **no mask**.

| Measure | Result |
| --- | --- |
| Cases | **105** |
| Stops | 83 `RETURN`, 21 `EXIT`, 1 Ctrl-Break (reported as `EXIT` through ReadKey) |
| Body starts | 127/127 |
| Branch outcomes | 29/30, with one declared unreachable |
| Call sites reached | `01C5`/`01D7`/`01DC`/`01E1` 22 each, `01E9` 20, `0249` 39, `028B` 32, `02A2` 32 |

The unreachable outcome is `01BE`'s `JB` taken: a non-zero number below `11Fh` is always inside a band already taken.

**Directed composed probes.** The same registered checker includes 20
additional author-selected cases. A bounded exact-original observation
at each direct child entry checks the relocated destination, saved
continuation and SP delta. Every matched boundary compares CPU14,
unmasked FLAGS, full 1 MiB backing RAM and environment order. With EGA
attached the independent planar oracle additionally compares all planes,
latches, indexed registers and ordered OUT/VRAM-write streams.

| Group | Cases | Observation |
| --- | ---: | --- |
| Admitted SP endpoints | 8 | Compose and blit return at both ends (SP 020Eh/FFFFh); ordinary error reaches Halt at both ends; low-end sound and STING also reach Halt. |
| Excluded SP | 2 | 011Eh matches at ParamStr entry (SP 0004h) before the model refuses; original continues to Halt. FFF2h is ARGUMENT in C before any mutation, not a DOS comparison. |
| Attached EGA placement | 3 | Mode-1 blit reaches 18 OUTs and 16 VRAM operands, with matching device state; mode-1 off-screen compose and mode-2 blit return without aperture writes. |
| Aperture refusals | 2 | Attached error at 00FF and attached Move into A000 match through the common entry boundary only; original continues to Halt or to outer return, respectively. |
| Parent-frame alias | 1 | A real Move writes over the outer x argument; states match at +0290 with C FRAME. Original continues through 1951 and returns. |
| Bounded observations | 4 | Budgets 0 and 1 for each placement child stop before the next taken backward jump (08D4 at +0B6E or 1951 at +19ED); matched state, not DOS termination. |

Focused directed receipt SHA-256:
`8f194812cc90c6f41cc870cd60c86de69abc8972d377fd6c99d2c12ef05b5280`.
Neither rejected SP nor model-only stop is in the return count. The legacy
105-case set still supplies complete caller start/branch coverage and the
actual Ctrl-Break non-return; it is not inferred from the new directed set.

**Historical DOSBox-X.** `--native` reads the relocated image at `1000h`, loads each case's regions and sets all fourteen
registers. It far-jumps to `015D` and returns to a capture label. **63** cases (all `RETURN`) compare CPU14 and the
regions `1C7C0+10000`, `30000+14000`, `44000+18000`, `7E000+2000` and `80000+C000`, with no mask. The result SHA-256 is
`23cb9ec487545901d842950f218c1aa2dce151d406a9d9aeaeab27e527b0fff1`.

Two parts are Unicorn-only:

- The error branch: QUIT ends the process.
- Video modes other than 0 and 2: their sequencer OUTs and `A000` stores would drive the real adapter.

The 0899 and SYSTEM text audits already corroborate those callees natively.

```sh
ctest --test-dir <build> -R poolrad_overlay_u40c_tile_015d_cpu --output-on-failure
python3 tools/overlay/check_checker_builds.py --require-current-main --execute OVL_040C_015D
python3 tools/overlay/ovl040c_015d_cpu_audit.py --unicorn --native --output resources/ovl040c-015d/report.json
python3 tools/overlay/emit_ovl040c_015d.py --check
```

`CHECKER_ROWS = ('OVL_040C_015D',)`; `--compile-only` builds the
checker without media. The original-byte run emits the row PASS marker
only after both the historical and directed assertions complete.
Any credit projection is a separate sole-row conditional commit.
