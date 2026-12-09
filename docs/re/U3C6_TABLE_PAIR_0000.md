# U3C6 entry 1: occupied-cell offset lookup

## Standalone checked entry and conditional credit

The existing raw C implementation comes from #629
(`73d03b250fbeddbde02cef72be215603dd12b9ac`). That review was of the
source candidate, **not** this registered replay or its conditional grant.
The historical source-only report below is retained for provenance.

**Ownership and accounting.** This call-free leaf belongs to the game's
multi-cell piece placement. Shape and cell select two adjacent bytes; the
two caller-supplied destinations receive independent X and Y offsets.
[U3C6:+03A0](U3C6_REBUILD_03A0.md) adds them separately to the slot's
coordinates and writes the slot ID to the occupancy grid. A second
[consumer](U3C2_CALLER_0909.md) uses both coordinates for target selection.
This is evidence from the leaf's table and two consumers, not attribution
by the caller name. Six near and two far sites, including exported slot
`STUB_03E0_0025`, point to **one** original; the credited callers are not
separate credits for their callee. See census row 641,
sheep-recall:chunk:354585. The folded projection changes one ownership row
and one strict row. Approval fields remain null; no verdict is claimed.

**Entry and parity domain.** The checked entry wraps the existing function;
other callers retain their original API and policies. At leaf entry S is in
[0004h, FFF0h]. Its two-byte local area and saved BP reach down to S-4, and
the last argument word ends at S+15. Both words of each LES, and the two
return words, are in-segment. Thus the known DOSBox-X LES segment-word
disagreement near FFFFh and the split RETF profiles are not assumed away
for a tested seam case: neither seam is reached in this domain.
The old whole-return gap (sheep-recall:chunk:385557) is distinct from
synthetic C-policy agreement: [native +071A cases](U3C6_STEP_071A.md)
and [native +0CB9 captures](U3C6_0CB9_PARITY.md) exercised the actual
nested +0000 wrapped return, and the [native +0909
caller](U3C2_CALLER_0909.md) measured an unwrapped frame. Those historical
comparisons end at caller boundaries and cover selected windows, not a
standalone native all-RAM oracle. Our admitted standalone frames need no
Unicorn CS substitution and no choice between conflicting seam rules. Low, odd
and upper endpoints run through return; 0000h, 0003h, FFF1h, FFF5h and
FFFFh refuse in C before modifying CPU/RAM. This is a host entry contract,
not original behavior on those five stacks. There are no nested callees.

Uses immutable executing code and conventional RAM (no EGA aperture/device
effects), A20 off, a separate CPU object, and no asynchronous interrupt or
single-step trap. The C does not detect every violation of these environmental
preconditions. Output pointers may alias each other, argument words, the
table, the local byte, saved BP or either far-return word. Only the final
architectural FLAGS are compared: the zero-shape CMP, or the final CMP of
the reloaded first result, is the last producer on every return. No
intermediate XOR/shift/ADD FLAGS or native observation is claimed. The flag
census classifies the unchanged CMP helper; the aperture row is flat/no,
**not** evidence of EGA parity.

**Replay.** At the original file offset and hash below,
`tests/recovered/check_overlay_u3c6_table_pair_0000.py` checks all 104
bytes and decodes all 41 instruction starts. It executes those original
bytes in 16-bit Unicorn and compares the C at return: all 14 CPU words
(including unmasked FLAGS), the complete MiB, and SP cleanup S+16.
The 83 returns cover both successors of both conditional jumps, the zero
shape early exit, negative and nonnegative X result, and live read/write
alias cases. Three cases execute the original occupancy caller's PUSH CS
and near CALL from +040B, verify its frame at leaf entry, and return to
+040F. They are constructed loaded frames, **not** live game captures.
The other 80 are synthetic leaf-entry frames. The ordered result digest
is `8220aa36af4b7599d9a662ff93ab0552f9d85c71a5f52ae4ec6fb35791de2afb`.
Not measured: native game reach, loader dispatch, arbitrary code aliases,
intermediate flags or hardware effects. These limits do not turn a
callee stop into a return: every admitted case reached the leaf's RETF.

