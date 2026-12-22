# Unit 0x86 spell handlers: identity arguments for the other 13

Identity arguments under the two-factor standard in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP accepted all 13 on 2026-12-22; the ruling is posted on PR #2336. The strict credit of these rows rests on the test described under Checks, which compares the C with the generated lift of the original bytes, not directly with the original instructions. The argument is the one made for the first three handlers in [U86_SPELL_IDENTITIES.md](U86_SPELL_IDENTITIES.md). [DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md) defines the spell ID byte.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`; unit 0x86 code starts at file offset 27018h.

## Argument

**Factor 1, reached from game code.** Credited `OVL_0086_3413` ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)) installs each handler in the table of spell handlers at `DS:6B84 + 4*ID`. `OVL_0086_0C20` calls through that table at +0EBDh. Stub offset = `20h + 5*entry`. The segment word of every installed pointer is `0096h`, the unit's stub segment, and is relocated.

**Factor 2, operates on documented game state.** Each body loads `DS:681B`, the ID of the spell being resolved, with its own instruction and passes it as the first of five words to the unit's shared worker at +08C3h. Each body also copies the string literal that precedes it into its stack frame and passes a far pointer to the copy. The body does not test or change the ID; the argument rests on the body reading a documented global itself, not on receiving it.

**Two handlers differ in one respect.** `OVL_0086_234C` and `OVL_0086_30A2` pass nonzero option bytes. The other 11 pass four zero bytes, as the first three handlers do. All 13 have the same instruction sequence.

## Table

Generated from the game files by `tools/overlay/u86_spell_table.py`, which stops if a body has another instruction sequence, a pointer lacks its relocation, or a call has another target. To verify it:

`python3 tools/overlay/u86_spell_table.py --game-dir DIR --check`

<!-- table: begin -->
Bodies. Each is 45 bytes and 25 instructions.

| Function | Span | File offset | SHA-256 |
|---|---|---|---|
| `OVL_0086_1162` | [1162h,118Fh) | 2817Ah | `11b3aa52b42e2de5e8da01bc8633046df58d47d70f258f52047612d9bef61126` |
| `OVL_0086_1499` | [1499h,14C6h) | 284B1h | `b15a1a23510e8a7dcba47263103056c0cc60f2fe005b31658c45b6cc45425570` |
| `OVL_0086_17E9` | [17E9h,1816h) | 28801h | `b9322001bc0186edf5085704247c23f9f7cb49e45bf3e141de0d41636f0bfea6` |
| `OVL_0086_1A16` | [1A16h,1A43h) | 28A2Eh | `9c7eb924589cc515c6b3d82181ec005bd59faa7f778092cedc415dd2ce00dd8a` |
| `OVL_0086_1A4F` | [1A4Fh,1A7Ch) | 28A67h | `906643b520ce52fcd0fd79cac6dec09ae2f81bd4030353213431b14615a748c2` |
| `OVL_0086_1ACC` | [1ACCh,1AF9h) | 28AE4h | `9f49f3532b86ef4bfbc3389306216ee6e59e74b6633e2c5e1bc6beb724614ffd` |
| `OVL_0086_225D` | [225Dh,228Ah) | 29275h | `d1217db334b16da6abe9e7c3fd6d8b4fb6d485bd1ddfd7dc303ec920fe49273e` |
| `OVL_0086_234C` | [234Ch,2379h) | 29364h | `22803ad065c67ab42f7ee56abcec7fcdd7d303493b0033f8ebc9833bf415b9f7` |
| `OVL_0086_2604` | [2604h,2631h) | 2961Ch | `9f68477a0724ebdc8fcbe385d89b75ffd15fbecd6dc527a1742c678f0d797d6c` |
| `OVL_0086_263D` | [263Dh,266Ah) | 29655h | `9424f472b73c4194146f3660d44a7fbb8a44cdd9c1fecebe4e64f4f8759fccf3` |
| `OVL_0086_2F99` | [2F99h,2FC6h) | 29FB1h | `7413c411eb82a90b02705f5f751e97e57e1ff8f69279a7aff6db4b42f9e8c154` |
| `OVL_0086_302A` | [302Ah,3057h) | 2A042h | `6e1bd23b9ab031ea5c5dfd76448a823cc51087192eaa1b1487093658c42b001e` |
| `OVL_0086_30A2` | [30A2h,30CFh) | 2A0BAh | `5116331ff22f712c58b4fa802d6d60887dbaa3bffaab6ff3b1c5e872be97a4a9` |

Installed pointers.

| Function | Stub | Entry | Cells (spell IDs) | Offset-word stores in `OVL_0086_3413` |
|---|---|---|---|---|
| `OVL_0086_1162` | `0096:0075` | 17 | 6BA4h (8) | +349Bh |
| `OVL_0086_1499` | `0096:0098` | 24 | 6BD0h (19) | +352Ah |
| `OVL_0086_17E9` | `0096:00AC` | 28 | 6BE4h (24) | +356Bh |
| `OVL_0086_1A16` | `0096:00C5` | 33 | 6BFCh (30), 6C4Ch (50) | +35B9h, +36BDh |
| `OVL_0086_1A4F` | `0096:00CA` | 34 | 6C00h (31) | +35C6h |
| `OVL_0086_1ACC` | `0096:00D4` | 36 | 6C08h (33) | +35E0h |
| `OVL_0086_225D` | `0096:00ED` | 41 | 6C1Ch (38) | +3621h |
| `OVL_0086_234C` | `0096:00F7` | 43 | 6C24h (40) | +363Bh |
| `OVL_0086_2604` | `0096:0106` | 46 | 6C34h (44) | +366Fh |
| `OVL_0086_263D` | `0096:010B` | 47 | 6C38h (45) | +367Ch |
| `OVL_0086_2F99` | `0096:013D` | 57 | 6C78h (61) | +374Ch |
| `OVL_0086_302A` | `0096:0147` | 59 | 6C80h (63) | +3766h |
| `OVL_0086_30A2` | `0096:0156` | 62 | 6C90h (67) | +379Ah |

