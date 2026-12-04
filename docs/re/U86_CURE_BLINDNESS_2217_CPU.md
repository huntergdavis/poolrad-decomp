# U86 +2217 Cure Blindness

Census row 518, `OVL_0086_2217`, is modeled by
`pr_u86_cure_blindness_2217_cpu` in
`src/recovered/overlay_u86_cure_blindness_2217_cpu.c`.
The original installer binds 0096:00E8 at DS:6C18/6C1A for
spell ID 37. The +3612 segment fixup is at GAME.OVR +2AA47.
Both retained captures record installation and zero entries.
See Sheep Recall ownership passage 364128.

The 61 executable bytes cover 25 starts in U86 [2217h,2254h),
GAME.OVR [2922Fh,2926Ch). The SHA-256 is
`280fea8e1713235d2d1b01273ad3ba4516d45e3005684b7ef6815d724ed9694f`.
The following nine-byte literal belongs to +225D. The spell
caller is separate from the U1E temple service.

The lookup boundary at +2228 calls the relocated :006B stub
with target DS:6C95/6C97 and effect key 21h. A zero AL bypasses
display. On a hit the caller rereads both target words through
live DS, supplies flag 1, and raw StrLoad copies the eight-byte
Pascal literal at +220F into SS:[BP-8]. The relocated :1FEB
display boundary receives the string pointer, flag and target.
Both host boundaries own callee effects, including cleanup and
any control transfer. This wrapper leaves the existing U9E
+1081 helper as a separate model.

The profile uses 1 MiB flat A20-off RAM, initial SP 001Ch..FFFCh,
immutable code and literal, and non-wrapping reached SS frames.
A pinned-media original-byte differential matched CPU, FLAGS,
full RAM and order and contents of 25 synthetic frames across
17 cases, all 25 starts and 11 original StrLoad executions.
Cases covered miss, hit, live DS and target changes, stack alias,
relocated bindings, stack endpoints, A20 wrap and reached stops or
transfers. Malformed call sites were compared at the model's
pre-instruction guards. Native loading, activation, actual effect
removal, display and EGA remain unverified.
