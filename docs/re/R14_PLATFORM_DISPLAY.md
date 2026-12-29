# R14 Platform, Display, and runtime foundation

This is the first standalone source slice on main
`633b989bfd237c450b8c50ae19bac8a47589ce33`. It carries the Platform and Display
bodies together with their Common, Map, Shared, Economy, and Save runtime
foundation. Combat, Encounters, Party, and Spells contribute interfaces only.
The nine runtime model headers are byte-identical to the existing public model
headers; their separate include root is used by the frozen runtime build.

The 51-file C inventory consists of 19 transformed files at existing paths,
22 Display bodies, and 10 auxiliary units. One auxiliary is a byte-identical
move from `src/game/map/human/directions.c` to `src/game/map/directions.c`.
The existing model test and its documentation now use that single path. No
legacy checker implementations are linked into the R14 overlay by this change.

## Source and build evidence

- Freeze manifest SHA-256:
  `732400f5a6fb424974a5e7bdb78a800801aab703984a958e4f00ae2dc05d3d31`.
  The complete manifest verified. The text location include describes 783
  source/offset/length/encoding entries; it does not store game text.
- In a separate build tree, overlay the candidate files on the matching frozen
  integration sources. Run the frozen archive Makefile with its default O0
  settings (`make -j2`), then configure its driver with SDL2 enabled and the
  rebuilt archive's integration root and build the existing `poolrad_r1`
  target. Repeat with SDL2 disabled for the headless link. GNU C 15.2 and SDL2
  2.32.10 built a 122-member archive that was byte-identical to the frozen
  archive. Both executables also matched their frozen counterparts: SDL2
  `3b710df28814a1c72a9a9d25f207d66c7f614c593a88daa5851055875d7f088b`;
  headless `5d2090f5ac7d1d0eef4f2de846e4827283100dadfb53c21122a0d5ebdfa3e982`.
  The O2 attempt failed under the unchanged warning policy on two potential
  path truncations in `save/save.c`; this is not an O2 build claim.
- A separate sealed link inventory found 714 planned names defined by the
  expected archive members. Both the SDL2 and headless links contain 708 of
  those names, under normal static-archive extraction. The six omitted names
  are from the Shared ECL member, including `ecl_compare_strings`. Archive
  membership and linked symbol presence do not show execution.

## Limits and follow-up

The existing model suite passed 16 tests. The basename-based model census
cannot distinguish `common/state.c` from `map/state.c`, or `display/video.c`
from `platform/video.c`. The flag and aperture checks stop at the first
collision. `git diff --check` reports three frozen blank lines at EOF in
`common/state.c`, `display/menus.c`, and `shared/gameplay.c`; the source bytes
are preserved. No check or warning policy is relaxed here.

The full link uses the remaining frozen area and driver sources as private
build inputs; the public slice alone is not a complete executable. No runtime
route was exercised and no bench comparison was rerun. There is no checker
registration, callable-denominator change, or strict-credit delta. Receipt
reconciliation and the repository-check follow-up are tracked in #2521.
