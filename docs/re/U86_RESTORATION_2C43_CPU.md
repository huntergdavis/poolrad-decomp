# U86 Restoration caller at +2C43

Census row 535, `OVL_0086_2C43`, is one game-owned far callable.
Spell ID 56 selects DS:6C64/6C66. Installer +3705..+3711 writes
stub 0096:0124, with fixup-backed segment operand at +3709.
Sheep Recall 364364 records original installation and loading with
zero observed handler entries in the retained captures.

The original occupies U0086 [2C43,2DF8), GAME.OVR [29C5B,29E10),
437 bytes and 158 starts through RETF at +2DF7. SHA-256
`f11d0e11061e114b00ddac3a13f6264f05b471a48fd9ceb6d82096fb0267c5f5`.
The Pascal literal at +2C37 is separate input. The following literal
belongs to the next handler.

`src/recovered/overlay_u86_restoration_2c43_cpu.c` exits when the
drain byte is zero. Otherwise it divides the reserve by the drain,
rereads the quotient and member as it updates the three health
bytes and reduces both drain fields. The eight-class scan compares
positive next-level thresholds against the best saved value, with
signed high and unsigned low words. Eligibility at +2F57 accepts
on AL zero and may change the live threshold before its second read.
If no class qualifies, the final update uses the retained stack
index. It increments the selected level and raises experience only
when below the saved threshold.

The synthetic eligibility, refresh and display boundaries use
RETF 6, RETF 4 and RETF 0Ch respectively. Refresh return is followed
by a reread of the outgoing member pointer and raw StrLoad into
SS:[BP-19h]. Pinned original-byte replay matched CPU, modeled FLAGS,
full ordinary RAM and ordered host frames in 38 cases across all
158 caller starts, 27 original StrLoad executions and 140 synthetic
frames. Coverage includes quotient and byte-wrap edges, ordered
quotient aliasing, threshold signs and ties, host-written thresholds,
retained index, rebinding, stack/A20 boundaries, stops and transfers.

Replay starts at the loaded entry with flat A20-off RAM, immutable code
and literal, and nonwrapping reached frames. The eight-iteration scan
stops before another increment if a host change would extend the scan.
Native C integration, live activation, real helper effects, display
and EGA remain unverified. One bounded callable is eligible on merge.
Strict full-C credit is zero.
