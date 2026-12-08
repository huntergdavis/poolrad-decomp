# Resident clipped sprite compositor at +0D71

Census row 742, RES_IMAGE_053B1 / RES_0464_0D71, names one existing
resident body. Sheep Recall 356213 documents sixteen original
relocation-backed far callers and game ownership through the
sprite clipping selector and dirty-row tables used by the display path.

The original 0464:[0D71,1484) is 1,811 executable bytes and 689
instructions, SHA-256
`42a9076df3357a1431eb7f4da2f1f1174614aeb747b56ef8df21f723fc9e2478`.
It returns at +1481 with RETF 10h. The generated case body uses the
tracked raw emitter, the sibling 08D4 flag and bus conventions, and the
merged SYSTEM LongInt multiply +0A5B and Move +1685. Shifts in the
sprite routine itself are modeled by the raw emitter's shift helper.
Run 705 supplies the retained prototype lineage.

The registered `tools/overlay/res0464_sprite_0d71_cpu_audit.py` uses owner
START.EXE and can build without media using `--compile-only`. Eighteen
directed cases cover display modes 0, 1 and 2, clipping enabled and
disabled, negative and positive coordinates, and reached reject and
draw paths. All cases compared 14 CPU words including raw FLAGS and
the 1 MiB backing buffer through the outer far return. In these
fixtures 552 target starts, 12 original LongInt multiply and 192
original Move entries were observed, with matching C call counts.
No synthetic dependency provides a return.

The admitted profile has immutable loaded code, valid disjoint sprite
records and stack in flat A20-off RAM, and no data accesses into the EGA
aperture. The checker refuses an original run that touches the aperture.
The 18 cases are directed coverage, not exhaustive path or intermediate
FLAGS coverage. Raw FLAGS agreement at the outer return does not
establish architecturally undefined MUL or multi-count Shift flags,
native activation, attached EGA, or aperture-crossing Move behavior.
Owner media remains private. No credit is claimed in this change.
Project placeholder attribution requires verified Writer re-attribution
before public release.
