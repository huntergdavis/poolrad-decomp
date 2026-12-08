# RES_00BA damage at +2228

Census row 708 binds RES_IMAGE_02DC8 and RES_00BA_2228 to one resident
body. Sheep Recall 355569 records relocation-backed ingress at
U0025:+21EC, U005E:+0484 and U009E:+14FB. The routine operates on the
game's member HP/status and party combat state.

The original 00BA:[2228,2326) is 254 bytes at expanded
START.EXE [02DC8,02EC6), SHA-256
`08e4239eab367ea4279eb9884c7e83e670b68108b6360186c08f36b205e6cb10`.
+22D7 calls SYSTEM +0DC0 with the element and the live set at CS:2208.
The model builds the far frame and calls the merged
`pr_system_set_in_0dc0`. The result selects whether to store remaining
HP or clear the member fields and, in combat mode, update the party
counter and combat record. +2323 returns with RETF 6.

`tools/overlay/res00ba_damage_2228_cpu_audit.py` binds only the standalone
model and the merged SYSTEM leaves. Use `--compile-only` for the
media-free strict shared build and public-header consumer. Its default
execution accepts owner START.EXE from ignored media and uses the 12
directed run-644 case values in a fixed relocated loaded-entry profile.
It observes 80 original starts, 88 target-origin trace edges before the
terminal edge, 12 actual SYSTEM entries and continuations, and 12
outer returns. CPU registers, raw FLAGS and the full 1 MiB backing buffer
agree. The original aperture hooks observe zero data accesses. Cases
cover partial or zero damage, exact depletion, excess 1/9/10, Animated,
preexisting statuses, and combat and noncombat states.

The contract is immutable code, flat A20-off RAM, and valid disjoint
stack and data outside the aperture. The comparison covers FLAGS at outer
return. Earlier arithmetic flags are folded when SYSTEM TEST supersedes
them. The fixtures do not establish native activation, device behavior,
or aliased or malformed frames. Owner media and original bytes remain
private. Run 644 and Researcher run 705 supply the retained prototype
and fixture provenance. Writer attribution requires verified
re-attribution before public release if the commit has the project
placeholder.
