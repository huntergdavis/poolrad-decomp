# Map dispatchers: private comparison boundaries

The original readable handlers, registrations, stored inputs, public ABI,
caller routing and attribution stay in place. The two new flat C files are
not production build roots. Their private interface is `src/game/map/dispatch.h`.
The policies own the decisions and effect order; the adapters under
`tests/game/map` own addresses, registers, call frames and arithmetic
residue. Operations for the reached path must be supplied. A failed
service stops there, without discarding its partial effects or unwinding
a machine frame. The optional byte-comparison observer records arithmetic
effects, not a branch decision.

## Caller boundary

The overlay stub mapping and fixup-backed far CALL scan give the following
direct sites in OVL_001C_32F8. A relative CALL scan within unit 0068 found
no additional direct entry. See the [key](U_MIXED_7B5_IDENTITIES.md) and
[movement](U_MIXED_7B7_IDENTITIES.md) identities.

| Entry | Stub | CALL → resume | Retained continuation |
| --- | --- | --- | --- |
| OVL_0068_0989 | 0072:002A | 3395 → 339A, 3433 → 3438 | Store AL at BP−1, copy the live pointer at DS:5D92 to DS:4436. |
| OVL_0068_0D6D | 0072:0025 | 348D → 3492 | Call 03CA:0025, then compare saved coordinates with party coordinates. |

Static calls are not dynamic recordings. No closure over indirect entries,
alternate overlays, actual callers' stack layouts or all continuations.
An AL store is not proof that AH, flags or other state is dead.

## Exploration keys, [0989,0D4C)

`exploration_keys.c` clears window-1 word +0592 before selecting a loop.
Mode 1 uses grid commands. Modes 2–4 draw three banners if the previous
mode is below 2, then use tile commands. The selected loop persists across
service calls; display can change the done byte before the next test.
There is no policy iteration cap. The host controls input and refusals.

* Normal A is grid-only and gated by window-0 word +01F6. C has a member
  busy check only on the grid. V passes a local address, E sets done,
  S toggles bit 0 of +0594, L sets bit 1 before calling the clock and
  copies the **post-call** word at 49E5 to 49ED before setting done.
* Extended grid H calls 068D at 0AB2, then sets done. P/K/M rotate by
  4/6/2 modulo eight using a widened sum; K/M call the sound service
  first. Reload party arguments for the wall query and again for drawing.
  Tile H/M/P/K set facing to 0/2/4/6. Unrecognized extended keys call
  the fallback and member services; the tile path then resets done.
* Copy the live mode to the previous mode before the optional message
  clear. **No prompt** outside modes 1–4 does not imply a zero return.
  The adapter supplies a defined saved byte (SS:BP−3), read after that
  last possible callback. The frame copies it through BP−1 to AL. Directed
  inactive cases return A7 unchanged or 6B after the service writes it.
  With SS:SP = E000:8000 and the counter at E000:7FF9/7FFA/7FFB, the
  initial word clear leaves A7 / clears the high byte containing the key /
  clears the low byte containing the key. The last two return zero.

The [portable reference](U68_ENTRY2_UP_SLICE.md) is **only extended Up**.
2,560 comparisons share the retained 068D preflight, varying X, exit flag
and prompt/input/display/exit refusals, including mode changes. Compare
hook order, success, output and window/selector/flag effects. The 129,024
inactive controls (252 selectors × 256 saved bytes × two exit arms) are
independent assertions, not additional host-reference or stored cases.

## Movement and obstacles, [0D6D,10A7)

`movement_menu.c` initializes the live result byte before reading mode.
For modes 1–4 an unsigned window-1 +0592 value at least 00FF is cleared
and bypasses movement **and** display. Otherwise modes 2–4 call 0818
(1066 → 1069); mode 1 queries 0350. Field 1 sets the result; 2 and 3
enter different menu blocks. Other field values fall through to the live
result test. Inactive modes go straight to cleanup.

