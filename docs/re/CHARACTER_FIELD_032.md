# Character record byte C+32h: the upper limit of C+11Bh

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`. This document gives no credit and no identity. It defines a field that rows may cite.

**Definition.** C+32h is an unsigned byte that limits C+11Bh from above: the routines below raise C+11Bh, compare it with C+32h without sign and, if it is larger, set it to C+32h.

| Routine | What it does | Where |
|---|---|---|
| `OVL_0038_2700` (strict credit) | Adds 3 to C+11Bh. If it is then above C+32h, copies C+32h to C+11Bh | +2706h; +270Fh..+271Bh (JBE); +2720h..+2727h |
| `OVL_009E_175D` (strict credit) | Goes on at once only if C+11Bh is below C+32h and its byte argument at `[BP+6]` is not 0. Adds its byte argument at `[BP+8]` to C+11Bh. If it is then above C+32h, copies C+32h to C+11Bh | +1782h..+1794h (JAE); +17B9h..+17CFh; +17D7h..+17EFh (JBE) |
| `RES_00BA_0973` (strict credit) | Shows C+11Bh in one style while it is below C+32h and in another from C+32h on | [RES_00BA_0973_CPU.md](RES_00BA_0973_CPU.md) |

In `OVL_0038_2700` the record is the handler argument at `[BP+0Ch]` ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)). In `RES_00BA_0973` it is the record the character screens pass.

## Limits

- The definition says how the two bytes relate, not what they count. C+11Bh is a PARTYSTRENGTH input in [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv). The game's rules make maximum and current hit points the likely reading ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)), but no instruction names them.
- Other objects also have a byte +32h, for example those `OVL_007F_1010` works on. A row must show that its pointer is a character record.
- The layout table still lists C+32h inside an unknown block.
