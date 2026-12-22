# U86 +234C Cause Disease

Census row 522, `OVL_0086_234C`, is modeled by
`pr_u86_cause_disease_234c_cpu` in
`src/recovered/overlay_u86_cause_disease_234c_cpu.c`.
The installer at +3635 binds 0096:00F7 at DS:6C24/6C26.
Spell ID 40 selects it through +0EBD. The U9E effect index FFh
resolves the same pointer in the retained synthetic probe,
which stops before activation. See Sheep Recall passage 364183.

The pinned original spans U86 [234Ch,2379h), GAME.OVR
[29364h,29391h), 45 bytes and 25 instruction starts through
RETF at +2378. SHA-256
`22803ad065c67ab42f7ee56abcec7fcdd7d303493b0033f8ebc9833bf415b9f7`.
The next literal begins at +2379.

The caller reads live DS:681B and preserves AH in the five argument
words. The four option low bytes are 0, 1, 0, 0 in push order.
Raw StrLoad at +236C copies the preceding 12-byte Pascal literal
from +2340 into SS:[BP-0Ch]. The synthetic +08C3 callback receives
the live frame and supplies RETF 0Eh to +2375. The final RETF
uses the live outer frame.

The profile is 1 MiB flat A20-off RAM with entry SP 0024h..FFFCh,
immutable loaded code and literal, and non-wrapping reached SS
frames. On hash-pinned DOS v1.3 inputs the differential matched
CPU, FLAGS, full RAM and ordered frames in 20 cases covering all
25 starts, 17 synthetic callbacks and 19 original StrLoad runs.
Cases exercised live ID and AH, stack aliases, relocated bindings
and frames, A20 seams, stops and transfers. Malformed bindings
were compared at their pre-instruction guards. Native loading,
activation, disease effects, display and EGA remain unverified.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
