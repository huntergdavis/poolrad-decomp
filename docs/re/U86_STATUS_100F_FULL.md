# U86 Bless caller at +100F

Census row 489, `OVL_0086_100F`, is one game-owned far callable.
Spell ID 1 selects DS:6B88/6B8A. Installer +343A..+3446 sets stub
0096:0057, public entry 11, with fixup-backed segment at +343E.
U9E slot 216 aliases the same cell. Sheep Recall 363583 records
installation and loading, with zero observed entries in the retained runs.

The original occupies U0086 [100F,1036), GAME.OVR [28027,2804E),
39 bytes and 18 starts through the plain RETF at +1035. SHA-256
`30569bf8ff23b4e37f0591a3a7927589bcec962961f76c51717406ab06305807`.
StrLoad reads the preceding literal at +1004. The following literal
belongs to the next handler.

`src/recovered/overlay_u86_status_100f_full.c` is the retained Claude
lane implementation from source commit `b927e49ef265da4124d92c983b2e6f3cbcff6652`
with the live code operand update at `c994ed6b853ea56de8ef618be0b12162c81e866d`.
Sheep Recall 35542 and 35277 record the local source history. The C body
is byte-identical to that retained tip. This recovery adds current build
registration, evidence and census rows, and clarifies the verified profile
in the public header. The original author, date and Claude coauthor carry forward.

The caller reads the active character from DS:5D92/5D94 and pushes
ES:[DI+10Eh] in AL with live AH. In the replay the far hook composes the
existing raw SYSTEM StrLoad, which copies the Pascal literal into
SS:[BP-0Bh]. The synthetic +0F4F hook sees the retained string pointer
and selector word, then the caller model performs RETF 6 from the live
frame. The caller completes its own far return from the reached BP.

The pinned original-byte replay matched CPU, modeled FLAGS, full RAM
and ordered hook frames in 15 cases across all 18 caller starts, 14
original StrLoad executions and 14 synthetic filter frames. Cases cover
selector/AH variation, the wrapped member field, saved-BP selector
alias, relocated bindings and frames, stack and A20 bounds, abort and
transfer. The retained scratch smoke test also passed.
The verified profile uses flat A20-off RAM, intact code and literal,
and nonwrapping reached frames. Replay starts at the loaded handler entry. Native
integration of the C model, live Bless activation, filter
effects, display and EGA remain unverified. One bounded callable is
eligible on merge. Strict full-C credit is zero.
