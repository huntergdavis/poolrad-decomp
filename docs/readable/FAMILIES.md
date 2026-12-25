# Families of recovered routines

**Generated** by `tools/readable/families.py --write`; do not edit by hand. Which routines look alike, so that the readable work can be done once per family. It does not say the routines mean the same.

Shape = the token stream of the file with comments, includes and call declarations removed, numbers -> N, call targets -> CALL, capital names -> K, other names -> ID. See the script for the exact rule.

- **217** routines (every file that includes `dos16.h`).
- **Exact families** (identical shape, 2 or more members): **3** families holding **6** routines (3%); the largest has 2 members.
- **Near families** (3-gram Dice >= 0.90 to the smallest member, 2 or more routines): **9** families holding **21** routines (10%).
- Routines in a family of their own (no look-alike): **196**.
- For information, with a looser rule: Dice >= 0.80: 72 routines in 34 families; Dice >= 0.70: 167 routines in 46 families.

## Exact families

| Members | Tokens | Routines |
|---:|---:|---|
| 2 | 174 | `OVL_0038_1671`, `OVL_0038_170B` |
| 2 | 211 | `OVL_0038_23A4`, `OVL_0038_23C2` |
| 2 | 298 | `OVL_0038_1A19`, `OVL_0038_1A4C` |

## Near families (shape alike by at least 90%)

| Routines | Tokens (smallest) | Lowest similarity | Members |
|---:|---:|---:|---|
| 4 | 266 | 0.91 | `OVL_0086_1A8A`, `OVL_0086_10A7`, `OVL_0086_1190`, `OVL_0086_3058` |
| 3 | 170 | 0.97 | `OVL_0038_165D`, `OVL_0038_1671`, `OVL_0038_170B` |
| 2 | 139 | 0.94 | `OVL_0038_2901`, `OVL_0038_1685` |
| 2 | 187 | 0.90 | `OVL_0086_1040`, `OVL_0086_2C09` |
| 2 | 211 | 1.00 | `OVL_0038_23A4`, `OVL_0038_23C2` |
| 2 | 252 | 0.97 | `OVL_0038_1699`, `OVL_0038_16E6` |
| 2 | 298 | 1.00 | `OVL_0038_1A19`, `OVL_0038_1A4C` |
| 2 | 336 | 0.93 | `OVL_0086_2217`, `OVL_0086_2E02` |
| 2 | 392 | 0.90 | `OVL_009E_100A`, `OVL_009E_1041` |
