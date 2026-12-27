# Typed map queries: non-replacing comparisons

One set of typed operations in [queries.c](../../src/game/map/queries.c),
sharing the [grid predicate](MAP_TYPED_LEAVES.md). The earlier #2439 caller audit
remains a limit on substitution, not a production implementation. The map area
has no new production target. Portable references and all machine paths stay
in place. The scan caller is not part of the conversion.

| Key | Portable reference | Typed operation |
|---|---|---|
| [057A](U3BD_CELL_ENTRY4.md) | pr_u3bd_entry4 | map_lookup_geo_quarter2_cell_byte |
| [047B](U3BD_NIBBLE_ENTRY2.md) | pr_u3bd_entry2 | map_wall_nibble |
| [0350](U3BD_FIELD_ENTRY3.md) | pr_u3bd_entry3 | map_effective_door_state |

Signed coordinates outside 0..15 go to the opposite edge, not modulo
16, unless the gate byte is 0 or 10, when the query returns zero. The
quarter-2 payload and its high bit have no newly assigned meaning. The
wall query reads quarters 0/1 for selectors 0/2/4/6 or returns a supplied
residue from an unwritten slot. The field query preserves that provenance
and defaults to one on residue or zero wall. Only a nonzero recognized
wall causes a quarter-3 read. Host missing or short buffers are distinct
from far address zero in machine memory.

## Identified incoming CALL sites

Offsets below are CALL IPs, not preceding PUSH CS instructions or return
IPs. Near forms have a far return. The far stubs are aliases, not extra
routines. See the entry notes above, [named calls](DOOR_MAP_CALL_NAMES.md),
[local callers](BATCH16D_VM_INSN.md) and the separate five-site grid table.

| Target | Caller entry | CALL IPs |
|---|---|---|
| 057A via 03D5:0034 | 001C:2CCF, 001C:31B4, 0025:19DB, 0068:073B, 03B4:016D | 2D06, 31C2, 1A47, 07C2, 019B respectively |
| 047B via 03D5:002A | 001C:2CCF, 0025:0482, 0025:19DB, 0033:012B, 0068:073B | 2DC7, 04C9, 1A5B, 0170, 07A1 respectively |
| 047B via 03D5:002A | 0068:0989 | 0ADE 0B25 0B6A |
| 047B near | 03BD:0350 | 03B4 |
| 047B near | 03BD:0000 | 00A2 00B8 00CF 00E6 |
| 047B near | 03BD:05FD | 06D5 06F8 0777 07F6 0819 0898 0910 09A7 0A87 0AB6 0B6D 0B9C 0C39 0C68 0CFB 0D2A |
| 0350 via 03D5:002F | 0033:012B, 0068:0294, 0068:068D, 0068:0D6D | 0155, 02D4, 06C0, 0D9E respectively |

The 29 identified calls to 047B include 21 local ones. Direct scans
do not close indirect dispatch, restoration, overlay-loader or injected
entry. The [saved route](SLOT_A_U3BD_LEAF_CALL_07F9.md) supports one
disjoint sample at 07F6 (page byte physical 3DB5D versus saved BP at
20FF2), not 06D5 or the alternate 0819. Normal startup requests 0400h
map bytes; disjointness still depends on intact allocation, pointer
lifetime and stack layout. [Window alias probes](OVL_0068_068D_CPU.md)
do not establish that the map itself overlaps on a live route.

## Counterexample and adapter limits

The negative test in [packed.c](../../tests/game/map/packed.c) preserves
the earlier C-to-C counterexample: standalone 047B, (0,0,2), DS=3000,
SS:SP=E000:8000, BP=A505, far pointer at DS:6A5C set to E000:7FFE.
The **pointee**, not either pointer word, is the low byte of this
routine's own saved BP. Initially 00, it becomes 05 on PUSH BP. The
full-state C entry returns AL=5; an early typed sample returns 0. Both
completed. A separate directed original-checker fixture with this collision
also returns 5. This does not establish live reachability.

The [test adapter](../../tests/game/map/query_abi.c) instead stages frame
writes, samples the gate only after a failed 031F check, normalizes
argument bytes and reads selected bytes only after the relevant frame
writes. For 0350 the nested BP is outer BP−14, and the residue is outer
BP−15. Preserve the inner wall sample, finish its frame, then read the
current pointer and field byte if needed. A directed case puts quarter 3
cell zero at E000:7FEF, the inner result slot: selector zero and wall
byte 30h change it from 0 to 3 before the outer read. The value APIs alone
cannot order these events. Keep all existing machine and readable paths.
Compare physical ranges with 16-bit offset and 20-bit address wrap;
different segment values do not establish separation. Whole RAM at return
cannot observe read order, same-value stores or overwritten writes. No
assumption of general alias safety, safe code/stack overlap, live SS
changes, corrupted returns, callback effects or caller-wide liveness.
[057A](OVL_03BD_057A_CPU.md) also has an existing bus path; flat RAM at
A000 is not an EGA read. No ports or device callbacks are reproduced.

## Reproduce

From the root with an existing scratch directory:

```sh
sh tests/game/map/queries.sh "$scratch"
sh tests/game/map/queries.sh "$scratch" --original
```

The portable suites compare status, output and requested report fields
including error paths. Their test objects alone redirect the entry names.
The original checks use local hash-checked inputs in
`resources/DOS/POOLRAD`, Unicorn and Capstone, with no distributed media.
The [057A audit](../../tools/overlay/ovl_03bd_057a_cpu_audit.py) checks
the stop, all words and full RAM. The [packed audit](../../tools/overlay/u33_cell_lookup_012b_audit.py)
runs 047B and 0350 as separate entries, not just as calls from 0033.
Each case runs an independent retained full-state C library, the typed
test adapter and the original. Status, 14 words and the entire 1 MiB
are checked. The packed adapter has two test modes. The retained-C mode
uses the [pinned rules](../../tools/overlay/pinned_shift_flags.py): a last
nonzero shift sets AF where Unicorn clears it. The raw mode models the
Unicorn convention. A scoped observer records the raw word delivered to
the existing rule, returns its verdict unchanged, and requires exact raw
FLAGS separately. Both modes must agree on all other CPU words and RAM.
Pinned-versus-Unicorn FLAGS are **not** bit-identical on split exits.
No claim of gameplay parity or credit.
