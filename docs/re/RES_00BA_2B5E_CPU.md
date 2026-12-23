# RES_00BA_2B5E: readable C, and the checker for resident routines

`src/recovered/resident_00ba_2b5e_dos16.c` is readable C for one resident routine of START.EXE. **Zero credit:** this document gives no credit and no identity.

| Item | Value |
|---|---|
| Span | START.EXE as its own loader expands it ([RESIDENT_LOADER_MAP.md](RESIDENT_LOADER_MAP.md)), segment 00BAh, [2B5Eh,2B87h) |
| Size | 41 bytes, 14 instructions |
| SHA-256 | `3de468d12bf7acabebe6a2eb77ee1e6818b8cb2065474be651e28cde1968830e` |

The body sets the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) to 3, calls `03CD:002A`, `03CA:0025`, `03CA:002A` and resident `+290B`, and passes the pointer at `DS:5D92/5D94` to resident `+0767`.

## What the checker does for a resident routine

`tests/recovered/check_dos16_handlers.py RES_00BA_2B5E` runs the original instructions and the C from the same state, as it does for overlay routines ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)). 45 cases pass and reach all 14 instructions. Only the source of the bytes differs. The case file has `segment` instead of `unit`; then

- the bytes come from the pinned START.EXE after `resident_loader_map.unpack`,
- the body must have the SHA-256 of the case file, and its name must be segment and start,
- the segment words of its far calls must be exactly the places in the body that START.EXE's relocation table lists.

For every row, resident or overlay, the cases that run to the end must together reach every instruction. A case that stops at a call does not count: with only such a case, C that pushes the wrong word after that call would pass. `tests/recovered/test_check_dos16_handlers.py` tests this rule without game files.

It refuses a case file with a wrong segment, start, hash or name, a missing or moved relocation, a missing call, or both `unit` and `segment`.

## Limits

- The body runs at segment F000h, and the case file chooses the loaded segment words and the bytes each callee removes. Neither comes from a loaded START.EXE. A routine that compares segments or reads data in its own segment needs another check.
- A near call must have the frame of a far one (`PUSH CS` first). A callee that returns near is not supported.
- The checker uses Unicorn, not DOS hardware, and stubs the outside calls.
- A routine that uses interrupts, port output or an indirect call still cannot be checked this way.
