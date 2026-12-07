# U0086 spell worker +08C3

The independent far entry is U0086:[08C3,0A7E), 443 bytes at GAME.OVR file offset
162011, SHA-256 `8ae339436edc8e6222d45e61726a556696ae736e497a2b0da59369178791e436`.
The catalog and Researcher run 690 identify 33 direct callers. Sheep Recall
363410 records the ingress and extent. The body ends with RETF 0Eh at +0A7B.
The entry stack contains return IP and CS, the far Pascal-string pointer,
four option words, and the spell ID word.

The raw CPU model executes SYSTEM StrStore, updates DS:6819 from the option
bytes, and checks the live target count at DS:6C94. A nonempty list uses the
explicit level byte or real 00BA:26C2, then latches the count and walks far
pointers at DS:6C95. It reads spell record fields in instruction order and
preserves the full stack words and the copied message. Empty-list returns
preserve the first DS:6819 write. The completed nonempty walk clears it.
The flat 1 MiB profile assumes immutable code and ordinary stack and data.
The model caps target visits at 255, the nominal byte count.

The model invokes the recovered +07D6 roll helper where reached. The helper's
opt-in API preserves the actual far frame at an unloaded `00B0:0048` dice stub
and stops before INT 3F. Its existing API keeps the previous unloaded-stub
rejection. Already-loaded dice can follow the existing C composition under
its own contract. The worker stops after entering the far destinations at
+098D (U009E:+0D63), +09AD (resident +0BB8), +0A0C (U009E slot +007F) or
+0A63 (U009E:+1656). The +09BB and +09D7 calls lie beyond the +09AD stop.

## Focused original-byte evidence

Researcher run 690 supplied the original installer-derived fixtures and
owner media pins. A scratch adapter snapshots the original worker ingress
and compares C at the worker's matching return or far boundary. The 108
fixtures span 27 installed IDs, 16 callers, and four list layouts. All
matched 14 CPU words including unmasked FLAGS and the full 1 MiB of RAM:

| Result | Cases |
| --- | ---: |
| Worker returned to its original caller | 82 |
| +0A63, U009E:+1656 pending | 19 |
| +098D, U009E:+0D63 pending | 6 |
| +07D6 entered unloaded U009E dice slot | 1 |

The 82 include the non-null Knock return. The pending comparisons include
all original far-frame words. Full effect application, the loader's INT 3F
transition, post-boundary return state, the unexercised +09AD/+0A0C paths,
and natural gameplay activation remain outside this evidence. This slice
carries no strict or bounded accounting change.
