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

One exception: an instruction that `tests/recovered/dos16_unreachable.json` names and that `dos16_unreachable.py` proves, on the original bytes and in the same run, can never run. An entry holds the routine, the address, the instruction's bytes, the routine's SHA-256, the kind of proof and one sentence. The proof walks every path from the routine's start, going on behind each call a path gets to (a call that no path reaches never runs, so nothing returns behind it). It also walks, with every value and flag unknown, from every instruction of the routine, past its first, that the unit names: its address stands as a word or as the sign-extended byte of a `push imm8` anywhere in the unit (a `push` and `ret` or a table could go there), or bytes outside the routine, walked or not, form a near jump or call to it, with a 16- or 32-bit displacement. The entry holds only if the listed address is still not reached. In the routine it refuses indirect jumps and calls, far jumps, a second return, prefixed jumps and returns, and the instructions of later processors that move control. It follows values only through `cmp`, conditional jumps, `jmp`, `mov al,imm` and `and al,imm` (only the bits of the immediate can be left). Two kinds of bytes may name no address, each under an assumption. An entry lists the numbers of those its proof needs (`"assumptions": [1]`), the proof refuses any other list, and its report says "proved under assumption 1". Assumption 1, no code calculates the address of a displacement: the 16-bit displacement of a near jump or call in walked code says how far the instruction goes. It counts as an address all the same when a word or pushed byte names it, and the fact is off for a unit that does not keep `CS` as compiled code does: anything with a `CS` prefix, a move from `CS`, a `push cs` that is neither a constant's far pointer passed on to a far call nor the near call of a framed procedure that returns far, a stub or such a call that leads to no frame, a `pop` of a kind compiled code does not have, a read of a return segment from the stack, or, in a procedure that returns far, a copy of `SP` or `BP`. What a called routine removes from the stack is not followed. Assumption 2, no code calculates a way into a string: the length byte and characters of a literal form no jump when walked code passes its address once, straight to the runtime's `0AF8:0B0B` or `0AF8:0B98`, when all characters are printable, when nothing keeps the address after the call, and when nothing decoded leads in. Nothing keeps it: `DI` is written by a load before it is read; `SI`, which the routine loads from it, is not read before it is written, and after `0AF8:0B98`, which can stop inside the literal, `SI` must be written before any return or other call (`0AF8:0B0B` leaves it behind the literal, and a called routine is taken not to hand it back). Nothing leads in: the literal lies behind a return, a `jmp` or another such text that is kept, no walked code runs it, no word or pushed byte names a position in it, and no jump or call goes into it that bytes form which neither walked code nor such a text holds. None of the three facts is used for a unit whose walked code has a `66h` or `67h` prefix. Assumption 3 is allowed for `OVL_0077_1CEE` only: neither the byte nor the argument `[bp+6]` changes between +1D1D and +1D27, so the byte `es:[di+2Eh]` that the first compare reads is the one the second reads. The five instructions from +1D1A to +1D27 are named by address and bytes, and with any other instruction, order or way in nothing is carried over. It is taken for granted that no interrupt handler and no device writes either. In the rest of the overlay unit it refuses the entry when:

- a stub word is an address inside the routine, or such an address plus 800h;
- the code walked from the stubs, from every `55 89 E5` and from the routine's own near-call targets runs, jumps or calls into the routine, makes a far transfer through memory or one that names an offset inside the routine (a far transfer into the resident segments `00BAh`, `08AEh` or `0AF8h` aside, whose offsets are resident addresses), or jumps or calls through a register or memory, or one of those paths leaves the unit;
- any bytes, walked or not, form a near jump or call, with a 16- or 32-bit displacement, to the listed address;
- the listed address appears as a word anywhere in the unit.

It refuses resident routines. The row fails if a case, a stopped one too, runs a listed address. The checker prints the number of listed addresses and every compare the answer rests on. An entry is added in the change that adds its routine. `test_dos16_unreachable.py` tests this without game files.

The proof is made for the pinned file (`GAME.OVR` SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`; the checker refuses any other). It takes for granted what the decoder says each instruction is, that every call returns to the next instruction, that no store or interrupt changes the routine's code, its saved BP or its return address, and that the unit is entered only through its overlay stubs. Three things stay open: jumps into the middle of an instruction; targets that are calculated, or loaded, and stand as a word nowhere in the unit (words in the data segment or in other units are not looked at; a calculated jump into a string or read of a displacement's bytes included); and jumps in bytes that the walk does not reach, to the middle of an instruction.

### Forms that a case file declares

A routine that is not plain far code with far calls says so in its case file, key by key, and each key is refused when the bytes do not call for it. The forms cover what the routines that need them use; the rest is refused, not modelled. An unknown key in a case file is refused too; `note` and `max_calls` are known and not used, and so is the `load` of a near call without `near_true`; the `load` of a `near_true` call is checked to be 0. Every number of a case file is a JSON integer (not a decimal, a boolean or text), and an `al` or `int` key is a plain decimal integer; the file is refused when it is read.

| Key | What is accepted |
| --- | --- |
| `ret` | near `RET`, `IRET`, or a call of the Halt that never returns |
| `events` | `IN AL,imm8`; `OUT imm8,AL` and `OUT DX,AL`; `INT 10h` AH=00h, 0Fh, 13h; `INT 21h` AH=25h, 35h, and 4Ch which ends the run; `JMP FAR CS:[address]` |
| `jtabs` | a resident routine's table behind `cmp bl,N / jae / jmp / sub bh,bh / sub bl,N / add bl,bl / jmp [bx+table]`, with the 100h-N entries those bytes allow |
| `unit_header` | an overlay unit that `find_units` does not list, header pinned in START.EXE, at most 512 stubs |
| `long_run` | more than 20,000 instructions, at most 30,000, with a reason |
| `indirect` on a call | `LCALL [address]` or `[DI+address]`; argument bytes compared with stored and live targets that can be followed, others named in the result line as synthetic |
| `near_true` on a call | a near callee that ends in plain `RET` |

The docstring of `check_dos16_handlers.py` gives the shapes; `test_dos16_forms.py` tests each without game files. At an `IN`, `OUT` or `INT` the callee sees CS:IP at the instruction and leaves IP behind it, and the C stops if that is not the next address it names. No case file can declare bytes as never run: that takes an entry of the list above.

## Limits

- The body runs at segment F000h, and the case file chooses the loaded segment words and the bytes each callee removes. Neither comes from a loaded START.EXE. A routine that compares segments or reads data in its own segment needs another check.
- A near call has the frame of a far one (`PUSH CS` first) unless it is marked `near_true`, which the checker allows only for a callee that returns near.
- The checker uses Unicorn, not DOS hardware, and stubs the outside calls.
- An `INT` is a stub that returns, except `INT 21h` with AH=4Ch, which ends the run; it pushes nothing. Ports and interrupt handlers are stubs, so nothing about hardware or timing is checked. What an indirect callee removes comes from the case file; it is compared only with targets that can be followed. A jump from code that was not walked into a jump table's dispatcher is not looked for.
