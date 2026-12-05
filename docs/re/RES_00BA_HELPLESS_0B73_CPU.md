# RES_00BA helplessness predicate at +0B73

Census row 685, RES_IMAGE_01713, identifies one independently entered
game-owned body. Sheep Recall 355344 verifies eight relocation-backed
overlay callers in units 002F, 0031 and 005E, and resident +0B45
following PUSH CS. The character-status caller uses the result to
show helplessness. The predicate selects four effect keys from the
live table DS:286C..286F and examines the character's sidecar list.

The body is 00BA:[0B73,0BB8), expanded [01713,01758), START.EXE
[017EF,01834), 69 bytes and 28 instruction starts through RETF 4.
SHA-256 `873ee7d7b10087ce6d12ee07c80798ae0ac74dc5917ba355222ca6fa3f068ac1`.

`src/recovered/resident_00ba_helpless_0b73_cpu.c` composes the
complete raw +2199 lookup at the original +0B9E site. The caller
rereads the table entry and character argument each time. It executes
all four lookups on the normal path even after a match. The result
is in AL. Reached binding and lookup-budget stops preserve CPU and
RAM. Each lookup has its own budget.

The strict public C11 consumer compiled, linked and ran. Pinned
original-byte replay matched CPU, FLAGS and full RAM over 62 cases,
all 28 caller and 37 lookup starts, and 238 lookup frames. Coverage
includes all 16 effect combinations, live table and cursor aliases,
relocation, A20 wrapping, stack bounds, an invalid near binding and
lookup-budget stops. The comparison uses the real lookup bytes with
no synthetic effects and no flag mask.

Replay starts at the loaded entry with flat A20-off RAM and
immutable code. Native activation and device effects remain outside
this evidence. One bounded callable is eligible on merge. The complete
caller and lookup support a separate proposed strict credit, subject
to independent accounting approval. The prior game +1/unknown -1
ownership transfer counts once. Physical and library totals are unchanged.

The retained checker `tools/overlay/res00ba_helpless_0b73_cpu_audit.py`
pins the original caller and its sole dependency, 00BA:[2199,2208),
packed START.EXE [02E15,02E84), SHA-256
`721e86627eac3e72deed41d2a26283e7c95444d99fc4f762a9714b11504dfa9c`.
It verifies the nine original ingress sites and runs the real lookup on
both sides. `--media` selects ignored owner media and `--compile-only`
builds the shared checker and strict consumer without reading media.

The original implementation attribution is preserved. The maintainer
author placeholder requires Writer re-attribution before release.
