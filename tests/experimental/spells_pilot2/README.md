# Step 5 spells pilot 2 (isolated experiment)

The C in `src/experimental/spells_pilot2` is not linked into the game. Its
callbacks express game operations and narrow field transfers, not a DOS CPU.
The test-only bridge translates those operations to the retained ABI. It works
on fresh, separate entry states for typed C, retained C, and original bytes.
Nothing from a retained or original result feeds a typed body or its bridge.

## Contract and provenance

The source-only author pass used the selected retained translation units in
base `de75dbf8669843eb34003b27609958887ebe6007` (tree
`a9948a22bd38bfd1eac95a5e505d9407fb6a35b7`), the unit-specific context cited
below, and the bounded bridge design from the first pilot. C was compiled and
frozen before opening the case inputs. The lock consists of the 30 fixed IDs,
15 each from B1 and frozen B2. The metadata-only `sample_lock.json` pins
all 30 retained sources and fixtures to exact main
`cdcb70caceacf22b46ae6d3ffae19bd659f2ff81` (tree
`bb69f30ecd383dfff89465ab513d2ac2a1a15d17`). B1 retained bytes are
unchanged from authoring. B2 retained token streams match the actual #2479
merge `0fbcccd480210395d04b367f42016efb8538729f` after normalizing only
export names, comments and whitespace; the replay definitions differ only
in source/export bindings. The 30 sources and fixtures match that merge
byte-for-byte on the pinned main. The typed C is unchanged from its initial
freeze.

| Stable rows | Proven local behavior / retained source and context | Still unknown or deliberately narrow |
| --- | --- | --- |
| 0038:19D9, 070F, 1399 | Named B1 retained callbacks, the 0038 effect dispatcher, and the record/second argument roles in `docs/re/EFFECT_LIST_NODE.md` | Selector and payload interpretations are limited to their use here; the second argument is not generally a list node. Two Silence clears can rebind separately. |
| 0038:29B6, 29CB, 29D9, 2A11, 2984, 319B | Named B1 retained pending-damage callbacks and dispatch index context | No broader inference about effect names from keys or flag bits. The no-op has no typed game effect. |
| 0038:2D88, 2BC8 | `docs/re/U38_EFFECT_SCALE_CLEAR_2D88_CPU.md`, `docs/re/U38_LINK_MESSAGE_2BC8.md` and retained callbacks | Target bytes 31h/32h, linked discriminator 2Eh and two caller words retain site-based meaning. |
| 0038:0947, 1671, 16E6, 1AAA | Retained B1 string check, poison/paralysis wrappers and variant walk; `docs/re/U38_STRING_MATCH_CPU.md` and `docs/re/U_MIXED_HELIUM_3_IDENTITIES.md` | Intermediate link roles and variant option meanings are unspecified. The check counter may alias scan progress; both are read live at the specified sites. |
| 001E:0751, 0928, 0249 | Retained temple-treatment wrappers; `docs/re/U1E_CURE_BLINDNESS_0249_CPU.md`, merged identity records | Answer selectors, prices and order are those of these three wrappers only. No validation of the real payment or prompt implementation. |
| 009E:0E52 | `docs/re/EFFECT_LIST_NODE.md` and pinned append routine | The word and byte 3 have no established meaning. Key, next pointer and the byte-4 role are documented; that does not give all second arguments this layout. |
| 0086:302A, 1040, 3058, 2604, 1162, 1ACC | Retained notice callers; pinned 0086 notice context and `overlay_u86_procvars_3413.c` | Individual options have no new names or behavior. Label identifiers stand for service resources, not copied text. The current spell argument is read at entry; it is not forced to the label's conventional ID. |
| 0086:07D6 | Retained conditional value routine and `docs/re/U86_ROLL_VALUE_07D6.md` | Multiplier context is limited to the calls and two descriptor bytes used here. |
| 006A:090A, 025C, 0B5B | Retained spellbook routines, `docs/re/U6A_RECORD_REMAINING_025C.md` and the 7B3/7B5 identity records | Selection exchange values, slot marks and capacity indexing do not establish a general character or inventory schema. |
| 007D:0925 | Retained pending-memorization scan and `docs/re/U_MIXED_HELIUM_4_IDENTITIES.md` | The fallback descriptor byte and result flag are scoped to this scan. |

## Checks and limitations

- A declared `P2Cell` transfers one field by value. The bridge validates the
  row, ownership grant, field direction, index, native payload width, and
  complete destination before committing dirty bytes. It never casts guest
  RAM to a C record. Reads are snapshots, not leases or retained pointers.
  Same-location aliases are observed on the next gather; different fields
  cannot be committed in one lease. The object identity is opaque to the C
  body, including when two identities name the same physical bytes.
- `fields.py` and `services.py` bind scoped fields and service operands.
  Stack mechanics exist exclusively in the test bridge. Global and
  caller-supplied pairs are sampled segment first, with that push committed
  before sampling the offset. An already-resolved pair is different.
  Services with staged operands have explicit carry or notice tickets.
  A conflict outside the declared lifetime/alias contract refuses the case.
- Typed boundaries check order, target and entry/return bindings, pending
  argument words, status and RAM without byte masks. Retained versus original
  checks every captured register and RAM byte at each boundary and outcome.
  Typed comparisons do not claim equivalence of non-semantic registers or CPU
  flags. Instruction coverage is from the original, with returning and stopped
  sets kept separate; it is not a claim of new original control flow.
- The locked harness validates fixtures against original source, overlay and
  call/fixup pins. Service replies and media access are the existing checker
  model, not new implementations of callees or demonstrations of game
  activation. No result supports routing, registration, replacement of
  retained functions, cutover or independent recovery credit.
- `test_contract.py` has synthetic negative controls and can probe a private
  completed matrix. `replay.py` takes exact Git/reference, lock and output
  locations. `gate.py` requires all 30 fresh workers, the challenge and seal,
  case and stop accounting, exact address/target sets, no masks and intact
  memory/run-time guards. The actual media, private receipts, helper executables,
  private attempt directories and result logs are not shipped.
