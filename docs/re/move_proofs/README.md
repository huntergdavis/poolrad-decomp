# Step 4 production relocation proof

Ship `tools/readable/step4_production_gate.py` and `tools/readable/step4_ci_inputs.py` together in the first approved move batch. This package does not install a workflow trigger on its own. The production proof is not a test-object comparison, a link, or a gameplay/parity claim. Actual case results are gathered separately with the existing test runners.

## Inputs and command

The reviewed JSON plan records `base`, `base_tree`, `source_moves`, `symbol_names`, `expected_changed_src`, `changed_headers`, `expected_production_tus`, `expected_cmake_routes` (relative source, target directory, profile index), and `standalone_profiles`. A standalone entry names the tracked recipe, before/after recipe SHA-256, relative production source, distinct route name, compile flags, and a fixture locator if the script derives the source from a case manifest. Use repo-relative paths only. The plan must enumerate all affected production sources, including ones omitted from CMake. Record an exact approved plan SHA-256 and the previous and candidate Git commits and trees out of band. Do not infer the pair by consulting the newest `main` midway through a run.

Run on a trusted CI runner or approved private machine configuration, once for the approved batch head, under the resource policy. The compiler/toolchain is shown in the emitted receipt. Pass an absolute work directory outside the checkout; it must not already exist.

```sh
python3 -Bu tools/readable/step4_ci_inputs.py \
  --repo "$PWD" --plan "$PLAN" --plan-sha256 "$PLAN_SHA256" \
  --base "$PREVIOUS_COMMIT" --base-tree "$PREVIOUS_TREE" \
  --head "$CANDIDATE_COMMIT" --head-tree "$CANDIDATE_TREE" \
  --out "$WORK" --expect-pairs "$APPROVED_PAIR_COUNT" -j4 --run
```

In a CI step, receive exact pins via inputs or known event metadata from a trusted ref; do not interpolate unchecked inputs into shell source. Use read-only repository permissions, one stage per approved head, and text-only artifacts: `prepared.json`, `receipt/inputs.json`, `receipt/objects.jsonl`, `receipt/summary.json`, and captured stdout. The optional `--run` is required for any object claim. Without it, this is a profile/closure preparation only and count `objects_tested` is zero. A missing summary is a failed/incomplete proof, not a pass.

The runner verifies frozen baseline Git blobs and the candidate against an exact edit receipt, then checks allocated code and data, global exports/imports, local and external relocations, and mapped dependencies. The allowed external renames form an exact bijection. Every production source is compiled at `-O0` and `-O2`; a distinct original optimization is also retained for explicit standalone profiles. A source or a recipe omitted from coverage, an ambiguous map, unexpected paths, dependency change, or any comparison mismatch fails closed. Mark the batch verified only when every expected production pair and the separate actual test/case gates pass.
