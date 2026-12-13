# OVL_007F_0294 · batch-2 row card (merged hand-written model, no new emitter)

The VP ruling of 2026-12-13 covers this row as follows:

* The batch carries the merged model unchanged: `src/recovered/overlay_u7f_number_0294_cpu.c` and
  `include/poolrad/recovered/overlay_u7f_number_0294_cpu.h`. Their blobs are byte-identical to main `fb442ec3`.
* The batch also carries the registered checker `tools/overlay/u7f_number_0294_cpu_audit.py`, unchanged:
  `CHECKER_ROWS` at line 23, and profile `--unicorn` at `tools/overlay/checker_execution_profiles.json:1286`.
* This card adds no code. It states the identity argument, the LIMIT boundary and the closure, with file:line. The
  replay on the batch head must AGREE, with sha256(stdout) equal to the round receipts. The first receipt is
  `657e377648f99354df7f052e088f0c459fecc17e2ee89edf9bf176867de5a1de`, from main `fb442ec3`.

## Body

GAME.OVR unit 7Fh `+[0294,0441)` is 429 bytes and 188 instructions, ending in `RETF 8` at +043E. Its SHA-256 is
`66d7b9df…aafe8`. The checker asserts the following (`tools/overlay/u7f_number_0294_cpu_audit.py`):

* the digest, at line 58;
* the 188-instruction decode, at line 61;
* 17 far calls, each carrying its own unit fixup, at line 63;
* the single `RETF 8`, at line 64;
* the 10 conditional sites, at line 65;
* that the queue's 440-byte extent is code plus the next string, at line 67.

## Identity argument (two-factor, #1195)

Both factors are stated in `docs/re/U7F_NUMBER_0294_CPU.md:55-77`, which landed in ce5dde5f and was corrected by
1787ad0c.

**Factor 1: three game_evidenced callers.** They are listed at `U7F_NUMBER_0294_CPU.md:57-59`:

* `OVL_0077_2156`, a far call at +23F5;
* `OVL_0077_24A7`, a far call at +26F3;
* `OVL_007F_0CEB`, which does `PUSH CS` and then a near `CALL` at +0F0E.

**Factor 2: argument-borne game state.** The body has no game-global memory operand, the same shape as the refused
`OVL_03B0_06FB`. The difference is that every caller passes `max` from documented game state
(`U7F_NUMBER_0294_CPU.md:68-72`):

* the active character record's indexed word `ES:[DI+88h+2i]`, through `LES DI,[5D92h]`;
* the word at `DS:[67F4h+4i]`.

The body uses `max`; it does not merely pass it on:

* `Str(max:5)` builds the clamp text. This is the Str call at `src/recovered/overlay_u7f_number_0294_cpu.c:130-136`
  (`CALL(0x02F2, STR, 0x1366)` at line 136).
* The body clamps against `max` with `CMP DX,[BP-3Eh]` and `CMP AX,[BP-40h]` (`U7F_NUMBER_0294_CPU.md:75`).

**Form.** This is FORM 2 in the `reviewed_commit` definition (`docs/re/REVIEW_LANE_HANDOFF.md:326-331`): the identity
argument is the commit that contains it, ce5dde5f/1787ad0c, and the author PR is the batch PR.

**Open.** The doc says the slot semantics are unresolved (`U7F_NUMBER_0294_CPU.md:70`). The reviewers decide whether
the argument-borne factor 2 is accepted. Nothing here grants it.

## LIMIT boundary

The original key loop (+02FB … +03FF `JMP 02FB`) has no bound of its own. It ends only on Enter (0Dh) or Esc (1Bh),
checked at +03F3/+03F9, which is `overlay_u7f_number_0294_cpu.c:221-224`.

The model counts taken back-edges in `loops`:

* the counter is declared at `overlay_u7f_number_0294_cpu.c:108`;
* it is incremented at `:225`, which is +03FF;
* the stop is checked at the loop head, `:140`. When `loops == env->key_limit`, the model returns
  `PR_U7F_NUMBER_LIMIT` with IP = 02FBh and `diagnostic.site` = 02FBh, before the next ReadKey call.

The contract is declared in `include/poolrad/recovered/overlay_u7f_number_0294_cpu.h:30`, `:41` and `:50`.

