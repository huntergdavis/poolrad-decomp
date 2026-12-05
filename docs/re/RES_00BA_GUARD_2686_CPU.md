# Resident Guard at 00BA:+2686

Census row 715, RES_IMAGE_03226 / RES_00BA_2686. Pinned DOS v1.3
original callers U002F:+0F80 and U0031:+0F9D are reached from
+0E45 and +0F4F respectively, with segment fixups at +0F83 and +0FA0.
The body is 00BA:[2686,26C2), image [03226,03262), packed START.EXE
[032EA,03326), 60 bytes and 24 instruction starts through RETF 4.
Body SHA-256
`e80a0f053622a2a05985374e68c0e1aa04b3459b9f745f2ca47c0830b20cb732`.
Sheep Recall 355702 establishes the Guard action and the linked
character-record guard flag at +7. U002F:+0F76 tests the Guard menu
choice, and U005E:+068D consumes the same flag during candidate selection.

`src/recovered/resident_00ba_guard_2686_cpu.c` models the whole
caller. It saves the reset result, rereads the character and linked
record pointers, writes the guard byte, passes the local string buffer
to StrLoad and display, then retrieves the saved AL and returns.
The target reset, StrLoad and display executions are explicit host
boundaries. Stop, malformed call and changed continuation retain the
reached guest state. Replay matched 49 cases across all 24 starts and 135 reached host
frames. It compares CPU, FLAGS, full RAM and ordered
far frames from original entry through return or the reached boundary,
including pointer rebinding, relocation and guard-byte aliasing.
Native activation, dependency effects and display are outside this
comparison.

One bounded callable on merge. Strict accounting and the prior ownership
determination are separate. The commit uses the maintainer author
placeholder and requires Writer re-attribution before release.
