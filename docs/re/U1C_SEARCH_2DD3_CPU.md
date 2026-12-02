# Unit 0x1C +0x2DD3 search route

`OVL_001C_2DD3` is translated by `pr_u1c_search_2dd3_cpu` in
[src/recovered/overlay_u1c_search_2dd3_cpu.c](../../src/recovered/overlay_u1c_search_2dd3_cpu.c).
The search-key branch and PROGRAM selector 9 call this routine. The
existing caller models expose those calls as hooks.

| Original input or span | Evidence |
| --- | --- |
| GAME.OVR | SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| Unit 0x1C [0x2DD3, 0x2E10) | File offset 15129, 61 bytes, SHA-256 `2097c463a248c594fa9d715b4c46d24335343fb630be7c9106df9a9369ae147e` |

The routine clears SS:[BP-1], runs the script word at DS:[49E7] via
`+3171`, then passes the local by far pointer to U6A stub `0075:0025`.
A nonzero local calls `00BA:27D9` and then runs the current script word
at DS:[49E9]. Both paths call view stub `03CA:0025`, clear DS:[557D],
and return with `RETF`.

The model passes each callee its original stack frame in shared A20-off
RAM. The host supplies loaded segments and callee effects. Strict C11
compile and link passed. Twelve original-byte comparisons under 16-bit
Unicorn with synthetic callees matched full RAM, CPU state and ordered
callee entries on both branches, including DS retargeting and a change
to the second script word. This check stops at the callee boundaries;
it does not establish end-to-end saved-game reachability.
