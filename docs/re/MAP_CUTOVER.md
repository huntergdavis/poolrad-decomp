# Doors and maps: checked cutover experiment (default OFF)

**Review decision: keep OFF.** Seven one-member grid scenarios agree,
including Pick and Bash success and failure. This is not a general
replacement. Revert by rebuilding clean with `-DPOOLRAD_TYPED_MAPS=OFF`.
No VM or game dispatch table is installed.

## Boundary contract

A typed area owns its decisions. Map-to-map calls use typed parameters and
results, including explicit context for nested procedures, not DOS callbacks.
Convert only at entry, exit and outside services. Use an explicit loaded
binding and verify ranges before mutation and after replacement. Unknown,
overlapping or unsupported bindings stop; do not fall back or infer that
two distinct segments are disjoint. This experiment is not a gameplay gate.

**Semantic gate.** Compare each outside routine in order, scalar arguments
by value, borrowed inputs by content, actual writes to output parameters,
completion or refusal, and game memory (including DS, heap, map, video and
device state). At area return compare the typed result, ordered effects and
game state. A refusal does not consume a scripted reply. Registers, address
identity, internal stack layout and call frames are not results. A stack
byte exposed as a parameter still counts, including reads through nested
procedures. Unknown owner or consumer bounds cannot earn a match.

On the checked route the caller is still 001C:32F8. The native port for
08AE:00DC receives its WORD command and signals completion; there is no
game result. No guest return record or saved BP is built for the direct
typed step. A device callback that can inspect arbitrary machine state
is not this service. The test host scripts device completion, not hardware.
The OFF side decodes real machine calls independently. The ON side passes
typed values and synchronous borrowed views. The test compares every RAM
byte outside the supplied stack allocation and separately compares the
exposed parameters. This is a checked grid binding, not general activation.

**Caller storage and lifetime.** A binding describes one normalized member
with no next link, two window owners and GEO. The owner supplies their
physical extents and lifetime. Validate mode, stack and roots at entry,
then recheck on service return before reuse. A failed binding is not a
request to try a different implementation. These checks are conditional:
they do not establish the lifetime of every possible heap, indirect caller,
interrupt, replacement pointer, saved game or reentrant service. In
particular they do not certify arbitrary callback depth or stack switching.

The area owner supplies a loaded literal region. The binding rejects an
alias with the stack, loaded resident region, GEO, either window or the
member. The Pascal lengths must fit their slots at 097A, 0D4C, 0D51,
0D57, 0D5E, 0D64 and DS:04B6. These are capacity checks, not proof of
authentic text. The typed service table is trusted to honor its grants:
load/append use a 256-byte working object, menu assignment has a 40-byte
payload limit, and the input views expire on return. The movement prompt
lends the existing parent key and decision bytes, including on refusal.
The scan interfaces require segment views, but the only reachable party
node must have offset 0 or 8, a null next link and a full 011D-byte owner.
No outside callback runs within the scan. Clear is restricted to the grid.

The input port takes a prompt, choices, five control bytes, extended-key
output, explicit parent key and decision references, and the returned key.
`tools/overlay/map_service_interfaces.py` identifies indexed parent reads
in 03B0:00CB and 03B0:01DA under 03B0:03BD, and the file pointer beyond
the popped arguments in 0AF8:0919. Do not infer privacy from a missing
direct LEA. Services borrow views synchronously; outputs are checked where
written, not assumed from the callee name. A refusal commits only effects
already performed. The fixture runner compares all RAM outside each
measured own-frame interval and accounts separately for passed locals,
including nested input fields and the loader's size/block outputs.
This is not a license to ignore an alias into game state.

## Linked route and export status

The archives are incremental builds on `20071aa3c1c3`. Both contain
one definition of each existing export. In ON, only the two dispatchers
select a typed entry when the caller uses `map_area_call`. Ordinary
machine clients retain the original paths. Direct internal calls do
**not** prove substitution of the corresponding standalone exports.
The following is a source/linked-path inventory, not sixteen runtime
body counters. General selection and caller closure are open for **all**
rows. See [source locations](DOOR_MAP_LOCATIONS.md).

