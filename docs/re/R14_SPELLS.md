# Frozen r14 KEEP Spells source import (#30)

This import starts directly from main `8b7cb90fa18d46f2df75353787a53ab355868c08`,
after the runtime headers, PARTY/Encounters, and Combat landed. It preserves
30 existing r14 Spells C translation units byte for byte. It adds no headers,
runtime routes, build registration, checker registrations, or credit. This is
an import of the existing integration, not new implementation credit.

## Source and retained link evidence

The integration inputs were verified against the freeze manifest (SHA-256
`732400f5a6fb424974a5e7bdb78a800801aab703984a958e4f00ae2dc05d3d31`).
The KEEP inventory (`1c537911c0226e008dfcb19bc7c3026dcc6c107cd811fb73fd8336bbb4a53ac7`)
maps 229 IDs to 193 distinct functions in 27 planned Spells files.
`handlers.c`, `state.c`, and `target_picker.c` are support units, not
additional inventory IDs. The archived membership record matches the frozen
sources and member hashes and places the mapped function symbols in both
pinned executables. It is not, on its own, an SDL2 link-selection proof.

| Frozen artifact | SHA-256 |
| --- | --- |
| Integration archive | `a55a63bebc5c6e37aa5250dd47edf8b07442db08aa002868a866c792f33f9af7` |
| SDL2 executable | `3b710df28814a1c72a9a9d25f207d66c7f614c593a88daa5851055875d7f088b` |
| Headless executable | `5d2090f5ac7d1d0eef4f2de846e4827283100dadfb53c21122a0d5ebdfa3e982` |

