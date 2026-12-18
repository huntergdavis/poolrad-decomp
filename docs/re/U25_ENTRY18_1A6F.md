# U25 entry 18, +1A6F — readable caller (zero credit)

`OVL_0025_1A6F` is the 596-byte, 191-instruction caller at GAME.OVR
unit 25, `[+1A6F,+1CC3)`, reachable via stub `002B:007A`. Its code
SHA-256 is `0c419930c203908e08a74a47f3e610cb0531a1abf30d4d7337f469de4471b737`.
`pr_u25_entry18_1a6f` is in `src/recovered/overlay_u25_entry18_1a6f.c`.
The Batch 16a lift is unchanged. No ledger, catalog, identity, or credit
changes.

## Caller and effects

The far entry takes one word; only its low byte is read. The caller
saves BP, reserves `1Eh` bytes, and returns with `RETF 2`. It sets
`DS:84D4`, sign-extends the mode byte into the current record's `+05CC`
word (record pointer at `DS:49D6`), and saves the template pointer from
`DS:5D92`. It walks the list headed by `DS:5D96`, follows links at
record `+0104`, compares each record's string with the template, and
clears `+010D` only for nonmatches.

A zero mode returns after marking. A nonzero mode calls the overlay
with a stack-local Pascal caption loaded from live `CS:1A65`. It
reloads the list head, follows it to the tail, and requests and copies
a `011Dh`-byte clone from the saved template. It sets the clone's marker
and other fields, clears its next and auxiliary links, writes the string
from live `CS:1A6A`, then appends it. Each auxiliary record from the
template's `+00C8` chain is allocated and copied as `003Fh` bytes.
The destination link at `+002A` points to the previous copy, so the
clone's auxiliary list is in reverse source order.

The model preserves ordered pair reads/writes, live far-pointer reloads,
register effects, flag-producing operations, and far-call frame writes.
The caller adds no nil-allocator, malformed-list, or replacement-callee
policy. VM call failures propagate without synthetic unwind. With a
nonzero VM budget, its list-loop headers consume steps in addition to
normal VM call accounting, but the readable body is not a per-instruction
step or budget replacement for the lift.

## Direct boundaries

All ten sites are far calls. The checker validates the original operands,
stub resolution, and normal return cleanup. A byte argument pushed via AX
retains the live high byte; StrLoad consumes the source pointer but leaves
the destination pointer for the overlay.

| Site | Dispatch key → target | RETF cleanup | Checker route |
| --- | --- | --- | --- |
| `+1AB3` | `0AF8:0C10` SYSTEM StrCmp | 8 | Original and existing VM body |
| `+1AEB` | `0AF8:0B0B` SYSTEM StrLoad | 4 | Original and existing VM body |
| `+1AF7` | `03E9:0034` → `OVL_03CE_01C8` | 8 | Scripted overlay boundary |
| `+1B31` | `0AF8:023F` SYSTEM GetMem | 2 | Scripted `DX:AX`, request `011Dh` |
| `+1B4A` | `0AF8:0A3F` SYSTEM Move | 10 | Original and existing VM body |
| `+1B75` | `0AF8:0B25` SYSTEM StrStore | 10 | Original and existing VM body |
| `+1C14` | `0AF8:023F` SYSTEM GetMem | 2 | Scripted `DX:AX`, request `003Fh` |
| `+1C39` | `0AF8:0A3F` SYSTEM Move | 10 | Original and existing VM body |
| `+1C69` | `0AF8:023F` SYSTEM GetMem | 2 | Scripted `DX:AX`, request `003Fh` |
| `+1C8E` | `0AF8:0A3F` SYSTEM Move | 10 | Original and existing VM body |

The production caller retains the lift's VM relocation and lookup keys;
registered models or the runtime fallback supply the callees. The oracle
intercepts the overlay at the relocated stub, including one case where
it replaces the list head. No overlay body, overlay-manager behavior,
file or device effects, or transitive callees are executed through that
boundary. GetMem is intercepted at all three sites, providing distinct
successful pointers with the verified cleanup. There is no heap state,
growth, allocation failure, error-tail or HeapError evidence.

## Reproduction and limits

With owner media under ignored `resources/`:

```sh
python3 -B tools/overlay/ovl0025_1a6f_readable_audit.py
python3 -B tools/overlay/verify_insn_vm.py \
    --manifest docs/re/vm_borland_rtl_manifest.json \
    --manifest docs/re/vm_batch16a_manifest.json --target-id OVL_0025_1A6F
```

The focused checker compares original bytes in Unicorn, the Batch 16a lift
and readable C in five constructed entry-to-return cases. It reaches
191/191 original instruction starts, 12/12 outcomes and all ten call sites
(31 boundary visits). It compares all CPU words including raw FLAGS, the
ordered call and stack records, and all 1 MiB of RAM. It also checks the
dirty flag, sign-extended mode, list markers and links, allocation-size
sequence, and unchanged EGA state in the C runs. The second command probes
the existing lift independently; it does not single-step the readable body.
The focused checker's `--compile-only` checks build/link without media.

These are finite, synthetic, ordinary-memory fixtures, not native gameplay,
aperture/device tests, wrapped-stack or alias edge coverage, full callee
closure, or strict credit. The bus-aware census row is only a source
classification.
