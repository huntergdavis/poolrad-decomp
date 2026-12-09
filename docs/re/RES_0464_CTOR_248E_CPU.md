# Resident bitmap-object constructor at `RES_0464:248E`

`pr_r0464_ctor_248e_cpu` is a standalone strict entry for START.EXE resident
0464:[248E,2595): 263 bytes, 95 instructions, `RETF 0Ch`. The body is the
same generated code that [OVL_040C_003B](OVL_040C_003B_CPU.md) re-proved in
scope through 0464 +0111 (#2199); this entry adds only a direct-entry
wrapper and its own domain (`tools/overlay/emit_ovl040c_003b.py`, additive).
Body SHA-256 `3476a8ae8b3a3c1430c591b9922d493db2e4c475d542f089257464a82ce9d32f`;
the hash-locked loader map places it at image `0x06ACE..0x06BD4`
(`resident_464_constructor_audit.py` pins the same span).

## Ownership

`RES_0464_248E` is listed `game_or_other_library_unresolved`. The evidence
for game ownership:

- **Callers.** Static far and near call sites into 0464:248E:
  - U36 +002D at +00B7, +00CF and +00E7 (`game_verified`, verified);
  - U33 +1E31 at +1F0B and U3B9 +00A2 at +0298 (both `game_evidenced`);
  - U3CE +04FC at +0561 (unresolved);
  - resident 0464 +0111 at +021F (PUSH CS / near CALL; reached from the
    credited game-verified U40C +003B, #2199), 0464 +1E5C at +1EEF (near),
    and 00BA +1892 at +18D6 (far, the one loader-ledger site).

  Two of the containing routines are verified game code and two more are
  game-evidenced; no caller is a known library routine.
- **Game state.** 248E reads `DS:[4A1E]`, the game's display-adapter mode
  byte. The game-specific 03F1 +0137 takes its EGA branch from the same byte
  (`COLD_START_CODEWORD_BOX_SOURCE.md`), and the U19 drawer selects its video
  mode from it (`COLD_START_CODEWORD_ROW14_PAGE_SELECTOR.md`).
- **Paired game-specific destructor.** The object 248E builds (dimension
  words at +0 and +2, depth byte at +8, span word at +11h, auxiliary far
  pointer at +13h/+15h) is released by the credited game-specific 0464 +2595
  ([RES_0464_BITMAP_RELEASE_2595_CPU.md](RES_0464_BITMAP_RELEASE_2595_CPU.md)).
  2595 reads exactly these fields and reapplies 248E's size rule:
  depth × span + 17h for the main block, and a quarter of depth × span for
  the auxiliary block when `DS:[4A1E] = 1`. The credited game-specific
  0464 +02A5 then postprocesses the object that 0111 builds through 248E.

None of this is stock Turbo Pascal: the SYSTEM unit has no such
allocator, and the layout is the game's own bitmap object.

## Behavior

Frame after `PUSH BP`:

- `[BP+6]`/`[BP+8]`: the far pointer slot;
- `[BP+0Ah]`: the flag byte;
- `[BP+0Ch]`: the depth byte;
- `[BP+0Eh]` and `[BP+10h]`: the dimension words.

All arithmetic keeps the low 16 bits.

1. span := `[BP+10h]` × `[BP+0Eh]` × 2, doubled again unless `DS:[4A1E] = 0`.
2. size := depth × span.
3. The slot receives GetMem(size + 17h). FillChar clears that block, then
   the header is written through the reread slot: +0 and +2 the dimension
   words, +11h the span, +8 the depth.
4. If flag bit 0 is clear, return.
5. Otherwise the auxiliary pointer at +13h/+15h receives GetMem(size / 4)
   when `DS:[4A1E] = 1`, else GetMem(size). FillChar clears that block,
   through the pointer reread from the object.

The flag test is `AND AL,1; OR AL,AL; JBE`. No backward branch, no
interrupt, no port access.

## Domain

- **Flat profile**, as in 003B: exactly 1 MiB of A20-off ordinary RAM, no
  EGA. The A0000..AFFFF aperture is excluded by contract: slot, heap and
  blocks are ordinary RAM.
- Entry IP 248Eh. CS, DS and SS lie outside 9001h..AFFFh, and code and call
  bindings are immutable.
- Entry SP is `0020h..FFF0h`. The ceiling keeps the 16-byte return frame
  plus arguments unwrapped. The floor covers the deepest measured frame,
  including GetMem's core and HeapError frames and FillChar.
- Out-of-domain entries are refused atomically before any change
  (ARGUMENT).
- **Statuses:**
  - OK: `RETF 0Ch` executed;
  - CALLEE: a GetMem stop (walk-cap LIMIT, or an indirect HeapError that is
    not SYSTEM's default);
  - RUNERROR: GetMem's RunError 203 on either allocation;
  - TRANSFER: a callee returned somewhere other than its call site.
- Reached state is retained at every stop. Slot, frame and heap aliasing
  behave as the original does, because every operand is reread in source
  order.

Every conditional outcome is reachable from this entry. That includes
`2520→258F` (flag bit 0 clear), which 003B's constant argument made
unreachable there; it is covered here, not excluded.

## FLAGS

The emitter's undefined-flag scan finds every undefined writer overwritten
before it is observed, except the AF of the `SHR AX,1` pairs at +252C/+252E
and +2553/+2555. Only the +2553/+2555 pair is observable at 248E's own
return, as the last FLAGS writer on the mode-1 auxiliary path: FillChar
writes no arithmetic flag. The +252C/+252E pair's flags are overwritten by
the GetMem that follows it, and the other auxiliary path (+2562) has no
shift.

The generated shift helper follows the repository's pinned DOSBox-X rule:
AF is set after a non-zero shift (`FLAG_SEMANTICS_CENSUS.md`, family 2).
Raw Unicorn leaves AF clear. The audit applies the declared split of
`tools/overlay/pinned_shift_flags.py`, as the 1DF0, 16EC and 0DBE audits do:

- where a non-zero shift is the original's last FLAGS writer, C must equal
  Unicorn with AF set;
- on every other arrival FLAGS must be exact.

Splits are counted in the report; this is not a blanket mask. Inside 003B
the same AF was overwritten before 003B's return, so it was never observed
there. The pinned MULW rule for the two `MUL`s is likewise never observed,
because later writers overwrite those flags on every path.

## Evidence

[`res0464_ctor_248e_cpu_audit.py`](../../tools/overlay/res0464_ctor_248e_cpu_audit.py)
(`--unicorn`) runs the setup below and compares C on CPU14 with unmasked
FLAGS, all 1,048,576 RAM bytes and the stop kind:

- the hash-locked expanded START.EXE at load segment 0;
- 248E entered directly with a far return frame;
- GetMem and FillChar executed from their original bytes, on heaps built as
  in the GetMem audit.

The sweeps cover:

- dimension words, depth and flag bytes, and `DS:[4A1E]` modes 0, 1, 2 and
  FFh;
- 16-bit product and size wrap, and nil (zero-size) auxiliary blocks;
- free-list allocation (split and exact fit) and heap-top allocation;
- RunError on the main allocation and on both auxiliary paths;
- non-default HeapError and walk-cap stops;
- a slot inside the new block, a slot inside its own argument frame, and a
  slot at offset FFFEh;
- FLAGS patterns, SP endpoints, an odd SP, a high SS and a random
  background.

Atomic C refusals cover SP below and above the domain, IP, and the DS, SS
and CS windows. Coverage required: **95/95** starts and **6/6** conditional
outcomes.

At evidence pin `3a4e0fe09be6c662301ea740e20b4fd9a8b95c41` on `829cd676`, the registered run returned
**AGREE**: 48 compared cases (41 returns, 3 RunError stops, 2 GetMem stops
(HeapError and walk cap), 2 transfers where a FillChar over the caller's frame
changed its return) plus 6 atomic C refusals; **95/95** starts and **6/6**
conditional outcomes, 149 composed callee calls, 13 counted
declared shift-AF splits and no other FLAGS difference; measured stack depth
0x1c bytes below the entry SP (floor `0020h`). Comparison SHA-256
`97ee94b1fa0babc7c2b6a36c1fc059194da090c01534411d18cc5993817f1f5e`; registered receipt SHA-256 `f9891ee0869ab2cb4338bbdd49d98a1c925bfbcc6620213ea5fac6dda61cfd7e`. Because the source
is shared, the registered OVL_040C_003B and OVL_03BD_0E08 checkers were rerun at
the same pin: both **AGREE**.

Not claimed: native reachability or a fresh native run; aliasing into the
aperture or into code; any credit for 0464 +0111 (a separate PR).

The commits carry the maintainer author placeholder. Re-attribute the
Writer before release.
