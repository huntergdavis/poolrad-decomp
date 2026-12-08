# Resident clipped sprite compositor at +0D71

Census row 742, RES_IMAGE_053B1 / RES_0464_0D71, names one existing
resident body. Sheep Recall 356213 documents sixteen original
relocation-backed far callers and game ownership through the
sprite clipping selector and dirty-row tables used by the display path.

The original 0464:[0D71,1484) is 1,811 executable bytes and 689
instructions, SHA-256
`42a9076df3357a1431eb7f4da2f1f1174614aeb747b56ef8df21f723fc9e2478`.
It returns at +1481 with RETF 10h. The generated case body uses the
tracked raw emitter, the sibling 08D4 flag and bus conventions, and the
merged SYSTEM LongInt multiply +0A5B and Move +1685. Shifts in the
sprite routine itself are modeled by the raw emitter's shift helper.
Run 705 supplies the retained prototype lineage.

The registered `tools/overlay/res0464_sprite_0d71_cpu_audit.py` uses owner
START.EXE and can build without media using `--compile-only`. Its 82
directed cases cover display modes 0, 1 and 2, clipping enabled and
disabled, signed coordinate rejects, padded stride, null pointers, and
the unsupported-mode return. They include both saved-background copy
paths, both mask loops, and both dirty-row extent overwrite paths.
All 14 CPU words, including raw FLAGS, and the 1 MiB backing buffer
match through outer RETF 10h. The checker pins 42 original LongInt
multiply entries and 1,416 original Move entries and matches their C
call counts. It checks the optional path starts in each relevant fixture,
including the null-mask control, and requires the saved-background
buffer to change when requested.

The checker disassembles the pinned original body and requires the
685 observed starts to equal that set minus these four exclusions. Let
`y` be the sign-extended vertical coordinate and `S` and `D` the
zero-extended source and destination heights. The initial guards admit
`-S <= y <= D`, and the disjoint record and stack contract keeps these
inputs stable through the decisions.

- At +0E64, the overflow portion `y + S - D` would exceed `S`,
  implying `y > D`, already rejected at +0E00.
- At +0EA8, the remaining space `D - (y + S)` would exceed `D`,
  implying `y < -S`, already rejected at +0DDF.
- At +1121 and +1315, the preceding XOR AX,AX and CMP AX,word
  make each unsigned JBE unconditional because zero is at most any word.

The profile is immutable loaded code with valid, disjoint sprite records
and stack in flat A20-off RAM. The checker refuses any original data
access into the EGA aperture. The coverage guard establishes instruction
starts and the stated exclusions under this contract. The fixtures do
not exhaust all input combinations or establish intermediate or undefined
MUL or multi-count Shift FLAGS, native activation, attached EGA, or
aperture-crossing Move behavior.
Owner media remains private. No credit is claimed in this change.
Project placeholder attribution requires verified Writer re-attribution
before public release.
