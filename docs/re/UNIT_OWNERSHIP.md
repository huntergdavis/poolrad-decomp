# Which unit a routine belongs to: 78 routines of the game's own units

[unit_ownership.csv](unit_ownership.csv) gives 78 routines the ownership value `game_unit`: their code belongs to a compiled unit of the game's own program. They stay in the total. The VP ruled on it on 2026-12-23.

## What the value does not say

- It is not an identity, and it is neither `game_evidenced` nor `game_verified`. The rule in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md) that unit co-location is never identity stands unchanged.
- It gives no credit, is no factor 2, and does not make a caller valid for factor 1. Each of the 78 routines still needs its own two-factor argument.
- A routine that turns out to be library code, such as a known runtime or toolkit body, loses the value and leaves the table.

No accounting tool reads the table, so no count changes. `tools/overlay/unit_ownership.py` checks it: every row is a callable backlog row whose owner was open, is not the initialization of a unit, is in the unit given, and that unit has at least three verified game routines. It also pins the 78 IDs, because the backlog is a snapshot in which a routine verified since then still looks open. A listed routine that is verified later stays in the table.

## Evidence

The main program of START.EXE begins with 48 far calls, one after another, at image offsets 0006h to 00F1h. START.EXE is packed with EXEPACK; the offsets are those of the unpacked image. Each call goes to the initialization of one compiled unit: 35 go to entry 0 of the 35 overlay stubs, 13 to resident units. In 34 of the 35 overlay units the initialization is an empty body in the last five bytes of the unit; the 35th is unit 0016 with its real initialization, also at its end. So the list shows real compilation units. The compiler builds a unit as a whole, so a unit that holds verified game routines is a unit of the game.

