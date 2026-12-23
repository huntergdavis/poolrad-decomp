# Character record byte C+32h: the upper limit of C+11Bh

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`. This document gives no credit and no identity. It defines a field that rows may cite.

**Definition.** C+32h is an unsigned byte that two routines use as the upper limit of C+11Bh. Each adds to C+11Bh, stores the low byte of the sum, and then compares the stored byte with C+32h without sign. If the stored byte is larger, it becomes C+32h. The limit applies to the byte after the addition: a sum above FFh wraps first, so the addition does not always raise C+11Bh.

| Routine | What it does | Where |
|---|---|---|
| `OVL_0038_2700` (strict credit) | Adds 3 to the byte C+11Bh. If the stored byte is then above C+32h, copies C+32h to C+11Bh | +2706h; +270Fh..+271Bh (JBE); +2720h..+2727h |
| `OVL_009E_175D` (strict credit) | Goes on at once only if C+11Bh is below C+32h and its byte argument at `[BP+6]` is not 0. Adds its byte argument at `[BP+8]` to C+11Bh and stores the low byte. If the stored byte is then above C+32h, copies C+32h to C+11Bh | +1782h..+1794h (JAE); +17B9h..+17CFh; +17D7h..+17EFh (JBE) |
| `RES_00BA_0973` (strict credit) | Shows C+11Bh. With its byte argument at `[BP+6]` equal to 0, the style is 0Eh while C+11Bh is below C+32h and 0Ah otherwise (0985h..0991h, JAE). If the argument is not 0, the style is 0Dh in both cases (0995h..099Bh) | [RES_00BA_0973_CPU.md](RES_00BA_0973_CPU.md) |

In `OVL_0038_2700` the record is the handler argument at `[BP+0Ch]` ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)). In `RES_00BA_0973` it is the record the character screens pass.

## Limits

- The definition says how the two bytes relate, not what they count. C+11Bh is a PARTYSTRENGTH input in [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv). The game's rules make maximum and current hit points the likely reading ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)), but no instruction names them.
- Other objects also have a byte +32h, for example those `OVL_007F_1010` works on. A row must show that its pointer is a character record.
- The layout table still lists C+32h inside an unknown block.