Reproduction: `python3 tools/overlay/check_checker_builds.py --execute OVL_03C6_0000 --output resources/u3c6-0000-execution.json`.
A compile-only success is not a replay. The media gate and the two
independent review verdicts are separate evidence.

## Historical source-only evidence

This local draft composes the complete call-free OVL_03C6_0000 body:
[0000,0068), 104 bytes / 41 instructions, RETF12 at0065. The next private
function begins0068; the old public-entry span ending00E3 includes it and
must not be called this whole function. Body SHA256:
05e4840e7db71675470a0c93a3741dafdde3f709d55970021096960a09506207.
GAME.OVR SHA256:
872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614.
START.EXE SHA256:
d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd.

The prior bounded whole-function deja recall timed out without reusable
evidence. Direct source reuse: 2b287c2's ordered entry1 prologue and CPU
conventions; 719cb89's first CMP; ed6b632/3d83581's two first branch sites;
8e9871a/1126457's live-local load and MOV SP,BP. Their earlier tests do not
establish parity of this new composition. The CPU type retains the reviewed
fourteen-word AX BX CX DX SI DI BP SP CS IP DS ES SS FLAGS order.

Six aligned near callers, each preceded by PUSH CS:0176(private0127),
040C(entry5),05F0(entry7),0772(entry9),0D2A(entry16),0EEC(entry17).
U3C2 private0909 has aligned far callers092A/09D8 with segment fixups
092D/09DB resolving to U3C6 exported entry1 stub03E0:0025. Indirect/runtime
references have not been proven absent. No callee, loader callback or
dependency substitutes for any original instruction in this body.

At entry SP=S, output2 pointer is S+4/+6, output1 is S+8/+10,
x low byte S+12, y low byte S+14. The saved BP is S-2 and local S-3.
The first CMP branches around both stores if y is zero. Otherwise each
table access independently reloads x/y and computes2*x+8*y, reading DS2844
then2845 and writing output1 then output2. The final CMP reloads output1's
pointer and its byte. Nonnegative writes local1; negative retains its
current value. Output aliases can change local, input arguments, pointers,
table, saved BP or return words. Return AL can therefore be non-Boolean.
Final flags are fully defined by CMP(y,0) or CMP(readback,0); intermediate
undefined XOR/SHL AF is overwritten on every exit. Other FLAGS survive.

The host ABI takes exact1MiB shared RAM, separate14-word CPU and explicit
return policy. UNMEASURED stops before RETF at0065 with prior effects;
WRAPPED_SS and CONTIGUOUS_PHYSICAL are distinct synthetic candidates.
Neither is promoted to native truth by borrowing another function's
capture. Word/far-pointer operand bytes are physically consecutive with
A20 wrap; effective addresses and separate candidate stack pops wrap16.
Code must remain immutable. Invalid host arguments reject before effects.

No source classifier/count changes, publication, emulator or native run.
Fresh local C11 -Wall -Wextra -Wpedantic -Werror compilation and169
independent synthetic full1MiB/all14CPU snapshots passed. They cover three
semantic routes, changed live x/y/table, non-Boolean local return, reloaded
far-pointer offset/segment, saved-BP/IP/CS aliases, LES at offsetFFFF,
A20 crossing, all three explicit return profiles, FFFD/FFFE/FFFF stacks,
both incoming arithmetic flag patterns and seven invalid-host guards.
Run elapsed0.10 seconds, maxRSS3760KiB, serial nice19, timeout20s per
compile/run; fresh host load5.04, CPU PSIavg10=7.99/avg300=11.95. These are
synthetic source checks; original execution parity remains unmeasured.

Pending gates: exact original bounded full-state comparisons and same-input native whole-function/
return/alias proof after PM lifts the host hold. A naturally reached game
frame and loader identity remain separate. All original media and derived
instructions/captures stay ignored under resources/.

target_function: OVL_03C6_0000. source_candidates: raw C/header/test above.
signals: hash-pinned104B/41starts, two conditional sites/four edges,
six near/two far aligned callers, ordered raw aliases,169 synthetic snapshots.
score: source candidate and synthetic checks only. verdict: unclear for
original/native parity. review_notes: no callback, silent policy default,
undefined final-flag normalization or strict-count promotion.