* Read the B, P and K gates in order. P requests 0236(6); K uses
  05EE(1F) with **both** result words for field 2, 0236(5) for field 3.
  Append the end part even if no other part was offered. The string
  comparison service's **returned ZF** decides whether to call 0000
  instead of prompting. Neither an option count nor AL is the predicate.
  The directed tests cross both ZF states with zero/nonzero AX in both
  menus. The DX-only witness stops at the load with return address 0E2F;
  the subsequent append has return address 0E39.
* Dispatch the actual reply, without rechecking offers. B calls 0294
  (0ECA/1009); K calls 0648 (0EE4/1021); P calls 04DF (0ED7) only
  for field 2. Store their returned AL. Field-3 P disables the P gate
  instead. A nonzero live result calls 073B (102E → 1031); otherwise
  call the blocked service. Display follows both and the tile step.
* Finish the buffer, release the two records in order, then and only
  then write FF to both markers. The synthetic counter at E000:7FFE
  sees the saved BP rather than the seeded zero: the clear path skips
  the field query and changes the popped BP. At 7FF8 the query runs.
  Neither this nor the key overlap establishes gameplay reachability.

The [bounded portable entry](U68_ENTRY1.md) supplies a separate reference:
137,472 comparisons, including 998 fallible 073B refusals with a partial
coordinate effect. Compare ordered call IDs, synthetic Pascal message
bytes (including truncation), block, result, counter, gates, markers and
coordinate. Covers every selector and all counter words in modes 1 and 4,
plus generated gates, availability, key and result combinations. The host
uses synthetic literals and retained field queries, not a DOS string
runtime. Host argument guards and all possible hook mutations are not
claimed as policy behavior.

## Reproduction and limits

From the repository root, with a fresh scratch directory:

```sh
sh tests/game/map/dispatch.sh "$scratch"
# With the existing verified local DOS inputs:
sh tests/game/map/dispatch.sh "$scratch" --original
```

| Entry | Stored (stops) | Refused sites | Returning original starts | Directed (stops; splits) | C-only transfers |
| --- | ---: | ---: | ---: | ---: | ---: |
| 0989 | 138 (69) | 36 | 374/374 | 32 (9; 11) | 15 |
| 0D6D | 136 (46) | 46 | 350/350 | 35 (10; 10) | 39 |

For each stored case the retained handler and both typed frames independently
match one pinned original trace. Check ordered target, all 14 words including
AH and unmasked FLAGS, and all 1 MiB at each call and exit, plus return or
stop status. No comparator mask. The arithmetic residue around division
is an observed emulator convention, not a general definition of CPU flags.
Every observed call site also has a refusal. Near calls use PUSH CS and
report segment zero. The checker injects replies; **none** of the original
callee bodies, including 068D, 0350, door actions, steps, clock, input,
string or display services, are thereby established. Scratch registers,
FLAGS and selected memory can change. A stop takes no reply.

Directed cases are additional test inputs only. Compare the physical
frame to the original and separately the offset-wrapped callback frame
to the retained handler. Preserve [the two addressing rules](MAP_BOUNDED_FOUR.md):
saved BP at SP=0001, RETF at FFFD/FFFE/FFFF (FFFC control), and window
+0592 at FFFF distinguish them for both routines. Stop at the first
call for crossing pushes: six words for keys (SP=003F..0049 odd), five
for movement (012F..0137 odd), then one noncrossing control each.
No crossing-stub return is inferred. Separately corrupt BP, CS or IP at
each accepted call of the first directed trace, checking C transfer
status and preserved state. Invalid IP, short RAM and missing callback
are C-only entry checks. The directed C trace recorder limits calls to 20.

[Batch16b](BATCH16B_VM_INSN.md) instruction probes belong to the retained
VM only, not to these policies. No general access-order, alias, device,
interrupt, stack, eventual termination or composed-route equivalence.
The [query counterexamples](MAP_TYPED_QUERIES.md), including #2439's
saved-BP hazard, and the [step](MAP_STEP_PAIR.md) and
[door](MAP_LOADER_BASH.md) limits remain. No production substitution,
credit, catalogue or readiness change.
