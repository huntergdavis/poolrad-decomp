# U005E ally-attack decision at +2998

Census row 334 identifies OVL_005E_2998, slot 16 at original stub
0068:0070. Sheep Recall 361469 verifies U002F:+0D8B with fixup +0D8E
and U005E:+2C65 preceded by PUSH CS. Code occupies U005E [2998,2A69)
and GAME.OVR [15193,15264), 209 bytes and 67 instruction starts
ending in RETF 8 at +2A66. Body SHA-256
`587680a47f557dd63459a6e137d79cf02b5711a2d15ed6083704c755e610bd25`.
The preceding question and following menu data are outside the body.

`src/recovered/overlay_u5e_ally_attack_2998_cpu.c` composes raw
resident +23B7 to check the first argument against the other member's
side byte. An existing match or override returns true. Otherwise raw
StrLoad copies the question and the relocated :0039 selector receives
the original option words and question pointer. Only uppercase Y
sets the decision markers and scans live party links. The routine
updates qualifying member state, clears target pointers and composes
raw resident +23DB to update the party counts.

The strict public C11 consumer compiled, linked and ran. Original-byte
replay matched CPU, FLAGS, full RAM and ordered selector frames in
41 cases across all 67 caller starts, with 40 raw probes, 27 original
StrLoad calls, 15 raw counts and 24 instrumented selector frames.
The comparisons cover threshold/status branches, non-Y results,
ordered alias writes, live list changes, relocated bindings and
stack, A20, bad bindings, budget and frame stops, and alternate return.

Replay starts at the loaded entry and uses flat A20-off RAM,
immutable code, nonwrapping reached frames and reached far-pointer
offsets through FFFCh. The selector is synthetic with RETF 0Ah.
Native loading, activation, the real selector and display effects
remain outside this evidence. One bounded callable is eligible on
merge. Strict full-C credit is zero.
