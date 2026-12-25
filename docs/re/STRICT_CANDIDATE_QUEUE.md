# Strict full-C candidate queue

## Ready helpers: t81, measured on `6d369fe3`

(Added 2026-12-25: the candidate `RES_03F1_0000` has had strict credit by name since #2386, without a
game identity. So it can no longer become a member. The text below is kept as measured.)

PM decision i23493(2)/(A), clarified in i23747 and VP i23751: a fully
modelled helper may compose without credit only when **all** of these hold:

1. Its own full evidence document exists and its audit runs from the original bytes.
2. It is refused on **factor 2 alone**. Missing evidence or identity is unfinished work.
3. **Every caller** is `game_evidenced` or stronger, including resident far and
   near callers. A resident caller may qualify by strict credit or a reviewed
   two-factor identity on main. Another ready helper does not qualify as a caller.

`READY_HELPER_CANDIDATES` pins the evidence and complete direct-caller census;
`READY_HELPER_MEMBERS` is the separate reviewed membership set. Eligibility does
not automatically grant membership. `load_ready_helpers` refuses an ineligible
member, and `load_queue` refuses member rows in the strict, identity and partial
model tables. Accepted members use `readiness=ready_helper` in both the direct
and transitive passes, **never credit**. Existing terminal declarations still apply.
Resident caller identity declarations have their own provenance-checked list,
`READY_HELPER_RESIDENT_IDENTITIES`, because the reviewed-identity CSV is overlay-only.
Declarations require the reviewed commit/PR, body hash/size and an evidence document
on main; an unmerged PR is not a declaration. That list is currently empty.

The original-byte caller check rederives overlay relocation-backed calls,
resident loader-relocated far calls and decoded resident near calls; an omitted,
additional or unknown-owner site refuses the export. The near-call census uses
the existing resident candidate-seeded path walk, with its documented seed
assumption. It is static caller evidence, not runtime observation. Exports pin
the rule source, resident ledger, helper evidence document and registered audit,
as well as the existing inputs; old exports must be regenerated.

**Exact membership on this base: empty.** `RES_03F1_0000` is the one deferred
candidate. Its own [full evidence](RES_03F1_BOX_0000_CPU.md) is present and its
original-byte audit reproduced. Its factor-2-only refusal follows the PM handoff
and #1551's reviewed argument; #1551 is still unmerged on this base. Two resident
callers fail the all-callers condition:

| Caller | Call site | Evidence kind | Class on `6d369fe3` |
| --- | --- | --- | --- |
| `OVL_006A_04A1` | `006A:+04F7` | overlay far, segment fixup | `game_evidenced` |
| `OVL_0077_004A` | `0077:+0073` | overlay far, segment fixup | `game_evidenced` |
| `OVL_0077_0EF8` | `0077:+11B8` | overlay far, segment fixup | `game_evidenced` |
| `RES_00BA_16EC` | `00BA:+177B` | resident far, loader fixup | `unresolved` |
| `RES_03F1_02E8` | `03F1:+032A` | resident near, preceding PUSH CS | `unresolved` |

The last caller is **02E8**, whose body is `[02E8,0367)`, ending with `RETF 10h`
at `0364`. `0329` is PUSH CS; `032A` is CALL 0000. It is not inside strict
`03F1:0137`. #1551's proposed 16EC identity cannot be counted as landed and would
not resolve 02E8. The exact empty set and both refusal reasons are pinned in tests.

### Paired measurement

Base and fetched main: `6d369fe3b7242dc00f84f32e0d761b51c8d519fd`.
Both full exports use the same tree, `--no-git`, inventory/callgraph/near-call
products and hash-checked START.EXE/GAME.OVR. Disabling the rule changes only
membership, keeping the caller/evidence checks. No credit table is changed.

| Measure | WITHOUT | WITH |
| --- | ---: | ---: |
| ready-helper members | 0 | 0 |
| strict candidate rows | 432 | 432 |
| composable bodies | 50 | 50 |
| CREDITED | 288 | 288 |
| REPLACED | 112 | 112 |
| candidate readiness rows changed | — | 0 |

**NO EFFECT: WITH and WITHOUT totals are identical, and no candidate readiness
row changes.** There are no admitted members to ablate individually. The deferred
03F1 candidate is assessed explicitly above; it must not be reported as a member
with a successful unlock. The existing nine driver-internal members are unchanged.

The original-byte audit reproduced 311 bytes / 145 instructions, body SHA-256
`fae6cb41423bcd48237e75a08f5eda70642254eac8449373291d57f34120a8a4`:
56 Unicorn cases, CPU14 + 1 MiB, zero flag masks, 145/145 starts, 8/8 outcomes,
1,124 composed tile calls. Stops: 48 RETURN, 6 EXIT, 1 BREAK, 1 OVERLAY.
Native: 16 RETURN cases, CPU14 and the documented selected memory regions,
zero flag masks; result SHA-256
`0b57f9c894a636c9816395c41a1386ca2e34c51ab7cfbddbdbdc5745f8f8b2aa`.
Native does not compare the whole 1 MiB; see the original evidence for excluded cases.

### 16EC consequence, separate from admission

A diagnostic export **assuming the entire RES_00BA_16EC closure is ready** changes
50 to 64 composable bodies: 14 rows, of which these seven are dispatch handlers:
`OVL_0038_017F`, `OVL_0038_0233`, `OVL_0038_070F`, `OVL_0038_0C4B`,
`OVL_0038_10DE`, `OVL_0038_23EC`, `OVL_0038_2556`.
The other seven are `OVL_002F_0FFF`, `OVL_006A_036C`, `OVL_006A_05A4`,
`OVL_0086_12A5`, `OVL_0086_1F41`, `OVL_0086_2EE5`, `OVL_0086_331A`.
These are measured consequences of the stated counterfactual, **not a promise or
an unlock achieved by t81**. CREDITED/REPLACED remain 288/112 even in that diagnostic.

Reproduce through the shared heavy-job wrapper (private outputs stay in ignored
`resources/`; the resources symlink is never committed):

A clean checkout needs the owner's hash-pinned media at the paths below and
Capstone **5.0.7**. Generate the inventory, callgraph and near-call audit first;
they are not committed files. This sequence was rerun on code head
`bf2ff1f56a32e816b4649ab3a7dd7ed70a70e95b`, based on `6d369fe3`, into a previously
absent input directory. The generator code is unchanged from that base.
`function_queue_audit.py` also checks the generated ledgers and canonical
accounting checkpoint pin. **`--inputs` takes the directory, not inventory.json.**

