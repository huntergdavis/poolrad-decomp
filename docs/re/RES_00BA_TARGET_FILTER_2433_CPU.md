# Resident target filter at 00BA:2433

`pr_res_00ba_target_filter_2433_cpu` models the loaded resident entry
`RES_IMAGE_02FD3` / `RES_00BA_2433` (census entry 711, CSV line 712).
A far character pointer and a byte-valued range word enter on the stack.
AL gives the number of accepted entries, and `RETF 6` removes the arguments.

Original `00BA:[2433,255B)` occupies expanded image `[02FD3,030FB)` and
`START.EXE [03097,031BF)`. The 296-byte span has 114 instruction starts
and ends with `RETF 6` at +2558. SHA-256
`20fc9f643e4b8ada45ed124a058574d5195d86a632beba034b2697ae63ce41eb`.
Sheep Recall 355635 records 14 relocation-backed callers in 12 parents
and the original game-specific character filtering and slot publication.

The model calls the raw U3C6 slot getters, U3C2 +0909 candidate builder,
resident +23B7 field predicate, and SYSTEM +1685 Move on the same CPU and
RAM. It makes no synthetic callee return. The candidate loop rereads the
source character and candidate slot, compacts matching three-byte records,
and publishes slot IDs through DS:6DE4. Loaded far stubs must resolve to
the expected entry offsets. The actual reached C dependency guards apply.

The contract uses immutable loaded code and bindings, ordinary flat
A20-off RAM, and an initially unwrapped frame with SP 00B0h..FFF6h.
The shared raw dependencies require the bound U3C6 +0000 segment and
compatible getter, builder, field and runtime frames. Synchronous use and
separate CPU storage are required. Every admitted outer back-edge counts
against a caller budget, and each dependency gets its own allowance.
ARGUMENT rejects an invalid entry or outer stub without mutation. CALLEE
preserves the reached dependency stop, and TRANSFER preserves an unexpected
return. Defensive stops have no original-behavior claim without a matching
oracle case. Caller flag logic follows the tested Unicorn profile. The
model does not claim natural activation, overlay loading, native timing,
arbitrary aliases, or aperture effects.

The focused differential builds the public C function and its actual
dependency closure with strict C11. It starts the original bytes in
Unicorn with generated records, original dependency bytes and loaded
far-JMP stubs. It compares all fourteen CPU words and 1 MiB RAM through
the outer return with no masks. No original media bytes are checked in.

The focused run passed 32 exact outer returns at four stack offsets
(00B0h, F000h, F001h and FFF6h), covering all 114 target instruction
starts. It reached each of the three getter sites and the builder site
32 times, the field test 60 times, and Move 16 times. The fixtures include
no initial candidates, all rejected, retained entries, and two retained
entries with compaction and slot publication.

The paired checker is `tools/overlay/res00ba_target_filter_2433_cpu_audit.py`.
Run it with no arguments for the differential or with `--compile-only`
for a media-free strict build.
