# U3BD zero-mode view bands at +0174

Census row 622, `OVL_03BD_0174`, is one game-owned far callable.
Sheep Recall 354346 establishes the zero-mode branch of +05FD,
which enters through PUSH CS at +061D and near CALL at +061E
and resumes at +0621. The helper has no public slot.

The original occupies U03BD [0174,0211), GAME.OVR [2EA6B,2EB08),
157 bytes and 68 starts ending in plain RETF at +0210. SHA-256
`d6ef19fac74cc9aba046448a4e106c7265345f23d70925579b49471eb467c2e7`.

`src/recovered/overlay_u3bd_view_bands_0174_cpu.c` issues four
render calls for rows 16, 59, 60 and 62, with heights 43, 1, 2
and 42 respectively. Each frame selects horizontal index 2
and width 11, reads its own live mask from DS:6A60..6A63,
and passes live DS:260A and the destination at DS:4A20/4A22.
The caller uses each relocated :2632 binding and resumes after
the callee's RETF 12h. Its outer POP BP and RETF use live SS:SP.

Pinned original-byte replay matched CPU, FLAGS, full RAM and
71 ordered synthetic render frames across 25 cases and all 68
starts. It covered mask extremes, live DS and destination changes,
stack/destination aliasing, relocated frames and callees, A20,
stops, transfers and reached stack bounds. A strict public-header
consumer compiled, linked and ran.

Replay starts at the loaded entry with flat A20-off RAM and
immutable code. Render effects are synthetic. The separate
Run014 receipt verifies the first original rendering call only.
Native C activation, a complete live view update, display and EGA
remain unverified. One bounded callable is eligible on merge.
Strict full-C credit is zero.