```sh
PYTHONPATH=/tmp/poolrad-capstone:/tmp/poolrad-unicorn:tools/overlay PYTHONDONTWRITEBYTECODE=1 \
  /home/hunter/workspace/poolrad-heavy.sh python3 tools/overlay/function_queue_audit.py \
  --exe resources/DOS/POOLRAD/START.EXE \
  --ovr resources/DOS/POOLRAD/GAME.OVR \
  --out-dir resources/t81-ready-helper/repro-inputs-bf2ff1f5
PYTHONPATH=/tmp/poolrad-capstone:/tmp/poolrad-unicorn:tools/overlay PYTHONDONTWRITEBYTECODE=1 \
  /home/hunter/workspace/poolrad-heavy.sh python3 tools/overlay/measure_ready_helpers.py \
  --expected-base 6d369fe3 \
  --inputs resources/t81-ready-helper/repro-inputs-bf2ff1f5 \
  --output-dir resources/t81-ready-helper/repro-measurement-bf2ff1f5
PYTHONPATH=/tmp/poolrad-capstone:/tmp/poolrad-unicorn:tools/overlay PYTHONDONTWRITEBYTECODE=1 \
  /home/hunter/workspace/poolrad-heavy.sh python3 tools/overlay/res03f1_box_0000_cpu_audit.py \
  --unicorn --native --output resources/t81-ready-helper/03f1-audit.json
```

The regenerated inputs exactly match the original receipt's SHA-256 values:

| Generated file | SHA-256 |
| --- | --- |
| `inventory.json` | `6de7664f10eb51dd33b98b5b7e27cde76a3fa3a5f52546b3c09bdcde69eca7f8` |
| `callgraph.json` | `c180ff957a769ad56f1afdfcdb25900ebb915a7a6098db9c726a89b2793f4dc3` |
| `near.json` | `a40ba4f2b8115f66e5fcb4e66aaca70e18bd17593d450ef010e1198e720cbd2c` |

The fresh-input paired run reproduced 432/50/288/112 on both sides, the empty
member set, both caller refusals, zero changed rows and the same 16EC diagnostic.

`measurement.json` records all input hashes, both totals, every caller's class,
per-member ablations when members exist, changed readiness rows and the separately
labelled 16EC diagnostic. The tool refuses accounting inputs differing from the
stated base. `--without-ready-helpers` is also available on the queue CLI itself.


`tools/overlay/strict_candidate_queue.py` ranks the **non-strict overlay
originals** as strict full-C work candidates and records, for each one, any
prior translation found in the main tree, inlined bodies, unmerged branches or
commit messages. It answers "what should the next strict translation be, and
what has already been attempted?" — not "how complete is the game?". The
whole-game denominator stays open and no completion percentage is calculated.

## RES_00BA_16EC dependency band: closed by policy

The three-hop floor remains **1,932 B**; the [permanent policy receipt](RES_08AE_IDENTITY_POLICY.md)
records why the audio-driver/service internals do not provide a game-credit
route under the current policy, despite documented gameplay use.
Driver role is established; authorship remains unresolved, and reopening
requires an owner-level policy decision rather than more capture.
[181A remains translated and uncredited](RES_08AE_BYTE_181A_CPU.md);
137C/13B1 remain environment-endpoint candidates requiring explicit contracts.
Four ordinary helpers cannot be laundered through declared_boundary.

## Schema 9 metadata repair

[QUEUE_METADATA_REPAIR.md](QUEUE_METADATA_REPAIR.md) records the original-byte
proof and regenerated rows. U86 +3092 is 5 bytes / 4 instructions, and U6A
+0824 is 155 bytes / 57 instructions; hash-checked corrections apply at ledger
generation. U9E +0000 now reports an explicit `indirect_unresolved` target
at +001E and is not composable. The blocker propagates to modeled callers.
SYSTEM +0C10 is covered by `pr_system_strcmp_0c10`; U25 +1815 still has a
semantic-only API and remains interface-caveated.

On the unchanged input identities, the schema-9 export (re-derived on the
244/290 main after #1162, queue SHA-256
`9b04734f31cf8aa367769fa5245e8c8fffffad66a3194c1a20a8127b01f169eb`) has 455
candidates, 63 composable rows (72 without the caveats), nine interface-caveat
rows, and 14 rows that explicitly name an unresolved indirect target (the
dispatcher and 13 direct callers).
These are queue metadata, not credit or completion counts. The schema-8
ranked tables, hashes and historical traps below remain dated snapshots;
they are not a fresh authoring backlog.

**"63 composable" is not a pool of bodies.** Readiness is necessary and not
sufficient: a row also needs an owner, and most of the cheap ones have none.
The breakdown, measured twice from different directions:

- From the queue: **63** rows have every callee ready; **7** are already
  credited; of the remaining **56**, **40 are five-byte callerless tails**
  (`callers.points = 0`, no fixup caller, `helper_candidate`, prior status
  `source_mention` or an inline mention) — fragments reached by nothing, which
  crediting would make an address rather than a body. Requiring ownership
  leaves **21**.
- From par-a's measured export: **58** zero-unready (the export already
  excludes strict rows, hence 58 rather than 63), **34** five-byte tails,
  leaving **24** — **13 owned**, 4 with unresolved library ownership, 7
  `helper_candidate`.

The two agree on the only thing that matters: **about 13 owned rows, cheapest
146 B**, not 58 bodies. Unready-byte cost is the wrong filter for pool size;
ownership is the binding one.

## Method

Inputs are the regenerated hash-pinned products (`inventory.json`,
`callgraph.json`, the decoded near-call audit `near.json`) plus the checked-in
[function ledger](overlay_function_ledger.csv),
[classification](overlay_classification.csv),
[strict full-C manifest](strict_full_c_addresses.csv) and a read-only view of
git history. The join reuses `function_queue.overlay_rows` and refuses
inconsistent inputs. `START.EXE`/`GAME.OVR` hashes are checked before use and
the near-call audit is only accepted when its failure counts are zero and its
site totals match the ledger.

**Candidate set.** Every overlay original in the inventory join (673) minus
the 148 overlay addresses credited in the strict manifest; the ten resident
credits are counted and ignored (this tool is overlay-only).

