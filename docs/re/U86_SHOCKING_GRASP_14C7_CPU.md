# U86 +14C7 Shocking Grasp

Census row 503, `OVL_0086_14C7`, is modeled by
`pr_u86_shocking_grasp_14c7_cpu` in
`src/recovered/overlay_u86_shocking_grasp_14c7_cpu.c`.
The +3531 installer binds 0096:009D at DS:6BD4/6BD6, with the
segment fixup at +3535. The +0EBD dispatcher selects that cell
for spell ID 20. The 71-byte body contains 37 instruction starts
and ends with `RETF` at +150D. The following literal belongs
to the separate +151B body.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U86 [14C7h,150Eh), GAME.OVR [284DFh,28526h) | `78a9f81cbc8a512cd25afd5ca0eb95a4f9a8a2eab3cbb63d4f70c0747d7d4611` |

The handler saves the live spell ID and rereads it before calling
raw 00BA +26C2 for the caster value. ID 20 normally selects the
caster's +9Bh byte, with the +26C2 override when DS:6DBF is set.
Raw U9E +0E2E rolls 1d8 through the loaded EA boundary. The caller
pops the live saved caster word and adds it to the zero-extended
die result. It passes the full sum, flag 0Ch, saved spell ID, two
zero low bytes and the empty +14C6 string to +08C3.

The flat A20-off profile composes the raw value, dice and StrLoad
models with immutable code and non-wrapping reached stack frames.
Unresolved dice dispatch stops at its stub, and the dice budget
stops at the reached SYSTEM boundary. +08C3 is a synthetic host
frame. Native loader execution, target effects, UI and live
spell reachability remain unverified.

The Unicorn comparison covered 30 cases, all 37 starts, all eight
die faces and 22 ordered synthetic target frames. CPU, flags and
full RAM matched in 29 cases. A seed alias that diverts the
SYSTEM far return retained the pinned DOSBox-X DIV flags
(0207h here, versus Unicorn's 0202h). Reached state and RAM
otherwise matched, with only CF and PF differing. The original
side entered class value 30 times, the roll latch 28 times, SYSTEM
Random 26 times and StrLoad 23 times. Inputs included live spell-ID
and seed aliases, relocated bindings, large sums, both stack ends,
cold dispatch, dice budgets and nested transfers.