| ID | Export | Proved scope or open path |
|---|---|---|
| 0025:19DB | `pr_u25_entry19` | Open: party-step companion only, no composed caller. |
| 0068:0000 | `pr_u68_0000` | Internal: end-only menu clears the active field. Export open. |
| 0068:0109 | `pr_u68_map_update` | Internal: two marks on Pick/Bash success, none on either failure. Export open. |
| 0068:0294 | `pr_ovl_0068_0294` | Internal: `map_bash_door`, field-3 hit and miss. Export open. |
| 0068:04DF | `pr_ovl_0068_04df` | Internal: one-member pick, roll, busy and mark decisions. Export open. |
| 0068:0648 | `pr_u68_record_clear` | Internal: K consumes first matching slot. Export open. |
| 0068:068D | `pr_u68_up_preflight` | Internal: direct Up boundary and field query. Export open. |
| 0068:073B | `pr_ovl_0068_073b` | Internal: direct commit sequence on success only. Export open. |
| 0068:0818 | `pr_ovl_0068_0818` | Open: isolated tile sequence, not a grid-route selection. |
| 0068:0989 | `pr_ovl_0068_0989` | Checked entry proved for grid extended H; other inputs open. |
| 0068:0D6D | `pr_ovl_0068_0d6d` | Checked entry: field 2 Pick/busy, K, E, end-only; field 3 Bash hit/miss. Other inputs open. |
| 03BD:031F | `pr_ovl_03bd_031f` | Internal: direct grid predicate in queries and marks. Export open. |
| 03BD:0350 | `pr_u3bd_entry3` | Internal: effective state for Up and movement. Export open. |
| 03BD:047B | `pr_u3bd_entry2` | Internal: direct wall sample and facing cache. Export open. |
| 03BD:057A | `pr_u3bd_entry4` | Internal: cell sample on commit. Export open. |
| 03BD:10C7 | `pr_ovl_03bd_10c7` | Open: isolated loader comparisons only; no composed selection. |

The linked caller `pr_ovl_001c_32f8` resumes at 3492 in both builds.
All seven scenarios start with extended H. Both sides receive the
requested 03CA:0025 refusal after the two map returns. The resident
command is zero. Coordinates start at 3,4; the seed starts at 12345678.

| Synthetic choice | Calls | Seed after | Door bytes | XY | Cache |
|---|---:|---|---|---|---|
| Pick | 26 | CB5B9059 | 04/7F | 4,4 | 09/51 |
| Pick, busy | 24 | CB5B9059 | 08/FF | 3,4 | 00/00 |
| Bash, hit | 24 | CB5B9059 | 04/7F | 4,4 | 09/51 |
| Bash, miss | 22 | CB5B9059 | 0C/FF | 3,4 | 00/00 |
| Knock | 26 | 12345678 | 08/FF | 4,4 | 09/51 |
| Exit from populated menu | 24 | 12345678 | 08/FF | 3,4 | 00/00 |
| End-only menu, no second input | 19 | 12345678 | 00/FF | 3,4 | 00/00 |

Bash changes only member type 15h versus 14h between hit and miss:
the seeded 1d6 gives 4 against inclusive limits 4 and 3. The composed
test uses the real roll, scan, marks and commit, not fixture overrides.
Knock clears the first of two matching 1Fh slots. All 360 paired records
agree: two setup observations, two observations per call, two area
returns and two scenario boundaries per route. The original 110-record
Pick/busy prefix is unchanged. Sixteen comparator mutations were detected.
Both builds rejected missing/mismatched owners, stack overlap, a non-null
link, pointer replacement and invalid literal bounds; both preserved
writes on refused movement input. No clean dual build, standalone
host-suite gate, general gameplay integration or review is implied.

## Supplemental raw-machine diagnostics

The earlier raw comparison, including its protected SP, BP, RAM and
register discrepancies on entry to 08AE:00DC, is not a semantic pass or
a requirement to imitate a discarded frame. Preserve that evidence and
its negative controls independently. In that diagnostic, retired private
area-frame bytes below SP at a handoff (including return or refusal) are
excluded only with exact ownership and no live pointer. Unknowns remain
protected in the raw comparison.

**Registers.** Generate [the edge table](MAP_BOUNDARY_LIVENESS.csv) from
the area manifest with `tools/overlay/boundary_liveness.py`. For every
boundary, ask separately whether the callee reads an incoming value before
defining it and whether the caller does so after return. Follow nested calls,
joins, partial registers and individual flag bits. A value surviving a call
is not automatically dead. Indirect or unsupported steps and unresolved
continuations protect all reaching values. A balanced PUSH/POP transports a
value only with a proved matching register and untouched, unobserved slot.
Follow the restored value beyond POP. An interrupt, possible alias or escape
invalidates that shortcut. Record allowed differences as “dead by table”.

