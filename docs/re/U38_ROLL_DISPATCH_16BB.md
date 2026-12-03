# U38 public entry 56, record gate at +0x16BB

`pr_u38_roll_dispatch_16bb` in `src/recovered/overlay_u38_roll_dispatch_1699.c`
models U38 `[0x16BB,0x16E6)`. The 43-byte body starts at file offset
`0x10316` in the ignored `GAME.OVR` (SHA-256
`872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`).
The slice SHA-256 is
`f836a42074f5f95a66aa729cf7af148d7c3d3301bd1bafec98d8ede8680fc54d`.
It occurs once in that input. U9E dispatch slot 68 (`DS:[6938]`) maps
through stub `0041:0138` to U38 public entry 56. The adjoining +0x1699
model ends at +0x16BB. The dedicated dispatch entry and character-record
gate on the +0x15EB game-list append path support gameplay ownership.
The historical registry classification remains `game_or_other_library_unresolved`.

Three `LES` instructions follow the caller's far record pointer through
offsets +0x108 and +0x0A. A byte value of 2 at +0x2E skips the call.
Otherwise the wrapper passes the caller record pointer, 0x003F, and zero
to +0x15EB. The callback starts with the original six-word call frame.
On success the wrapper applies the callee's `RETF 8` and checks the
continuation at +0x16E2 before restoring BP and applying `RETF 0x0A`.
A missing or refused call or an altered return leaves the reached state
available to the host.

A strict C11 build and the existing +0x1699 C regression passed. Seven
scratch comparisons with the original bytes in Unicorn exercised both
paths and byte comparison flag edges, comparing CPU, full 1 MiB RAM,
and call frame. Separate C cases covered a missing callback and an
altered return. The host uses flat A20-off RAM and a synthetic +0x15EB
callback. The helper's body and live game reachability remain outside
the measured boundary.

Each LES forms a 16-bit effective offset and reads four adjacent linear
bytes with 20-bit physical aliasing. In the Unicorn original-byte oracle,
`5100:FFFE` loaded `6100:0311` and skipped +0x15EB. The held model read
the segment-base decoy `6200` and took the call. The fixed model matched
the oracle there and at `F000:FFFF`. An independent `F000:FFFD` case
crossed 1 MiB within a word without an effective-offset carry; aliasing
selected `6100`, while a separate upper bank selected `6400`.
DOSBox-X normal/386 selected the segment-base decoy at `FFFE` and
confirmed A20 aliasing with the gate disabled. The flat profile uses the adjacent reads measured in Unicorn.
