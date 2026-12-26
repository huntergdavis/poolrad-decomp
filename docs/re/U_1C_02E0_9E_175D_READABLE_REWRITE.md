# Structured DOS16 C for LOAD CHARACTER and healing

These are rewrites of existing credited C, not new routines, identities or credit. Gemini Helium wrote the original C. A gpt-6.2-sol lane wrote the structured replacements.

Two Claude models then compared the whole of each replacement with every original instruction (+02E0h to +03B3h, 70 instructions; +175Dh to +1845h, 82 instructions), in separate sessions and without the other's report: claude-opus-5-5 (`a-rw2`, 2026-12-26T16:12Z) and claude-opus-5-6 (`b-rw2`, 2026-12-26T16:16Z). Each copy held two planted errors, one per routine; both readers found both and no other difference. Both also judged the C readable: written by hand, structured, tests on values.

| Routine | Registered source | Original range (unchanged) | Prior credit evidence |
| --- | --- | --- | --- |
| `OVL_001C_02E0` | [overlay_u1c_handler_02e0_dos16.c](../../src/recovered/overlay_u1c_handler_02e0_dos16.c) | Unit `001Ch` `[02E0h,03B4h)`, 212 bytes, 70 instruction starts | [Helium packet 2](U_MIXED_HELIUM_2_IDENTITIES.md) |
| `OVL_009E_175D` | [overlay_u9e_handler_175d_dos16.c](../../src/recovered/overlay_u9e_handler_175d_dos16.c) | Unit `009Eh` `[175Dh,1848h)`, 235 bytes, 82 instruction starts | [Helium packet 1](U_MIXED_HELIUM_1_IDENTITIES.md) |

## What changed

- **LOAD CHARACTER:** the list walk exits on the unsigned index and count or on a nil link, with `OR` still updating AX and FLAGS. The refresh helper short-circuits on the three byte tests in order, so each early return exposes the original comparison's flags. The selected segment is compared before the offset; the offset is not read on the unequal-segment path. The index is read again after the link writes; the selected pointer is read again after the refresh call, with its segment pushed first. All nine former local flag predicates now test values.
- **Healing:** separate helpers check whether to apply the heal, add and cap the byte value, and update status and notify if needed. Refused calls still return without an epilogue; an ineligible heal still reaches the ordinary result-byte load. The cap comparison reads the byte back after the write, and the status is reloaded after a possible status write. Every former character pointer reload still goes through the frame, including the reload after the cap store and the reloads around the status store. Nine local flag predicates now test values and the three `goto finish` exits are gone. The membership call at `+1775h` returns its answer in ZF: the call helper's boolean reports delivery, not membership, so the single test of callback-returned ZF remains.

The wrappers, fixture registration, return cleanup, and shared DOS16 helpers are unchanged. The CMP/OR writes remain at their original semantic points even when the C branch tests values, because the whole FLAGS word can be visible at the next outside boundary.

## Compatibility checks

| Routine | Stored cases | Instructions | Refused sites | Returning access cases | Differing width / order cases | Identical old/new ordered events | Optimized old/new |
| --- | ---: | ---: | ---: | ---: | --- | ---: | --- |
| `OVL_001C_02E0` | 51 | 70 | 4 | 47 | 0 / 0 | 10608 | `DIFF` |
| `OVL_009E_175D` | 53 | 82 | 3 | 50 | 0 / 0 | 2140 | `DIFF` |

All stored cases passed the registered original-byte checker, GCC `-O0`, and Clang `-O2` (Zig clang driver targeting Linux). The CTest DOS16 smoke passed with 30,251 checks and zero failures. The evaluation-order scan reported 0 candidate sites in the rewritten bodies. The registered checks compare registers, FLAGS, RAM, and call sequence at each outside boundary and return.

The width observer compares whole-case byte sets; the order observer compares sets on each side of an outside call. The separate old/new trace compares the ordered guest-byte or guest-word operations (address and value) and call markers, including stopped cases, with each run also passing the original-byte boundary comparison. It does not claim an identical host access trace or replace the original oracle.

The optimized comparison uses the `equiv.py` model with its current-header adapter, GCC 15.2.0, and helper SHA-256 `a1c6eda790340980dbc34ad89400dc5ffb46e2f1c0e6e79313f796cfec338117`: it force-inlines the helpers and uses opaque RAM and FLAGS operations, comparing normalized SSA and data directives. `SAME` is a positive result in that model; `DIFF` is not a behavioral failure or an equivalence proof. In particular the model does not infer the relationship between an opaque FLAGS value and the operands given to CMP.

