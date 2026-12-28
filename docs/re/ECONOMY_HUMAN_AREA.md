# Inactive human-readable Economy area

This stages five translation units and their private interfaces without replacing
legacy consumers or enabling a runtime route. The approved file plan is unchanged.
The table records exact source groups and previously exercised cases, not new
checker registrations, credit, or an integrated parity verdict.

| File | Original row IDs | Matched cases per build mode |
| --- | --- | ---: |
| `money.c` | `OVL_0025_1CC3`, `OVL_006C_42ED`, `OVL_0077_28BE`, `OVL_007F_00A8`, `OVL_007F_0130`, `OVL_007F_0185` | 636 |
| `pool.c` | `OVL_0077_2156`, `OVL_0077_24A7`, `OVL_007F_0203`, `OVL_007F_044C`, `OVL_007F_0A01`, `OVL_007F_0A88`, `OVL_007F_0B93`, `OVL_007F_0CEB` | 333 |
| `shop.c` | `OVL_0023_0030`, `OVL_0023_0361`, `OVL_0023_053E`, `OVL_0077_1734`, `OVL_0077_1CEE` | 60 |
| `temple.c` | `OVL_001E_0013`, `OVL_001E_00BF`, `OVL_001E_0401`, `OVL_001E_0510`, `OVL_001E_09D7`, `OVL_001E_0D09`, `OVL_001E_0249`, `OVL_001E_02ED`, `OVL_001E_0751`, `OVL_001E_083A`, `OVL_001E_0928` | 148 |
| `treasure.c` | `OVL_0020_0000`, `OVL_0020_0D38`, `OVL_0020_0ECD`, `OVL_0020_1527`, `OVL_007F_0FD2`, `OVL_007F_19B2` | 141 |

The six unchanged Money IDs match receipt `5629449b`. The 30 other IDs match
packet `economy-read-ae8b11ca` on the staged C bytes (682 cases per mode); Money
was linked unchanged there and its IDs were not rerun. Both records compare
scripted calls and state in O0 and O2. They do not establish live UI behavior or
cover all branches. Examples of observed paths include shop purchase and its
insufficient-funds and rejection cases, a cancelled coin transfer sequence, the
sale proceeds helper, and treasure's initial redraw and presence checks. The
coin sequence did not complete an interactive transfer. The staging checks were
source and dependency comparisons, syntax checks, and census regeneration; the
combined staged program was not linked, activated, or rerun.

The shared enum retains all 710 public role ordinals and the 86 Economy role
numbers used by the recorded runs, including `TEXT_TEMPLE_SERVICE_EXIT` at 713.
It contains all 738 names in the newer private catalog plus five retained public
roles that catalog does not bind. Nine common names have different ordinals
from that catalog because the public slots take precedence. The newer catalog
has 17 more bindings than the 721-role bench catalog and changes four existing
Display bindings; none of those changes affects a role used by Economy or Map.
These are metadata comparisons by name, not loader equivalence or a new bench
verdict. A combined loader must compile or resolve the named bindings against
the reconciled enum, reject unbound roles, and be validated before activation.
Loader data is not part of this staging.

The frozen Economy offset mutant was detected in both build modes; frozen
missing- and wrong-binding controls come from Platform, not the Economy run.
Neither those controls nor the Economy differential were rerun on this tree.

## Activation limits

- **Money:** confirm the range and failure contract for DOS real-to-integer
  scaling, the denomination-loop bounds, and nonzero coin weights.
- **Pool:** validate the denomination before indexing the pool, reconcile
  picker return/cancellation and active-character identity, and bind prompts.
- **Shop:** reconcile per-entry eligibility, shared pool/item ownership, and
  the display and purchase contracts beyond the scripted cases.
- **Temple:** reconcile picker prompts, live character and pool state, and the
  treatment and effect-table bindings.
- **Treasure:** establish divisor and appraisal buffer bounds, confirm
  post-combat field meanings, and reconcile live loot/pool ownership.

The staged interfaces still need adapters for the Shared dice call and Party
services before they can be wired together. The existing address-derived helper
names remain a style gap. Missing branch coverage is a follow-up, not a claim of
full coverage or a hold on inactive staging.
