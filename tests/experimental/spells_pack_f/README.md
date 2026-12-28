# Spells Pack F — inactive experiment

F holds exactly 28 pre-existing stored rows and 1,312 cases. The original
private work split was 26 rows / 1,293 cases plus two name/move-held rows /
19 cases. Both rows are modeled under their existing names; the name/move
holds remain. No fixture edits, production registration, or recovery credit.

The installed workflow discovers `plain.sh` just as for the other packs:

```sh
bash tests/experimental/spells_pack_f/plain.sh O2
bash tests/experimental/spells_pack_f/plain.sh O2-NDEBUG
```

These media-free checks cover the immutable sample, native contract, and
adapter controls. The checks stay active with `NDEBUG`. They are not a
substitute for original-versus-retained-and-typed comparison.

The private `verify.py` runner takes an unused directory under ignored
`resources/`; its existing authorized original inputs must be available.
The manifest retains the original source/fixture pin. The F provenance
gate accepts only the whole original dependency pair or the exact reviewed
`7c438070` pair, with the other inherited blobs and modes unchanged. Each
stored case runs original first, with fresh retained and typed state in
each optimized mode. A separate `audit.py` readback checks the saved evidence
without executing cases. Never publish original media, listings or witnesses.

The checker does not treat a refusal as a prescribed stop or a match. Three
stored returns in `OVL_0086_1B11` (29, 45, 53) read beyond the typed local
frame after scripted callback writes. They remain in the denominator and
are reported as refusals by the stock verifier rather than hidden, changed,
or waived. Coverage from matching cases is bounded to the frozen inputs
and the compared helper, memory and return boundaries. It is not a gameplay
or real-callee equivalence claim.
