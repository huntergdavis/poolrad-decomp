# U002F Bandage at +0FFF

Census row 136 identifies OVL_002F_0FFF. Its three original PUSH CS /
near CALL sites are +0917, +0EC9 and +0FC6. The first two query with
mode zero. The third requests treatment. Sheep Recall 358760 records
the decoded ingress, exclusive extent and game ownership.

The body is U002F [0FFF,10AF), GAME.OVR [A806,A8B6), 176 bytes and
57 instruction starts, ending with RETF 2 at +10AC. Its SHA-256 is
`2a5a0f24651e4a25b5b9bd4a16f14bc9a40eef7959e7763b44e6f2ad577b3d4e`.
The preceding Pascal string and following menu data are outside the
body and are supplied only by the loaded original image.

`src/recovered/overlay_u2f_bandage_0fff_cpu.c` checks linked-record
byte +13, member byte +10E, and member status +10C, in that order.
On treatment it writes status 4 and clears linked byte +0E, copies
the notice with raw SYSTEM StrLoad, and calls the relocated display
boundary. After a normal return it clears the live mode byte and
resumes the linked scan. AL returns the eligibility result. Reached
data pointers, stack aliases and display continuation are live.

The strict public C11 consumer compiled, linked and ran. Original-byte
replay matched CPU, FLAGS, full RAM and the ordered display frames in
36 cases with all 57 caller starts, 19 original StrLoad runs and
17 instrumented display frames. Coverage includes all three eligibility
rejections, first-treatment behavior, relocation, live list changes,
aliasing, A20 and offset wrapping, two frame edges, binding stops,
budget stops and an alternate return.

The replay starts at the loaded entry with flat A20-off RAM,
nonwrapping reached frames, immutable code and no interrupts.
Display behavior uses a synthetic RETF 0Ch boundary. Native
activation, rendering and EGA effects remain unverified. One
bounded callable is eligible on merge. Strict full-C credit is zero.
