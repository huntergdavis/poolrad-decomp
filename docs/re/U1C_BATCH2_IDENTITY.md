# U1C batch 2: identity cards (PR #2234)

These are the written identity arguments for the nine strict rows of batch 2 ([poolrad-batch-prs], OWNER 2026-12-13). Both reviewers judge them.

## Strict-row evidence link for 0E5E and 0DEF

`docs/re/strict_full_c_addresses.csv` cites this document for `OVL_001C_0E5E` and `OVL_001C_0DEF` (Coordinator ruling A, 2026-12-13). `tools/overlay/check_evidence_docs.py:41-61` accepts only these id forms: `OVL_001C_0E5E`, `001C:0E5E`, `0x001c:0x0e5e`, `+0E5E`, `0x0E5E` and `28:0E5E`. The reviewed batch-1 docs say only `U1C:0E5E` / `U1C:0DEF`. Their bytes stay as reviewed, and the checkpoint's per-function `evidence_doc` stays the CPU doc linked in each card below.

## Why there is no `reviewed_function_identities.csv` row

All nine addresses are ECL opcode handlers of unit 0x1C, listed in `ECL_HANDLERS` at `tools/overlay/classify_overlay.py:161-165`. That list feeds `BASE_VERIFIED` (`:166`), the historical game_verified identity set.
`load_reviewed_identities()` rejects a CSV row for any address already in `BASE_VERIFIED`: it raises `duplicate reviewed game identity` (`tools/overlay/classify_overlay.py:191-192`).
So the identity basis is the base-verified (form-1/resident) classification, the same as for the merged U1C credits 0234, 0292 and 0EBC.
This grant changes no identity: verified game identities stay 383, and the projection leaves `overlay_classification.csv` byte-identical.

Each card carries the six `reviewed_function_identities.csv` fields, plus the basis lines at the batch base `fb442ec359fd22172fe324e9735c85b3808581e9` (line numbers are unchanged at the batch head).
`reviewed_commit` is the function's reviewed evidence commit, an ancestor of the batch head. `body_sha256` is the SHA-256 of the body bytes in `GAME.OVR` at the classification row's `ovr_offset`, recomputed for this grant; it matches the evidence doc.

## OVL_001C_0E5E (ECL GETTABLE)

- id: `OVL_001C_0E5E`
- evidence_doc: `docs/re/OVL_001C_0E5E_CPU.md` ([OVL_001C_0E5E_CPU.md](OVL_001C_0E5E_CPU.md))
- review_pr: 2234 (this batch PR)
- reviewed_commit: `775f144d5130dbeda0d60aab2ad3489be3acbfe9` (evidence commit)
- body_sha256: `30aabe87e9b1c4ac74b51cc202f2657be9ca70e40df0f76d55b2f0010c554db1`
- body_bytes: 94
- Basis: `tools/overlay/classify_overlay.py:163` lists `0x0E5E` in `ECL_HANDLERS`, so `(0x1c, 0x0E5E)` is in `BASE_VERIFIED` (`:166`). `docs/re/overlay_classification.csv:29` reads `0x1c:0x0e5e,0x1c,0x0e5e,7076,B,0,game_verified,verified`.

## OVL_001C_0DEF (ECL AND/OR)

- id: `OVL_001C_0DEF`
- evidence_doc: `docs/re/OVL_001C_0DEF_CPU.md` ([OVL_001C_0DEF_CPU.md](OVL_001C_0DEF_CPU.md))
- review_pr: 2234 (this batch PR)
- reviewed_commit: `401e2559b7d6e6e345ded4cbf01da152c4d6f56d` (evidence commit)
- body_sha256: `0c16bd23a8d5f91bf2131b9b8c2ae9cf785a88f919bf2f613ff6abb10f226967`
- body_bytes: 111
- Basis: `tools/overlay/classify_overlay.py:164` lists `0x0DEF` in `ECL_HANDLERS`, so `(0x1c, 0x0DEF)` is in `BASE_VERIFIED` (`:166`). `docs/re/overlay_classification.csv:28` reads `0x1c:0x0def,0x1c,0x0def,6965,B,0,game_verified,verified`.

## OVL_001C_16C9 (ECL SURPRISE)

- id: `OVL_001C_16C9`
- evidence_doc: `docs/re/OVL_001C_16C9_CPU.md` ([OVL_001C_16C9_CPU.md](OVL_001C_16C9_CPU.md))
- review_pr: 2234 (this batch PR)
- reviewed_commit: `a1012ff2e912e22a7a9d2da497d2dddc615467bf` (evidence commit)
- body_sha256: `85c9d34635ee54fac2bcf25953df145e1ba558d9531a88da6375f0f1c1e1b6d8`
- body_bytes: 198
- Basis: `tools/overlay/classify_overlay.py:163` lists `0x16C9` in `ECL_HANDLERS`, so `(0x1c, 0x16C9)` is in `BASE_VERIFIED` (`:166`). `docs/re/overlay_classification.csv:38` reads `0x1c:0x16c9,0x1c,0x16c9,9231,B,0,game_verified,verified`.

## OVL_001C_1629 (ECL party SURPRISE)