**Locals.** `tools/overlay/boundary_locals.py` uses the same manifest and
emits owner, allocation size and byte displacements below BP (zero denotes
frame metadata). Follow reachable instructions rather than decoding trailing
data. Track address formation, SS:offset pairs, aliases, passed BP, saved
links and indexed nested access. An address-taken local is an interface:
pass its actual value by reference and accept writes on return. The same
applies to externally reachable parent slots. Use existing caller-owned
storage, not reconstructed frames. Incomplete call closure, unbounded
indices, uncertain extents and padding never establish privacy. Only a
proved nonescaping byte may be classified “private local”; bind it to its
specific owner and activation and recheck physical aliases before exclusion.
Poison those bytes and dead register bits on ON, test poisoned originals
where listings exist and reject a deliberately corrupted classification.

For example, 0068:0989's KEY and DONE are separate bytes. Neither is
addressed directly by LEA, yet 03C5:002A passes its own BP to a nested
procedure. The caller has 60 bytes of locals; the arguments, return and
saved BP add 28. With selection 114 the nested byte reads at 03B0:0215
and 022B can reach caller BP−3 and BP−2 respectively. These are directed
observations, not reads on the immediate Up input. Both remain protected.
The table generator reports possible aliases, not execution frequencies.

## Stored fixture limits

`fixture_gate.py` compares separate linked entries to the same scripted
original. The seven current fixture call overrides intercept individual typed
dependencies only; the composed door test does not use these overrides.
A typed policy exercised here is not proof that a general machine export
routes to it. Cases use the checker input, including seeded bytes outside
the installed routine, not different literals copied from an overlay.

`map_string_extents.py` derives guaranteed producer widths and consumer
StrAssign limits. `fixture_strings.py` binds output-only destinations
without treating a prior length as input. No real copy is inferred when
the script supplies none. A subsequent read must fit both the consumer
rule and the independently established owner. An unproved read is not a
pass, even if both implementations could read identical adjacent bytes.
Scripted writes, including changes to named caller locals, are checked
separately. This does not execute authentic nested services or devices.

**Validation.** Compare linked implementations, not source-built substitutes.
Keep 0068:0989 case 138 and 03BD:10C7 case 35 as separate reference-only
cases (window overlap and unresolved release extent). No default activation
until ownership, live links, indirect callers and service depth are closed.
Case 138's entire W1 intersects the active stack even though one sampled
word misses. Case 35's release extent is unresolved, not a proved byte hit.

## Recorded inputs and new bounded fixtures

The original 624 records remain separate. On the pre-repair builds,
OFF agreed with their scripted
references; ON has 421 conditional matches (348 under strict no-image
accounting), two reference-only records and 201 **input incomplete (string
output not populated)**, neither passes nor failures. This includes the
withdrawn 0989 cases 95–100 and 137. No old case is reclassified by a
new result. Scripted coverage is not execution of real nested callees.

`bounded_parents.json` lists each new fixture's one-based parent, measured
half-open frame interval and original call count under the catalogue hash.
`bounded_strings.py` constructs separate `bounded-v1` inputs. It keeps the
seed, layout, existing pokes, replies and refusal ordinal. Twelve installed
overlay literals and two installed DS choice strings are available; none
needed synthetic text. Check the local media hashes, DS initialization,
lengths, fixups, address wraps, measured frame, touched operands, selected
objects, original pokes and routine image before admitting source spans.
The private owner-screen input is pinned separately. Neither the strings
nor any media are part of the patch.

Both sides run the same explicit load, assignment, append and decimal
output service. 0AF8:1366 uses the listing's one-character limit, not
a last-minute reduction of a caller's requested extent. The script
records each actual write, including only the prefix and added suffix
on append. A delivered string cannot authorize a read beyond its own
object or the consumer's limit. Reused overlapping temporaries invalidate
the previous definition. Comparison replies remain scripted; all 39
recorded movement comparisons agreed with the supplied string contents.
No other missing effects, such as file reads or memory moves, are inferred.

