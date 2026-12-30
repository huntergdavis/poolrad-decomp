# `src/game/display/flight.c` — projectile row and signed-word line initialization

This evidence covers two arithmetic changes, in `OVL_005E_26B0` and
`OVL_03C2_01A0`. It compares native C on base
`dabcf3f853cb94ddaa1c6fdd35174c4de49ded81` and repaired C at
`fb224eca25cf72ab0bd6302f73928114c16f90a3` against the supplied readable
C at `dab5bba905ccd3109101f89109940c80b8040d99`. It does not establish
whole-file or gameplay parity.

| Native `src/game/display/flight.c` | Git blob | SHA-256 |
| --- | --- | --- |
| Base | `ca6fb5067dfd4f9ab9a5fe8504cdd2659d48f99d` | `870e7453c4634ea874811850e288d22736787e4fa11832b66abf5b3667e00633` |
| Repaired | `4d803a7c00c99729893f70de0b7b8b133499b468` | `906d36ff89b487863d75334b62ef39ff5bb5280e58e0ca71801e7fb4e00ab244` |

| Readable source | Git blob | SHA-256 |
| --- | --- | --- |
| `src/game/display/draw_projectile_flight.c` | `902e881521e25ec181f1570597b809c815c3b222` | `02d3158d6d81d84a7876c80c157a21ae8cacbeb25caa0abc2f045a2ee31a6a76` |
| `src/game/shared/initialize_line_record_from_endpoints.c` | `31b6205825eff147932f50d4aac8436e484dcb6f` | `b76605b06ebbc8aa19c71b40e2e1645d99d9630ec36c9b6a2abfbde1a3431732` |

## `005E:26B0` — use the remainder for the even-direction row

The readable even branch divides the unsigned direction by four, adds the
remainder to base row 13, then independently shifts the original direction
right by two for the half. Base native C used the quotient for both. The
repair uses `13 + direction % 4` for the row and keeps `direction / 4` for
the half. The odd branch, table, mirror behavior, and call sites are
unchanged.

The test passed numeric weapon type 9 with a short fixed displacement from
`(8,8)` to `(9,8)` and injected each direction independently. Each row and
half used a distinct constant-filled fixture buffer, with eight data bytes
and two mask bytes per destination slot in layout mode 1. The copy arguments
are `(row, half, slot, mirror)`; these even cases all select slot 0 and do
not mirror.

| Direction | Base row/half | Repaired and readable row/half | Slot 0 fill, base → repaired (data/mask) |
| --- | --- | --- | --- |
| 2 | 13/0 | 15/0 | `0x3a`/`0x8a` → `0x3e`/`0x8e` |
| 4 | 14/1 | 13/1 | `0x3d`/`0x8d` → `0x3b`/`0x8b` |
| 6 | 14/1 | 15/1 | `0x3d`/`0x8d` → `0x3f`/`0x8f` |

Direction 0 and odd directions 1, 3, 5, and 7 were unchanged; only 5 and 7
requested mirroring. The mirror double copies the synthetic constant planes;
it does not check actual mirroring. The other destination slots stayed
unchanged both before the first stop callback and after return.

The row was the only changed copy argument in directions 2, 4, and 6;
the half, slot, and mirror arguments were unchanged. The common numeric
callbacks retained their order and other arguments: direction, any
selection-related temporary allocation/transform/release, stop `(0)`,
missile callback `(77)`, source X/Y then target X/Y, numeric flight callbacks,
impact callback `(98)`, stop `(10)`, and return. The launch arguments are
`(source_x, source_y, target_x, target_y, frames, delay)` =
`(8, 8, 9, 8, 1, 10)` in this fixture. Ordered callbacks and resulting values
were compared, not CPU register or FLAGS equivalence. The getter order was
observed with this compiler, not required by C. Other weapon types, directions
outside 0–7, real table population, and live reachability of the injected
combination were not established.

## `03C2:01A0` — wrap each difference before taking its magnitude

The readable initializer subtracts as a 16-bit word before taking the
magnitude and uses that same signed difference for the step sign. Base
native C took the magnitude of the promoted difference before narrowing the
span. The repair subtracts in `int32_t`, reduces each axis modulo 65536,
decodes the signed word in range, then takes the magnitude and sign from
that signed value. The magnitude bypasses `abs` for `INT16_MIN`, so the
signed span remains −32768 (word `0x8000`). No advance or traversal code
changed.

For X `−32768 → 32767` at fixed Y, the signed word difference is −1. The
initial record changes from X span −1, decision −2, straight increment −2
to X span +1, decision −1, straight increment 0. The X step remains −1 and
the diagonal increment remains −2. The small control `(1,5) → (4,5)`
was already equal. Additional initializer-only controls covered reverse X,
forward and reverse Y, and differences of `+32768` and `−32768` on each
axis (`−32768 → 0` and `0 → −32768`, with the other axis fixed). The
reverse and Y wrap cases match with magnitude 1 and the corresponding
signed step. All four half-range controls retain word `0x8000` and step
sign −1 on the exercised axis. These are initialized record comparisons;
none of the large-difference or half-range records was stepped.

## Paired verification

The in-scope comparison comprises eight injected direction cases and two
line initialization cases (small and wrapped X). On Apple Clang 16, arm64,
C11, all ten pairs returned normally on both sides before and after the
repair at both `-O0` and `-O2`. Agreement among returning pairs improved from
**6/10 to 10/10 per mode**. Exactly three row/destination states and one
initialized record changed per mode. The other six native traces and all
ten readable traces were byte-identical before and after. The common
ordered service traces matched in both versions.

Separately, **7/7 additional initializer-only controls** matched per mode;
the native initializer control runs used nonrecovering UBSan and produced
no diagnostics.

`00BA:1A29` is excluded and remains **HOLD** for its 148-entry bound,
direction-list indexing, zero-delay handling, and production viewport,
drawing, and sound effects. This note reports no result for that routine.
