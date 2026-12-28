# Spells Batch 2: relocation evidence

This relocates 107 approved spell/effect routines in 107 intact translation units. Stable identities, catalogue names and limits, registrations and credit are unchanged. Case and C test edits are restricted to source/symbol bindings and the reviewed comment for the portable callback. No gameplay or full-project link claim is made.

## Exact measured pins

| Input | SHA / count |
|---|---|
| Base commit | `de75dbf8669843eb34003b27609958887ebe6007` |
| Base tree | `a9948a22bd38bfd1eac95a5e505d9407fb6a35b7` |
| Measured candidate | `da333b0aa702d0615d886a2bbb84b80e48438899` |
| Measured candidate tree | `4edf8e95b5684f56fab160d2ae31d18ef734a9a6` |
| Full binary diff SHA-256 | `afd95e3fa39346e753c992b64ffea743b671cd5dff7793db71e22a6cf8bef732` |
| Exact [production plan](spells-batch2-production.json) SHA-256 | `d5bec58f8de0d4e97ea22d54099c17abfd5fc8a84e2d0058a65c4a7b047f19d5` |
| Ordered pair keys SHA-256 | `eba3e35ea6b9808f4cba52e1ccfe54495c407aefaa9be7dd39f64a1bcecb5fad` |
| Actual production pair receipt SHA-256 | `3b7e532c109ea71cbd673d5c7eb50feff27e59159a8fb13a15ade107619498c8` |
| Terminal production summary SHA-256 | `fba2faba1c1b0dfc17638f2c97e3d8443a7a9583784c5fa600c067f9fd37ed48` |
| Checked seal SHA-256 | `b8ae33f94832c6075b790f5188a4ede3f0a167b0a9a037c4857dad97e6426bdc` |
| Registered cases receipt SHA-256 | `810e3956b41ccedb7a5167d31e9e37758d058c422f5197354b7d71d434e2554b` |
| Census generation/check receipt SHA-256 | `14134fa646141d5bc346e399df69f445dc3483b651ef90b25c0607abe624bbaf` |

The production proof compared **7,332/7,332 matching pairs** across 744 production TUs (733 CMake profiles, 2,212 standalone profiles including the exact map `pick.sh`). The 14,664 compiled objects cover 2,945 `-O0`, 1,442 original `-O1`, and 2,945 `-O2` pairs. Equality covers mapped allocated code/data, exports, imports, dependencies and relocations, not raw object metadata or test objects.

The original-byte checker passed **3,466/3,466 cases from 106 manifests** on each side; the three portable consumers passed and the registered C harness compiled on each side. The official aperture census regenerated and passed its strict check and 20 regression tests; all 1,485 model rows and 158 caller/callee rows matched as mapped multisets. The pair CSV remained byte-identical. Eight custom address markers and one stock address marker were verified by exact inverse; all 771 locked identities and 33 A-LIMITED rows were preserved.

The proof was measured on the candidate commit/tree above, not on a later evidence-only commit that adds this note and plan. The proposed evidence package changes no production source, header, recipe, case, or generated registry.

## Reproduction

At the measured candidate's proof-tool revision, use the checked-in `tools/readable/step4_ci_inputs.py` and the linked production plan. Both pinned commits and trees must be available locally. Use a fresh output directory and run only under an admitted resource scope.

```sh
python3 -Bu tools/readable/step4_ci_inputs.py \
  --repo "$PINNED_REPO" --base de75dbf8669843eb34003b27609958887ebe6007 \
  --base-tree a9948a22bd38bfd1eac95a5e505d9407fb6a35b7 \
  --head da333b0aa702d0615d886a2bbb84b80e48438899 --head-tree 4edf8e95b5684f56fab160d2ae31d18ef734a9a6 \
  --plan docs/re/move_proofs/spells-batch2-production.json \
  --plan-sha256 d5bec58f8de0d4e97ea22d54099c17abfd5fc8a84e2d0058a65c4a7b047f19d5 \
  --out "$NEW_OUTPUT" --expect-pairs 7332 --jobs 2 --run
```

Without `--run` this only prepares and checks inputs; it does not compare production objects. Timing and receipt ordering can vary on reproduction.