The retained headless proof described in [the Combat note](R14_COMBAT.md)
uses the frozen integration export, its `OPT=0` archive and the CMake
`poolrad_r1` target. The retained archive and executable match the frozen
hashes above. Its link map selects 121 of the archive's 122 members,
including all 30 Spells objects exactly once in the archive, byte-matched
to the frozen objects. Each of the 12 directly linked objects has its own
compiler depfile; the separate `link.d` is linker metadata, not a thirteenth
object. The selected archive members and direct objects account for 160
sealed project inputs, including 26 headers. All 144 integration inputs
mapped to this staged tree match byte for byte; 16 outer runtime inputs
remain outside that mapping. This reuses the frozen-overlay link proof,
not a new standalone main-tree link or execution. It does not establish
a complete `-O2` build: the retained whole-archive attempt hit the Save
path-truncation diagnostics ([#2522](https://github.com/huntergdavis/poolrad-decomp/issues/2522)).

## Exact-source comparisons and limits

The earlier area receipts do not establish equality for these frozen
hashes. The two sealed KEEP passes compared the staged source hashes
with the readable C reference at `dab5bba905ccd3109101f89109940c80b8040d99`
using the same 151-file frozen compile closure. The retained per-ID
receipts and raw returning observations were checked at `-O0` and `-O2`.

| Sealed pass | Distinct matched IDs | Equal observations per mode |
| --- | ---: | ---: |
| KEEP29 (`957bb319`): Notices 15, Resistance 7 | 22 | 2,112 |
| KEEP29b (`2f690b6e`): Attributes 3, Casting 1, Healing 1, Spellbook 5, Strength 3, Study 1, Wards 1 | 15 | 1,440 |
| Non-overlapping total | 37 | 3,552 |

KEEP29b excluded the 22 earlier matches rather than counting them again.
Of the 192 IDs outside these matches, 180 were not run and 12 were scoped
exclusions: 11 prior headless callbacks with a changed runtime header,
plus `OVL_0077_1A8A`. For that Items row the freeze retains
`active_in_combat`; this import does not take the separate proposal or
claim guard credit ([#2520](https://github.com/huntergdavis/poolrad-decomp/issues/2520)).
The omitted paths include changed target, save, effect, equipment, spell
row and menu contracts, callback tables, and unsafe drain/restoration probes.

The scoped whole-file read of Notices checked 15 distinct bindings to one
C function. Its fixtures call the wrapper directly and compare ordered
calls to an intercepted worker, resolved text and selected state. They do
not exercise actual dispatch, target iteration, effects, or rendering.
This source read is not approval of the import. The fixture declaration
and worker signature agree on that path; differing spell row/candidate
records were not used by the Notices or selected Resistance cases. This
is not general ABI parity ([#2521](https://github.com/huntergdavis/poolrad-decomp/issues/2521)).
Equal means agreement at the exercised scripted boundary, not full DOS
or gameplay parity. No benchmark or build was rerun. The unlock is
staging the named frozen sources for review. New checker credit: **0**.

## Required census updates

The aperture observability report adds 30 models and qualifies three
inherited colliding paths (`checks.c`, `damage.c`, `effects.c`). All 158
aperture pairs are unchanged. The four new flag groups are author-classified
as game-data false positives: `avoidance.c:87` reads an item metadata byte;
`choices.c:94` initializes a menu-node byte and `choices.c:143,166`
mark headings versus entries; `damage.c:52–58` chooses and stores a
damage-type mask. None writes modeled x86 FLAGS. No original-byte branch
scan or instruction agreement is claimed; independent review is pending.

## Targeted `items.c` and `control.c` scripted repairs

Two minimal repairs were applied directly on `6db1d65bcf55f7f977cce672a143e8e770bbf01b`
(3 changed source lines total; both files' sources were unchanged from
`39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad`, and no other functions were edited):

- `src/game/spells/items.c` (`OVL_0077_1A8A`, lines 185 and 192;
  [#2520](https://github.com/huntergdavis/poolrad-decomp/issues/2520)):
  reads `automatic_turn` (offset `271`, `0x010F`) instead of
  `active_in_combat` (offset `269`, `0x010D`), matching
  `dab5bba905ccd3109101f89109940c80b8040d99:src/game/spells/dispatch_item_spell_and_conditionally_consume.c:194,212`.
  Comparisons (`== 0` and `!= 0`), bool conversion, item handling, and turn-end
  semantics are unchanged.
- `src/game/spells/control.c` (`OVL_0086_11DD`, line 157):
  passes `TEXT_CHARM_PERSON_UNAFFECTED` (`0x281DC`, unit `0x86` base `0x27018` + `CS:0x11C4`)
  instead of generic `TEXT_IS_UNAFFECTED` (`0x2C532`), matching
  `dab5bba905ccd3109101f89109940c80b8040d99:src/game/spells/gate_charm_dispatch_and_check_effect_0bh.c:22-47`.
  Both referenced strings are 13 bytes, byte-distinct, and differ only in ASCII case;
  no game text is copied here.

### Scripted comparison results (`-O0` and `-O2`)

Each file was checked separately against the readable C reference at
`dab5bba905ccd3109101f89109940c80b8040d99` using the existing sealed fixtures
and comparators with no added exceptions. No standalone build, test, or rerun
was executed for this commit.

| File / repair SHA-256 | Repaired ID (before -> after) | Unaffected IDs | Whole-file total per mode | Seal prefix |
| --- | --- | ---: | ---: | --- |
| `src/game/spells/items.c` (`69d84e505efe74cd25c17faebb871208ddbbe0b1f247df977be755dfde0cd2a1`) | `OVL_0077_1A8A`: `144/160` -> `160/160` | 6 IDs: `576/576` | 7 IDs: `736/736` | `9e45b141` |
| `src/game/spells/control.c` (`ebfa498d6a1f38d5343099dd6ad929cfac7f242338f7809bcea96964ce7d97fe`) | `OVL_0086_11DD`: `19/96` -> `96/96` | 8 IDs: `768/768` | 9 IDs: `864/864` | `5f280add` |

Original baseline failures were `OVL_0077_1A8A` at seed `98` (mode `4`,
participation `1`, automatic `0`; call trace offset `128`, `152/152` bytes) and
`OVL_0086_11DD` at seed `0` (call trace offset `17`, `58/58` bytes; `77` seeds
with creature type `> 1` took the unaffected-message branch). Paired outcome
digests for the 6 unaffected `items.c` IDs (`576/576`) and 8 unaffected
`control.c` IDs (`768/768`) matched their prior baselines in both `-O0` and `-O2`.
Each job compiled only its own changed C file, not the other. Both modes shared
13 byte-identical headers under normalized `exact/` paths, matching main at `6db1d65b`.
No `drain.c` or other spell repairs are included.

### Retained holds and limits

These comparisons establish scripted boundary agreement only — not gameplay,
rendering, full-inventory, or blanket parity. No checker credit or live DOS
gameplay claim is added. All `4 + 6` whole-ID holds remain open:

- **`items.c` (4 holds; 3 supported: `OVL_0038_3134`, `OVL_0038_317A`, `OVL_0086_19C3`)**:
  - `OVL_0038_07E0`: no existing match, unlink branch, duplicate suppression, or full inventory.
  - `OVL_0038_2EDA`: effect byte `+3D` forced to `0`; no valid nonzero key.
  - `OVL_0038_30A5`: effect byte `+3D` forced to `0`; no nonzero high nibble or damage payload.
  - `OVL_0077_1A8A`: both `#2520` `automatic_turn` edits are supported in the fixture,
    but positive picker/slot-clear and combat usable/reset output overrides are untested,
    and unlink is a scripted request only (no real list mutation or freeing).
- **`control.c` (6 holds; 3 supported follow-ups: `OVL_0038_070F`, `OVL_0038_0B1B`, `OVL_0086_11DD`)**:
  - `OVL_0038_0400`: signed left shift of negative `combat_side` differs from DOS byte
    arithmetic; no proven nonnegative caller domain; stored-bit, remove-B3, and
    morale-preserve cases absent.
  - `OVL_0038_1E77`: line success forced `false`; flight/attach/find/dispatch unbound or
    unexecuted; successful coordinate order and live target reloads differ in source.
  - `OVL_0086_151B`: zero target count throughout; cost, lookup, slot drop, and debit absent.
  - `OVL_0086_1658`: zero targets and zero nonempty call rows; saves, effect apply,
    projectiles, and coordinate order untested.
  - `OVL_0086_190F`: no type-`0E` candidate; debit, count increment, and append untested.
  - `OVL_0086_206F`: no eligible corpse; conversion, attachment, and coordinate order untested.
  - Additionally for supported `OVL_0086_11DD`: the fixture checks a stable target slot
    only; the original reloads the live slot before dispatch, which is not modeled if rewritten.

## Targeted `drain.c` defined-case repairs

Two minimal repairs were applied to `src/game/spells/drain.c` on
`c81d4efe994d24c70350d391f82e73c92af5437c` (5 changed lines total;
`drain.c` was unchanged from `39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad`,
tested SHA-256 `60b8837d659b3cdf8784f50837c16b3b5f5c0fe2ad7ffdba05857f8310d7eeb9`):

- `show_level_drain_message` (lines 76–77): format `"%s%s"` with
  `game_text(TEXT_DRAIN_PREFIX)` and `suffix` instead of
  `count_text`, `TEXT_DRAIN_PREFIX`, `suffix`, eliminating the uninitialized
  `count_text` read when `levels <= 1` and duplicate count/suffix when
  `levels > 1`.
- `find_restorable_class_slot` (lines 158–159, 183): initialize
  `best_level = 13` (`0x0D`, keeping `level + 1` in bounds for
  `class_level_xp_table[8][15]`) and `best_xp = 10000000` (`0x00989680`,
  replacing `UINT32_MAX`, which compared as signed `-1` and discarded all
  positive XP candidates), while preserving `*xp_out = found ? best_xp : UINT32_MAX`
  so the caller's no-selection fallback does not export `10000000` XP.

### Scripted defined-case results (`-O0` and `-O2`)

The tested run replaced only `src/game/spells/drain.c` on
`39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad` against the readable C reference at
`dab5bba905ccd3109101f89109940c80b8040d99` (seal prefix `4db678e9`). All five
paired-output digests matched across `-O0` and `-O2` (coverage: `-O0` `130/136`
lines, `52/64` edges; `-O2` `137/143` lines, `57/72` edges):

| ID | Function | Defined cases per mode (`-O0` / `-O2`) | Prior historical hold status |
| --- | --- | ---: | --- |
| `OVL_0038_2002` | `select_drain_class_slot` | `96/96` | Unchanged; eligible in-range/disjoint only |
| `OVL_0038_2122` | `apply_level_drain` (`arg=0/1/2`) | `99/99` (`3` zero, `48` one, `48` two) | Formatter HOLD cleared for defined cases |
| `OVL_0038_23A4` | `apply_linked_level_drain` (`passes=1`) | `96/96` | Inherited formatter HOLD cleared for valid linked target |
| `OVL_0038_23C2` | `apply_linked_level_drain` (`passes=2`) | `96/96` | Inherited formatter HOLD cleared for valid linked target |
| `OVL_0086_2C43` | `restore_drained_level` | `113/113` (`0..104`, `106..113`; `32` zero-drain, `81` active restores, `89` rule calls) | Eligible defined cases supported; `#2520` HOLD retained below |
| **Total** | **5 IDs / 4 functions** | **`500/500`** | **Defined returning cases only** |

Note that `c81d4efe994d24c70350d391f82e73c92af5437c` changed unrelated game
paths; this evidence is from the pinned `39d9f5f2` replacement run, and no
standalone build, test, bench, or replay was executed for this commit.

### Retained holds and limits

- **`#2520` HOLD retained for `OVL_0086_2C43` seeds `105`, `114`, and `115`**:
  seed `105` (level `14`) and retained-index / no-slot probes `114` and `115`
  were deliberately excluded. The reference updates its selected index only on
  acceptance and later reads that frame byte; `restore_drained_level` ignores
  `false` and uses slot `0` / `UINT32_MAX`. No no-slot or retained-index
  outcome is tested, claimed, or inferred.
- **Scripted boundary only**: returning seeded service stubs are compared; this
  does not establish live update, rebuild, status, spell-rule, or text-provider
  behavior, `2002` sentinel/no-selection/frame-residue handling, `2122` zero
  divisor or arbitrary drain counts, `23A4`/`23C2` DOS stack cleanup or invalid
  pointers, nonreturning callbacks, aliasing, DOS residue, gameplay,
  real-provider, device, or full parity. All prior `items.c` and `control.c`
  holds above remain unchanged. No checker credit is added.
