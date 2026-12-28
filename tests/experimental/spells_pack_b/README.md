# Step 5 spells — Pack B (experiment only)

B is the fixed 30-row sample (15 moved B1, 15 moved B2), with 856 registered
cases. It follows the two excluded pilots; it does not alter them. The
metadata-only `sample_lock.json` pins the retained sources and cases to
`c3b1be2533e32a5d320296dd36b0bd3317fdfba9` (tree
`c32ce15a144c5ce68c3dd07c9a366508b65647f8`). Prior pilot IDs were excluded
before ranking by `sha256("poolrad-spells-next60-v1:" + stable_id)`. The B ID
SHA-256 is `13812c0cf495779ce41e839c85bef2ecdcbb2dd78791dbf020e0afdd4fe846e6`.
The author sealed the C bodies before inspecting cases.

## What the types mean

- Callback identifiers, offsets in the bridge, and call resources come from
  the corresponding retained unit in the sample lock. The notice resource
  keys name source sites; no game text or media are copied.
- Record byte names which only have a tested offset, value range or role are
  deliberately narrow. In particular the payload at +3 is not a complete
  record type, the +31/+32 family is not a universal character flag, and
  byte pair selectors do not establish the broader effect meanings. The two
  callers with a second pointer do not automatically share a record type.
- The line model uses signed byte coordinates, a word-sized start/end tuple
  and the exact remaining-budget rules. Cell outputs not named by source are
  declared only as line-service exchange fields. Installation binds the
  stipulated effect slots while leaving slot 88 alone; none is activated.
- Each field exchange uses one typed C cell, not a guest RAM overlay.
  The bridge grants read/write width, index and object role, validates
  complete dirty destinations, and compares reference source and generation.
  A helper reply invalidates ordinary references; source-proven staged
  operands are recovered in a separate ticket. Ordered far pointer pushes
  commit the segment before rereading the offset. No production caller is
  registered, and no build or gameplay path is changed.

## Replaying and accepting

`replay.py` builds the exact retained unit and starts retained, original and
typed from separate fresh states. Supply the pinned repository, a reference
tree with those retained TUs, headers and original runner modules, the
metadata lock, private owned media through the existing runner configuration,
and an isolated scratch/result directory. Replay workers do not copy game
media or dump fixture data. Typed checks compare helper target/order/entry
and return bindings, each pending word, full RAM and prescribed outcomes.
Retained–original checks additionally include every captured CPU register
and flag. No masked RAM bytes. The entire sample is needed, not a subset.

Original per-case execution witnesses are separate from worker summaries.
Compare starts on completed cases to the independently decoded expected set;
derive exact stopped unions separately. The gate opens the pinned fixture
and verifies its original static decode and the staged-witness seal, and
recomputes pending extents from original helper SP, the entry layout and the
decoded prologue. This prevents the standalone summary from substituting a
truncated stop set, zeroed pending count, or fabricated common returning and
decoded start. The witness authority digest must come from the sealed
measured run, not the receipt being challenged. This is an integrity check,
not a signature or a claim that untrusted workers cannot fabricate execution.
Unsupported rows or lookups, reuse/staleness, missing workers, masks, dirty
scope violations and optimized Python all fail closed. Use serial workers
with the measured host bounds.

Proof remains bounded to the registered fixtures and shared deterministic
reply model, not the actual callees or live game behavior. Typed code is not
an oracle for incidental registers or FLAGS. This package grants no recovery
credit and requests no production integration.