| New bounded-v1 inputs | Original recorded | Typed match | Input outside the contract | Not run |
|---|---:|---:|---:|---:|
| 0068:0818 | 2 | 2 | 0 | 0 |
| 0068:0989 | 106 | 106 | 0 | 0 |
| 0068:0D6D | 39 | 39 | 0 | 0 |
| 03BD:10C7 | 54 | 50 | 4 | 0 |
| Total | 201 | 197 | 4 | 0 |

Original-only recording completed first: 114 returns, 87 refusals,
5,454 calls, 1,615 producer calls and 4,828 string bytes written.
The pre-repair typed run matched 110 full records, then stopped on
`bounded-v1:OVL_0068_0D6D:45`, seed 1024816316. Field 3 and B at call
15 require 0068:0294, then 0068:073B, display and cleanup. The old ON
policy rejected B before call 16 without a scripted refusal. The repair
dispatches B, P and K to separate typed actions. The isolated test alone
supplies the original scripted F5 reply for 0294. The repaired case
matched all 21 calls and normal return.

Accounting is a join, not a claim of one green run. Keep the 108 previous
tile/exploration matches (identical policy objects); recheck the two
previous movement matches; include the repaired incident; then account
for 86 matches and four rejections from the 90-row continuation. The
197 matched rows cover 110 returns, 87 refusals and 5,390 calls.
The four 10C7 rows 6, 18, 22 and 26 are **input outside the contract**:
call 5, 0802:0716, writes four bytes at 225276, but the size output is
only [225276,225278). The second word reaches saved BP. Do not widen
the owner, clip the poke, or synthesize a frame. The block output is a
separate four-byte object at BP−6. The original four scripts are intact.

**Separate generated-success probes.** Four `bounded-success-v2` scripts
use the shared parameter generator, preserving parent seed, layout and
input ID, not the old error-path replies or writes. Each supplies a
two-byte unsigned size 0402h and a normalized pointer to a separately
declared seeded RAM block of that size. Check the two-byte header plus
four 256-byte source ranges, disjoint 1024-byte GEO destination and
2048-byte window, full release extent, and final ID at window +018A.
The original-only run checked actual output addresses and downstream
borrows and was sealed first. All four typed records agreed (40 calls).
No files were read by the scripted service, no copies or frees inferred.
These are additional fixtures, not passes for the rejected inputs.

### Private review inputs

Use the sealed private input set, not a source-rebuilt checker as a
stand-in for the linked library. SHA-256:

- Old ledger: `902b35adab52df044d53907bb7c7a6dee53d61c8080d55472fb2827b5ac4ebe9`
- Owner exclusions: `76fb11b072e8a8bedcf81de1ce55292174f5e1fea37189efaed37c42e24df98c`
- Pre-repair ON fixture product: `66d976442b526d9d7c929f06d9deb5cc70c3120a73a922219a8a0a2463b8d08b`
- Original-only record: `dfbdc864a6ae0e44c3d7dad06584dcfae3a29a9704a750bc2c3fa8cf8c9551b2`
- Repaired ON fixture product: `a9dc6ffd98f95baa7c8875a188ecba464305a65306518f23f391df34931db5fe`
- Seven-route events: `d98fe06a859563e972dea1df710dad0bcf45042219e08f99a31ea338f7742434`
- Shared generator: `c226b698442dc5c965be96e44f2abf446b893559b21aae98efcfbb2a338f0fd3`
- Generated original and typed records: `25c94caa2a5c9e85333dba5b978ff52ccda7789e9274fc43a0f2d30551302a4b`
- Pre-repair typed prefix: `3632b12a988536c21f84d7ecde014fb56adeb3e7027eb10a8a2ca95178655156`

For authorized reproduction only, use separate guarded processes and fresh
private output directories under ignored `resources/`. Set PYTHONPATH to
`tools/overlay:tests/recovered:tests/game/map` and supply the local DOS
media binding. `tests/game/map/bounded_gate.py record` takes an output
directory and `--exclude` with the screened ranges. Verify the resulting
`events.jsonl` and seal it before starting `compare` with a different output
directory, the same `--exclude`, `--reference` pointing to that record,
`--seal` its SHA-256 and `--library` the linked ON fixture product.
The default full comparison collects every difference before exiting
nonzero. The four over-owner rejections remain visible in `census.csv`;
`matches.jsonl` contains matches only. The private generated-probe runner
and generator are separately pinned and are not prerequisites for v1.
