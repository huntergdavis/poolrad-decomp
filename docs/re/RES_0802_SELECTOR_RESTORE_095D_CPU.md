# RES_0802 archive-selector restore at +095D

Absolute census row 791, RES_IMAGE_0897D, identifies one independently
entered body, RES_0802_095D. The executable extent is 0802:[095D,0968),
expanded [0897D,08988), START.EXE [089B4,089BF), 11 bytes and six
instruction starts through plain RETF at +0967. Body SHA-256
`13477f07f12a705a2d81da71b7a8c095ddaa2b0862535095dd2be3a6d3b24d54`.

Sheep Recall 357161 identifies two original U006F callers, +0664
after picture construction and +23CC on the transition save path.
The segment operands at +0667 and +23CF have original relocations.
The ECL property 0312h getter reads the restored active archive
selector, and the DAX opener uses it to select the archive path.
This resolves game ownership for the existing census body.
Historical source-unit authorship remains unresolved.

`src/recovered/resident_0802_selector_restore_095d_cpu.c` models the
complete call-free body. It saves BP, copies the saved selector at
DS:5377 through AL into DS:5376, restores BP, and performs the far
return. AH and FLAGS are preserved. Selector and stack aliases can
change the restored BP or return pair. The model uses loaded
immutable code and flat A20-off RAM with a nonwrapping stack frame.
Original caller activation is outside the replay scope.

The checker verifies both original media hashes, packed provenance
and the two relocation-backed call sites. It compares all six original
instruction starts in 319 cases with full CPU, FLAGS and RAM, including
all 256 selector values, relocated code, stack boundaries, saved-BP and
return-pair aliases, and A20 wrapping. No flags are masked. A strict
public C11 consumer compiled, linked and ran.

Run with owner media in ignored resources, or pass its directory via
`--media`.

```sh
python3 tools/overlay/res0802_selector_restore_095d_cpu_audit.py
python3 tools/overlay/check_checker_builds.py RES_0802_095D
```

One new bounded callable is eligible on merge. Independent strict
credit review is proposed for the same complete leaf. The protected
strict ledger is unchanged in this source change. The ownership
receipt records game +1 and unknown -1 for this row with physical
and library totals unchanged. Count that reclassification once.
