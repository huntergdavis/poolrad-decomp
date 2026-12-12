# U1C:0E5E — ECL GETTABLE, raw CPU

`pr_u1c_gettable_0e5e_cpu` composes the original GETTABLE (`2Ah`, three
operands). The existing bounded API and game-verified identity are unchanged;
this pin does not grant strict credit.

The body is `GAME.OVR` unit 1Ch `[0E5E,0EBC)`, file `[1BA4,1C02)`, 94 bytes
and 35 starts, SHA-256
`30aabe87e9b1c4ac74b51cc202f2657be9ca70e40df0f76d55b2f0010c554db1`.
The sole in-unit ingress is `PUSH CS; CALL` at `30B8h/30B9h`. No branches;
`RETF` at `0EBBh`. All six far calls are fixup-backed:

| Call | Loaded U25 entry | Effect |
|---|---|---|
| `0E67` | `0000` | Decode three ECL operands. |
| `0E74` | `06AF` | Pack slot 1's raw bytes as the table base. |
| `0E7F` | `0136` | Read slot 2, keeping only its low byte. |
| `0E8F` | `06AF` | Pack slot 3's raw bytes as the destination. |
| `0EA5` | `0E0C` | Read the word or zero-extended script byte at base + index, modulo 65536. |
| `0EB3` | `0C77` | Store the resulting word at the destination. |

The flat entry uses 1 MiB A20-off RAM, immutable code, loaded far-JMP stubs,
and ordinary RAM outside the EGA aperture. It inherits the callees' budgets
and finite-list domain. The `0C77` entry is `14h` below outer SP (saved BP,
ten local bytes, two argument words, far frame), so `0C50h + 14h = 0C64h`
is the floor; `FFFCh` is the far-return ceiling.

The registered `ovl001c_0e5e_cpu_audit.py --unicorn` checks the original-byte
closure against C: CPU14, full RAM, file-service state/log, environment log
and stops. It exercises low-byte and wrapped indices, the load/store classes,
wall-load/skip/absent paths, SP boundaries and atomic refusals. Only the
0E08 AF split at `3BDh:1091` is permitted. The companion scan lowers only the
outer SP guard. No DOS-native, EGA, overlay-manager or gameplay claim.
