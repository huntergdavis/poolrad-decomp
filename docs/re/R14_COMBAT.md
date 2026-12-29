# Frozen r14 Combat source import

This direct-main draft starts from `b9c167801ef833ff12a72cd6b37990802747706f`,
after the runtime headers and the Party/Encounters sources landed.
It imports 17 C files under `src/game/combat/`, without modifying retained
implementations, headers, build registration, dispatch, or credit. Attribution:
this imports the existing r14 integration snapshot; it does not assign new
implementation or behavioral-verification credit to the importer.

## Provenance

The r14 freeze manifest SHA-256 is
`732400f5a6fb424974a5e7bdb78a800801aab703984a958e4f00ae2dc05d3d31`.
All 439 entries passed verification relative to the freeze root. The imported
C files match the frozen source bytes. The inventory maps 123 original IDs to
117 distinct functions. All mapped definitions were located in the specified
translation units; inventory membership is not a behavioral comparison.

| C file | IDs | Functions | SHA-256 |
| --- | ---: | ---: | --- |
| `actions.c` | 12 | 11 | `059bca156582b70807175999fb8aa2d5194caa6e85bbe2ebb066d2b5e91fa806` |
| `aftermath.c` | 5 | 5 | `77de508a69ad5fbf183c3ad359f6aa2ae77fb73d7b7f6d93bce92a0fabc6c811` |
| `aim.c` | 8 | 8 | `cdf1f369f71f8ea378f551f4982d60d79c402b7df53177c8272798fb6c24a4a9` |
| `attack.c` | 7 | 7 | `473a4303c62eded9e81e2ee6664255baa1c1497c96e61333a1ba5371c4459a2d` |
| `battle.c` | 9 | 9 | `465a616fc7e2f0140bb18413656a3dc9a2e4288cdb01b9d953b93fab304eaa16` |
| `damage.c` | 7 | 7 | `c0d0eaaf9379a6e4dd24175a93d99c3f4463297bba4ab7eb83b256b78f6ef0f2` |
| `facing.c` | 5 | 5 | `33d17310779a52529681ae3bacadda175dd15b5657d86fd13da9346e65b21912` |
| `menu.c` | 6 | 6 | `f91c36e6ba186b6822e8d92377381f5854c787d9e9a7fd143ded009e65897e7b` |
| `movement.c` | 6 | 6 | `1a88837a18b0d52df1edfc49f186cb019ac5bbd80dc105085d4e911af2faa773` |
| `placement.c` | 5 | 5 | `9a917d40bd52e2fa9859baabdbec3eaafc45efec0cbaa32cbc391efd4a8e3747` |
| `sight.c` | 6 | 6 | `c8f1a2cd4d3a6e22768c173984badeac16e1ce1a861ee499a4853b9334fe8042` |
| `slots.c` | 9 | 7 | `2917bb1f4e6176b13300654fa8ff5bcfe840c66343b2197cae9df0e13bbd8a3b` |
| `stats.c` | 5 | 3 | `e8210119d20ec761c1d927debdf2fb9d6cabbec55531c47564396710f56e7704` |
| `tactics.c` | 7 | 7 | `96dc5a40391cac02abbc0a29be7c416d5d2d67ed3502777a5cb2ed0ddcbd89bb` |
| `targets.c` | 11 | 11 | `7b8178cada808625c310296bff487118aa0b877e9b5c525984540c2344c7f603` |
| `terrain.c` | 7 | 7 | `309f94b5cf75f24b133344cfa4c4609830c0789cb2b4163e44339e758f0871f2` |
| `walls.c` | 8 | 7 | `b76b9a8081373dd976f944a779d43126d15d4ffcf357818b19817e11313f8643` |

## Retained build and link proof

