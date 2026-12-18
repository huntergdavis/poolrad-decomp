# U38 routine: readable handler at +0x16BB

`pr_u38_handler_16bb` is a hand-written translation of all 43 reachable bytes /
17 instructions at U38 `[16BB,16E6)`, file `[10316,10341)`. SHA-256:
`f836a42074f5f95a66aa729cf7af148d7c3d3301bd1bafec98d8ede8680fc54d`.
No identity or credit is claimed.

The model loads the far pointer at `[bp+0C/bp+0E]`, follows `+108h` then
`+0Ah`, and compares byte `+2Eh` to `2`. If the byte is not `2`, it calls the
same-segment far-return routine `15EB` via the original `push cs; call` frame
with `[bp+0C/bp+0E]`, constant `003Fh`, and byte `0`. Every normal path returns
with `RETF 0Ah`.

The `15EB` call target remains a host boundary. The host supplies callee effects
and the complete far return; the model checks returned CS:IP and reports abort
or unexpected transfer without rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers two
routes, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 16bb` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **12/12 cases** across two routes, three stack layouts, and two seed variants per (route, layout). No
callee body, native game capture, live gameplay integration, or end-to-end
native parity is claimed.

## Identity argument

identity argued, not accepted

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` from `resources/DOS/POOLRAD/GAME.OVR`
(SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`).

- L1, the installer store: in `OVL_0038_31A2` at code offset `+0x350C` `B8 38 01`
  (`mov ax,0138h`), `+0x350F` `BA 41 00` (`mov dx,0041h`), `+0x3512` `A3 38 69`
  (`mov [6938h],ax`), `+0x3515` `89 16 3A 69` (`mov [693Ah],dx`). The segment word
  `0041h` at `+0x3510` is fixup-relocated.
- L2, the slot: `(6938h − 6828h) / 4 = 44h = 68` decimal.
- L3, the dispatch: `OVL_009E_0000` at `+0013` ... `+001E` `lcall [di+6828h]`.
- L4, the stub: `0041:0138` is `CD 3F BB 16 00`: `INT 3Fh` to offset `0x16BB` of unit
  `0x38`. Entry index `(0138h − 20h) / 5 = 38h = 56` decimal; resolves to unit offset
  `0x16BB`.

This row is stored into slot 68 only.

### Sweep for other writers

A byte-level sweep of `GAME.OVR` for `6938h`/`693Ah` found only the installer stores
at `+0x3512`/`+0x3515`. Method limit: computed addresses would not be seen.

### Reachability limits

- `OVL_009E_0000` is NOT strict-credited.
- None of the dispatcher's constant-index callers passes `44h` (68 decimal). The three
  data-dependent callers were not checked for this slot.
- The argument rests on the credited installer `OVL_0038_31A2` being the only writer
  of `DS:6938`/`DS:693A`.

### Factor 2: documented game state the body itself uses

The body reads the following documented record fields (offsets into the character record
behind the far pointer at `[bp+0xC]`/`[bp+0xE]`, per
`docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES.md` and `docs/re/OVERLAY_UNIT38_WALK_ENTRIES.md`):

- far pointer at record `+0x108`/`+0x10A` (read at `+0x16C3`..`+0x16CA`);
- far pointer at the resulting object `+0x0A`/`+0x0C` (read at `+0x16CD`..`+0x16D4`);
- byte `+0x2E` of that object, compared to `2` (read at `+0x16DB`).

The meaning of byte `+0x2E` is not established beyond its documentation as a linked
byte (`docs/re/RESIDENT_CHARACTER_LINK_FLAGS.md`).

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x16BB,0x16E6)`; file `GAME.OVR [0x10316,0x10341)`; 43 bytes;
  SHA-256 `f836a42074f5f95a66aa729cf7af148d7c3d3301bd1bafec98d8ede8680fc54d`.
- Author PR for this body: #2287, merged head
  `ca0e2d0030323e3aeb7bdd1efae713322404e204`.
- `reviewed_commit` form: FORM 2 (identity argument lands separately in this packet commit).
