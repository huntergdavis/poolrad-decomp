# U009E member-effect body +1656

One game-owned original, census row 577, enters at U009E:+1656 through
00B0:0084 or either same-unit direct call. Sheep Recall 364731 records
seven overlay far callers, two near callers, and the independently
owned member-effect replacement and append behavior. The body spans
U009E:[1656,173D), GAME.OVR [2C540,2C627), 231 bytes and 93 starts.
Its SHA-256 is `6fbc9894259b2fbe43f1529305dc80c62eadc9cb0e882b12cb12c39d8836d48b`.
The sole RETF 14h sits at +173A.

The model copies the Pascal message with real SYSTEM StrStore, writes
the live effect type to DS:6817 and composes real group 9 via +02FA.
It reads the post-group effect and option bytes. Rejection copies the
original unaffected message with real StrLoad and stops at entered
00BA:16EC. The accepted path uses real 00BA:2199 to find the same effect,
applies the original unsigned replacement decision, and composes +0026
release when needed and +0E52 append with real GetMem. An empty copied
message returns through RETF 14h. Otherwise it stops at entered 00BA:1FEB
with the original frame. The following +17E3 has not executed at that stop.

The +02FA and +0026 handler boundaries carry their original pending
state. The model requires loaded immutable bindings and uses the existing
dependency budgets. It neither executes overlay loading nor supplies
a host return for display or an indirect handler.

## Comparison scope

Researcher run 690 supplied 19 original ingress frames at the public
slot. A focused scratch comparison replays the original callers to
recover the actual frame, CPU and source message, then installs a loaded
U009E body with the existing group-checker relocation recipe. The
comparison fixture declares an empty party fallback, an empty initial
member sidecar, and a synthetic but real GetMem bump heap. These are
loaded-entry inputs, independent of any natural gameplay activation or
overlay-manager transition. Display closure and real hardware effects
are outside the proof. No strict or bounded credit is claimed.

All 19 captured-frame cases match at the entered +1FEB display edge.
Five directed cases add an empty-message outer return, rejection at
+16EC, a retained-node append, and two pending handler stops (one from
+02FA and one from +0026). Together they reach 91 of 93 body starts.
All 24 compare full 1 MiB RAM. The 22 return or display cases compare all
14 CPU words exactly. At each indirect handler stop the only CPU
difference is AF, set by the inherited DOSBox-X normal/386 SHL profile
and clear in the original-byte Unicorn run, as pinned in the +0160 and
+0026 contracts. No other bit is masked.

The display-return JMP at +16B5 and the clear call at +1732 remain
outside the slice. The separately reviewed +08C3 worker still stops
at the unloaded public stub.
