# RES_00BA spell-slot clear at +148B

Census row 696, RES_IMAGE_0202B, identifies one game-owned body.
Sheep Recall 355377 verifies original relocation-backed calls at
U005E:+0531, U0086:+0CBF/+0EA7/+0F20 and U009E:+154F. The U0086
spell-loss path supplies the spell ID for the active character.
The record and its spell slots also have independent game consumers.

The body is 00BA:[148B,14CE), expanded [0202B,0206E), START.EXE
[02107,0214A), 67 bytes and 24 instruction starts through RETF 2
at +14CB. SHA-256
`9e04ac250875bd319f8c317d19b62b8db47f4c90d9189b878b50131b0fa4af53`.

`src/recovered/resident_00ba_spell_slot_clear_148b_cpu.c` models
the complete call-free body. It reads the live character pointer at
DS:5D92, scans bytes +17h through +2Bh, and clears the first match
for the argument low byte. A miss writes no record slot. Stack
locals, the pointer reload before the clear, and the return pair
retain their original aliasing. The final counter comparison
produces 1 or 2, clearing the six arithmetic flags in either case.

Original-byte replay matched in 304 cases across all 24 instruction starts, CPU, FLAGS
and full RAM, including every ID, all match positions, duplicates,
misses, pointer and frame aliases, relocation, A20 wrapping and
stack bounds. The strict public C11 consumer compiles, links and
runs. The retained checker
`tools/overlay/res00ba_spell_slot_clear_148b_cpu_audit.py` reads pinned
owner media from `resources/DOS/POOLRAD` by default or an explicit
`--media` directory. `--compile-only` builds the checker library and
runs the strict public consumer without reading media. Original-byte
comparisons start at the loaded entry and assume immutable code,
flat A20-off RAM and nonwrapping stack offsets. Native caller
activation and device effects are outside this evidence.

One bounded callable is eligible on merge. Proposed strict credit
requires separate independent accounting approval. The prior game +1,
unknown -1 ownership transfer counts once, with no physical or
library delta.
