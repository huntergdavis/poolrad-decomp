# U31 character action decision at +0F4F

Census row 149, OVL_0031_0F4F, is an independent combat-state
decision. Sheep Recall 358933 verifies five original PUSH CS / CALL
sites at +01F5, +0A82, +0B30, +0C26 and +0D88. The body selects
reset or Guard using helplessness, the link predicate and the live
action byte at +3 of the member's +108h-linked combat record.
The linked state test and differing actions establish game ownership.

Pinned GAME.OVR [0BB0F,0BB6E) maps to U0031:[0F4F,0FAE),
95 bytes and 31 starts through RETF 4 at +0FAB. Body SHA-256
`7b0ef9368366772a1226a45b22e166649d7313ad7918fca76400b4ab3d35c846`.
The following 19 bytes belong to the next routine's literal inputs.

## Historical callback evidence

This section records the earlier flat model (#2116). It is not the
credited path; the credit rests on the EGA-bus composition below.

`src/recovered/overlay_u31_decision_0f4f_cpu.c` models the full
caller through its live return. It composes real +0B73/+2199,
+2E03 and +2637 models. Screen clear +17E3 and Guard +2686 are
explicit host interfaces in that flat model. Original call operands select the reached
segment. Unsupported bindings and callee stops preserve reached state.

The strict public consumer compiled, linked and ran. Replay matched
99 cases across all 31 caller starts, with 594 original real
dependency entries and 120 synthetic host frames. CPU, FLAGS and
full RAM matched, including live pointer rebinding, short-circuit
branches, bad call operands and host stop or transfer.

The comparison starts at the loaded entry with flat A20-off RAM
and immutable code. Reached stack and far data frames must fit their
segment. Native activation, display and Guard effects are outside the
test. That historical patch made no census or accounting change.

The commit carries the maintainer author placeholder. Re-attribute
the Writer before release.

## Every callee real: the EGA-bus composition

`pr_u31_decision_0f4f_bus_cpu` (same source and header) runs this body with
no caller callback. A fixed private host binds the two former host
interfaces to their strict models on one EGA bus: the +17E3 screen clear
through `pr_r00ba_clear_17e3_cpu` (03F1 +0137, with caller budgets) and
the +2686 Guard through `pr_res_00ba_guard_2686_composed` (target reset,
SYSTEM StrLoad and the timed +1693 display; credited in #2196). +0B73
with +2199, +2E03 and +2637 keep their raw models, on the bus RAM. The
callback API above is unchanged.

Domain (refused atomically, nothing changed, otherwise): exactly 1 MiB
A20-off RAM with an attached EGA; entry SP `018Ah..FFF8h`, which places
the Guard entry at SP−0Ch on its composed floor `017Eh` and the clear at
SP−8 inside its `004Ch..FFFCh`; the whole CS, DS and SS segment windows
avoid `A0000..AFFFF`. Every callee contract applies unchanged: immutable
code and call bindings, nonwrapping frames, ordinary character, linked
and sidecar operands, 1693's display profile and 03F1 +0137's EGA limits.
**Inherited precondition:** +0B73's +2199 lookup walks the character's
sidecar list (X+7Fh, links at node +5/+7). Its strict credit
([RESIDENT_SIDECAR_LOOKUP_2199_CPU.md](RESIDENT_SIDECAR_LOOKUP_2199_CPU.md))
admits finite lists; a cyclic list without the key makes the original loop
forever. 0F4F adds no loop and inherits that precondition unchanged (the
0A09/U25 +0136 ruling). Fixtures use nil, one- and two-node lists only.
Budgets (each +2199 lookup cap, the clear and rectangle loop-backs) are
refusal boundaries (STOP), never returns. The body is straight-line:
95 bytes, 31 starts, no backward branch.

[`ovl_0031_0f4f_cpu_audit.py`](../../tools/overlay/ovl_0031_0f4f_cpu_audit.py)
(`--unicorn`) runs every reached byte of the closure from the original
image in the 2686/1693 audits' layout and device environment, and compares
C on CPU14 with unmasked FLAGS, the full backing RAM, ordered OUTs and
VRAM writes, the packed EGA state, and every callee entry frame. Cases
cover helplessness, the link predicate and the action byte (Guard and
reset paths), both 17E3 selectors, SP endpoints, FLAGS patterns, the
no-delay display, and atomic SP/segment refusals.

At evidence pin `19339652885d1cda2d3583f7f0c13865bddabe39` on `fb91a4a6`, the registered run returned
**AGREE**: 26 compared cases (18 reset and 8 Guard paths, including one-
and two-node sidecar lists and the no-delay display) returned from the
original with every callee real, plus five atomic C refusals (SP 0189h and
FFF9h; DS 9001h, SS A000h, CS AFFFh). **31/31** starts and **6/6**
conditional outcomes; **4,024** ordered OUTs and **94,176** ordered VRAM
writes matched with the EGA state; every callee entry frame matched.
Comparison SHA-256 `2356b07ac1bf692367317c686b0fca651ce8140c043bed997cffc476e2c136bd`; registered receipt SHA-256 `7228bf1d5b1194dcdfd0a734d7bd3070baf9552ebf310765f2d978b082142768`. No native run
is claimed; the earlier 99-case callback replay above is superseded as
credit evidence by this composition.
