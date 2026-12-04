# U86 +1B11 Stinking Cloud

Census row 515, `OVL_0086_1B11`, is modeled by
`pr_u86_stinking_cloud_1b11_cpu` in
`src/recovered/overlay_u86_stinking_cloud_1b11_cpu.c`.
Spell ID 34 dispatches through DS:6C0C/6C0E and public stub 0096:00D9.
The original installer and native zero-arrival observations are recorded
in Sheep Recall passage 364104. The executable span is U86 [1B11h,1F35h),
GAME.OVR [28B29h,28F4Dh), with 1,060 bytes and 402 starts through
RETF +1F34. SHA-256
`32ace92d0cdef1da2d2a386fc0d7edc25f9f9eae13e2506c06edf18ca3f533e3`.

The per-instruction C translation uses the repository raw CPU emitter
with site-tagged far-call handling. It reads relocated call segments
and preserves the reached frame on a host stop, unexpected transfer,
or loop bound. Raw StrLoad is composed. The host supplies the other
callee outcomes, including allocation, map lookup, redraw, timing,
clear, display, and member handling. The replay obtains allocator,
map, redraw, delay and clear outcomes by executing loaded original
instructions. Display and member handling use explicit stack-only
returns, with RETF 0Ch and RETF 4 respectively.

Three fixtures use the retained owner checkpoint or its original-produced
occupied overlap derivative. They cover nil-head allocation, append,
non-overlap map updates, overlap without map changes, and zero and nonzero
member dispatch. They compare the caller through outer RETF, including
331 distinct caller starts, 40 ordered hosted call entries and three
original StrLoads. CPU and full flat RAM match at the end of each fixture.
At four member call entries, AF differs from raw Unicorn after the last
nonzero SHL and matches the pinned DOSBox-X last-writer comparator.
Every other compared CPU bit and all compared flat RAM match.

Writer run 351 and Researcher run 672 identify the private input receipts.
The replay uses synthetic entry frames, flat redraw and clear, and a frozen
BIOS delay input. It verifies caller effects under those boundaries.
Live activation, real member effects, actual display, continuous EGA state,
heap failure and unexercised overlap and rejected-tile variants remain
outside the verified scope.