LIMIT is a host cap, not original behaviour. The checker's budget is 64 (`u7f_number_0294_cpu_audit.py:212`, `:233`),
and none of its 49 cases reaches it. On the main receipt they stop 48 RETURN and 1 EXIT. LIMIT is therefore not compared
against the original. The C test pins only ARGUMENT and CALLEE (`docs/re/U7F_NUMBER_0294_CPU.md`, "C test").

## Closure (all 17 far calls)

| Sites | Callee | State on main `fb442ec3` | Composed at |
|---|---|---|---|
| +02A9, +0341, +037F, +03D9 | SYSTEM StrStore 0AF8:0B25 | runtime covered, `tools/overlay/strict_candidate_queue.py:138` | `pr_system_strstore_0b25`, `overlay_u7f_number_0294_cpu.c:69` |
| +02F2 | SYSTEM Str 0AF8:1366 | runtime covered, `strict_candidate_queue.py:147` | `pr_system_str_1366`, `:72` |
| +031F | SYSTEM StrLoad 0AF8:0B0B | runtime covered, `strict_candidate_queue.py:136` | `:72` |
| +032E | SYSTEM CharStr 0AF8:0C3B | runtime covered, `strict_candidate_queue.py:140` | `:73` |
| +0333 | SYSTEM StrCat 0AF8:0B98 | runtime covered, `strict_candidate_queue.py:142` | `:72-73` |
| +03CB | SYSTEM Copy 0AF8:0B57 | runtime covered, `strict_candidate_queue.py:137` | `:74` |
| +0350, +042A | SYSTEM Val 0AF8:13B1 | runtime covered, `strict_candidate_queue.py:149` (#1303) | `pr_system_val_13b1`, `:77` |
| +02BA, +03EB, +040E | RES_0709_05EB space | strict, `docs/re/strict_full_c_addresses.csv:300` | `pr_r0709_space_05eb_cpu`, `:78-81` |
| +02CE, +03A4 | RES_0709_0626 printer | strict, `strict_full_c_addresses.csv:301` | `pr_r0709_printer_0626_cpu`, `:82-86` |
| +02FB | RES_0899_0059 ReadKey (with QUIT RES_0899_0000) | strict, `strict_full_c_addresses.csv:323` (and `:322`) | `pr_r0899_readkey_0059_cpu`, `:87-96` |

How the calls are composed:

* Each call pushes the far frame, reads the segment word live from CS:(site+3), and composes the callee
  (`overlay_u7f_number_0294_cpu.c:63-100`).
* A callee that does not return is CALLEE, except that ReadKey's EXIT and BREAK are named stops (`:91-94`).
* A return that lands anywhere other than the next instruction is TRANSFER (`:99`).

The checker runs the original code under Unicorn with the image and the 17 fixups relocated. It compares CPU14, all
1 MiB of RAM, the EGA state, the EGA OUTs, the VRAM writes and the event log (`u7f_number_0294_cpu_audit.py:273-289`).
Coverage is 188/188 starts and 19/19 feasible outcomes. One outcome, `JG` +0363 taken, is argued infeasible at
`U7F_NUMBER_0294_CPU.md:99`.

## Status contract: stated deviation from the generated rows

The merged model keeps its own status set (`overlay_u7f_number_0294_cpu.h:44-52`). It differs from the generated batch
rows in two ways:

* ReadKey's EXIT (Halt) and BREAK (Ctrl-Break) are two separate statuses, `PR_U7F_NUMBER_EXIT` and
  `PR_U7F_NUMBER_BREAK` (`overlay_u7f_number_0294_cpu.c:91-94`). They are not one EXIT class.
* A callee's own non-return status, including a nested TRANSFER, is CALLEE, with the site and status kept in the
  diagnostic (`:98`). Only a return to an unexpected CS:IP is TRANSFER (`:99`). So a nested callee TRANSFER does not stay
  TRANSFER.

No fixture reaches either path; the receipt's stops are only RETURN and EXIT. Under the VP ruling the model is not
changed, so this deviation is stated for the reviewers rather than fixed.

## Not established

* These are supplied-state experiments.
* LIMIT is not compared against the original.
* The native DOSBox-X receipt in `U7F_NUMBER_0294_CPU.md` is historical, from 4850dac6, and is not part of this batch.
* Identity acceptance and any grant are left to batch integration and the two reviews.
