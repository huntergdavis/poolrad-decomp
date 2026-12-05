# Resident character-level predicate at 00BA:+2F57

Census row 726, RES_IMAGE_03AF7 / RES_00BA_2F57. Pinned DOS v1.3
U0086:+2D4A reaches this entry with segment fixup +2D4D. The
caller's result test uses the predicate in the spell-selection path.
The routine directly reads character class +2Eh, the signed-index
level field at +96h, and Strength +10h. Sheep Recall 355856
documents both ownership factors. This identity is distinct from
OVL_0038_2F57 and retains the prior ownership determination once.

The call-free original occupies 00BA:[2F57,309E), expanded
[03AF7,03C3E), packed START.EXE [03BAD,03CF4), 327 bytes and 110
instruction starts through RETF 6 at +309B. Body SHA-256
`92d1395ec0d47b1090757be19c072701fb430715adcb0c02cc4013207ff5f51c`.

`src/recovered/resident_00ba_level_2f57_cpu.c` models the full body.
The order of comparisons preserves the last arithmetic FLAGS and
the reached pointer loads. The signed index, local stack bytes,
live far return, and offset arithmetic are visible in the replay.
The strict public C11 consumer passed. All 580 original-byte cases
matched CPU, FLAGS, and full RAM across 110/110 instruction starts,
including class and Strength thresholds, signed indices, stack limits,
relocation, and aliasing. The supported profile is flat A20-off RAM, immutable code, and
nonwrapping stack offsets. Native gameplay and device integration
are outside this comparison.

One bounded callable on merge. The call-free original-byte proof is
available for a separate strict proposal. This patch changes no strict
ledger or ownership totals. The maintainer author placeholder
requires Writer re-attribution before release.

The retained checker `tools/overlay/res00ba_level_2f57_cpu_audit.py`
verifies both media hashes, packed provenance, reachable instruction
closure, and the original ingress. Run with `--media` to supply owner
media or `--compile-only` for the media-free strict public consumer.
