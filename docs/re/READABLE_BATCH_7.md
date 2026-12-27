# Readable C, batch 7

Adds 11 readable DOS16 implementations of existing credited routines: 2 A, 9 A-LIMITED (1 with exact named unrun starts).
Readable C would move from 741 to 752 of the same 771 counted routines. No strict-credit, identity, denominator, or Step 2 naming change.
Exact base `5063c81717a41346616d07f10df9cae6cb8a6ce9`. The [five-gate matrix](readable_batch_7_gates.csv) covers all 30 remaining machine rows on that base.

## Comparisons

All 23 previously unbound writer rows passed actual native full-state and ordered-access comparison against their pinned converted C on the compared inputs. Capped inputs and unexercised refusal keys are not counted as matches or coverage.
All 377 frozen VP-search inputs passed the stock full guest-state checker and ordered-access audit against the corresponding edited C: 319 returning, 58 stopping, across 26 held and already-readable IDs. These search inputs do not change earlier readable-row registrations or imply their scope is complete.
The selected fixtures have 265 matching in-domain full-state and ordered comparisons: 903/917 returning-path starts, 199/222 distinct directions, 22/22 refusal sites.

## Selected scope

| Row | Scope | Matches | Starts | Directions | Refusals | Accepted reading |
|---|---|---:|---:|---:|---:|---|
| `OVL_005E_1BF8` | A-LIMITED | 21 | 179/193 | 31/36 | 4/4 | read-v2-28 report lines 14,46 |
| `OVL_005E_2574` | A (in-domain only) | 25 | 64/64 | 24/24 | 1/1 | read-v2-28 report lines 5,15,52–54; accepted Batch 6 matrix |
| `OVL_006C_0000` | A | 9 | 73/73 | 6/6 | 4/4 | read-v2-23 report lines 7,28 |
| `OVL_006C_408C` | A-LIMITED | 11 | 176/176 | 23/24 | 1/1 | read-v2-23 report lines 11,32 |
| `OVL_0077_275B` | A-LIMITED | 18 | 45/45 | 9/10 | 2/2 | read-v2-24 report lines 3,29 |
| `OVL_040C_015D` | A-LIMITED | 30 | 127/127 | 29/30 | 8/8 | read-v2-19 report lines 13,55 + accepted Sol 4 supplement report lines 14–19 |
| `RES_00BA_01FB` | A-LIMITED | 37 | 44/44 | 12/14 | 0/0 | read-v2-09 report lines 11 |
| `RES_00BA_03A0` | A-LIMITED | 26 | 52/52 | 13/16 | 1/1 | read-v2-10 report lines 7,22 |
| `RES_00BA_1168` | A-LIMITED | 27 | 54/54 | 22/24 | 0/0 | read-v2-10 report lines 12,44 |
| `RES_00BA_11EA` | A-LIMITED | 40 | 62/62 | 24/30 | 0/0 | read-v2-10 report lines 13,48 |
| `RES_0709_05EB` | A-LIMITED | 21 | 27/27 | 6/8 | 1/1 | read-v2-20 report lines 9 |

| Limited row | Exact open directions | Exact unrun starts |
|---|---|---|
| `OVL_005E_1BF8` | `1CDB:fallthrough 1CE0:fallthrough 1CE0:taken 1D01:fallthrough 1D01:taken` | `1CDD 1CE0 1CE2 1CE5 1CE8 1CEC 1CEE 1CF0 1CF2 1CF5 1CF8 1CFD 1CFF 1D01` |
| `OVL_006C_408C` | `4196:taken` | `none` |
| `OVL_0077_275B` | `27C6:taken` | `none` |
| `OVL_040C_015D` | `01BE:taken` | `none` |
| `RES_00BA_01FB` | `021E:taken 0239:taken` | `none` |
| `RES_00BA_03A0` | `03D7:taken 03EE:taken 03FE:taken` | `none` |
| `RES_00BA_1168` | `117D:taken 118B:taken` | `none` |
| `RES_00BA_11EA` | `11F9:taken 1222:taken 1230:taken 123E:taken 124C:taken 1264:taken` | `none` |
| `RES_0709_05EB` | `05F2:taken 05FE:taken` | `none` |

Open directions are not execution claims. Each is mapped to both outcomes in the accepted listing and C reading; named instruction starts remain unrun and are checked as such by the existing coverage mechanism. No new unreachable ruling was made.

The exact `015D` supplemental reading binds both outcomes of `01BE`; `01BE:taken` stays open and unexecuted. The older raw model’s separate `FRAME` refusal contract was not matched or claimed.

## `OVL_005E_2574`: exact in-domain scope only

Original fixture ordinal 13 and its prior search ordinal 8 duplicate are the same synthetic exhausted-stack input, outside the approved comparison domain under [#2431 comment 8112101786](https://github.com/huntergdavis/poolrad-decomp/pull/2431#issuecomment-8112101786). It remains archived unchanged; it was not replayed, repaired, adopted, or counted. The fixture in this package covers the 25 distinct in-domain inputs only. On those inputs `25D1:fallthrough` was observed and the separately required remaining coverage was complete.

## Holds and limits

The matrix keeps missing terminal inputs, missing refusal sites, original-oracle errors, missing readings, and unavailable native hand pairs separate. No observed edited-versus-original mismatch was recorded; the eight indeterminate stored originals and the loader-rejected `RES_0899_0104` case are not parity or coverage evidence.

Fixtures are synthetic. Outside calls and device events are modeled stubs. No live gameplay, real EGA aperture/bus/latch behavior, or global boundary behavior was verified. The existing divide-error and segment-boundary limits still apply. No changes were made to stock checker behavior. Two independent package reviews are pending.