**Callee readiness.** From callgraph edges whose `src_func` is the candidate:
decoded-validated near calls with exact prologue targets and fixup-confirmed
far calls. The callgraph's near scan is a raw byte scan, so phantom `E8`
candidates inside instruction bytes (for example the byte inside a `SHR AL,1`
encoding) are filtered by requiring the exact-prologue flag. Each overlay
target is `strict` (strict manifest), `partial` (manifest `partial`: bounded
or provisional, and it takes precedence over a mapped file), `modeled` (a
merged per-routine file in `src/recovered`, `include/poolrad/recovered` or
`tests/recovered`, or a manifest `full` entry), `modeled_blocked` (a merged
model whose transitive closure still contains an unready callee), `verified`
(classification `game_verified` with no model) or `untranslated`. A strict
overlay credit is `interface_caveat` instead of `strict` when its published
C endpoint is not a raw-CPU callee (for example
`OVL_0025_1815`/`+18EB` expose `ecl_helpers.h` semantic compare APIs).
The string comparator's runtime dependency `0AF8:0C10` already has the
merged `pr_system_strcmp_0c10` raw model, but the overlay API still needs
CPU/stack effects before a caller can pass it a live CPU and RAM
image. Resident
targets are `resident_covered` only when their `RES_<seg>_<off>` id is both
strict-credited and listed `full` in the callee-model manifest (the
callbacks only read and write the same RAM, as with `RES_00BA_2E8B`
composed through `+101D`'s RAM-backed IO adapter), `resident_callback` when
the manifest lists the credit as `callback` (true external effects such as
release or presentation are left to a host callback),
`resident_interface_caveat` when a `full` credit's published endpoint exposes
callback memory I/O rather than a CPU-state callee (`RES_00BA_23DB` through
`resident_party_count.h`; `RES_00BA_2199` gained the raw-CPU
`pr_res_00ba_2199_cpu` model in PR #902 and is no longer caveated), else
`resident_unmapped` — an unlisted strict credit counts as unready so a
future credit cannot slip through. Runtime targets are `runtime_covered`
only for a target in the checked-in `RUNTIME_COVERED_ENDPOINTS` set, which
lists the SYSTEM/runtime leaves with merged raw-CPU full-state models
(`0AF8:0A3F` Move, `0AF8:0B25` StrStore, `0AF8:0DC0` set IN, `0AF8:11C0`
RANDOM, `0AF8:11D6` random bit, `0AF8:120F` seed step, `0AF8:16A8`
FillChar, `0AF8:182A` UpCase), else `runtime_unmapped`.
**Only strict, closure-ready modeled, resident_covered and runtime_covered
count as ready; `indirect_unresolved`, `interface_caveat`, `resident_interface_caveat`, `partial`,
`modeled_blocked`, `verified`, `resident_callback`, `resident_unmapped` and
`runtime_unmapped` do not**: readiness reports `ready`, `unready` and
`total`, and a body is `composable` only when every target is ready. Readiness is the
transitive closure over overlay, resident and runtime edges: strict bodies
and manifest-`full` models are reviewed endpoints that handle their own
environment calls; every other modeled body is ready only when each overlay
callee in its closure is ready, each resident target is strict-credited and
no runtime call is uncovered. The schema-2–5 corrections (2026-10-17, after
Claude's, Astra's, Codex's and the #848 review) stop the queue proposing
bodies whose callees are not yet full-state composable.

**Unresolved indirect dispatch.** Direct-call graphs omit dynamic targets.
The evidence-backed `UNRESOLVED_INDIRECT_DISPATCH` map records known open
boundaries. A dispatcher receives a target with `kind="indirect"`,
`readiness="indirect_unresolved"`, a known instruction `site`, and null
target `seg`/`offset` because the live handler address is unresolved.
An overlay edge to that dispatcher also carries the reason and evidence
document. Explicit dispatch blockers override a stale strict/full label,
and propagate through modeled callers. This is not an exhaustive audit
of every indirect call in the corpus.

**Caller evidence.** Fixup-confirmed far callers resolving to the candidate's
exact start, and decoded near callers with an exact prologue target. An
`aligned PUSH CS` caller is one whose call-site opcode is immediately preceded
by `PUSH CS` (`0x0E`) in the hash-pinned `GAME.OVR` — the Turbo Pascal overlay
call convention documented at sites such as `push cs; call +0x07BC`.

**Prior-translation detection.**

* Main tree: a candidate with its own per-routine file is `main_model`. A
  mention in a source file whose routine is strict-credited is
  `inline_in_strict` (the +07BC-in-+0E0C case); in a merged model,
  `inline_in_model`; anywhere else in source, tools or docs, `source_mention`.
* Address tokens: explicit `OVL_XX_YYYY`, `0xXX:0xYYYY` and `uXX_YYYY` forms
  count anywhere; bare `+0xYYYY` / `+YYYY` / `0xYYYY` forms require unit
  context on the same line or in the file name, so offsets inside unrelated
  hex strings do not match. File names accept both repository conventions
  (`uXX_YYYY_words` and `uXX_words_YYYY`).
* Branches: file names under the five evidence directories on every
  **unmerged** tip (a tip whose commit is not an ancestor of `origin/main`).
  Merged tips are main-tree state and are skipped.
* Commits: all-reachable subjects and bodies, same token rules.

**Scoring.** `score = ownership + grade + callee + callers + size + composable
- penalty`: ownership 40/25/5/0 for game_verified/game_evidenced/
helper_candidate/unresolved; grade 20/10/5/0 for A/B/C/D; callee
`round(min(30, 6·strict + 4·modeled + 2·verified + 1·partial +
1·modeled_blocked + 2·resident_covered + 1·runtime_covered) · ready/total)`
(12 for a leaf, `ready` = strict + modeled + resident_covered +
runtime_covered), so unready targets dilute the callee points; callers
`min(15, 5·fixup) + min(10, 2·aligned PUSH CS) + 2·(near)`; size 12/8/4/2/0
for ≤48/≤128/≤256/≤512/larger bytes; `composable` +6 when every callee is
ready; prior penalty 45 main_model, 40 inline_in_strict, 25 unmerged_branch,
18 inline_in_model, 8 commit_mention, 5 source_mention, +5 per additional
strong channel, capped at 60. Ties break on ID. Every row carries its
`score_terms`.

**Determinism and pins.** Sorted inputs everywhere; with frozen refs two
identical runs produce byte-identical JSON. The export records SHA-256 for
every input file, the branch-tip table, and the raw `git log` scan. The
schema-9 export (queue SHA-256
`9b04734f31cf8aa367769fa5245e8c8fffffad66a3194c1a20a8127b01f169eb`,
on the 244/290 main after #885–#1162 plus the phantom-edge filter, the
inline-prior filter, the remaining raw-CPU interface caveats and the
modeled-system-runtime coverage) was generated from `START.EXE` `d825df2b…a07bd`,
`GAME.OVR` `872964a3…28614`, inventory `6de7664f…ca7f8`, callgraph
`c180ff95…f4dc3`, near audit `a40ba4f2…cbd2c`, with 1714 refs / 1207 tips /
537 unmerged tips (`tips_sha256` `0668410a…`) and 2664 commits (`commits_sha256`
`160aca38…`). Git pins are point-in-time;
other lanes keep pushing refs. **The digest is point-in-time at the recorded
commit: it does not track HEAD, and a branch-ref advance alone does not require
a re-pin — see the checkpoint for the pin used for credit.**

## First ranked list (top 25 of 457)

| rank | id | unit:offset | bytes | insns | grade | classification | callees (strict/modeled/verified/untranslated) | ready/unready | composable | fixup callers | aligned PUSH CS | prior | score |
| ---: | --- | --- | ---: | ---: | --- | --- | --- | --- | --- | ---: | ---: | --- | ---: |
| 1 | `OVL_03B4_016D` | `0x3b4:0x016d` | 307 | 114 | A | game_evidenced | 5/0/0/3 | 5/3 | no | 10 | 0 | source_mention | 76 |
| 2 | `OVL_001C_0292` | `0x1c:0x0292` | 78 | 30 | B | game_verified | 4/0/0/0 | 4/1 | no | 0 | 1 | commit_mention | 74 |
| 3 | `OVL_0077_004A` | `0x77:0x004a` | 1219 | 495 | A | game_evidenced | 1/0/0/3 | 8/7 | no | 3 | 3 | source_mention | 72 |
| 4 | `OVL_001C_0EBC` | `0x1c:0x0ebc` | 76 | 29 | B | game_verified | 3/0/0/0 | 3/1 | no | 0 | 1 | source_mention | 71 |
| 5 | `OVL_001C_19B0` | `0x1c:0x19b0` | 1025 | 405 | B | game_verified | 4/0/0/0 | 11/4 | no | 0 | 1 | source_mention | 71 |
| 6 | `OVL_009E_0D63` | `0x9e:0x0d63` | 128 | 53 | A | game_evidenced | 1/0/0/0 | 1/1 | no | 14 | 1 | source_mention | 71 |
| 7 | `OVL_009E_1656` | `0x9e:0x1656` | 263 | 109 | A | game_evidenced | 1/0/0/0 | 5/4 | no | 7 | 2 | source_mention | 71 |
| 8 | `OVL_0086_331A` | `0x86:0x331a` | 249 | 113 | A | game_evidenced | 0/0/0/0 | 8/1 | no | 2 | 1 | source_mention | 70 |
| 9 | `OVL_009E_1869` | `0x9e:0x1869` | 201 | 75 | A | game_evidenced | 3/0/0/0 | 4/3 | no | 4 | 0 | source_mention | 70 |
| 10 | `OVL_03BD_0E08` | `0x3bd:0x0e08` | 703 | 278 | A | game_verified | 0/0/0/1 | 6/7 | no | 8 | 0 | commit_mention | 70 |
| 11 | `OVL_001C_0BD1` | `0x1c:0x0bd1` | 163 | 66 | B | game_verified | 3/0/0/1 | 6/2 | no | 0 | 1 | source_mention | 69 |
| 12 | `OVL_001C_1EF8` | `0x1c:0x1ef8` | 1747 | 653 | B | game_verified | 5/0/0/1 | 8/4 | no | 0 | 1 | source_mention | 69 |
| 13 | `OVL_001C_25CB` | `0x1c:0x25cb` | 159 | 66 | B | game_verified | 3/0/0/0 | 5/2 | no | 0 | 1 | source_mention | 69 |
| 14 | `OVL_005E_0D23` | `0x5e:0x0d23` | 303 | 102 | A | game_evidenced | 1/0/0/0 | 3/1 | no | 3 | 1 | source_mention | 69 |
| 15 | `OVL_03C6_02D5` | `0x3c6:0x02d5` | 203 | 87 | A | game_evidenced | 2/0/0/2 | 2/2 | no | 6 | 1 | source_mention | 69 |
| 16 | `OVL_001C_2CCF` | `0x1c:0x2ccf` | 260 | 88 | B | game_verified | 5/0/0/2 | 5/4 | no | 0 | 1 | source_mention | 68 |
| 17 | `OVL_0086_0C20` | `0x86:0x0c20` | 815 | 322 | A | game_evidenced | 4/0/0/4 | 8/10 | no | 6 | 0 | source_mention | 68 |
| 18 | `OVL_001C_1435` | `0x1c:0x1435` | 500 | 177 | B | game_verified | 3/0/0/1 | 4/1 | no | 0 | 1 | source_mention | 67 |
| 19 | `OVL_006C_3291` | `0x6c:0x3291` | 342 | 100 | A | game_evidenced | 1/0/0/1 | 1/1 | no | 7 | 2 | source_mention | 66 |
| 20 | `OVL_009E_0AE7` | `0x9e:0x0ae7` | 360 | 164 | A | game_evidenced | 2/0/0/2 | 4/3 | no | 4 | 0 | source_mention | 66 |
| 21 | `OVL_009E_0F06` | `0x9e:0x0f06` | 204 | 74 | A | game_evidenced | 2/0/0/2 | 4/5 | no | 3 | 0 | source_mention | 66 |
| 22 | `OVL_03BD_10C7` | `0x3bd:0x10c7` | 319 | 124 | A | game_verified | 0/0/0/0 | 5/6 | no | 2 | 0 | commit_mention | 66 |
| 23 | `OVL_005E_08B2` | `0x5e:0x08b2` | 952 | 344 | A | game_evidenced | 4/0/0/2 | 6/5 | no | 2 | 0 | source_mention | 65 |
| 24 | `OVL_007D_0C9A` | `0x7d:0x0c9a` | 454 | 181 | A | game_evidenced | 2/2/0/6 | 10/7 | no | 1 | 0 | source_mention | 65 |
| 25 | `OVL_007F_0CEB` | `0x7f:0x0ceb` | 659 | 260 | A | game_evidenced | 1/1/0/3 | 7/4 | no | 4 | 0 | source_mention | 65 |

Queue summary (schema 9, on the 244/290 main after #885–#1162, the
phantom-edge and inline-prior filters, the remaining raw-CPU interface caveats
and modeled system-runtime coverage): 457 candidates, 72 would be composable without the
caveats and 63 are composable — 9 bodies carry an interface caveat;
classification game_evidenced 301, game_verified 45, helper_candidate 45,
unresolved 66; grades A 278, B 177, D 2; prior status main_model 73,
inline_in_model 20, inline_in_strict 20, unmerged_branch 9, commit_mention 25,
source_mention 310; 603 fixup-backed and 624 aligned-PUSH-CS caller sites across
the queue. Near-call evidence is `decoded_validated` for this export.


## Measured selection cost (do not select on the row fields)

The queue's byte fields are **decode bounds, not costs**, and selecting on them
has now produced two wrong answers: `OVL_0025_0C77` reads 405 B in its row while
its measured closure is **>=1,672 B / >=590 starts across four non-overlapping
bodies** (4x the row, and still a lower bound before thirteen further targets),
and several rows carried trailing data that a first-`RETF` measurement removes.
Use this table instead; every figure is measured from `GAME.OVR` / the
loader-expanded image with the `RETF` located, and the one-hop figure includes
directly-called untranslated bodies.

| candidate | measured cost | rows unlocked | cost per row | status |
| --- | --- | ---: | ---: | --- |
| `RES_00BA_1693` | 89 B / 44 starts | 3 | **~30 B** | credited (PR #1162) |
| `OVL_0086_08C3` | ~3.7 KB one-hop (443 B body; 11 leaves, depth 7) | 26 | **~143 B** | held: priced, not funded |
| `RES_00BA_16EC` | 1.8 KB one-hop · 6.3 KB full closure (65 routines) | 14 | **~131 B one-hop, ~451 B full** | held: priced, not funded |
| `OVL_0025_0C77` | >=1,672 B / >=590 starts (lower bound) | 10 | **>=167 B** | declined: row understated 4x |

### Remaining menu under ~600 B nominal, priced one hop (2026-10-23)

Decoded to the first `RETF` from the media; one-hop callees counted with their
own decoded sizes; near calls to uncredited in-unit bodies counted as a hop;
indirect-dispatch bodies left **unpriced** rather than guessed.

| candidate | measured cost | rows unlocked | **cost/row** | note |
| --- | --- | ---: | ---: | --- |
| `OVL_007F_0000` | 32 B (12 starts) | 2 | **16 B** | **identity reopened 2026-10-20**: follows `0054` under the near-call A1 ruling once `0054` is strict; see the correction below |
| `OVL_007F_0054` | 148 B = 84 + 32 (calls `007F_0000`) | 2 | **74 B** | **identity class (a)** under the two-factor standard; see the correction below |
| `OVL_001C_13D7` | pricer prints **499 B** one-hop (94 + `0C77`'s 405); the chain's measured closure is >=1,672 B, so **>=1,766 B** | 1 | **>=1,766 B** | corrects an earlier 94 B entry: its four `lcall 0x2B:0x52` resolve to unit `0x25` entry 10 = `+0C77`. The one-hop print is a floor, not the price |
| `OVL_0077_275B` | 132 B | 1 | 132 B | |
| `OVL_03C6_0105` | 156 B = 34 + 122 | 1 | 156 B | |
| `OVL_0038_1545` | 709 B | 4 | 177 B | |
| `OVL_0038_0FAC` | 580 B | 3 | 193 B | |
| `OVL_0038_15EB` | 672 B | 3 | 224 B | |
| `OVL_009E_1869` | **635 B** = 201 + 99 (`03C6_1298`) + 247 (`00BA_16EC`) + 88 (`00BA_23DB`) | 2 | **318 B** | earlier 274 B was **pre-near-call-correction and is stale**; note it depends on the held `16EC` hub, so its true cost carries that chain |
| `OVL_009E_0026` | — | 5 | **not priced** | calls `OVL_009E_0000`, readiness `indirect_unresolved` |
| `OVL_009E_0160` | — | 1 | **not priced** | same dispatch blocker |

**Identity verdict for the `0x7F` pair: not establishable from the media.**
Measured against the standard used to credit other rows:

* **Callers.** Unit `0x7F` entry 1 (`+0x54`) has six call sites, all the
  byte-identical static stub call `lcall 0x8F:0x0025` — units `0x68 +C7AB`,
  `0x6A +B645`, `0x6C +94F7`, `0x6F +4E90`, `0x75 +27D9`, `0x77 +1E3C`. Only the
  last carries a relocation (segment word at `+1E3F`); the other five are static.
  The enclosing functions are `OVL_0068_10A7` (`helper_candidate`) and
  `OVL_0077_1CEE` (`game_evidenced`) — **neither is credited**, so citing them as
  game evidence would be circular.
* **Dispatch-table ownership.** `+0x54` *is* entry 1 of unit `0x7F`'s own public
  entry table, but that table's ownership is precisely the question at issue.
* **Behaviour.** `+0x0000` takes two words, calls the credited resident
  `00BA:13AB`, adds the constant **1500**, returns it. `+0x0054` is a bounds
  helper over caller-supplied far pointers: it calls `+0x0000` twice, reads
  `es:[di+0x102]`, compares against a sum and sets a byte flag. **Neither reads
  any documented DS game state, and neither contains strings** — which is exactly
  why the classifier returns `game_or_other_library_unresolved`, and the decode
  confirms the classifier rather than contradicting it.

So the pair stays out of the credit tables. It is a cheap *body* and an
unestablished *identity*, and the difference is the whole point of the rule.

**Correction (2026-10-20): the verdict above was too narrow, and `0054` is game
code.** The text above is kept as history. The verdict required the body itself
to address documented DS game state; that test looked in the wrong place. The
one relocated caller, `0x77:+1E3C` (segment word `+1E3F`, inside `game_evidenced`
`OVL_0077_1CEE`), executes `push [5D94]; push [5D92]; push ax; push ss; push di;
lcall 0x8F:0x25`. So `0054` receives the active-character far pointer
(`DS:5D92/5D94`, measured natively in
[SLOT_A_NATIVE_19E3_INSERTION_RETURN.md](SLOT_A_NATIVE_19E3_INSERTION_RETURN.md))
at `[bp+0Ch]/[bp+0Eh]`. It passes that pointer to `+0000` twice and reads the
character record's `+0x102` twice: the record is the subject of the operation,
not a pass-through. `OVL_0077_275B`, credited in #1191, has exactly the same
shape: its relocated caller `0x23:+024D` pushes the same pointer as its target.
Treating one as game code and not the other would be inconsistent. The project
therefore adopts the **two-factor identity standard** recorded in
[REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md#identity-standard-two-factor-adopted-2026-10-20):

* `OVL_007F_0054` is identity class **(a)** now.
* `OVL_007F_0000`, reached only by `0054`'s `push cs; call 0` sites, becomes (a)
  by the near-call A1 ruling once `0054` is strict-credited.
* Neither row is credited by this note. Each still needs its body evidence and
  an independent acceptance.

Decision: VP inbox i19579. Measurement: reviewer par-a, i19578.

The pricer prints **one-hop figures only**. Where a callee is itself a chain, the
printed number is a floor: `13D7` prints 499 B while its measured chain is
>=1,672 B. Read the print as "at least".

**Reproduce this table with** `python3 tools/overlay/price_candidates.py`. The
script is committed beside the numbers on purpose: a wrong price should cost a
ten-minute re-run, not an argument. Its own docstring carries the two method
rules below, so the method travels with the code that implements it.

### Rejected on measurement: `OVL_0086_08C3` (2026-10-24)

Largest absolute unlock on the board (26 rows) and a **decisive no**, because
readiness rather than body size decides it.

* Own extent **443 B / 177 starts** to the first `RETF` (the row says 462 B — 19 B
  of trailing data). The queue lists **9 targets**, 5 unready.
* **One hop = 3,731 B**, which fits a 5 KB cap and is exactly why this row looked
  affordable.
* Every one of the five unready leaves routes through **`OVL_009E_02FA`**, whose
  own single target is **`OVL_009E_0160`** — an unresolved **indirect dispatch**.
* Expanding one more bounded hop gives a 10-body **4,448 B** second hop holding
  `RES_00BA_16EC` (the held 6.3 KB closure), `OVL_009E_0026` (118 installer
  targets / 76 unbound slots), `0160`, `0FD2`, `100A`, `03C6_0E11`, `148B`,
  `1FEB`, `2228`.
* **Two-hop floor 8,179 B against a 5,000 B cap — 64% over, and still a floor**
  (it excludes the third hop and 16EC's closure entirely).

The **144 B/row** this row carried in the table above is a one-hop figure and is
**the most fragile number in the menu**: it is cheap only because the expensive
part is one hop further out.

### Dispatch traps (a second trap class, distinct from identity traps)

The 44-callee identity list above is about bodies whose *ownership* is settled
but which have no C. `08C3` exposed a different trap: a body that is cheap at one
hop because a **callee hides an indirect dispatch**.

| dispatch trap | why it traps | measured |
| --- | --- | ---: |
| `OVL_009E_02FA` | `partial`, 1,985 B, and its single target `0160` is an unresolved indirect dispatch | 1,985 B body |
| `OVL_009E_0160` | 410 B, readiness `indirect_unresolved` — the dispatcher itself | 410 B body |

Check for these **after** the queue target list and **before** quoting a one-hop
number: if any callee is `indirect_unresolved`, one hop is not a bound.

**Resident bodies have no queue row at all**, so for residents the equivalent list
must come from an artifact: see
[RES_00BA_16EC_ONE_HOP_TARGETS.md](RES_00BA_16EC_ONE_HOP_TARGETS.md)
(reproduce with `tools/overlay/resident_target_list.py`).

### Held: `RES_03F1_0000` (band-gated, 2,576 B floor)

`03F1:0000`, **311 B / 145 starts**, loader-derived. Its only far call binds
**`OVL_040C_015D`** (336 B / 127 starts), so one hop reads as 311 + 336 = 647 B -
affordable-looking, and the same trap shape as `08C3` and `1545`.

`OVL_040C_015D`'s unready set is **2,265 B on its own**: `RES_0464_00FF` 13,
`RES_0464_08D4` 1,181, `RES_0464_1951` 513, `RES_0899_0000` 51,
**`RES_0899_0059` 171**, plus two runtime endpoints. `0059` is the body whose
dependency set was ruled unestablishable. `1951` has since been translated (#1213), but it
stays in this unready set: a resident without identity cannot be declared ready by either the
strict table or the manifest, so it is undeclarable until it has identity
([IDENTITY_CLEARED_PRICING.md](IDENTITY_CLEARED_PRICING.md#res_0464_1951-translated-and-evidenced-but-undeclarable-2026-10-20)).

**Two-hop floor 2,576 B** through a wall that has not moved: held with `1545`,
`0FAC`, `15EB` and `08C3`. The two "leaves" said to gate `RES_00BA_16EC` -
`03F1:0000` here and `0709:0768` in the other lane - are **the same wall viewed
from two sides**.

### Band closed on identity, not on cost: the `0899:0059` route (2026-10-25)

The `0x38` band was routed through `RES_00BA_16EC` → `0709:0768` → `0BF5` →
`RES_0899_0059`, and `0059` is **game code** (it saves and restores the
`DS:0x5372` mode byte via `DS:0x5373` and toggles `DS:0x49F7` — documented state,
independently confirmed by the other lane). So the block is not ownership of
`0059`; it is the ownership of `0059`'s own dependencies.

Measured **three-hop floor: 1,932 B**, which stands as a *measurement*. The
route is nevertheless **closed**, because the blocker is an **identity wall**:

* **Four bodies with unresolved identity** — `181A`, `1742`, `17AE`, `006C` —
  each with **zero** direct overlay CALL fixups, parents unresolved in the
  ledger, and two existing documents already recording their identity as
  unresolved. Transitive reachability is not identity.
* **Two declarable candidates only** — `137C` and `13B1` — which reach `INT21`,
  PIT `OUT 0x43`/`0x40`, `OUT 0x40`, `IN`/`OUT 0x61` and `OUT 0xC0`. Declaring
  them needs vector and port contracts plus an oracle that does not exist.

**The `declared_boundary` class was not widened to cover these**, and the reason
is worth keeping verbatim: *four ordinary helpers cannot be laundered through
`declared_boundary`*. The class exists for boundary **endpoints** whose contract
the differential supplies — not for code whose ownership is merely unknown.
Widening it would convert an identity question into a paperwork answer, which is
the failure mode this lane has spent the night removing.

### Rejected on measurement: `OVL_0038_1545` (2026-10-24)

153 B own extent (row says 166 — 13 B trailing data), 4 rows, and it **fails the
same way**:

* Its three unready callees are `OVL_0038_0058` (181 B), `OVL_009E_0D63` (128 B)
  and **`RES_00BA_16EC`** (247 B body, 1,193 B one-hop, 6.3 KB closure).
* `0D63` routes into `02FA` → `0160`, the dispatch trap.
* `0058` has five unready callees of its own, including `02FA`, `03C6_0E11`
  (662 B) and `RES_00BA_0767` (390 B).
* **Two-hop floor 3,801 B for 4 rows = 950 B/row**, with two held hubs inside.

**`16EC` gates 53 candidate rows, 21 of them in unit `0x38` (57 candidates there):** these
53 rows list `RES_00BA_16EC` among their callees (an earlier wording said the whole
`0x38` band was gated, which the 21 of 57 count does not support), including `09C0`, `10DE`, `23EC`, `2F57`,
`017F`, `1935`, `1E77`, `2556`, `1CAD`, `1399`, `0233`, `176F`, and
`0FAC`/`15EB`/`1545`/`0058` from the priced menu. Until 16EC lands, none of those
rows is a one-hop job — so their progress belongs to the lane building 16EC, not to
a separate author picking them off.

**The identity-known-but-untranslated trap list (44 callees, 26 rows).** These
are overlay bodies whose **identity is settled** (`game_verified`) but which have
**no strict C body**, so a pricer that treats identity as readiness will price
their callers as cheap. Check any quote against this list *after* checking the
queue's target list:

| identity-known, untranslated callee | candidate rows it gates |
| --- | ---: |
| `OVL_0025_0C77` | 16 |
| `OVL_03BD_0E08` | 3 |
| `OVL_001C_3171` | 3 |
| `OVL_03BD_10C7` | 2 |
| `OVL_001C_0001` | 2 |
| plus 39 further callees, each gating one row | 1 each |

`OVL_0025_0C77` alone gates 16 rows and is the declined 1,672-byte chain; that
single entry is why the queue looks expensive in several places at once. If
anyone asks why a small-looking row prices as a chain, start here.

**Use the queue's fixup-verified target list, not your own disassembly.** A
second pass that expanded one hop from a linear decode priced
`OVL_001C_2F2D` at 580 B with no unready callees, while the queue lists **49
targets** for it (11 strict, 18 `verified`, 19 `modeled_blocked`). Decode-only
expansion understates any body whose calls do not fall out of a clean linear
sweep. Re-priced from the queue's targets, the sub-600 B menu settles as:

| candidate | cost | rows | B/row | gate |
| --- | ---: | ---: | ---: | --- |
| `OVL_007F_0000` / `_0054` | 32 / 116 | 2 / 2 | 16 / 58 | ~~identity not establishable~~; **reopened 2026-10-20** (two-factor standard, see the correction above); body not yet authored |
| `OVL_03C6_0105` | 95 = 34 + 61 | 1 | **95** | needs `RES_0464_2A0D`, a BIOS INT 10h thunk the record leaves uncredited on purpose |
| `OVL_0077_275B` | 132 | 1 | **132** | cheapest creditable and unblocked when priced; **credited in #1191** |
| `OVL_0038_1545` | 709 | 4 | 177 | |
| `OVL_0038_0FAC` | 580 | 3 | 193 | |
| `OVL_0038_15EB` | 672 | 3 | 224 | |

So the cheap era closes with two independent gates rather than one price wall:
the sub-100 entries are either uncreditable (the `0x7F` pair) or depend on a
boundary the record deliberately refuses to credit (`2A0D`). The cheapest row
that is both creditable and unblocked is **132 B/row**.
*(2026-10-20: the `0x7F` gate was an identity test that looked in the wrong
place and has been corrected; see the correction under the identity verdict.
The `2A0D` gate stands, because a BIOS INT 10h service has no game state as its
subject.)*

**Identity is not readiness.** The first version of this table was wrong for
`OVL_001C_13D7` because it treated a callee's `game_verified` **classification**
(identity known) as ready. Callee readiness is **strict translation**: `0C77` has
identity but no C body, so the 94 B row is really the 1,672 B chain plus a 94 B
tail. Ready = in the strict table, plus runtime-covered endpoints and manifest-
`full` residents — never the classification column.

The two `0x7F` rows are one job, not two: `0054` calls `0000`, so 32 + 84 = 116 B
of body buys 2 credits and makes 4 rows composable — **~29 B/row combined**. That
is the cheapest thing left, and its cost is an **identity decision** (both are
`game_or_other_library_unresolved`, the class that kept `OVL_03B0_06FB`
uncredited), not more translation. The cheapest *clean* translation is
`OVL_001C_13D7` at 94 B/row.

Two rules follow. **Select on cost per unlocked row, not on absolute body size**
— `08C3` and `16EC` are cheaper per row than `0C77` despite being larger, which
is the opposite of what the row fields suggest. And **treat any row figure as a
decoded bound until a first-`RETF` measurement confirms it**; the trailing-data
error class has now affected seven rows, including every one of the last three
bodies reviewed.

## Highest-leverage next recoveries

A callee that is the *only* untranslated dependency of a candidate row gates that
row outright. The **fan-out** (rows gated) is not the **cost**: several top rows
have deep dependency trees, so they are not cheap wins. `transitive cost` sums
every transitive untranslated dependency's own size (the blocker plus its
closure); `leaves` and `depth` describe that closure. Costs use each
candidate's bounded-decode size, so they are a lower bound on recovery effort.

| single untranslated callee | rows it alone gates | of those game_evidenced | blocker own B / insns | transitive cost B / insns | transitive leaves | depth |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `OVL_0086_08C3` | 32 | 28 | 462 / 177 | 6257 / 2541 | 11 | 7 |
| `OVL_03B0_03BD` | 11 | 11 | 830 / 298 | 910 / 329 | 1 | 2 |
| `OVL_009E_1344` | 6 | 5 | 786 / 301 | 5176 / 2112 | 8 | 6 |
| `OVL_03B0_10D1` | 5 | 5 | 111 / 52 | 1021 / 381 | 1 | 3 |
| `OVL_009E_175D` | 5 | 5 | 268 / 94 | 268 / 94 | 1 | 1 |
| `OVL_03B0_0D9A` | 5 | 4 | 823 / 333 | 1733 / 662 | 1 | 3 |
| `OVL_009E_115C` | 4 | 4 | 488 / 189 | 488 / 189 | 1 | 1 |
| `OVL_0038_0058` | 4 | 4 | 181 / 62 | 4571 / 1873 | 8 | 6 |
| `OVL_0038_1545` | 4 | 0 | 166 / 67 | 4865 / 1993 | 9 | 7 |
| `OVL_0025_054E` | 3 | 0 | 353 / 124 | 5899 / 2393 | 8 | 5 |
| `OVL_005E_1884` | 3 | 2 | 666 / 226 | 12433 / 4996 | 21 | 8 |
| `OVL_006C_3291` | 3 | 2 | 342 / 100 | 464 / 159 | 1 | 2 |

Read it as: a large fan-out with a deep, expensive closure must not be read as a
cheap multi-row unlock; prefer blockers whose transitive cost and depth are
small.

`OVL_0025_1815` is additionally gated on the unmodeled runtime string compare
`0AF8:0C10` (not a `RUNTIME_COVERED_ENDPOINTS` member), and U38
`+2556/+070F/+0C4B` and `+0B1B/+2610` remain gated on `RES_00BA_16EC` and
`OVL_0038_0058` respectively even after the SYSTEM string leaves `0B0B/0B98`
became covered.

## Claude's traps, as detected

| trap | queue evidence |
| --- | --- |
| U25 `+07BC` inlined in strict `+0E0C` | `inline_in_strict`, covered by `OVL_0025_0E0C`; mentions at `src/recovered/overlay_u25_load_word_0e0c.c:1,405`; its one near caller is the documented `+0E4A` aligned `PUSH CS` call; rank 541, score 11 |
| U33 `+0B97` | `unmerged_branch`: `src/recovered/overlay_u33_pair_writer_0b97.c` and docs on `codex/fullc-u33-0b97` |
| U33 `+0221` | `unmerged_branch`: `overlay_u33_clipped_writer_0221.c` on `codex/fullc-u33-0221` |
| U33 `+1403` | `unmerged_branch`: `overlay_u33_both_outside_1403.c` on `codex/u33-1403-retf-wrap` |
| U6C `+3FB3` | `unmerged_branch` on `codex/u6c-record-tier-3fb3` plus commit `010074dc` ("Compose complete U6C +3FB3 caller…"); callee `+3F31` strict |
| U6C `+408C` | `unmerged_branch` on `codex/u6c-record-weighted-408c` plus commit `ed314c24`; callee `+3F31` strict |
| U38 `+12B2` | `unmerged_branch`: `overlay_u38_effect_match_12b2.c` on `codex/fullc-u38-12b2`; callee `+0C06` strict |
| U38 `+25BC` / `+264B` / `+2A87` / `+2D88` | callee `OVL_0038_101D` readiness **modeled** — the merged provisional target-selector helper that composes the resident selector through its hook; each also has an unmerged attempt on its `codex/fullc-u38-*` branch, reported separately |

The `+101D` helper itself appears as `main_model` (rank 598): its merged
provisional full-C model is why the four callers above read as callee-ready.

Readiness corrections (schemas 2–5, 2026-10-17): resident, runtime, partial,
verified-without-model and closure-blocked callees all count as unready —
e.g. `OVL_0033_1E31` (3/14), the U9E dice candidates, the U1C
`+2C03`/`+2F2D`/`+3171`/`+0C77` cases whose verified or blocked callees
previously slipped through, and `OVL_0025_0000`, which is composable again
now that #862/#863 made its `+1153`/`+12FB` string cores full models.
Schema 5 (the #848 review) closes resident and runtime edges too: the six
U38 rows `+25BC`/`+264B`/`+2A87`/`+2B7D`/`+2D88`/`+2AE6` are composable
because their `OVL_0038_101D` callee's resident selector `RES_00BA_2E8B` is
strict-credited and manifest-`full` (`resident_covered`), not because the
edge was ignored. Schema 6 classifies all nine resident credits: the two
sidecar models `RES_00BA_1509` (release/copy/presentation callbacks) and
`RES_00BA_15F7` (allocation callback) are `callback`, so `OVL_0025_1DF0`
reads `resident_callback` and drops out of composable. A follow-up filters
phantom near-call candidates from the raw byte scan by requiring the
exact-prologue flag, so rows such as `OVL_0033_08A4` no longer read unready
because of an `E8` byte inside another instruction. Composable bodies carry
a +6 score term. Schema 7 (queue hygiene after #890) stops counting strict credits whose
published C endpoint is not a raw-CPU callee: `OVL_0068_0109`
(`overlay_u68_map_update.h` scalar arguments and a segment view) and resident
`RES_00BA_23DB` (`resident_party_count.h` memory callbacks). The VP's
`RES_00BA_2199` caveat (`resident_sidecar_lookup.h` callback memory I/O) was
removed once PR #902 landed the raw-CPU `pr_res_00ba_2199_cpu` full-state
model, restoring U31 `+0675` and U25 `+1FB1` to composable. Nine bodies now
carry an interface caveat and three (`OVL_0068_04DF`, `OVL_0068_0294`,
`OVL_0038_0400`) drop out; the other six were already unready for other
reasons. On the 235/281 main (214 overlay credits) the schema-9 candidate set is 459 and 57 bodies are composable.

`OVL_0068_0294` is the last row held back from this pool. It is recorded as a
disposition, not an acceptance: bounded model, no identity, no strict credit,
with its `AF` exception and unmeasured closure gaps named. See
[OVL_0068_0294_DISPOSITION.md](OVL_0068_0294_DISPOSITION.md).

## Reproduce

Synthetic checks need only Python:

```sh
python3 -m unittest tools/overlay/test_strict_candidate_queue.py
```

With Capstone 5.0.7 available, regenerate the hash-pinned products first
(the audit re-checks the three checked-in ledgers byte-for-byte and requires
byte-identical repeated queue exports):

```sh
PYTHONPATH=/tmp/poolrad-capstone PYTHONDONTWRITEBYTECODE=1 \
  python3 tools/overlay/function_queue_audit.py \
  --exe resources/DOS/POOLRAD/START.EXE \
  --ovr resources/DOS/POOLRAD/GAME.OVR \
  --out-dir resources/function-accounting-current
```

Then export the strict candidate queue (`git fetch origin` first so the
branch scan sees current tips):

```sh
python3 tools/overlay/strict_candidate_queue.py \
  --inventory resources/function-accounting-current/inventory.json \
  --callgraph resources/function-accounting-current/callgraph.json \
  --near-calls resources/function-accounting-current/near.json \
  --ovr resources/DOS/POOLRAD/GAME.OVR \
  --repo . \
  --json resources/strict-candidate-queue/queue.json
```

Local JSON products stay under ignored `resources/`; the export contains
addresses, file names, counts and short quoted repository lines only. Owner
media are read without modification. `--no-git` skips the branch/commit scans
for a fast overlay-only pass.

## Limits

* Mention scanning is heuristic. Docs mention many addresses, so 397 of 600
  rows carry at least one low-weight `source_mention`; the strong signals are
  own files, strict-model inlines, unmerged branch files and commit matches.
* File-name routine extraction cannot map files that omit the offset (for
  example `overlay_u3bd_wallset.c`); such files contribute no `main_model`
  evidence.
* Commit-message detection requires an explicit ID or an offset with unit
  context; branch file names remain the primary unmerged-translation detector.
* Resident targets are mapped to `RES_<seg>_<off>` ids from the callgraph's
  runtime stub address and are ready only when that id is strict-credited
  AND manifest-`full`; `callback` and unlisted credits are unready. Runtime
  targets (the SYSTEM segment) have no per-target id and are ready only for
  reviewed endpoints, so an uncovered runtime call blocks every other
  modeled body.
* The frozen queue SHA-256 is point-in-time: it hashes the branch-tip table
  and raw `git log` scan, so re-running at a later ref changes the digest even
  when nothing else does. The stable invariants are the counts (candidates,
  composable, interface-caveat bodies) and the classification/grade tables;
  compare those, not the digest, when re-deriving at a new ref.
* Near call sites remain candidate-based: the decoded audit validates
  instruction boundaries under the prologue-seed assumption, not the seeds
  themselves.
* [partial_callee_models.csv](partial_callee_models.csv) is the curated
  callee-model manifest (`id,status,evidence_doc`; overlay statuses `full`
  and `partial`, resident statuses `full` and `callback`). It carries models
  whose shared file name cannot be mapped by filename (the U25 string cores
  `OVL_0025_1153`/`OVL_0025_12FB` are `full` since #862) and classifies all
  nine strict resident credits (schema 6; seven `full`, the sidecar
  remove/append `callback`), and must be updated when a model's completeness
  changes.
* Ledger `bound`/`decoded` sizes can exceed the actual callable extent — for
  example `OVL_001C_0B52` is 127/126 bytes in the ledger but 118 bytes / 41
  instructions through its RETF; the queue reports the ledger values and
  `instructions` as bounded-decode metadata, except for the explicitly
  hash-checked executable spans in `function_ledger.EXECUTABLE_SPANS`.
  A first RETF alone is not a safe general truncation rule.


## Six-span ledger follow-up

The [reviewed corrections](QUEUE_METADATA_REPAIR.md#six-reviewed-executable-extents)
now cover U1C +271F, U6A +0E37, U38 +1730/+1363/+2EDA and U7D +05F0.
Hash-pinned executable spans are applied before feature decoding. Four are
strict and excluded; the visible rows are U7D +05F0 at 232 bytes / 102
instructions and U38 +2EDA at 113 / 47. These corrections confer no readiness
or credit. The regenerated schema-9 snapshot retains 459 candidates,
57 composable rows, nine interface-caveat rows and fourteen explicit
indirect-blocker rows. Ranked tables and git pins above are historical.


## U38 +25BC extent follow-up

The [U38 +25BC correction](QUEUE_METADATA_REPAIR.md#u38-25bc-follow-up)
changes its ledger extent from 84 bytes / 34 instructions to 73 / 29 using
the accepted body hash before feature decoding. Its eleven-byte tail is
excluded and separately hashed. On main 83306859 this original is already
strict, so it is excluded from the candidate queue. Regeneration on the
current 235/281 main yields 459 candidates and 57 composable IDs; the 467/65
and 465/63 figures are snapshots that predate the later identity/credit
acceptances through #1136.
This follow-up changes no identity, strict map, readiness or accounting.

## Checker availability before handoff

A proposed row must have a runnable checker on the current main baseline before
review. Fetch main, update the author branch to include it, then run the row gate
using a Python environment with Capstone 5.0.7 and Unicorn 2.1.4:

```sh
git fetch origin main
python3 tools/overlay/check_checker_builds.py OVL_0038_12B2 --output resources/checker-builds.json
```

The gate refuses a HEAD that does not include fetched main, unknown row IDs,
compiler errors, load/bind errors, and checkers that do not confirm completion.
It discovers literal `CHECKER_ROWS = ("OVL_0038_12B2",)` registrations in the
actual Python checker files under `tests/recovered/` and `tools/overlay/`.
Each registered file implements `--compile-only` using the same build function,
compiler source list, dynamic-library load and exported-symbol binding as its
normal audit. It prints `CHECKER_BUILD_OK` only after those operations succeed.
There is no second source list or stand-in compiler command to drift out of sync.

The initial registry covers two rows and five build paths: +12B2's differential
and native checkers, and +2B20's differential, native and raw-closure audit builds.
The raw-closure native helper shares the latter audit's library. Existing
unregistered rows are not claimed covered. Every newly proposed row must register
its actual checkers; passing another row's gate is insufficient. The CI
`checker-builds` job runs all registered builds with no game media, and also
requires registration for any manifest row added or changed relative to fetched
main. It does not run native emulation or differential comparisons.

The JSON receipt pins fetched main, HEAD and checker file hashes. Compile success
alone is insufficient: shared libraries may retain unresolved symbols until load,
so the gate loads and binds the real entry points. Synthetic regressions exercise
this failure, missing compiler inputs, absent completion markers, unknown IDs and
new unregistered manifest rows. A build pass establishes checker availability;
it does not establish parity, coverage, identity or credit. For uncommitted work,
the receipt's checker hashes identify the files actually tested.

The +12B2 completeness pilot measured zero newly ready callers (460 candidates /
58 composable on its tested baseline), so its declaration remains documentation
only; see [its measured coverage and limits](U38_EFFECT_MATCH_12B2.md).
Future full-model declarations must first run the before/after readiness
counterfactual and unlock at least one caller. Record a zero delta and skip the
manifest row. Authors make completeness claims; reviewers accept them. Neither a
manifest declaration nor a checker-build pass adds credit.
