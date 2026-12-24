# Start-up order and the 44 empty unit initializations

START.EXE's main program begins with 48 far calls, one after another, at image offsets 0006h to 00F1h of the image that the EXEPACK loader unpacks. Each goes to the initialization of one compiled Turbo Pascal unit: 13 to resident units, 35 to entry 0 of an overlay stub. The call after them starts the main program's own code.

In 44 units the initialization is `PUSH BP; MOV BP,SP; POP BP; RETF` and nothing else, five bytes. That is what the compiler emits for a unit without initialization code. In the 34 overlay units among them it is the last five bytes of the unit. Four units have real code there.

The owner decided on 2026-12-23: "for poolrad, yes remove empty functions unless they serve some purpose later, or we could just make them empty stubs". So they stay in the C as empty stubs. **Zero credit.** They are not in the total of 771 either: [empty_unit_init.csv](empty_unit_init.csv) lists them with the class `empty_unit_init`.

`OVL_0086_3092` has the same five bytes but is not an initialization: unit 0086 stores its stub in a handler table at +3788h, and the unit's own initialization is `OVL_0086_37B0`. It is not in this list.

START.EXE SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`, GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

## The order

| Call at | Target | Unit | Routine | Original |
|---|---|---|---|---|
| 0006h | `0AF8:0000` | resident unit 0AF8 | none in the backlog | real code |
| 000Bh | `0A40:0000` | resident unit 0A40 | none in the backlog | real code |
| 0010h | `0A31:0000` | resident unit 0A31 | `RES_IMAGE_0A310` | empty |
| 0015h | `08AE:01D2` | resident unit 08AE | `RES_IMAGE_08CB2` | empty |
| 001Ah | `0899:013C` | resident unit 0899 | `RES_IMAGE_08ACC` | empty |
| 001Fh | `0802:0968` | resident unit 0802 | `RES_IMAGE_08988` | empty |
| 0024h | `0709:0F82` | resident unit 0709 | `RES_IMAGE_08012` | empty |
| 0029h | `0464:2A4A` | resident unit 0464 | `RES_IMAGE_0708A` | empty |
| 002Eh | `042B:00A4` | resident unit 042B | `RES_IMAGE_04354` | real code |
| 0033h | `0428:0020` | overlay unit 040C | `OVL_040C_02AD` | empty |
| 0038h | `03F1:0367` | resident unit 03F1 | `RES_IMAGE_04277` | empty |
| 003Dh | `03EE:0020` | overlay unit 03D2 | `OVL_03D2_00F7` | empty |
| 0042h | `03ED:0000` | resident unit 03ED | `RES_IMAGE_03ED0` | empty |
| 0047h | `03E9:0020` | overlay unit 03CE | `OVL_03CE_0640` | empty |
| 004Ch | `03E0:0020` | overlay unit 03C6 | `OVL_03C6_12FB` | empty |
| 0051h | `03DB:0020` | overlay unit 03C2 | `OVL_03C2_0BD9` | empty |
| 0056h | `03DA:0000` | resident unit 03DA | `RES_IMAGE_03DA0` | empty |
| 005Bh | `03D5:0020` | overlay unit 03BD | `OVL_03BD_1206` | empty |
| 0060h | `03D0:0020` | overlay unit 03B9 | `OVL_03B9_07C0` | empty |
| 0065h | `03CD:0020` | overlay unit 03B6 | `OVL_03B6_0283` | empty |
| 006Ah | `03CA:0020` | overlay unit 03B4 | `OVL_03B4_02A0` | empty |
| 006Fh | `03C5:0020` | overlay unit 03B0 | `OVL_03B0_1245` | empty |
| 0074h | `00BA:309E` | resident unit 00BA | `RES_IMAGE_03C3E` | empty |
| 0079h | `00B0:0020` | overlay unit 009E | `OVL_009E_1932` | empty |
| 007Eh | `00AC:0020` | overlay unit 009B | `OVL_009B_045E` | empty |
| 0083h | `0096:0020` | overlay unit 0086 | `OVL_0086_37B0` | empty |
| 0088h | `008F:0020` | overlay unit 007F | `OVL_007F_2256` | empty |
| 008Dh | `008C:0020` | overlay unit 007D | `OVL_007D_0E60` | empty |
| 0092h | `0085:0020` | overlay unit 0077 | `OVL_0077_2B0D` | empty |
| 0097h | `0082:0020` | overlay unit 0075 | `OVL_0075_08F6` | empty |
| 009Ch | `007C:0020` | overlay unit 006F | `OVL_006F_23E0` | empty |
| 00A1h | `0078:0020` | overlay unit 006C | `OVL_006C_4454` | empty |
| 00A6h | `0075:0020` | overlay unit 006A | `OVL_006A_1FD9` | empty |
| 00ABh | `0072:0020` | overlay unit 0068 | `OVL_0068_10A7` | empty |
| 00B0h | `0068:0020` | overlay unit 005E | `OVL_005E_3C6D` | empty |
| 00B5h | `0041:0020` | overlay unit 0038 | `OVL_0038_38A9` | empty |
| 00BAh | `003E:0020` | overlay unit 0036 | `OVL_0036_0615` | empty |
| 00BFh | `003B:0020` | overlay unit 0033 | `OVL_0033_1F8D` | empty |
| 00C4h | `0038:0020` | overlay unit 0031 | `OVL_0031_1922` | empty |
| 00C9h | `0035:0020` | overlay unit 002F | `OVL_002F_127A` | empty |
| 00CEh | `002B:0020` | overlay unit 0025 | `OVL_0025_2215` | empty |
| 00D3h | `0028:0020` | overlay unit 0023 | `OVL_0023_0798` | empty |
| 00D8h | `0025:0020` | overlay unit 0020 | `OVL_0020_1671` | empty |
| 00DDh | `0022:0020` | overlay unit 001E | `OVL_001E_0F32` | empty |
| 00E2h | `001F:0020` | overlay unit 001C | `OVL_001C_3508` | empty |
| 00E7h | `001C:0020` | overlay unit 0019 | `OVL_0019_0359` | empty |
| 00ECh | `0019:0020` | overlay unit 0017 | `OVL_0017_0809` | empty |
| 00F1h | `0016:0020` | overlay unit 0016 | `OVL_0016_00AC` | real code |

## In C

`src/recovered/startup_units.c` has the 48 calls as a table, an empty function for each of the 44, and `pr_startup_run`, which goes through them in order and hands the four units with real code to a callback. Their code is not translated here: `0AF8` is the SYSTEM unit, `0A40` the CRT unit, `RES_IMAGE_04354` initializes resident unit 042B, and `OVL_0016_00AC` stores the heap-error callback.

`tools/overlay/startup_units.py` checks the table against the original files: the 48 calls, their targets and IDs, the five bytes of each empty one and that they end their overlay unit, and that the other four are not empty. It needs the owner's files; `test_startup_units.py` tests its refusals without them.
