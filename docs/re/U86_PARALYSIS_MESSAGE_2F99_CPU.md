# U86 +2F99 paralysis-message caller

Census row 540, `OVL_0086_2F99`, is modeled by
`pr_u86_paralysis_message_2f99_cpu` in
`src/recovered/overlay_u86_paralysis_message_2f99_cpu.c`.
Dispatch ID 61 selects DS:6C78/6C7A and stub 0096:013D.
The installer segment fixup is at GAME.OVR +2AA77.
The retained checkpoints show installation with zero arrivals.
See Sheep Recall passage 364445 and Researcher run 673.

The original body occupies U86 [2F99h,2FC6h), GAME.OVR
[29FB1h,29FDEh), 45 bytes and 25 instruction starts through
RETF at +2FC5. SHA-256
`7413c411eb82a90b02705f5f751e97e57e1ff8f69279a7aff6db4b42f9e8c154`.
The literal at +2FC6 belongs to the following caller.

The original reads live DS:681B and preserves AH in the five
argument words, four with low byte zero. Raw StrLoad at +2FB9
copies the 13-byte Pascal literal from +2F8C into SS:[BP-0Dh],
leaving the adjacent BP-0Eh scratch byte intact. The synthetic
+08C3 worker receives the full far frame and supplies RETF 0Eh
to +2FC2. The outer RETF uses the live return frame.

The profile uses 1 MiB flat A20-off RAM, entry SP 0026h..FFFCh,
immutable loaded code and literal, and non-wrapping reached
SS frames. Pinned original-byte replay matched CPU, FLAGS,
full RAM and ordered frames in 20 cases covering all 25 starts,
17 synthetic frames and 19 original StrLoad executions. The
cases include ID and AH variation, saved-BP aliases, relocated
bindings and frames, A20 and stack boundaries, the adjacent
scratch sentinel, and stops and transfers. Malformed call sites
were compared at their pre-instruction guards. Native loading,
activation, worker effects, display and EGA remain unverified.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
