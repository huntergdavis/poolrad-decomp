# U38 routine: readable handler at +0x0BCF

`pr_u38_handler_0bcf` is a hand-written translation of all 55 reachable bytes /
22 instructions at U38 `[0BCF,0C06)`, file `[0F82A,0F861)`. SHA-256:
`9f1ec667c9bd2c225500980e91f7ea7112afcd9858ac407b2433fbd8c23dec4a`.
No identity or credit is claimed.

The model pushes the caller frame args `[bp+6]` (byte, zero-extended), `[bp+8]`,
`[bp+0A]`, `[bp+0C]`, and `[bp+0E]` and calls `00B0:0025` twice: first with
`AL=0x2B`, then with `AL=0x2C`. Both calls use the same six-word argument
layout. The routine then returns with `RETF 0Ah`.

The far target (`0025`) remains a host boundary. The host supplies callee
effects and the complete far return; the model checks returned CS:IP and reports
abort or unexpected transfer without rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers the
two-call route, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 0bcf` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **24/24 cases** across three stack layouts and eight seed variants per layout. Loaded far-call segment
words are relocated in both models. No callee body, native game capture, live
gameplay integration, or end-to-end native parity is claimed. The harness has a per-row bit-coverage assertion (`--bit-coverage`) over the entry values AX, BX, CX, DX, SI, DI, ES, BP, the five argument words, the return CS and IP, the record and node pointer halves, and the stub-returned AX, DX and FLAGS, with the exceptions listed in the harness. It does not cover entry FLAGS, SP, DS, SS or the entry CS:IP, and it computes coverage from a parallel copy of the case values rather than from the values the cases run on; these gaps are tracked in issue #2289.

## Identity argument

identity argued, not accepted

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` from `resources/DOS/POOLRAD/GAME.OVR`
(SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`).

- L1, the installer store: in `OVL_0038_31A2` at code offset `+0x3352` `B8 B1 00`
  (`mov ax,00B1h`), `+0x3355` `BA 41 00` (`mov dx,0041h`), `+0x3358` `A3 B0 68`
  (`mov [68B0h],ax`), `+0x335B` `89 16 B2 68` (`mov [68B2h],dx`). The segment word
  `0041h` at `+0x3356` is fixup-relocated.
- L2, the slot: `(68B0h − 6828h) / 4 = 22h = 34` decimal.
- L3, the dispatch: `OVL_009E_0000` at `+0013` ... `+001E` `lcall [di+6828h]`.
- L4, the stub: `0041:00B1` is `CD 3F CF 0B 00`: `INT 3Fh` to offset `0x0BCF` of unit
  `0x38`. Entry index `(00B1h − 20h) / 5 = 1Dh = 29` decimal; resolves to unit offset
  `0x0BCF`.

This row is stored into slot 34 only.

### Sweep for other writers

A byte-level sweep of `GAME.OVR` for `68B0h`/`68B2h` found only the installer stores
at `+0x3358`/`+0x335B`; the other byte occurrence (`0x2B3A6`) decodes as an
unrelated `mov al,0x68`. Method limit: computed addresses would not be seen.

### Reachability limits

- `OVL_009E_0000` is NOT strict-credited.
- None of the dispatcher's constant-index callers passes `22h` (34 decimal). The three
  data-dependent callers were not checked for this slot.
- The argument rests on the credited installer `OVL_0038_31A2` being the only writer
  of `DS:68B0`/`DS:68B2`.

### Factor 2: documented game state the body itself uses

This body forwards its caller's frame arguments and calls the dispatcher twice; it
reads and writes no documented game variable or record field of its own. Its only
memory operands are the frame slots it forwards, and it selects the constant effect
types 2Bh and 2Ch for the dispatcher.

factor 2 not established

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x0BCF,0x0C06)`; file `GAME.OVR [0xF82A,0xF861)`; 55 bytes;
  SHA-256 `9f1ec667c9bd2c225500980e91f7ea7112afcd9858ac407b2433fbd8c23dec4a`.
- Author PR for this body: #2287, merged head
  `ca0e2d0030323e3aeb7bdd1efae713322404e204`.
- `reviewed_commit` form: FORM 2 (identity argument lands separately in this packet commit).