What each body does. Options are the low bytes of the four words pushed after the spell ID, in push order. Literal bytes include the length byte; the hash is the first 16 digits of its SHA-256.

| Function | Load of `DS:681B` | Options | Literal | Literal bytes | Literal hash | Frame | Destination | Copy call | Worker call |
|---|---|---|---|---|---|---|---|---|---|
| `OVL_0086_1162` | +1168h | 00h, 00h, 00h, 00h | CS:1150h | 18 | `40c0f25ba97ed62c` | 12h | [BP-12h] | +1182h | +1188h |
| `OVL_0086_1499` | +149Fh | 00h, 00h, 00h, 00h | CS:148Dh | 12 | `171568e404d83c46` | 0Ch | [BP-0Ch] | +14B9h | +14BFh |
| `OVL_0086_17E9` | +17EFh | 00h, 00h, 00h, 00h | CS:17D7h | 18 | `64bc79d24404f8d2` | 12h | [BP-12h] | +1809h | +180Fh |
| `OVL_0086_1A16` | +1A1Ch | 00h, 00h, 00h, 00h | CS:1A09h | 13 | `03c87afaaaceb246` | 0Eh | [BP-0Dh] | +1A36h | +1A3Ch |
| `OVL_0086_1A4F` | +1A55h | 00h, 00h, 00h, 00h | CS:1A43h | 12 | `7ce40d0b1b8e13ef` | 0Ch | [BP-0Ch] | +1A6Fh | +1A75h |
| `OVL_0086_1ACC` | +1AD2h | 00h, 00h, 00h, 00h | CS:1AC0h | 12 | `39a03f21e7695e90` | 0Ch | [BP-0Ch] | +1AECh | +1AF2h |
| `OVL_0086_225D` | +2263h | 00h, 00h, 00h, 00h | CS:2254h | 9 | `5fb309f094f14a7b` | 0Ah | [BP-09h] | +227Dh | +2283h |
| `OVL_0086_234C` | +2352h | 00h, 01h, 00h, 00h | CS:2340h | 12 | `8b9a70ab66982001` | 0Ch | [BP-0Ch] | +236Ch | +2372h |
| `OVL_0086_2604` | +260Ah | 00h, 00h, 00h, 00h | CS:25F3h | 17 | `48e599ce782afe2a` | 12h | [BP-11h] | +2624h | +262Ah |
| `OVL_0086_263D` | +2643h | 00h, 00h, 00h, 00h | CS:2631h | 12 | `294632af0303f577` | 0Ch | [BP-0Ch] | +265Dh | +2663h |
| `OVL_0086_2F99` | +2F9Fh | 00h, 00h, 00h, 00h | CS:2F8Ch | 13 | `ee064832b9239cb3` | 0Eh | [BP-0Dh] | +2FB9h | +2FBFh |
| `OVL_0086_302A` | +3030h | 00h, 00h, 00h, 00h | CS:301Dh | 13 | `03c87afaaaceb246` | 0Eh | [BP-0Dh] | +304Ah | +3050h |
| `OVL_0086_30A2` | +30A8h | FFh, 01h, 00h, 00h | CS:3097h | 11 | `cf5b765801fccc95` | 0Ch | [BP-0Bh] | +30C2h | +30C8h |
<!-- table: end -->

## Models

| Models | Worker's `RETF 0Eh` | Entry checks |
|---|---|---|
| `OVL_0086_1162`, `OVL_0086_1499`, `OVL_0086_263D` (`overlay_u86_status_*_full.c`) | performed by the model | no check of the entry IP or the call opcodes |
| the other ten (`overlay_u86_*_cpu.c`) | performed by the caller-supplied worker | stop on a wrong entry IP or call opcode |

## Checks

`tests/recovered/test_overlay_u86_spell_callers.c` runs each C model against the generated lift of the same bytes: nine cases per function, comparing all 14 CPU fields, 1 MiB of RAM and the state at the worker call, plus two error checks per function. It also makes the callees break their contract, and checks that each model stops as its header says: a worker that returns to another IP or CS, or stops the run; a damaged call to the worker; and for the three `_full` models a copy or worker that changes SS, SP, BP or the code, and an entry stack that wraps or overlaps the body, where the header documents a check. Deleting any one of these checks from the models of `OVL_0086_1162`, `1499`, `17E9`, `263D`, `30A2` and of the pilot's `10E9` made the test fail. For each of the 13 functions, nine wrong versions of the C failed the test: a wrong spell ID address, a wrong option byte, a cleared AH, a wrong literal offset, a wrong destination, a smaller stack frame, a wrong return address for the worker, a wrong final return, and an unrestored BP.

## Limits

- The test compares with the lift, not directly with the original instructions. The documents for `OVL_0086_1499` and `OVL_0086_263D` report no original-byte replay.
- The worker at +08C3h is a stub in the test. Nothing is claimed about it, about the meaning of the option bytes, or about what any spell does.
- Entry FLAGS in the test always have reserved bit 1 set, as on the 8086.
- The argument is static. No capture of the original game reaching one of these 13 handlers is cited here. The captures described in the documents for `OVL_0086_1A4F`, `OVL_0086_1ACC`, `OVL_0086_225D`, `OVL_0086_2604` and `OVL_0086_2F99` show the handler installed but never reached.
