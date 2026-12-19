# U38 slot 23: readable handler at +0x07E0

`pr_u38_handler_07e0` is a hand-written translation of all 312 reachable bytes /
103 instructions at U38 `[07E0,0918)`, file `[0F43B,0F573)`. SHA-256:
`e69db1e310b0ec6e71b5b97975e799e122561e24d933abd9ba02922b011f4fd4`.
The 31A2-installed handler is U9E slot 23. Identity and credit: see the Identity argument section.

The model walks the record's `+C8` far-pointer chain until null or the node with
bytes `+2E=14h` and `+31=F3h`. A nonzero selector conditionally calls `1509`
with the remaining node. Selector zero with no matching node and record `+C7`
below `10h` allocates a `3Fh` record, initializes its fields, inserts and frees
it, loads a message, and calls `16EC`. Every path calls `0BB8` and returns with
`RETF 0Ah`.

The eight far targets (`023F`, `16A8`, `1509`, `15F7`, `0254`, `0B0B`, `16EC`,
`0BB8`) remain host boundaries. The host supplies effects and each complete far
return; the model checks returned CS:IP and reports abort or unexpected
transfer without rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers nine
routes (null, found, walked, selector, threshold, allocation), abort, transfer,
and argument checks. `tests/recovered/check_overlay_u38_batch1.py 07e0` executes
the original bytes in Unicorn and compares full 1 MiB RAM, all 14 CPU fields,
and ordered 12-word call frames in **216/216 cases** across nine routes, eight seed variants per (route, layout), DS/SS
alias, and stack wrap. Loaded far-call segment words are relocated in both
models. No callee body, native game capture, live gameplay integration, or
end-to-end native parity is claimed. The harness has a per-row bit-coverage assertion (`--bit-coverage`) over the entry values AX, BX, CX, DX, SI, DI, ES, BP, the five argument words, the return CS and IP, the record and node pointer halves, and the stub-returned AX, DX and FLAGS, with the exceptions listed in the harness. It does not cover entry FLAGS, SP, DS, SS or the entry CS:IP, and it computes coverage from a parallel copy of the case values rather than from the values the cases run on; these gaps are tracked in issue #2289.

## Identity argument

identity ACCEPTED by VP 2026-12-18 per owner decision; credit approved in this PR

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` from `resources/DOS/POOLRAD/GAME.OVR`
(SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`),
not copied from any other doc.

- L1, the installer store: in `OVL_0038_31A2` at code offset `+0x32C3` `B8 89 00`
  (`mov ax,0089h`), `+0x32C6` `BA 41 00` (`mov dx,0041h`), `+0x32C9` `A3 84 68`
  (`mov [6884h],ax`), `+0x32CC` `89 16 86 68` (`mov [6886h],dx`). The segment word
  `0041h` at `+0x32C7` is fixup-relocated (all 138 segment immediates of the
  installer are loader fixups, per `docs/re/U38_EFFECTS_INSTALL_31A2.md`).
- L2, the slot: `(6884h − 6828h) / 4 = 17h = 23` decimal, so the entry is
  `6828h + 4·17h`, table base `DS:6828h`, slot 23 decimal (`17h`).
- L3, the dispatch: `OVL_009E_0000` at `+0013` `mov al,[bp+10h]; xor ah,ah; mov di,ax;
  shl di,1; shl di,1` then `+001E` `lcall [di+6828h]`.
- L4, the stub: `0041:0089` is `CD 3F E0 07 00`: `INT 3Fh` to offset `0x07E0` of unit
  `0x38`. Entry index `(0089h − 20h) / 5 = 15h = 21` decimal; the stub table entry
  resolves to unit offset `0x07E0`, which is this row's address.

This row is stored into slot 23 only.

### Sweep for other writers

A byte-level sweep of `GAME.OVR` for the two-byte encodings of `6884h`/`6886h`
found only the installer stores at `+0x32C9`/`+0x32CC`; the other occurrences in the
file decode as unrelated instructions or data, not stores to those addresses. Method
limit: a write through a computed pointer would not appear in this sweep.

