# U86 coordinate effect caller at +2F4D

Census row 539, `OVL_0086_2F4D`, is one game-owned far callable.
Spell ID 60 selects DS:6C74/6C76. Installer +3739..+3745 writes
stub 0096:0138, with fixup-backed segment operand at +373D.
Sheep Recall 364439 records original installation and loading, with
zero observed handler entries in the retained captures.

The original occupies U0086 [2F4D,2F8C), GAME.OVR [29F65,29FA4),
63 bytes and 35 starts through RETF at +2F8B. SHA-256
`2dbc72a703b6541f0c7a49a14bd843cc398e59204919989e962e9ed94db00955`.
The following Pascal literal belongs to the next handler.

`src/recovered/overlay_u86_coordinate_effect_2f4d_cpu.c` reads the
selected coordinates in source order and composes raw U9E +0DE3 and
SYSTEM Random for one six-sided die. The first synthetic worker at
+28BC receives the coordinates, roll plus 20, key 4 and a local byte
pointer. Its RETF 0Ch resumes at +2F78. The caller proceeds without
testing the output byte. The +295B worker receives 3, 20, 4 and 0 in
push order, with live AH. Its RETF 8 resumes at +2F88. Sheep Recall
364303 and 364312 establish the separate workers' original boundaries.

Pinned original-byte replay matched CPU, modeled FLAGS, full ordinary
RAM and ordered host frames in 29 cases across all 35 caller starts,
26 loaded dice entries, 25 original Random calls and 42 synthetic
frames. Cases exercise all die faces and magnitudes 21–26, the first
coordinate push aliasing the second read, ignored output values, live
AH, relocated bindings and frames, A20 and stack limits, stops and
transfers.

Replay starts at the loaded entry in flat A20-off RAM with immutable
code and nonwrapping reached frames. Native C integration, live
activation, the two workers' actual effects, display and EGA remain
unverified. One bounded callable is eligible on merge. Strict full-C
credit is zero.
