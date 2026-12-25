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

### Instructions that can never run

One exception: an instruction that `tests/recovered/dos16_unreachable.json` names and that `dos16_unreachable.py` proves, on the original bytes and in the same run, can never run. An entry holds the routine, the address, the instruction's bytes, the routine's SHA-256, the kind of proof and one sentence. The proof walks every path from the routine's start and from the return of every call. It also walks from every address of an instruction inside the routine, past its first, that stands as a word anywhere in the unit, with every value and flag unknown, because a `push` and `ret` or a table could go there; the entry holds only if the listed address is still not reached. In the routine it refuses indirect jumps and calls, far jumps, a second return, prefixed jumps and returns, and the instructions of later processors that move control. In the rest of the overlay unit it refuses the entry when:

- a stub word is an address inside the routine, or such an address plus 800h;
- the code walked from the stubs, from every `55 89 E5` and from the routine's own near-call targets runs, jumps or calls into the routine, makes a far transfer through memory or one that names an offset inside the routine, or jumps or calls through a register or memory;
- any bytes, walked or not, form a near jump or call, with a 16- or 32-bit displacement, to the listed address;
- the listed address appears as a word anywhere in the unit.

It refuses resident routines. The row fails if a case, a stopped one too, runs a listed address. The checker prints the number of listed addresses and every compare the answer rests on. An entry is added in the change that adds its routine. `test_dos16_unreachable.py` tests this without game files.

The proof takes for granted what the decoder says each instruction is, that every call returns to the next instruction, that no store or interrupt changes the routine's code, its saved BP or its return address, and that the unit is entered only through its overlay stubs. Three things stay open and are taken for granted: no computed jump goes into the middle of an instruction of the routine; no code calculates an address inside the routine that stands nowhere as a word; and bytes that nothing runs do not jump (a jump in them to another instruction of the routine than the listed one is not looked for).

## Limits

- The body runs at segment F000h, and the case file chooses the loaded segment words and the bytes each callee removes. Neither comes from a loaded START.EXE. A routine that compares segments or reads data in its own segment needs another check.
- A near call must have the frame of a far one (`PUSH CS` first). A callee that returns near is not supported.
- The checker uses Unicorn, not DOS hardware, and stubs the outside calls.
- A routine that uses interrupts, port output or an indirect call still cannot be checked this way.
