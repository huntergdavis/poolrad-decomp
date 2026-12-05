# Resident 0709:0D68 timed message

Census row 771 is RES_IMAGE_07DF8 / RES_0709_0D68. The original
0709:[0D68,0DBE) is 86 bytes and 48 instruction starts, with RETF 6
at +0DBB. The loader-expanded range is [07DF8,07E4E); its SHA-256
is `71f6cb1365940a88acaf2cd986d4a09918c14871a4d52a44a11fcc7f5d53030b`.
Sheep Recall 356922 verifies seven reachable relocation-backed overlay
calls and identifies a separate eighth fixup in dead code. At U006C:+20DA
the caller supplies the name of the active character and the game-specific
message about why that character cannot be modified. The resident body
selects the bottom status row and clears it on both sides of the timed
message. Historical source-unit authorship remains unresolved.

`src/recovered/resident_0709_timed_message_0d68_cpu.c` copies at most
40 Pascal characters via real SYSTEM StrStore, clears row 24 via +05EB,
prints at column zero with +0626 and the live color word's low byte,
runs real +0DBE and its CRT delay, then clears row 24 again. Each call
uses the original frame and original continuation. Callee stops retain
reached state. Code checks validate the reached call encodings.

A focused original-byte comparison runs the loaded caller through the
outer far return with all four real C dependencies and all original
dependency instructions in the oracle. It compares the 14 CPU words,
ordinary RAM, ordered port writes and EGA write operands. It uses the
existing EGA-compatible glyph fixture and a fixed BIOS calibration byte
with no IRQ progression, matching the bounded CRT delay contract.
Five cases match, covering all 48 caller starts, four returns (normal,
empty, capped at 40, and zero delay) and one malformed StrStore stop.
The returns compare 12,444 OUTs and 23,424 EGA write operands in order.
No software callee effects are substituted. Physical EGA planes and
latches are outside this comparison, as are native activation, live
BIOS progression and other video modes.

This change adds no accounting or progress entries. The existing
maintainer author placeholder requires Writer re-attribution before
release.

The retained proof `tools/overlay/res0709_timed_message_0d68_cpu_audit.py`
runs the same five fixtures from pinned START.EXE. Its registered
default profile takes no arguments. Use `--media` to select the owner
media directory, or `--compile-only` for a strict build and symbol bind
without media. The merged implementation was reviewed at
`ac54c445248c1c0e8f6dffc86ba40edb93bc9e32` in #2119, with independent
reviews f4412426-68eb-4feb-869b-f3319ed0eadf and
3230bb3c-83a4-4402-a91b-448444ba35fc. This retains the existing proof
scope and makes no strict accounting decision.