- id: `OVL_001C_1629`
- evidence_doc: `docs/re/OVL_001C_1629_CPU.md` ([OVL_001C_1629_CPU.md](OVL_001C_1629_CPU.md))
- review_pr: 2234 (this batch PR)
- reviewed_commit: `518252f372fbe100b044ae3ac314bd828f02a9ed` (evidence commit)
- body_sha256: `d63cdc3dadb9a9cffce7594b4e7a564eda5a9ee01af2b3a447807d51f6d64e07`
- body_bytes: 160
- Basis: `tools/overlay/classify_overlay.py:163` lists `0x1629` in `ECL_HANDLERS`, so `(0x1c, 0x1629)` is in `BASE_VERIFIED` (`:166`). `docs/re/overlay_classification.csv:37` reads `0x1c:0x1629,0x1c,0x1629,9071,B,0,game_verified,verified`.

## OVL_001C_2C03 (ECL record search)

- id: `OVL_001C_2C03`
- evidence_doc: `docs/re/OVL_001C_2C03_CPU.md` ([OVL_001C_2C03_CPU.md](OVL_001C_2C03_CPU.md))
- review_pr: 2234 (this batch PR)
- reviewed_commit: `62986ac24b8891199477a3d96794c77b281a22e7` (evidence commit)
- body_sha256: `fcb6c2c304bd02708141d6cc162e03b0e8d911e240d9291b07f61f02f0067c5a`
- body_bytes: 204
- Basis: `tools/overlay/classify_overlay.py:164` lists `0x2C03` in `ECL_HANDLERS`, so `(0x1c, 0x2C03)` is in `BASE_VERIFIED` (`:166`). `docs/re/overlay_classification.csv:54` reads `0x1c:0x2c03,0x1c,0x2c03,14665,B,0,game_verified,verified`.

## OVL_001C_01A3 (ECL arithmetic)

- id: `OVL_001C_01A3`
- evidence_doc: `docs/re/OVL_001C_01A3_CPU.md` ([OVL_001C_01A3_CPU.md](OVL_001C_01A3_CPU.md))
- review_pr: 2234 (this batch PR)
- reviewed_commit: `44b34f4d81add7271ee76db19557784d6970b4cb` (evidence commit)
- body_sha256: `32f04c0374596652b532b94da3cd8eddfaa90108b8b3b7ed9f754c7591aa7707`
- body_bytes: 145
- Basis: `tools/overlay/classify_overlay.py:161` lists `0x01A3` in `ECL_HANDLERS`, so `(0x1c, 0x01A3)` is in `BASE_VERIFIED` (`:166`). `docs/re/overlay_classification.csv:12` reads `0x1c:0x01a3,0x1c,0x01a3,3817,B,0,game_verified,verified`.

## OVL_001C_12C6 (ECL PARTY STRENGTH)

- id: `OVL_001C_12C6`
- evidence_doc: `docs/re/OVL_001C_12C6_CPU.md` ([OVL_001C_12C6_CPU.md](OVL_001C_12C6_CPU.md))
- review_pr: 2234 (this batch PR)
- reviewed_commit: `fa8e5ec2c4c12cbff3ab44cc5f91749c50b8f3bb` (evidence commit)
- body_sha256: `d05d638ad745ffead625d9983e1ad6751d0ce20254c40cef299403b7fad18058`
- body_bytes: 273
- Basis: `tools/overlay/classify_overlay.py:162` lists `0x12C6` in `ECL_HANDLERS`, so `(0x1c, 0x12C6)` is in `BASE_VERIFIED` (`:166`). `docs/re/overlay_classification.csv:34` reads `0x1c:0x12c6,0x1c,0x12c6,8204,B,0,game_verified,verified`.

## OVL_001C_0126 (ECL COMPARE)

- id: `OVL_001C_0126`
- evidence_doc: `docs/re/OVL_001C_0126_CPU.md` ([OVL_001C_0126_CPU.md](OVL_001C_0126_CPU.md))
- review_pr: 2234 (this batch PR)
- reviewed_commit: `49779305eda7230997e62adcd75ac5ee31973047` (evidence commit)
- body_sha256: `330e74c38244df80bd2af04209126a207b5ebdf5dcf97c4781d4b960e2a52404`
- body_bytes: 125
- Basis: `tools/overlay/classify_overlay.py:161` lists `0x0126` in `ECL_HANDLERS`, so `(0x1c, 0x0126)` is in `BASE_VERIFIED` (`:166`). `docs/re/overlay_classification.csv:11` reads `0x1c:0x0126,0x1c,0x0126,3692,B,0,game_verified,verified`.

## OVL_001C_1435 (ECL party statistics)

- id: `OVL_001C_1435`
- evidence_doc: `docs/re/OVL_001C_1435_CPU.md` ([OVL_001C_1435_CPU.md](OVL_001C_1435_CPU.md))
- review_pr: 2234 (this batch PR)
- reviewed_commit: `0d2990db30b19d21ebfcfbd7b1700d7be80825f8` (evidence commit)
- body_sha256: `cc48d6044499007b8e31cbd858f1c9f9c23b48126250e2bf8fc4d2c92a563f95`
- body_bytes: 500
- Basis: `tools/overlay/classify_overlay.py:162` lists `0x1435` in `ECL_HANDLERS`, so `(0x1c, 0x1435)` is in `BASE_VERIFIED` (`:166`). `docs/re/overlay_classification.csv:36` reads `0x1c:0x1435,0x1c,0x1435,8571,B,0,game_verified,verified`.

## Not credited here: OVL_001C_13D7

13D7 is a nested far procedure that 1435 calls. Its evidence (commit `2fc37a194c9c86786ec923f0b9f23a51ee3e6be6`) is in this batch only because the 1435 C and checker need its code.
It is `game_evidenced`/`provisional` (`docs/re/overlay_classification.csv:35`) and is not in `BASE_VERIFIED`. It gets no strict row and no identity card here; its identity argument goes to batch 3.
