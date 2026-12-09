# Base comparison for default media receipts

The owner-host default suite is `tools/run_media_checks.sh`. When main moves,
use the checked-in list and comparison below as **one prerequisite** for reusing
a successful receipt. This does not change CI, approve a credit, or authorize
skipping the suite on its own.

```sh
python3 tools/media-receipt/media-base-diff.py RECEIPT_BASE_SHA NEW_MAIN_SHA
```

Use full commit IDs from trusted refs in a clean checkout. Save the JSON report
and the checked-in `media-inputs.txt` in the credit evidence. The report records
the complete path list (including added/deleted sides of renames) and SHA-256
of the NUL-separated diff, checker and policy. Exit 0
(`base_path_decision: REUSE`) means a forward base change touched only listed
non-inputs, or touched no paths; both commits must carry the exact checker and
policy. The verdict is for the base-path comparison only. Anything else,
including a legacy base without the policy, a Git error, an unlisted path, a
protected input or a mode/type change on a non-input, means **rerun**.

For example, #2179 changed the expected count in
`tools/overlay/test_reviewed_near_only.py`. It is a media input because
`tools/run_media_checks.py` discovers `tools/overlay/test_*.py`; even this
accounting-only change disqualifies the old receipt.

Before reusing a receipt after the base-path check passes, obtain and retain
all of the following in the credit evidence:

- Old successful receipt: exact tested candidate head/tree and base, default
  suite/command and heavy ticket, exit 0, test count with no skips, and raw
  log digest. A run on some other candidate is not a receipt.
- New candidate head/tree and identical candidate delta against the new base
  (check the full binary diff of both base-to-candidate pairs, including
  generated and accounting files). A path pass for main says nothing about
  differences in the credit itself.
- Git state used by the actual suite: `test_conditional_dependency_contract`
  diffs against `origin/main`, and candidate queue regeneration reads refs
  and `git log --all`. A path diff cannot attest either. The receipt-base
  attestation must pin the resolved `origin/main` for each run/checkout,
  the candidate-delta attestation must cover the actual diff against that
  ref, and the queue-digest attestation must cover regeneration with the
  actual refs/history available. Unexplained differences or missing
  attestations mean rerun.
- Matching input content digests on the actual runs/checkouts: owner media,
  private captures/assets, generated inventory/callgraph/near inputs and
  candidate queue, and other out-of-tree or symlink referents used by the
  suite. Include the external heavy wrapper and unchanged toolchain,
  dependencies, invocation and environment. Git cannot attest these.

If any evidence is missing or ambiguous, rerun the default command on the
exact candidate at credit priority through the owner-host heavy wrapper.
Never use this decision to skip post-merge CI. The broker's check of the merge
tree against current main and exact-head review requirements still apply.
