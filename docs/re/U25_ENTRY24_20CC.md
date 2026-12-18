# U25 entry 24, +20CC — readable caller (zero credit)

`OVL_0025_20CC` is the 329-byte, 130-instruction caller at GAME.OVR
unit 25, `[+20CC,+2215)`, reached through `002B:0098`.
The span SHA-256 is
`97548dbe39d1db32a5e4e048c68ef36d5049a1591890bb942ededc547806b5ad`.
`src/recovered/overlay_u25_entry24_20cc.c` implements
`pr_u25_entry24_20cc` without changing the Batch 16a lift or any ledger,
catalog, identity, or credit record.

## Caller contract

The original far arguments are a record pointer (offset, segment), then
a word amount. The caller saves BP, reserves `206h` bytes, and returns
with `RETF 6`. Record byte `+010C == 6` returns immediately after the
comparison. Otherwise the caller formats the zero-extended amount with
Str width zero and maximum length three.

The message starts with a live CS literal and the record's Pascal string.
The unsigned comparison of record byte `+011B` plus ten against the
amount chooses the suffix. The short path appends one literal; the long
path appends a literal, the formatted amount, and another literal. The
literal data at `CS:207E..20CB` remains in the caller's RAM, not in the C
source. StrLoad and StrCat retain the destination pointer on the stack;
StrStore consumes it with the final message pointer and 255-byte limit.

If `DS:5E25 > 16h`, the caller sets the row to `11h` and prompts with
another live CS literal. It sets `DS:5E24 = 26h`, passes the prompt flag
and message to the printer, then calls damage, clear, and load-pieces.
The damage call takes only the low byte of the amount (the pushed word
retains live AH). Load-pieces takes the live far pair at `DS:5D92/5D94`
after the clear returns. The model preserves live LES reloads, flag
effects, call frames, and residual stack bytes.

## Direct far boundaries

All 17 sites and nine targets are exercised. The normal RETF cleanup
widths below are checked against the original resident image. The caller
uses the same VM lookup and relocation keys as the lift. A non-OK
callee status is propagated without synthetic unwind.

| Site(s) | Target | Cleanup (bytes) | Oracle route |
| --- | --- | ---: | --- |
| `+20FA` | SYSTEM `0AF8:1366` Str | 12 | Original and existing VM body; also runs existing near helper `1254` |
| `+211C, +2151, +21AD` | SYSTEM `0AF8:0B0B` StrLoad | 4 | Original and existing VM body |
| `+2126, +2130, +215B, +2165, +2170, +217A` | SYSTEM `0AF8:0B98` StrCat | 4 | Original and existing VM body |
| `+213F, +2189` | SYSTEM `0AF8:0B25` StrStore | 10 | Original and existing VM body |
| `+21B2` | `0709:0BF5` prompt | 6 | Scripted |
| `+21DD` | `0709:0768` text-window printer | 16 | Scripted |
| `+21EC` | `00BA:2228` damage | 6 | Scripted |
| `+21FD` | `0709:0DD3` clear | 8 | Scripted, including a late pointer update |
| `+220A` | `00BA:0767` load pieces | 4 | Scripted; no through-return closure |

The five resident stand-ins compare their entries and apply matching
synthetic effects/returns on both sides. They do not execute the real
prompt/input, printer/device, damage/state, clear/device, or load-pieces
bodies or their transitive callees. In particular, the test of the caller
epilogue at `+220F` starts from a scripted `0767` return, not a real
`0767` through-return witness.

## Reproduction and limits

With owner media under ignored `resources/`:

```sh
python3 -B tools/overlay/ovl0025_20cc_readable_audit.py
python3 -B tools/overlay/verify_insn_vm.py \
    --manifest docs/re/vm_borland_rtl_manifest.json \
    --manifest docs/re/vm_batch16a_manifest.json --target-id OVL_0025_20CC
```

Five constructed entry-to-return cases compare original bytes in Unicorn,
the Batch 16a lift, and readable C. They cover the early return and both
message paths with and without the prompt, including equality at the
amount threshold, the row threshold, a capped string, and a high-bit
amount. Every run checks call-site CPU words/raw FLAGS, return and
argument words, final CPU and all 1 MiB of RAM. The C runs also check
unchanged EGA state. The focused checker requires 130/130 original
starts, 6/6 branch outcomes, and exactly 44 visits across all 17 sites and
nine targets; it also checks the strings and selected arguments at the
resident boundaries.

The second command independently probes the existing lift, not the
readable body. The focused checker's `--compile-only` mode checks linking
without media. The fixtures do not claim native gameplay, aperture/device
execution, alias or wrapped-stack coverage, actual resident through-return
closure, or readable per-instruction step/budget parity. The aperture
census row classifies the source only.
