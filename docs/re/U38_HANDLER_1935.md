# U38 routine: readable handler at +0x1935

`pr_u38_handler_1935` is a hand-written translation of all 164 reachable bytes /
64 instructions at U38 `[1935,19D9)`, file `[10590,10634)`. SHA-256:
`01c6fde8e8da168ee961fd17f877bb89be4e113ba404061d475825361fa90de0`.
Identity and credit: see the Identity argument section.

The model loads the far pointer at `[bp+0C/bp+0E]`, follows `+108h`, copies the
far pointer at `+0Ah/+0Ch` into `DS:6826h/6828h`, and compares byte
`+10h` of that target to `13h`. If the byte is `>= 13h`, it returns
immediately. Otherwise it calls `03E0:006Bh` and then `00B0:0052h` twice, pushes
`00B0:0025h`, then loads a string via `0AF8:0B0Bh` and displays it via
`00BA:16ECh` before returning. The routine uses a 0Eh-byte local frame and every
normal path returns with `RETF 0Ah`.

The far targets (`006B`, `0052`, `0025`, `0B0B`, `16EC`) remain host
boundaries. The host supplies callee effects and complete far returns; the
model checks returned CS:IP and reports abort or unexpected transfer without
rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers two
routes, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 1935` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **48/48 cases** across two routes, three stack layouts, and eight seed variants per (route, layout). Loaded
far-call segment words are relocated in both models. No callee body, native game
capture, live gameplay integration, or end-to-end native parity is claimed. The harness has a per-row bit-coverage assertion (`--bit-coverage`) over the entry values AX, BX, CX, DX, SI, DI, ES, BP, the five argument words, the return CS and IP, the record and node pointer halves, and the stub-returned AX, DX and FLAGS, with the exceptions listed in the harness. It does not cover entry FLAGS, SP, DS, SS or the entry CS:IP, and it computes coverage from a parallel copy of the case values rather than from the values the cases run on; these gaps are tracked in issue #2289.

## Identity argument

identity ACCEPTED by VP 2026-12-18 per owner decision; credit approved in this PR

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` from `resources/DOS/POOLRAD/GAME.OVR`
(SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`).

- L1, the installer store: in `OVL_0038_31A2` at code offset `+0x3581` `B8 5B 01`
  (`mov ax,015Bh`), `+0x3584` `BA 41 00` (`mov dx,0041h`), `+0x3587` `A3 5C 69`
  (`mov [695Ch],ax`), `+0x358A` `89 16 5E 69` (`mov [695Eh],dx`). The segment word
  `0041h` at `+0x3585` is fixup-relocated.
- L2, the slot: `(695Ch − 6828h) / 4 = 4Dh = 77` decimal.
- L3, the dispatch: `OVL_009E_0000` at `+0013` ... `+001E` `lcall [di+6828h]`.
- L4, the stub: `0041:015B` is `CD 3F 35 19 00`: `INT 3Fh` to offset `0x1935` of unit
  `0x38`. Entry index `(015Bh − 20h) / 5 = 3Fh = 63` decimal; resolves to unit offset
  `0x1935`.

This row is stored into slot 77 only.

### Sweep for other writers

A byte-level sweep of `GAME.OVR` for `695Ch`/`695Eh` found only the installer stores
at `+0x3587`/`+0x358A`. Method limit: computed addresses would not be seen.

### Reachability limits

- `OVL_009E_0000` is NOT strict-credited.
- None of the dispatcher's constant-index callers passes `4Dh` (77 decimal). The three
  data-dependent callers were not checked for this slot.
- The argument rests on the credited installer `OVL_0038_31A2` being the only writer
  of `DS:695C`/`DS:695E`.

### Factor 2: documented game state the body itself uses

The body reads the following documented fields (offsets into the character record
A behind the far pointer at `[bp+0xC]`/`[bp+0xE]`):

- far pointer at record `+0x108`/`+0x10A` (read at `+0x193E`);
- far pointer at the resulting object P's `+0x0A`/`+0x0C` (read at `+0x1943`/`+0x1947`);
- byte `+0x10` of that resulting object Q, compared to `0x13` (compare starts at
  `+0x1956`).

It also writes `DS:6826`/`DS:6828` (stores at `+0x194B`/`+0x194E`), which is
unit 0x38's scratch far pointer Q, documented in
`docs/re/OVERLAY_UNIT38_WALK_ENTRIES.md` (entry 110: "`Q` = far pointer at
`P[0xA..0xD]`, stored to `[0x6826]/[0x6828]`") and
`docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES.md` (entry 4: "`[0x6826]/[0x6828] = Q`
(always)"). It is written at 16 unit-0x38 sites, not a dispatcher temporary.
The game meaning of byte `+0x10` of Q is not documented anywhere found.

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x1935,0x19D9)`; file `GAME.OVR [0x10590,0x10634)`; 164 bytes;
  SHA-256 `01c6fde8e8da168ee961fd17f877bb89be4e113ba404061d475825361fa90de0`.
- Author PR for this body: #2287, merged head
  `ca0e2d0030323e3aeb7bdd1efae713322404e204`.
- `reviewed_commit` form: FORM 2 (identity argument lands separately in this packet commit).

## Credit evidence

The strict credit for `OVL_0038_1935` rests on the readable-C parity harness
`tests/recovered/check_overlay_u38_batch1.py 1935` (48 original-byte full-state cases) and its
`--bit-coverage 1935` assertion. The generated `checker` label in
`docs/re/credit_evidence_kind.csv` reads `batch16b_vm_insn_audit.py`
because that is what the checker registry discovers for this id. The VM
per-instruction audit `batch16b_vm_insn_audit.py` checks the generated VM body,
not this hand-written C, and is a cross-check only, not the backing for this credit.
