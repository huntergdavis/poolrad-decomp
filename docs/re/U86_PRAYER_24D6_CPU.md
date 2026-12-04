# U86 +24D6 Prayer

Census row 524, `OVL_0086_24D6`, is modeled by
`pr_u86_prayer_24d6_cpu` in
`src/recovered/overlay_u86_prayer_24d6_cpu.c`.
Spell ID 42 selects DS:6C2C/6C2E and stub 0096:0101.
The installer fixup is at GAME.OVR +2AA51. Retained captures
show installation and zero handler arrivals. See Sheep Recall
passage 364197.

The body occupies U86 [24D6h,251Eh), GAME.OVR [294EEh,29536h),
72 bytes and 35 instruction starts through RETF at +251D.
SHA-256
`3e4e2aa29d08c500720cc0e2cd5e8c417c06b6f9c5877e28345e133af38371b5`.
The following literals belong to later routines.

The caller reads DS:681B twice and pushes a separately read ID
word for raw class-value +26C2. It adds the zero-extended returned
AL to sixteen times the signed byte at active member +10Eh,
using the live far member pointer at DS:5D92. The final ADD
overwrites the shift flags before observation. The caller pushes
the result word and three zero low bytes with the result's high
byte preserved. Raw StrLoad copies the preceding eleven-byte
Pascal literal from +24CB to SS:[BP-0Bh]. The synthetic +08C3
worker receives the reached frame and supplies RETF 0Eh to +251A.

The profile is 1 MiB flat A20-off RAM with entry SP 0024h..FFFCh,
immutable loaded code and literal, and non-wrapping reached SS
frames. Original-byte comparisons check CPU, FLAGS, full RAM
and ordered worker frames. Cases cover signed byte extremes,
class selectors and override, the alias between the first push
and second ID read, relocated bindings, stack and A20 seams,
host stops and transfers. Malformed bindings use pre-instruction
guards. Native loading, activation, real Prayer effects, display
and EGA remain unverified.

The differential matched all 26 cases, covering all 35 caller
instruction starts, 22 synthetic worker frames and 24 original
StrLoad executions.
