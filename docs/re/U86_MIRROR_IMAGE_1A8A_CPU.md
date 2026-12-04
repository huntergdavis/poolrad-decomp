# U86 +1A8A Mirror Image

Census row 513, `OVL_0086_1A8A`, is modeled by
`pr_u86_mirror_image_1a8a_cpu` in
`src/recovered/overlay_u86_mirror_image_1a8a_cpu.c`. The +35CD
installer binds 0096:00CF at DS:6C04/6C06, with the +35D1
segment relocation at GAME.OVR +2AA3D. The +0EBD dispatch
selects that cell for spell ID 32. U9E ledger index 247 names
the same cell outside that C dispatcher's admitted range.
The public stub's surrounding table distinguishes it from the
identical five bytes in the separate U77 item unit. Registry row
611 is unique. Both retained native captures recorded zero arrivals.
Ownership was audited in Sheep Recall passage 364092.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U86 [1A8Ah,1AC0h), GAME.OVR [28AA2h,28AD8h) | `5ca95fd2fd07ce56729bcc01299bc0ab9fd627b56a62565ebac48bc0739cc535` |

The 54 executable bytes cover 29 starts through RETF at +1ABF.
The following 12-byte literal belongs to the next caller.
The caller saves the live DS:681B spell ID with AH and pushes
count 1 and range 4. The loaded +0048 stub reaches raw U9E
entry 8 and SYSTEM Random. Raw StrLoad copies the preceding
14-byte Pascal literal from +1A7C into SS:[BP-0Eh]. The +08C3
host receives the saved spell-ID word, roll word, three zero low
bytes and local pointer in the original frame. It supplies
the reached effects and RETF 0Eh to +1ABC. Final RETF uses the
live outer frame.

The profile uses 1 MiB flat A20-off RAM, initial SP 0028h..FFFCh,
immutable loaded code and literal, and non-wrapping reached SS
frames, including when relocated by the host. An unresolved dice
stub stops at the reached stub frame. The Random call cap stops
at U9E +0E0E. Native activation, loader execution, target
duplication effects, display and EGA remain unverified.

The Unicorn differential covered 26 cases, all 29 caller
instruction starts, all four faces, 22 original Random executions,
18 original StrLoad executions and 16 ordered synthetic +08C3 frames.
It checked seed updates, live spell and saved-word aliases,
relocated bindings and returns, physical A20 seams, budget and
host stops, and nested transfers. CPU, FLAGS, full RAM and all
frames matched raw Unicorn in 25 cases. The SYSTEM far-return seed
alias matched with the repository's pinned DOSBox-X last-writer
comparator for DIV BX at SYSTEM +11D0. At that transfer C FLAGS
were 0207h and raw Unicorn FLAGS were 0202h, differing only in CF
and PF. All other registers and RAM matched. The malformed caller
bindings and cold stub compare at their explicit pre-instruction
stop boundaries.
