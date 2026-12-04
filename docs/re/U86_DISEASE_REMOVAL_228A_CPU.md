# U86 disease-removal helper at +228A

Census row 520, `OVL_0086_228A`, is one game-owned far callable.
Sheep Recall 364139 establishes two original PUSH CS / near CALL
sites, +2335/+2336 from the installed Cure Disease entry and
+2E89/+2E8A from the healing caller. The helper has no public
dispatch slot. Cure Disease stub 0096:00F2 enters +232F, whose
forwarding body shares the same accounting identity.

The original occupies U0086 [228A,232F), GAME.OVR [292A2,29347),
165 bytes and 61 starts through plain RETF at +232E. SHA-256
`f540d16a1f0e7a0c26ad697c0fc7dbf82bafebbd2c215ccddb5c50d6d22042b0`.
The retained captures recorded zero helper entries.

`src/recovered/overlay_u86_disease_removal_228a_cpu.c` sets DS:681F
and checks the selected target for keys 22h, 2Bh and 32h. A 2Bh hit
requests releases of 2Ch then 1Fh. A 32h hit requests release of
39h. The helper checks each returned AL, rereads the live target
before each call, clears the live DS flag on its epilogue and
returns the live saved result byte in AL. Lookup and release
callbacks supply RETF 6 and RETF 0Ah respectively.

Pinned original-byte replay matched CPU, FLAGS, full RAM and 131
ordered synthetic frames across 32 cases covering all 61 starts.
Cases include all eight lookup outcomes, live DS and target changes,
relocated SS and bindings, the DS flag aliasing the saved byte, A20,
stops, transfers and reached-frame guards. A strict public-header
consumer compiled, linked and ran.

Replay starts at the loaded entry with flat A20-off RAM, immutable
code and bounded stack frames. Lookup and release outcomes are
synthetic. Native C loading, activation and actual disease removal
remain unverified. One bounded callable is eligible on merge, with
zero strict full-C credit.
