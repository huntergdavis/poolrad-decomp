# Resident bitmap-block loader at `RES_0464:0111`

`pr_r0464_load_0111_cpu` is a standalone strict entry for START.EXE resident
0464:[0111,02A5): 404 bytes, 154 instructions, `RETF 0Eh`. The body is the
same generated code that [OVL_040C_003B](OVL_040C_003B_CPU.md) re-proved in
scope (#2199). This entry adds a direct-entry wrapper with its own domain
(`tools/overlay/emit_ovl040c_003b.py`, additive). It is stacked on the
standalone [RES_0464_248E](RES_0464_CTOR_248E_CPU.md) entry, whose generated
body 0111 calls near.
Body SHA-256
`ac5dab193845bac0fc67613a82dc60b7148a930e9d1d9f319129e32a7f24271a` (404 bytes).
The hash-locked loader map places the body at image `0x04751..0x048E4`
([LOAD_MONSTER_RESIDENT_BLOCK_ROUTE.md](LOAD_MONSTER_RESIDENT_BLOCK_ROUTE.md)).

## Ownership

`RES_0464_0111` is listed `game_or_other_library_unresolved`. The evidence
for game ownership:

- **Callers.** There are 19 relocation-backed far call sites. The routines
  that contain them:
  - U36 +002D at +04DB and +04FD, and U40C +003B at +00BE: `game_verified`;
  - U17 +0627 at +0672 and +06CA: `game_evidenced`;
  - U75 +02A4 at +036D, +03E1, +043B, +0496 and +04F2: `game_evidenced`;
  - U3B9 +05D9 at +0638 and +0681: `game_evidenced`;
  - U3CE +01C8 at +02B2, +02F3, +035E, +039F, +045B and +04C4:
    `game_evidenced`;
  - U3CE +0022 at +0083: unresolved.

  No caller is a known library routine.
- **Game-specific closure.** 0111 loads a numbered block from a game archive
  through the game-specific composed 0802:0716 loader (disk prompts and
  QUIT). It releases a prior object through the game-specific 0464 +2595.
  It builds the bitmap object with 248E, whose ownership argument is the
  game display-mode byte `DS:[4A1E]` and the paired 2595 destructor. It
  postprocesses the object with the game-specific 0464 +02A5. The header
  words it copies (+0, +2, +4, +6, the depth byte +8 and the 8-byte table
  at +9) are the game's bitmap layout. None of this is Turbo Pascal SYSTEM
  code.

## Behavior

Frame after `PUSH BP`:

- `[BP+6]`/`[BP+8]`: the far slot;
- `[BP+0Ah]`: the selector byte for 02A5;
- `[BP+0Ch]`: the flag byte (248E's auxiliary bit, also passed to 02A5);
- `[BP+0Eh]`: the block-ID byte;
- `[BP+10h]`: the far name string.

1. StrStore the name (at most 255 bytes) into a local.
2. If the slot is non-nil, release its object through 2595.
3. StrLoad the extension constant `CS:010C` beside the name, then load the
   block through 0716 into a local far pointer and size.
4. If the size is zero, return at once (`+0171` → `+029F`, no 0899:0104).
   Otherwise:
   - Move the header fields into locals;
   - construct the object with 248E (dimension words, the depth byte, the
     flag byte, the slot);
   - store header words +4 and +6;
   - Move the 8-byte table to object +9;
   - postprocess with 02A5 (source offset 11h);
   - FreeMem the block;
   - call 0899:0104.

No backward branch, no interrupt, no port access in the body.

## Domain

- **Flat profile**, as in 003B: exactly 1 MiB of A20-off ordinary RAM, no
  EGA. The aperture is excluded by contract.
- Entry IP 0111h. CS, DS and SS lie outside 9001h..AFFFh, and code and call
  bindings are immutable.
- Entry SP is `09FAh..FFEEh`. The ceiling keeps the 18-byte far frame
  unwrapped. The floor is 003B's measured floor `0B16h` less 003B's fixed
  frame above its 0111 call: 2 + 108h + 0Eh + 4 = 11Ch. The binding is the
  same nested 0716/05CD open.
- Out-of-domain entries are refused atomically before any change
  (ARGUMENT).
- Every callee contract applies unchanged:
  - 0716's composed file-service, prompt and QUIT environment;
  - 2595's and FreeMem's heap rules, with `heap_steps` capping each walk;
  - 02A5's flat profile and host loop guard (`max_loopbacks`);
  - 248E's standalone contract.

  0111 adds no loop.
- **Statuses:**
  - OK: `RETF 0Eh`;
  - CALLEE;
  - TRANSFER;
  - EXIT: Halt from the loader's prompts or QUIT, never a return;
  - RUNERROR: GetMem, FreeMem or the loader.

## FLAGS

FLAGS are compared unmasked at every stop. The 0111 body's own flag writers
are `OR`/`CMP` before its two conditional branches, and every path ends
after callee returns: 0899:0104 on the load path, and 0716 on the zero-size
path. 248E's shift AF is overwritten by later callees before 0111 returns.

## Evidence

[`res0464_load_0111_cpu_audit.py`](../../tools/overlay/res0464_load_0111_cpu_audit.py)
(`--unicorn`) reuses the 003B audit's original-byte oracle and environment.
It enters 0464:0111 directly with each case's own frame and compares C on
CPU14 with unmasked FLAGS, all 1,048,576 RAM bytes, the file-service state
and log, the environment log, and the stop.

The sweeps follow the callers' argument shapes:

- selector 0, 1, 0Dh and FFh;
- flag byte 0 and 1, so 248E's auxiliary bit both ways;
- block IDs 1 to 7 and FFh;
- names of 0, 1 and 255 bytes;
- nil and non-nil prior slots (a real prior load released through 2595);
- `DS:[4A1E]` modes 0, 1, 2 and FFh, each with both flag values;
- an absent file (0716 returns size zero: the `+0171` → `+029F` exit), with and without a prior object;
- RunError in the loader's allocation and at each of 248E's three GetMem sites;
- a slot outside the symbol table;
- FLAGS patterns and SP endpoints.

Atomic C refusals cover SP, IP and the segment windows. Coverage required:
0111 **154/154** starts and **4/4** conditional outcomes, and 248E
**95/95** and **6/6**.

At evidence pin `d427d38fb3f9b3b69ba44b37def4998f4559dd4d` on `829cd676`, the registered run returned
**AGREE**: 39 compared cases (35 returns, 4 RunError stops) plus 6 atomic C
refusals. Coverage was 0111 **154/154** starts and **4/4** outcomes, and 248E **95/95** and **6/6**,
with 582 composed callee calls. FLAGS were unmasked; there were no flag masks
and no declared split was needed at 0111's stops. Comparison SHA-256
`e0c35a771e45ab75d1f2626b8d668b202719c94824874a58ee0757ad2d2366e2`; registered receipt SHA-256 `373600f0481bf616a6554dd2c3ee27df4528cea200326e1a307e9376d4c06212`.

The SP-floor scan (`res0464_load_0111_sp_scan.py`, not registered evidence)
compiled the floor down to 2 and walked entry SPs 09E0..0A0F step 1. The highest
nested refusal is `09F9`, so the declared floor `09FAh` is exact.

Because the source is shared, the registered OVL_040C_003B, OVL_03BD_0E08 and
RES_0464_248E checkers were rerun at the same pin; all three **AGREE**.

Not claimed: native reachability or a fresh native run; aliasing outside the
flat profile; any credit for 248E here (credited separately, #2203). The EXIT
(loader prompts or QUIT) and CALLEE stop classes are implemented and inherited
from the composed callees, but no fixture reaches them from 0111's own entry:
an absent file is a zero-size return. They are not claimed as compared here.

The commits carry the maintainer author placeholder. Re-attribute the
Writer before release.
