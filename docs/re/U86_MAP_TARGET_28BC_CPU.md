# U86 map target helper at +28BC

Census row 531, `OVL_0086_28BC`, is one game-owned far callable.
Sheep Recall 364303 establishes four original PUSH CS / near CALL
sites with CALL at +2B05, +2BE7, +2F75 and +31EA. The helper has
no public slot. Retained captures recorded zero arrivals.

The original occupies U0086 [28BC,295B), GAME.OVR [298D4,29973),
159 bytes and 61 starts through RETF 0Ch at +2958. SHA-256
`2a44b3a27db091ec0abd2d3e085f6c2cf5b3acfc97b2b85de12cb32e8f3a68f1`.

`src/recovered/overlay_u86_map_target_28bc_cpu.c` clears the caller's
output byte before the map query and sets it only for a nonzero
tile with an FFh marker. It rereads the occupant after the output
write. A nonzero occupant selects a member and sets DS:6819 to
0Ch. The helper passes the full saving-throw result to the effect
call, reaches the resident call, then clears the live DS:6819.
A zero occupant skips that sequence and leaves the flag alone.

Pinned original-byte replay matched CPU, FLAGS, full RAM and 101
ordered synthetic frames across 37 cases and all 61 starts.
Coverage includes the tile and occupant branch combinations,
maximum indices, full save-word forwarding, output aliasing
and rebinding, DS and stack relocation, A20, stops, transfers,
and reached-frame limits. A strict public-header consumer
compiled, linked and ran.

Replay starts at the loaded entry with flat A20-off RAM, immutable
code and bounded reached frames. Map query, saving throw, effect
and resident outcomes are synthetic, with original cleanup of
0Ch, 8, 0Ah and 2 argument bytes respectively. Native activation,
map, effect, display and EGA outcomes remain unverified.
One bounded callable is eligible on merge. Strict full-C credit is zero.