START.EXE SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`, GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

The overlay units have the numbers that the IDs of the backlog use; their stub segments have other numbers.

| Call at | Target |
|---|---|
| 0006h | `0AF8:0000` (resident) |
| 000Bh | `0A40:0000` (resident) |
| 0010h | `0A31:0000` (resident) |
| 0015h | `08AE:01D2` (resident) |
| 001Ah | `0899:013C` (resident) |
| 001Fh | `0802:0968` (resident) |
| 0024h | `0709:0F82` (resident) |
| 0029h | `0464:2A4A` (resident) |
| 002Eh | `042B:00A4` (resident) |
| 0033h | `0428:0020` (stub of overlay unit 040C, body +02ADh) |
| 0038h | `03F1:0367` (resident) |
| 003Dh | `03EE:0020` (stub of overlay unit 03D2, body +00F7h) |
| 0042h | `03ED:0000` (resident) |
| 0047h | `03E9:0020` (stub of overlay unit 03CE, body +0640h) |
| 004Ch | `03E0:0020` (stub of overlay unit 03C6, body +12FBh) |
| 0051h | `03DB:0020` (stub of overlay unit 03C2, body +0BD9h) |
| 0056h | `03DA:0000` (resident) |
| 005Bh | `03D5:0020` (stub of overlay unit 03BD, body +1206h) |
| 0060h | `03D0:0020` (stub of overlay unit 03B9, body +07C0h) |
| 0065h | `03CD:0020` (stub of overlay unit 03B6, body +0283h) |
| 006Ah | `03CA:0020` (stub of overlay unit 03B4, body +02A0h) |
| 006Fh | `03C5:0020` (stub of overlay unit 03B0, body +1245h) |
| 0074h | `00BA:309E` (resident) |
| 0079h | `00B0:0020` (stub of overlay unit 009E, body +1932h) |
| 007Eh | `00AC:0020` (stub of overlay unit 009B, body +045Eh) |
| 0083h | `0096:0020` (stub of overlay unit 0086, body +37B0h) |
| 0088h | `008F:0020` (stub of overlay unit 007F, body +2256h) |
| 008Dh | `008C:0020` (stub of overlay unit 007D, body +0E60h) |
| 0092h | `0085:0020` (stub of overlay unit 0077, body +2B0Dh) |
| 0097h | `0082:0020` (stub of overlay unit 0075, body +08F6h) |
| 009Ch | `007C:0020` (stub of overlay unit 006F, body +23E0h) |
| 00A1h | `0078:0020` (stub of overlay unit 006C, body +4454h) |
| 00A6h | `0075:0020` (stub of overlay unit 006A, body +1FD9h) |
| 00ABh | `0072:0020` (stub of overlay unit 0068, body +10A7h) |
| 00B0h | `0068:0020` (stub of overlay unit 005E, body +3C6Dh) |
| 00B5h | `0041:0020` (stub of overlay unit 0038, body +38A9h) |
| 00BAh | `003E:0020` (stub of overlay unit 0036, body +0615h) |
| 00BFh | `003B:0020` (stub of overlay unit 0033, body +1F8Dh) |
| 00C4h | `0038:0020` (stub of overlay unit 0031, body +1922h) |
| 00C9h | `0035:0020` (stub of overlay unit 002F, body +127Ah) |
| 00CEh | `002B:0020` (stub of overlay unit 0025, body +2215h) |
| 00D3h | `0028:0020` (stub of overlay unit 0023, body +0798h) |
| 00D8h | `0025:0020` (stub of overlay unit 0020, body +1671h) |
| 00DDh | `0022:0020` (stub of overlay unit 001E, body +0F32h) |
| 00E2h | `001F:0020` (stub of overlay unit 001C, body +3508h) |
| 00E7h | `001C:0020` (stub of overlay unit 0019, body +0359h) |
| 00ECh | `0019:0020` (stub of overlay unit 0017, body +0809h) |
| 00F1h | `0016:0020` (stub of overlay unit 0016, body +00ACh) |

A resident unit reaches from its paragraph to the next one in the list. `0AF8` is the SYSTEM unit and `0A40` the CRT unit.

## The 78 routines

| Unit | Verified routines | `game_unit` routines |
|---|---|---|
| overlay 0025 | 26 | `OVL_0025_156D`, `OVL_0025_1788` |
| overlay 0038 | 105 | `OVL_0038_0BCF`, `OVL_0038_2901`, `OVL_0038_317A` |
| overlay 005E | 13 | `OVL_005E_1085`, `OVL_005E_1B1E`, `OVL_005E_3389`, `OVL_005E_3A86` |
| overlay 006C | 8 | `OVL_006C_42ED` |
| overlay 0086 | 44 | `OVL_0086_0F4F`, `OVL_0086_228A`, `OVL_0086_232F`, `OVL_0086_2764`, `OVL_0086_3092`, `OVL_0086_328A` |
| overlay 009E | 11 | `OVL_009E_0000`, `OVL_009E_0026`, `OVL_009E_02FA`, `OVL_009E_0FD2`, `OVL_009E_100A`, `OVL_009E_1041` |
| overlay 03B0 | 15 | `OVL_03B0_1140` |
| overlay 03B9 | 4 | `OVL_03B9_0000`, `OVL_03B9_0050`, `OVL_03B9_0070`, `OVL_03B9_0697` |
| overlay 03BD | 8 | `OVL_03BD_0174`, `OVL_03BD_05F3` |
| overlay 03C6 | 13 | `OVL_03C6_00E3`, `OVL_03C6_0105` |
| overlay 03CE | 3 | `OVL_03CE_0022` |
| resident 00BA | 25 | `RES_IMAGE_00FE2`, `RES_IMAGE_01307`, `RES_IMAGE_0148F`, `RES_IMAGE_01513`, `RES_IMAGE_01583`, `RES_IMAGE_01713`, `RES_IMAGE_01C13`, `RES_IMAGE_01C4D`, `RES_IMAGE_0202B`, `RES_IMAGE_0228C`, `RES_IMAGE_02432`, `RES_IMAGE_0257E`, `RES_IMAGE_025C9`, `RES_IMAGE_02B8B`, `RES_IMAGE_02DC8`, `RES_IMAGE_02EEA`, `RES_IMAGE_02FD3`, `RES_IMAGE_030FB`, `RES_IMAGE_03226`, `RES_IMAGE_032CA`, `RES_IMAGE_03379`, `RES_IMAGE_034AB`, `RES_IMAGE_036FE`, `RES_IMAGE_03728`, `RES_IMAGE_037E8`, `RES_IMAGE_03AF7` |
| resident 0709 | 8 | `RES_IMAGE_07090`, `RES_IMAGE_07101`, `RES_IMAGE_07130`, `RES_IMAGE_07147`, `RES_IMAGE_0720C`, `RES_IMAGE_077F8`, `RES_IMAGE_07A73`, `RES_IMAGE_07BF6`, `RES_IMAGE_07C85`, `RES_IMAGE_07CCF`, `RES_IMAGE_07DF8` |
| resident 0802 | 9 | `RES_IMAGE_08020`, `RES_IMAGE_08040`, `RES_IMAGE_08195`, `RES_IMAGE_08232`, `RES_IMAGE_08376`, `RES_IMAGE_08445`, `RES_IMAGE_0896A`, `RES_IMAGE_0897D` |
| resident 0899 | 3 | `RES_IMAGE_08AB2` |

The verified routines are those of 2026-12-23, after the credit change that brought the strict count to 470.

## Not listed, because their owner is not open

Six routines of these units are missing from the table although the backlog calls their owner unresolved: `OVL_0025_0511`, `OVL_0038_165D`, `OVL_0038_1671`, `OVL_0038_1685`, `OVL_0038_170B` and `OVL_006C_34DF`. The backlog is an older snapshot. [overlay_classification.csv](overlay_classification.csv) has all six as `game_evidenced`, because each calls a verified routine ([OVERLAY_CLASSIFICATION.md](OVERLAY_CLASSIFICATION.md)); the table takes only routines whose owner was still open there. `OVL_006C_34DF` calls `OVL_03CE_04FC`, which has strict credit. The evidence for its unit is the same as for `OVL_006C_42ED`: the main program starts unit 006C at 00A1h, and the unit holds eight verified routines.

## Still open

Thirty-four routines stay open, because their unit has fewer than three verified routines: 18 in resident 0464, 10 in resident 08AE, 2 in resident 03F1, 1 in resident 042B (`RES_IMAGE_04354`, the initialization of that unit, which has real code), and `OVL_0017_0000`, `OVL_03B6_0207` and `OVL_03D2_0004`. The 44 empty unit initializations are not in the table.
