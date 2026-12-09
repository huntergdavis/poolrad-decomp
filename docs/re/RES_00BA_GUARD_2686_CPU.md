# Resident Guard at 00BA:+2686

Census row 715, `RES_IMAGE_03226` (alias `RES_00BA_2686`). Pinned DOS v1.3
callers U002F:+0F80 and U0031:+0F9D, segment fixups +0F83/+0FA0. Body
00BA:[2686,26C2), expanded image [03226,03262), packed START.EXE
[032EA,03326): 60 bytes, 24 instruction starts, sole RETF 4 at +26BF.
SHA-256 `e80a0f053622a2a05985374e68c0e1aa04b3459b9f745f2ca47c0830b20cb732`.
The nine preceding bytes are the length-prefixed “Guarding” literal at +267D.

**Ownership** (sheep-recall:chunk:355702): U002F:+0F76 tests the Guard menu
choice `G` before +0F80; U0031:+0F97 reaches the second caller. Guard follows
character +108h and sets byte +7 of the linked record to 1; U005E:+068D reads
the same byte and skips the candidate when it is zero.

## Behavior

| Site | Effect |
| --- | --- |
| +2686..+2692 | Save BP, reserve 10 bytes, push the character far pointer and CS. |
| +2693 | Near call to the reset +2637: reloads the live character pointer, clears linked +3,+0,+7,+6, returns AL=1. |
| +2696..+26A1 | Save AL at BP−1; reload the character and its +108h pointer; set linked +7 to 1. |
| +26A6..+26B0 | StrLoad (0AF8:0B0B) copies CS:267D into SS:BP−0Ah; RETF 4 leaves that destination on the stack. |
| +26B5..+26B6 | Push CS; near call to the display +1693 with that string (StrStore, clear row 24, print, CRT delay, clear row 24). |
| +26B9..+26BF | Reload saved AL (1 unless an alias overwrote it), restore the frame, RETF 4. |

There is no conditional branch in the body, so its edges are the three call
continuations (+2696, +26B5, +26B9) and the return.

## C contract

`pr_res_00ba_guard_2686_cpu` keeps the earlier callback API unchanged.
`pr_res_00ba_guard_2686_composed` (`src/recovered/resident_00ba_guard_2686_composed.c`)
has no caller-supplied boundary: it dispatches the three already-checked call
frames to the strict reset +2637, the SYSTEM StrLoad runtime model and the strict
display +1693 on one EGA bus, and resumes only if each returns to its original
continuation. Nested status is not converted into a return.

- **Entry SP** S ∈ **[017Eh,FFF8h]**. Reset enters at S−14h (needs ≥0004h),
  StrLoad at S−18h, display at S−14h (needs [016Ah,FFF8h]); the parent's
  arguments end at S+7. Admitted 017Eh, 017Fh, FFF7h, FFF8h; refused 017Dh and
  FFF9h before any state change.
- **Segments**: CS, DS and SS outside 9001h..AFFFh (refused atomically; DS
  9001h, SS AFFFh and CS A000h are tested). Reached character and linked-record
  operands of the flat reset, and StrLoad's operands, must lie outside
  A0000..AFFFF. Counterexample: when a guard-byte alias rewrites the live
  character offset during reset and the reloaded +108h pointer is A5A5:A5A5,
  the original writes the EGA aperture while the flat reset writes RAM. That
  input is outside the contract and not part of the admitted replay; the
  admitted alias case rebinds to an ordinary linked record.
- Immutable code, literal and call bindings; nonwrapping live frames;
  synchronous observers; no interrupts. Inherits +1693's supported display,
  delay and device profile.
- **FLAGS**: raw outer-return FLAGS (those left by the display chain) are
  compared. The SUB SP flags are overwritten before any observation; no
  intermediate FLAGS claim.
- **Timing**: the CRT delay loop is executed instruction-for-instruction (zero,
  one and multi-tick factors and inactive display), with its final CPU/RAM
  effects compared. No wall-clock or interrupt-timing claim.

## Evidence

`tools/overlay/res00ba_guard_2686_cpu_audit.py` (registered; `--unicorn`)
authenticates both DOS files, the Guard extent, the call sites, the StrLoad
relocation and both caller bindings. The original runs the real expanded resident
reset, StrLoad and display closure (delay wrapper and CRT delay) and the real
caller bytes; the candidate runs the composed C. Per case it requires all 24
starts in order, every child entry with its original far frame, and the actual
outer return, then compares CPU14, full 1 MiB RAM, ordered OUT events with CS:IP,
ordered VRAM write operands and the independent EGA device state.

Registered result: **16 original whole returns**, 24/24 starts, all three call
continuations; two cases enter through the original U002F menu setup (+0F76,
returning to +0F85) and U0031 decision setup (+0F97, returning to +0FA2).
The menu case checks the producer sequence of linked +7 (52h → 0 → 1), the
display's AL being replaced by the saved 1, and the caller's store of 1; on
that RAM the original U005E:+0685 selector takes +0694, and with +7 zeroed it
takes +0701. That consumer check runs separately, not as a continuous native
path. Cases also vary delay factor/count, inactive display, display modes 0/1/2,
entry FLAGS, two stack aliases (saved AL and live character rebind) and both SP
endpoints. Five atomic refusals are additional. 5,040 OUTs and 25,088 VRAM
writes compared. No native activation or natural gameplay capture.
