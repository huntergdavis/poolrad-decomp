# U86 +2604 Bestow Curse

Census row 526, `OVL_0086_2604`, is modeled by
`pr_u86_bestow_curse_2604_cpu` in
`src/recovered/overlay_u86_bestow_curse_2604_cpu.c`.
Spell ID 44 selects DS:6C34/6C36 and stub 0096:0106.
The installer relocation is at GAME.OVR +2AA55. Both retained
captures record installation and zero handler arrivals.
See Sheep Recall passage 364232 and Researcher run 668.

The original body occupies U86 [2604h,2631h), GAME.OVR
[2961Ch,29649h), 45 bytes and 25 instruction starts.
SHA-256
`9f68477a0724ebdc8fcbe385d89b75ffd15fbecd6dc527a1742c678f0d797d6c`.
The literal at +2631 belongs to the following routine.

The caller reads live DS:681B and preserves AH in the five
argument words, four with low byte zero. Raw StrLoad at +2624
copies the preceding 17-byte Pascal literal at +25F3 into
SS:[BP-11h]. The scratch byte at BP-12h lies outside that
destination. The synthetic +08C3 callback receives the reached
far frame and supplies RETF 0Eh to +262D. The final RETF reads
the live outer frame.

The profile is 1 MiB flat A20-off RAM with initial SP
002Ah..FFFCh, immutable loaded code and literal, and non-wrapping
reached SS frames. Differential playback of pinned originals
matched CPU, FLAGS, full RAM and ordered frames in 20 cases
covering 25 starts, 17 synthetic frames and 19 original StrLoad
executions. Cases cover live ID and AH, both saved-BP aliases,
relocated bindings and outer frames, stack/A20 boundaries,
the adjacent scratch sentinel, and code and host stops and transfers.
Native activation, actual curse effects, display and EGA remain unverified.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
