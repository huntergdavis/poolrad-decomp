# U40C +003B: 8x8 symbol-set loader with its resident closure

`pr_u40c_symbols_003b_cpu`
([source](../../src/recovered/overlay_u40c_symbols_003b_cpu.c),
[contract](../../include/poolrad/recovered/overlay_u40c_symbols_003b_cpu.h)) is a
raw-CPU, full-state model of GAME.OVR unit 40Ch `[003B,013A)` with its two
uncredited resident callees re-proved in scope. The source is generated from
the original bytes by
[`emit_ovl040c_003b.py`](../../tools/overlay/emit_ovl040c_003b.py)
(`--check` verifies the committed file). No original bytes are reproduced
here; spans are pinned by SHA-256.

## Spans

| Body | Bytes / instructions | Exit | SHA-256 | Status |
| --- | ---: | --- | --- | --- |
| U40C `[003B,013A)` | 255 / 106 | `RETF 4` | `ad7edbc4df929c7819866a03313aa025fa1a26f524969356106a904542af2297` | target |
| 0464 `[0111,02A5)` | 404 / 154 | `RETF 0Eh` | `ac5dab193845bac0fc67613a82dc60b7148a930e9d1d9f319129e32a7f24271a` | re-proved in scope (§6), no separate credit |
| 0464 `[248E,2595)` | 263 / 95 | `RETF 0Ch` | `3476a8ae8b3a3c1430c591b9922d493db2e4c475d542f089257464a82ce9d32f` | re-proved in scope (§6), no separate credit |

Media: GAME.OVR `872964a3…7928614`, START.EXE `d825df2b…a07bd` (owner-held,
ignored). Ownership: `sheep-recall:chunk:355088` (row 672, game-owned 8x8
symbol-set loader).

## Behaviour

003B tests the slot byte `[BP+6]` against the code-segment set at `CS:0000`
(SYSTEM set IN 0DC0); a non-member returns at once. A member builds the file
name from the `CS:0020` prefix, `Str(DS:[5376],1)` and `Str([BP+8],3)` in
`SS:BP-108h`, then calls 0464:0111 with (far pointer `DS:5E3A+4*slot`, size
code 0Dh, kind 1, disk `[BP+8]`, name). A non-nil result reaches 0899:0104
and returns. A nil result restores the video mode (0464:00FF), writes the
`CS:0025` message, the name and `CS:0039` to Output, Writeln, ReadKey, restores
the mode again and calls QUIT 0899:0000, which reaches Halt and **never
returns** (status EXIT, never claimed as a return).

0111 stores the name, releases a prior object through the credited 0464:2595,
loads the block through the composed 0802:0716 (file service, prompts and
QUIT), Moves the header, constructs the object with 248E, sets header words,
Moves the payload, runs the credited 02A5 postprocess (given a bus with this
body's RAM and nothing else; its entry rejects an attached EGA), FreeMems the
block and idles.

248E allocates `rows*cols*2*depth+17h` bytes (doubled again when
`DS:[4A1E] ≠ 0`) over SYSTEM GetMem, clears them with FillChar and stores the
header. When its `[BP+0Ah]` bit 0 is set and `DS:[4A1E] = 1`, it allocates
and clears a second block of a quarter of the size at object `+13h`.

## Closure and callees

Every other callee runs through its merged model on the same RAM: SYSTEM
0DC0, 1366, 0B0B, 0B98, 0B25, Move 1685/0A3F, FillChar 16A8, GetMem 023F,
FreeMem 0254, Write 0919, Writeln 084A; the credited 0464:2595 and 02A5,
0802:0716 (composed), 0899:0059, 0000 and 0104; and 0464:00FF's raw model.
Each callee must return to the instruction after its call (else TRANSFER);
far-call segment words are read live.

## Domain

- **Flat profile:** exactly 1 MiB A20-off ordinary RAM; no EGA is modelled,
  and the A0000..AFFFF aperture is excluded by contract (strings, heap,
  blocks and objects are ordinary RAM). The aperture census records this
  source as flat with a declared exclusion; like U77 +189D, the bus it builds
  for 02A5 carries RAM only.
- Initial CS, DS and SS outside 9001h..AFFFh; immutable code.
- Entry IP 003Bh; entry SP `0B16h..FFF8h`, checked atomically before any
  change. The floor is measured, not derived: with the outer refusal
  disabled, a scan of 0A00h..0BFEh (step 2) and 0B00h..0B2Fh (step 1) on the
  load and absent-file paths finds nested 0716/05CD refusals up to 0B15h.
- Statuses: CALLEE, TRANSFER, EXIT (Halt), RUNERROR (GetMem/FreeMem/loader);
  LIMIT and PORT are reserved (the generated bodies have no backward jumps
  and no OUT). Reached state is retained.

## FLAGS

The emitter's undefined-flag scan finds undefined writers overwritten on
every path except the 248E `SHR AX,1` AF before the aux-block GetMem/FillChar
calls, where AF is live at the callee boundary. FLAGS are therefore claimed
**at the outer return only**, compared unmasked there. The generated helpers
(`mul16`, shifts, inc/dec, logic) match existing FLAGS-census clusters by
digest; no new census row is needed.

## Evidence

[`ovl040c_003b_cpu_audit.py`](../../tools/overlay/ovl040c_003b_cpu_audit.py)
(`--unicorn`) runs the original bytes of the whole closure on a flat oracle
with the 6F:0EC4 file, 0716, QUIT and keyboard substrate and 015D's Output
text stubs, and compares C on CPU14 with unmasked FLAGS, the full 1 MiB, the
file state and log, and the ordered environment log at every stop. It uses
an explicit 57-source compiler list.

Development run (not yet a registered receipt; local WIP): **28/28 cases
match** (24 RETURN, 4 EXIT), 628 composed callee calls, covering non-members,
loads of 1x1x1 to 8x8x2, slots, digits, FLAGS patterns, SP endpoints, absent
file (Write, ReadKey, QUIT with keys, hotkey and Ctrl-C), a real
preload-release through 2595, and `DS:[4A1E]` modes 0, 1, 2 and FFh
(including a mode-1 preload-release). Coverage: 003B **106/106** starts and
4/4 outcomes; 0111 **154/154** and 4/4; 248E **95/95** and 5/6, with the one
missing outcome declared unreachable and checked fail-closed both ways:

- 248E `2520→258F` (`JBE` after `AND AL,1`): 003B pushes the constant 1 as
  0111's `[BP+0Ch]` (`00A7`, `00A9`), 0111 forwards that byte unchanged
  (`0215`, `0218`) as 248E's `[BP+0Ah]`, and 0111 never writes its
  `[BP+0Ch]`; the bit is always set. The audit pins these instructions from
  the bytes.

Not claimed: native reachability or a fresh native run; arbitrary
aliasing outside the flat profile; any separate credit for 0111 or 248E.

## Accounting

No accounting is changed by the evidence commits. Grant and media are
separate steps after review.
