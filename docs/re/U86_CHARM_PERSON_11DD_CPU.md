# U86 Charm Person caller at +11DD

Census row 497, `OVL_0086_11DD`, is one game-owned far callable.
Sheep Recall 363673 establishes spell ID 10 through installed
stub 0096:007F. Installer +34AF..+34B8 writes DS:6BAC/6BAE.
The segment operand at +34B3 has GAME.OVR fixup +2AA11.
Retained captures recorded installation and zero handler arrivals.

The original occupies U0086 [11DD,1299), GAME.OVR [281F5,282B1),
188 bytes and 79 starts through plain RETF at +1298. SHA-256
`92a6bf621b30bbf73e5a3b14b25f3e59c687171aa348c3c8178d850f800bd9a7`.
The following Pascal string belongs to the Enlarge caller.

`src/recovered/overlay_u86_charm_person_11dd_cpu.c` saves the target
and rejects when either tested target byte exceeds 1. The rejection
message uses raw StrLoad. The success path composes raw class-value
+26C2, adds the signed caster byte scaled by 128, and passes the
word and a second raw StrLoad message to +08C3. The sidecar lookup
uses the saved target. On a hit, dispatch uses the live DS target
and the lookup's returned pointer.

Pinned original-byte replay matched CPU, FLAGS, full RAM and 75
ordered synthetic frames in 38 cases across all 79 starts, with
31 class-value calls and 35 original StrLoad executions. It covered
both rejection gates, signed arithmetic edges, class variants,
lookup miss and hit, live DS and stack changes, relocated calls,
A20, stops, transfers and bounded frames. A strict public-header
consumer compiled, linked and ran.

Replay starts at the loaded entry with flat A20-off RAM and immutable
code and literals. Display, worker, lookup and dispatch effects are
synthetic. Native C loading, activation, downstream charm effects,
display and EGA remain unverified. One bounded callable is eligible
on merge. Strict full-C credit is zero.
