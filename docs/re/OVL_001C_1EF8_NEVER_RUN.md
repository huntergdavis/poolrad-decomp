# OVL_001C_1EF8: exact conditional proof for the never-run block

This is a proof for one pinned routine, not a coverage waiver or a change to
the general overlay walk. [The checker](../../tests/recovered/dos16_1ef8_unreachable.py)
requires the precise file, unit and body hashes, and every one of the 20
original instruction starts `+22F4h` through `+2316h`. No other address or
row is authorized by it. Any future list entries must each name all three
assumptions below in their `reason` fields. This proof-only change adds none.

1. **Layout.** With `DS=load+0C7Ch` and `SS=load+14F2h`, the last byte of
   `DS:49D6h..49D9h` is at load-relative `11199h`, below the first possible
   stack byte at `14F20h`. The script calculates this separation. It cannot
   claim the same result for arbitrary DS/SS. In Unicorn, the
   `test_pointer_alias_external_write_and_alternate_entry_run_the_block`
   **layout** subcase sets DS=SS and BP=4E10h: the store at +220Eh changes
   the pointer's low byte and the original code executes +22F4h.
2. **Asynchronous changes.** We assume no interrupt handler or device writes
   the word `ES:[DI+582h]` or its pointer between the two reads. This is not
   an interrupt or device proof. The exact slice has no calls or other
   stores: +2200h writes 4 to the choice (`SS:[BP-1]`), and +220Eh saves AL
   (`SS:[BP-043Ah]`). A path reaching the second read has passed the AL≠0
   test, so even direct aliasing of that byte store with a byte of the
   record word cannot make that word zero. If +2200h runs, the choice is 4,
   so it cannot pass the later choice-3 test. The Unicorn **asynchronous
   write** subcase changes the word before the second comparison and reaches
   the block.
3. **One cross-boundary word.** We assume no code reads `CS:25A7h` as a target
   word. The bytes spelling `22CBh` are the routine's last `RETF` opcode at
   +25A7h and the next routine's length byte for a 34-byte literal at
   +25A8h. At +261Ah..+261Fh the unit supplies that literal to the pinned
   forward-copy StrLoad; it reads starting at +25A8h, not +25A7h. The checker
   verifies both owners, rejects names to +25A7h, overlapping fixups and
   CS-relative indirect transfers, and exempts only this single word from
   the conservative starts. The Unicorn **alternate entry** subcase enters
   +22CBh with ZF set and executes +22F4h.

The checked backward slice from the last JE at +22CBh has 31 exact
instructions including the first LES at +21E2h. It follows both entry states:
from that LES and from +2200h (a separately named entry which writes choice
4). No off-slice internal edge bypasses that start. The other conservative
starts remain unchanged, and the pinned U001C stubs do not enter the row.
The outside `LCALL` at +14F9h is relocation-backed resident `00BA:2199h`,
not a U001C stub. The proof removes only the taken +22CBh edge, then checks
that the conservative whole-row graph loses exactly the authorized 20 starts.

The pure refusal tests run without media in repository hygiene CI. The
owner-file tests additionally exercise the certificate and the three
original-byte countermodels. These countermodels show why the assumptions
matter; they are not claims about reachable states in ordinary gameplay.