The frozen integration proof used its existing Makefile (`make OPT=0`,
C11, `-Werror`, `-fno-common`) and CMake `poolrad_r1` target in a
disposable export. No build or execution was repeated for this draft.
The archive SHA-256 is
`a55a63bebc5c6e37aa5250dd47edf8b07442db08aa002868a866c792f33f9af7`.
Each of the 17 Combat objects occurs once in its 122 members, with
the sealed source, object and inventory hashes verified. The frozen
SDL2 and headless binaries have Combat symbol presence for all 123
mapped rows; the membership receipt is not an SDL2 link map.

| Frozen executable | SHA-256 |
| --- | --- |
| SDL2 (launcher selection and build artifact agree) | `3b710df28814a1c72a9a9d25f207d66c7f614c593a88daa5851055875d7f088b` |
| Headless | `5d2090f5ac7d1d0eef4f2de846e4827283100dadfb53c21122a0d5ebdfa3e982` |

The retained headless proof independently matches the frozen archive and
binary. Its map selects 121 archive members, including **all 17** Combat
objects. Its 12 directly linked objects each have one compiler dependency
file; the separate `link.d` is linker metadata, not another object. The
prior SDL2 proof described in [the Party/Encounters note](R14_PARTY_ENCOUNTERS.md)
reports 14 direct objects, not 15, plus `link.d`. This draft does not
infer independent SDL2 link selection solely from the symbol receipt.

All 160 project inputs in the retained headless dependency scan match
the freeze, including 26 headers. On this draft, 114 corresponding
integration inputs match byte for byte, 30 Spells C inputs are absent,
and 16 outer runtime inputs are outside the staged tree. This reuses a
frozen-overlay proof, not a standalone main-tree link or loader claim.

The retained whole-archive `-O2` attempt compiled all 17 Combat objects
but stopped at the two Save path-truncation diagnostics in `save/save.c`
([#2522](https://github.com/huntergdavis/poolrad-decomp/issues/2522)).
The `-O0` link is not an `-O2` full-build claim.

## Exact-source comparisons and limits

The earlier Combat area receipts do not match the frozen source hashes.
KEEP29 and KEEP29b both used the readable C reference
`dab5bba905ccd3109101f89109940c80b8040d99` and the same 151-file frozen
compile closure. The matched source and reference hashes, raw returning
observations in both modes, and the KEEP29b recorded parameter bindings
were checked against the sealed records. For the slot-field selector the
three bindings were X, Y and SHAPE, not interchangeable duplicates.

| Sealed pass | Distinct matched IDs | Equal observations per mode (`-O0` and `-O2`) |
| --- | ---: | ---: |
| KEEP29 (`957bb319`) | 10 | 4,645 |
| KEEP29b (`2f690b6e`) | 16 | 7,744 |
| Non-overlapping total | 26 | 12,389 |

Of the 123 mapped IDs, 96 were not run and one was attempted but unbound:
`OVL_0033_0810` stopped at `vary_eligible_terrain` with no completed rows.
KEEP29b excluded the earlier ten matches and the unbound attempt rather
than retrying or double-counting them. In the matched `RES_00BA_0000`
fixture, the item table is const rather than mutable and byte 6 has a
different declaration; the 16-byte stride and the read offsets 14, 11, 9
and 10 agree for the exercised cases. This is not general ABI or type
parity. The omitted paths include service, slot/shape, placement, AI,
and display contracts not established by the fixtures.

Equal means agreement at the exercised scripted boundaries, not
whole-function parity, live play, loader behavior, hardware or exhaustive
coverage. No bench was rerun, production route enabled, checker registered
or credit changed. Follow-ups: [#2518](https://github.com/huntergdavis/poolrad-decomp/issues/2518)
and [#2521](https://github.com/huntergdavis/poolrad-decomp/issues/2521).

## Required census updates

The aperture observability rows add 17 models and qualify inherited name
collisions with Display, Map, and Party. All 158 aperture pairs are
byte-identical. Six new flag groups are author-classified as game-data
false positives: one item-metadata byte in stats, one in targets, and
four terrain-class masks. None writes CPU FLAGS; no instruction agreement
or original-byte branch scan is claimed. Independent exact-head review
is still required.
