# U86 Reduce caller at +136E

Census row 499, `OVL_0086_136E`, is one game-owned far callable.
Spell ID 13 selects DS:6BB8/6BBA at dispatcher +0EBD. Installer
+34D6..+34DF writes stub 0096:0089 with the segment operand at +34DA
backed by GAME.OVR fixup +2AA17. Sheep Recall 363780 records original
installation and loading with zero observed arrivals in the retained captures.

The original occupies U0086 [136E,13CC), GAME.OVR [28386,283E4),
94 bytes and 38 starts through plain RETF at +13CB. SHA-256
`d59e2e2fd53ccc6e49f50007f32e9e1b8bd15172d3bfa56fb312c1c249788634`.
The following Pascal literal belongs to the Friends caller.

`src/recovered/overlay_u86_reduce_136e_cpu.c` checks DS:6C94 and calls
the save check with index 4 and modifier 0. A successful save returns
immediately. A failed save reaches the lookup with key 0Ch. A lookup
hit rereads the target, copies the original Pascal message with raw
SYSTEM StrLoad and reaches display. The save, lookup and display hooks
supply their original argument cleanup of 8, 6 and 0Ch bytes respectively.

Pinned original-byte replay matched CPU, FLAGS, full RAM and 54 ordered
synthetic frames in 27 cases covering all 38 caller starts and 13
original StrLoad executions. Coverage includes all gate outcomes, live
target rereads after DS changes, relocated frames and bindings, the A20
seam, stops, transfers, bad call sites and reached-frame guards. A strict
consumer using the public header compiled, linked and ran.

Replay starts at the loaded entry with flat A20-off RAM, immutable code
and bounded reached stack frames. Save, lookup and display outcomes are
synthetic. Native C loading and activation, saving-throw behavior,
effect removal, display and EGA remain unverified. One bounded callable
is eligible on merge, with zero strict full-C credit.
