# U25 entry 8, +054E — readable caller (zero credit)

`OVL_0025_054E` (`002B:0048`) is the 353-byte, 124-instruction caller at
GAME.OVR unit 25, `[+054E,+06AF)`. The body digest is
`176b070b0b8969975f2f30126aa7c2bbe61a19b7262ad9a583705f8d40e7d844`.
`src/recovered/overlay_u25_entry8_054e.c` adds `pr_u25_entry8_054e`; the
Batch 16a lift remains unchanged. No credit, ledger, identity, or VM
catalog changes.

## Behavior and ABI

The far entry takes five words: the offset and segment of two state bytes,
then three byte arguments stored in word slots. The caller saves BP, reserves
16 local bytes and returns with `RETF 0Ah`. It first refreshes an established
primary state if the secondary state is unset. It then services the primary
state if the secondary is still unset, optionally clearing a pending refresh,
preparing display state, and choosing the display argument based on
`DS:49FA`. The low byte of (entry mode + 1) lives at `SS:[BP-9]`; AX itself
is not truncated until a subsequent AL write.

The secondary section checks the existing state byte and compares the last
byte zero-extended against the record **word** at offset `+05C2`. The mode,
display, lock and enable tests gate the update. On update it records the low
byte and marks the secondary state dirty; the word value `00FFh` takes the
second text/setup path, otherwise it calls the same-unit `+0511` helper.
The code preserves live LES reloads, CMP/XOR/INC flags, AH on AL-only writes,
ordered memory effects, and dead stack words. The two Pascal strings start
before the entry at `CS:0544` and `CS:054A`; the caller reads them through
StrLoad on the live bus, not through compiled-in text.

## Direct callee boundaries

| Call site(s) | Dispatch key → target | Frame and checker behavior |
| --- | --- | --- |
| `+0567, +0594` | `03CA:0025` → `OVL_03B4_016D` | Far, cleanup 0; scripted overlay return |
| `+05A3, +0652` | `0AF8:0B0B` → SYSTEM StrLoad | Far, cleanup 4; actual original and existing VM body. SS-local destination pointer remains on stack |
| `+05B4, +0663` | `03D0:002A` → `OVL_03B9_00A2` | Far, cleanup 12, including the retained destination; scripted overlay return |
| `+05D5, +05E4` | `03D0:0043` → `OVL_03B9_0708` | Far, cleanup 6; scripted overlay return |
| `+0683` | `03D0:0025` → `OVL_03B9_0000` | Far, cleanup 10; scripted overlay return |
| `+0699` | `0025:0511` → `OVL_0025_0511` | `PUSH CS; CALL near`, callee returns far with cleanup 4; scripted overlay return |

The production caller uses normal VM dispatch and the same relocation
and unmapped-call contract as the lift. A binding or fallback is responsible
for any external execution not supplied by the registry, including resolving
overlay stub keys; a non-OK call status is propagated with no synthetic unwind.
The checker intercepts far overlays at the relocated stub, and the near
overlay at its same-unit entry. It does not claim to model their effects.
The readable function is not an instruction-step or instruction-budget
replacement for the lift; it preserves IP at calls, stops from calls, and
the final far return under the stated ABI.

## Reproduction

With owner media under ignored `resources/`:

```sh
python3 -B tools/overlay/ovl0025_054e_readable_audit.py
python3 -B tools/overlay/verify_insn_vm.py \
  --manifest docs/re/vm_borland_rtl_manifest.json \
  --manifest docs/re/vm_batch16a_manifest.json --target-id OVL_0025_054E
```

The focused checker verifies the caller span and direct operands, stub
resolutions and callee RETF widths. Nine constructed entry-to-return cases
compare the original bytes in Unicorn, the Batch 16a lift, and readable C.
They reach 124/124 original starts, 26/26 conditional branch outcomes and
all ten call sites (26 boundary visits). Each boundary compares all CPU words
including raw FLAGS, return words and argument words; final comparisons
include all 1 MiB of RAM and all CPU words. The C runs also check unchanged
EGA state. The fixtures include a callee replacing the state-pointer offset,
a byte argument of FFh, and record words 00FFh and 01FFh. The second command
independently probes the existing lift, not the readable rewrite
([Batch 16a](BATCH16A_VM_INSN.md)). The focused checker's
`--compile-only` mode exercises media-free build/link only.

The whole-function evidence uses synthetic state with the real StrLoad body
and identical scripted overlay boundaries. No fixture points into the EGA
aperture; the bus-aware census row is a source classification, not aperture
evidence. This is not native gameplay, an overlay-manager test, a device-path
test, full callee closure, or strict credit.
