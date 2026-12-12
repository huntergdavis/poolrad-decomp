# U1C:0DEF — ECL AND / OR, raw CPU

`pr_u1c_and_or_0def_cpu` composes the original shared handler for opcodes
`2Fh` and `30h`; the existing bounded API and game-verified identity are
unchanged. This pin does not grant strict credit.

The body is `GAME.OVR` unit 1Ch `[0DEF,0E5E)`, file `[1B35,1BA4)`:
111 bytes, 43 starts, SHA-256
`0c16bd23a8d5f91bf2131b9b8c2ae9cf785a88f919bf2f613ff6abb10f226967`.
The sole in-unit ingress is `PUSH CS; CALL` at `30F3h/30F4h`. The two jumps
are forward; `RETF` is at `0E5Dh`. All six far calls are fixup-backed:

| Call | Loaded U25 entry | Effect |
|---|---|---|
| `0DF8` | `0000` | Decode three ECL operands. |
| `0E00` | `0136` | Read slot 1's value. |
| `0E0B` | `0136` | Read slot 2's value. |
| `0E1B` | `06AF` | Pack slot 3's raw bytes as a destination. |
| `0E47` | `18EB` | Compare 0 with the zero-extended result byte, setting all six compare bytes. |
| `0E55` | `0C77` | Store that zero-extended byte as a word. |

The result is the low byte of slot 1 AND slot 2 if `DS:6F7F == 2Fh`;
every other latch value takes OR. The final observed flags come from
the callee chain, not from the outer logical instructions' undefined AF.

The flat entry takes 1 MiB A20-off RAM, immutable code, loaded far-JMP stubs,
and ordinary RAM outside the EGA aperture, and inherits the callees' budgets
and finite-list domain. Saved BP, eight local bytes, two argument words
and the far frame put the store entry `12h` below outer SP. Its `0C50h`
floor requires `0C62h` at the handler; `FFFCh` is the far-return ceiling.

The registered `ovl001c_0def_cpu_audit.py --unicorn` compares the relocated
original closure against C: CPU14, full RAM, stop and ordered file/environment
effects. The fixtures check both branches, bitwise truncation and the six
compare bytes, window/class-4 loads and stores, wall-load/skip/absent paths,
and SP/stop boundaries. Only the inherited 0E08 AF split at `3BDh:1091` is
permitted. The companion scan lowers only the handler guard. No DOS-native,
EGA, overlay-manager or gameplay claim.
