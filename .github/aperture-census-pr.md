The aperture census workflow opened this PR to recover unexpected drift on `main` after running `tools/overlay/aperture_census.py --write`.

PRs that change census inputs include the exact generated CSV changes. Both branch-push and pull-request CI run the same strict check.

For this recovery PR, verify the following against current `main`.

- The diff changes only `docs/re/aperture_observability.csv` and `docs/re/aperture_pairs.csv`.
- The diff matches regeneration from the committed model sources. Run `python3 tools/overlay/aperture_census.py --check` on this head.
- Every added, removed, or changed row follows from those sources. Identify the source change behind any unexpected row before approving.

The workflow runs the census generator. Build, CTest, and media verification require separate checks.