## Single-change sweep

The serial `rows16.py` sweep used GCC `-O0` with the current checker adapter. It mutates numeric literals, conditions and simple statements in the rewritten C; it is not a coverage measurement. The unchanged baseline is excluded from the totals.

| Routine | Changes | Detected | Did not compile | Survived | CPU limit | Grounds after follow-up |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `OVL_001C_02E0` | 112 | 100 | 5 | 7 | 0 | 7 / 7 |
| `OVL_009E_175D` | 107 | 96 | 3 | 8 | 0 | 8 / 8 |

A timeout alone is not a result about nontermination. The per-mutation sources and exact early-boundary/cycle details are retained in the local receipts.

### OVL_001C_02E0

| Mutation / C line | Kind | Ground | Reason |
| --- | --- | --- | --- |
| n13 / L43 | const+1 | reason | Only the initial CMP's FLAGS change; the decision uses count itself. Either the loop CMP or the exit link OR replaces all arithmetic flags before a use or outside boundary. |
| n61 / L43 | remove | same-code | Matching normalized optimized output and data directives under the current header. |
| n62 / L49 | remove | same-code | Matching normalized optimized output and data directives under the current header. |
| n63 / L50 | remove | reason | The loop has no calls and writes only SS:[BP-4..BP-1] (the link) and SS:[BP-7] (the index), not SS:[BP-6] (the count). The initial count read supplies the same byte on every iteration; the reload is kept to match the DOS access sequence. |
| n64 / L51 | remove | reason | The unsigned bound uses the captured index/count values. Either the inner or outer link OR replaces all arithmetic flags before a use or outside boundary. |
| n70 / L63 | remove | reason | The two preceding words are written to SS:[BP-4..BP-1], which cannot overlap the index at SS:[BP-7], even with 16-bit wrapping. No call occurs between the first index read and INC. The second read is deliberately retained for access order. |
| n104 / L147 | remove | reason | DX holds the head's high word initially, or the last next-link high word after an advance. That word was written to the frame link high slot, and neither the loop exit checks nor the preceding writes to other slots can change that word or DX. The reload is retained to mirror the original. |

### OVL_009E_175D

| Mutation / C line | Kind | Ground | Reason |
| --- | --- | --- | --- |
| n20 / L113 | const+1 | same-code | Matching normalized optimized output and data directives under the current header. |
| n53 / L36 | remove | reason | At all three calls to write_character_byte, the preceding character-byte read loaded the same frame pointer. No RAM writes or intervening calls occur between that read and the helper. The omitted load preserves ES:DI even if the previous write elsewhere changed the frame pointer; this reload is retained to match the original accesses. |
| n57 / L50 | remove | reason | The cap comparison and branch use the captured byte. The next use of AX for an outside argument comes after AL is loaded with 32h; on the direct healing arm AL is loaded with the amount before any use. The pointer-argument pushes do not use AX. |
| n72 / L90 | remove | same-code | Matching normalized optimized output and data directives under the current header. |
| n75 / L96 | remove | reason | The cap decision uses the reread byte directly, not AL. On clipping, AL is reloaded from the cap before the store. Otherwise the status operations use separate values and overwrite AL with 4Eh before a notification call or with the result byte before return. This does not assume the prior write could not alias the frame pointer. |
| n76 / L98 | remove | reason | The clipping decision uses the reread byte and cap. Pointer reloads and a possible cap write consume no FLAGS, and update_status_after_healing replaces all arithmetic flags at the first guard CMP before any flag use or outside boundary. |
| n80 / L113 | remove | reason | Removing the status-5 CMP leaves the byte predicate and optional write unchanged. The following status-4 CMP replaces all arithmetic flags before a use or outside boundary. |
| n83 / L123 | remove | reason | On mode 5, CMP 5,5 would leave the same arithmetic flags as the preceding equal status-4 CMP (4,4). Otherwise the notification path replaces all arithmetic flags with XOR before the outside call; its leading pushes and pointer reads do not consume those flags. |

## Limits

No live gameplay, exhaustive inputs, or replacement behavior of the outside callees was verified. No count, credit, or identity record was changed. The two readings are static comparisons, not PR verdicts.
