# U86 Haste caller at +2892

Census row 530, `OVL_0086_2892`, is one game-owned far callable.
Spell ID 48 selects DS:6C44/6C46. Installer +369D..+36A9 sets stub
0096:0115, public entry 49, with fixup-backed segment at +36A1.
Sheep Recall 364293 records original installation and loading, with zero
observed handler entries in the retained captures.

The original occupies U0086 [2892,28BC), GAME.OVR [298AA,298D4),
42 bytes and 20 starts through RETF at +28BB. SHA-256
`606f5d7e698a9f498172cfdc9506971b83b49bd6cf951bf62302405ce02b0ed5`.
StrLoad reads the preceding Pascal literal at +2888.

`src/recovered/overlay_u86_status_2892_full.c` carries the retained
Claude lane implementation from `d293038f03edb0fc531f40030651616586032a31`
with the live code operand update at `a85a9e8a505eee431653efbad4de51e60248f4b3`.
Sheep Recall 35278 and 35287 document the local source history. The C
is byte-identical to that tip. Current integration adds build registration,
evidence, census rows and a verified profile in the header. The original
author, date and Claude coauthor carry forward.

The caller pushes effect key 2Ah, then reads the active character from
DS:5D92/5D94 and pushes ES:[DI+10Eh] with AH preserved in both words.
At the far hook, the replay adapter composes raw SYSTEM StrLoad into
SS:[BP-0Ah]. The synthetic +2764 hook receives the retained string
pointer, selector and effect key. The model performs the helper's
RETF 8 from the live frame and uses the reached BP for its own return.

Pinned original-byte replay matched CPU, modeled FLAGS, full RAM and
ordered hook frames in 17 cases across all 20 caller starts, 16 original
StrLoad executions and 15 synthetic filter frames. Coverage includes
the key push changing the next selector read, a saved-BP alias, member
offset wrap, relocated bindings and frames, stack and A20 bounds,
abort and transfer. The retained scratch smoke test also passed.

Replay starts at the loaded handler entry under flat A20-off RAM with
intact code and literal and nonwrapping reached frames. Native C
integration, live Haste activation, target-filter effects, display and
EGA remain unverified. One bounded callable is eligible on merge.
Strict full-C credit is zero.
