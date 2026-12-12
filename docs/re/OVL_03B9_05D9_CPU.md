# U3B9 entry 6 `+05D9`: two-slot portrait bitmap cache loader

`pr_u3b9_entry6_05d9_cpu` is the composed raw-CPU entry for
`OVL_03B9_05D9`. This is evidence only: no identity or strict-credit grant.

## Original body and composition

Pinned `GAME.OVR` unit `03B9h` starts at file offset `0x2E0CE`; entry-table
slot 6 is `+05D9` (far stub `03D0:003E`). Body `[05D9,0697)` is file span
`[0x2E6A7,0x2E765)`, 190 bytes, SHA-256
`298d7072584f24c9e18290f02df67ecd9638c8a87961d318d602866f6239b604`.
There are 80 instruction starts, six forward conditionals, eight direct far
calls, no back edges, and one `RETF 4` at `+0694`. The generator decodes the
pinned body; each far-call segment word is read from the relocated CPU image
at `site+3`. All eight words are listed in the unit's original fixup table.

| Site(s) | Original callee | Composed effect |
|---|---|---|
| `05F5` | `0AF8:1366` | SYSTEM `pr_system_str_1366` formats the selector as a width-zero decimal short string capped at one byte. |
| `061A`, `0663` | `0AF8:0B0B` | SYSTEM `pr_system_strload_0b0b` copies the slot-specific unit string into the local name buffer. |
| `0624`, `066D` | `0AF8:0B98` | SYSTEM `pr_system_strcat_0b98` appends the suffix to that name. |
| `0638`, `0681` | `0464:0111` | Credited `pr_r0464_load_0111_cpu` receives block ID, selector 0, flag 0, the name, and the corresponding bitmap slot. |
| `068C` | `0899:0104` | Credited `pr_r0899_idle_0104_cpu` handles the trailing keyboard/idle step, even if both requests skip. |

StrLoad and StrCat each clean up the source but retain the destination far
pointer. The latter still sits on the stack as the `0111` name argument; the
body pushes only the remaining five argument words. The outer entry takes
the low bytes at `[BP+8]` (first) and `[BP+6]` (second) after `PUSH BP`.

## Game ownership

The wrapper implements the game's portrait cache policy rather than generic
Pascal string or file behavior. It sources the archive suffix from `DS:5376`
(`src/recovered/overlay_u3b9_entry6_05d9_cpu.c:104`); the selector has a
verified game writer in `OVL_0036_002D`
([`docs/re/RES_0802_05CD_CPU.md:182`](RES_0802_05CD_CPU.md#L182)). The
`FFh` argument skips a slot. Otherwise `DS:6B00`/`DS:6B05` are the two
cache tags: a matching non-`FFh` tag suppresses the load, whereas an unset
or different tag triggers it (`src/recovered/overlay_u3b9_entry6_05d9_cpu.c:117–123,147–153`).
The corresponding game bitmap far slots are `DS:6B01`/`DS:6B06`
(`src/recovered/overlay_u3b9_entry6_05d9_cpu.c:141–144,171–174`;
[`docs/re/RES_0464_LOAD_0111_CPU.md:25`](RES_0464_LOAD_0111_CPU.md#L25)).
It sets each tag after its `0111` call returns, even for a zero-size
absent-file return (`src/recovered/overlay_u3b9_entry6_05d9_cpu.c:145–146,175–176`).

The original `PUSH CS; CALL` at `U3B9:+05BA/+05BB` is inside `+04F9`,
classified `game_evidenced`/`active_char`
([`docs/re/overlay_classification.csv:615`](overlay_classification.csv#L615));
`+05D9` itself is `game_evidenced` at line 616. The far ingress at
`U25:+052D` supplies the same two-byte request through `03D0:003E`
([`docs/re/U25_ENTRY7_0511.md:31`](U25_ENTRY7_0511.md#L31)); the mode-1
resident load route `00BA:+2822` passes `DS:49FD`/`DS:49FE` through the same
stub ([`docs/re/RESIDENT_LOAD_ROUTE_27D9.md:49,57`](RESIDENT_LOAD_ROUTE_27D9.md#L49)).
The three call sites were verified against the original unit or expanded
resident image. No caller is being promoted here.

## Accepted domain and differential evidence

The entry requires exactly 1 MiB of A20-off flat RAM, immutable code and
call bindings, `IP=05D9h`, and `CS`/`DS`/`SS` outside `9001h..AFFFh`.
All accessed storage is ordinary RAM; the EGA aperture is excluded.
`SS:SP` points at the outer far return. `RETF 4` consumes eight bytes, so the
ceiling is `FFF8h`. At either `0111` call its entry SP is the outer SP minus
`116h` (`2 + 102h + 4 + 0Ah + 4` bytes); the `0111` floor `09FAh`
([`docs/re/RES_0464_LOAD_0111_CPU.md:74–77`](RES_0464_LOAD_0111_CPU.md#L74))
puts the outer floor at `0B10h`. The helper `ovl03b9_05d9_sp_scan.py` lowers
only that outer floor and checks `0AF0h..0B1Fh` at unit stride. The highest
nested refusal was `0B0Fh` on both two-load modes and the both-absent path;
the both-skip path had none in the scanned interval. Callee environment and
execution limits remain those of the composed entries.

`ovl03b9_05d9_cpu_audit.py --unicorn` executes the unpatched original overlay
and loader-expanded resident bytes with their fixups and the shared synthetic
file/keyboard environment. It compared CPU14 with unmasked FLAGS, all
1,048,576 RAM bytes, file-service state and ordered logs, environment log, and
stop class. The checker asserts original `0111` call order, slot offsets and
block IDs against the fixtures and compares the candidate's load count.

Measured: **37/37** differential cases (**35 RETURN, 2 RUNERROR**),
**80/80** body starts, **12/12** conditional outcomes, 234 direct composed
calls (54 to `0111`), and **7/7** atomic domain refusals. Cases include the
16-way sentinel/hit/unset-miss/other-miss product, absent and present files,
replacement of two objects preloaded by original `05D9`, selector and block
ID extremes, first- and second-load heap exhaustion, initial FLAGS, odd SP,
and the accepted stack/segment boundaries. The two unit string prefixes
are read from the media at runtime, not kept in fixtures.

This is entry-level agreement over those fixtures, not native DOS capture,
natural game reachability, or EGA behavior. No `EXIT`, `CALLEE`, or `TRANSFER`
stop from `05D9` was observed; stop propagation is not separately proved here.
The audit does not independently trace every intermediate C callee frame.