### Reachability limits

- `OVL_009E_0000` (the dispatcher) is NOT strict-credited.
- One of the dispatcher's constant-index callers passes `17h` (slot 23) — this slot
  is among the eight constant indices (`0Bh, 0Bh, 17h, 2Bh, 2Ch, 3Ah, 3Ah, 4Eh`).
  The three data-dependent callers (unit 0x38 `+0x2F30` reading `[rec+3Dh]`;
  unit 0x77 `+0x1533`/`+0x164F` reading `[rec+3Eh]`) were not checked for this slot.
- The argument therefore rests on the credited installer `OVL_0038_31A2` being the
  only writer of `DS:6884`/`DS:6886`.

### Factor 2: documented game state the body itself uses

The body reads the following documented record fields (offsets into the 285-byte
character record behind the far pointer at `[bp+0xC]`/`[bp+0xE]`):

- record far-pointer chain head at `+0xC8`/`+0xCA` (read at `+0x07E6`..`+0x07EE`);
  `docs/formats/DOS_CHARACTER.md` lists `0xc8..0xcb` among the in-memory
  far-pointer slots ("In-memory far-pointer slots, not portable file offsets").
- threshold byte `+0xC7` (compared to `0x10` at `+0x086C`).

Only `+0xC8`/`+0xCA` and `+0xC7` are offsets into the character record. The
remaining reads are fields of CHAIN NODES reached from record `+0xC8` and linked
through node `+0x2A`, per `docs/re/OVERLAY_UNIT38_WALK_ENTRIES.md` entry 110
("head at record `+0xC8`, link at node `+0x2A`"): byte `+0x2E` (compared to
`0x14` at `+0x080E`), byte `+0x31` (compared to `0xF3` at `+0x0818`), and
link words `+0x2A`/`+0x2C` (read at `+0x0828`/`+0x082C`).

The body does NOT write record byte `+0x2E`. It writes a NEW `0x3F`-byte object
returned by the far call `0AF8:023F` (with `0x3F` pushed at `+0x0877`..`+0x087A`):
`+0x2E = 14h` at `+0x089A`, `+0x30 = 14h` at `+0x08A2`, `+0x31 = F3h` at
`+0x08AA`, `+0x32 = 1` at `+0x08B2`, `+0x3D = 17h` at `+0x08BA`, and
`+0x3E = 89h` at `+0x08C2`; it then passes that object with the record to
`00BA:15F7` at `+0x08D3`. The meaning of byte `+0xC7` is not documented anywhere
found. No `DS` game variable is read or written directly by this body; all state
is reached through the record pointer.

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x07E0,0x0918)`; file `GAME.OVR [0xF43B,0xF573)`; 312 bytes;
  SHA-256 `e69db1e310b0ec6e71b5b97975e799e122561e24d933abd9ba02922b011f4fd4`.
- Author PR for this body: #2286, merged head
  `612add5937643c2e0404f0590be30c2d352a8a36`.
- `reviewed_commit` form: FORM 2. The evidence and C translation landed in an
  earlier commit; this identity argument lands separately in this packet commit,
  so if the row is later credited, `reviewed_commit` must be the commit that
  contains this argument, with the author PR named in `review_pr`.

## Credit evidence

The strict credit for `OVL_0038_07E0` rests on the readable-C parity harness
`tests/recovered/check_overlay_u38_batch1.py 07e0` (216 original-byte full-state cases) and its
`--bit-coverage 07e0` assertion. The generated `checker` label in
`docs/re/credit_evidence_kind.csv` reads `batch16b_vm_insn_audit.py`
because that is what the checker registry discovers for this id. The VM
per-instruction audit `batch16b_vm_insn_audit.py` checks the generated VM body,
not this hand-written C, and is a cross-check only, not the backing for this credit.
