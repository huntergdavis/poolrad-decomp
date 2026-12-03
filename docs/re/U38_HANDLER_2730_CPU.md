# U38 +0x2730 slot 99 handler

`pr_u38_handler_2730_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 83. U9E dispatch slot 99 at DS:[69B4h] maps
through `0041:01BF`. The registry counts the stub and body as one game
callable. It follows +2610 in the corrected #1019 missing list.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x2730,0x27D9), file offset 70539 | `4fa5b62c39592ed0c42bdd7b11c9207783a62a170354af5a0ac3991752e3c83f` |

The unique 169-byte body has 61 instruction starts. Its four segment
fixups at +278E, +27A6, +27B5 and +27D1 bind the U9E stubs :008E,
:0048, :0052 and :002A. Actor kind 4 supplies probe amount 6.
Kind 5 supplies six minus the sidecar rank when rank is below six.
A nonzero amount probes :008E. On a nonzero probe result, the
body rolls one four-sided die, appends type 5Fh with the roll
plus one, clears byte +4 through the first pointer and passes the
live pointer operands to removal with type 63h. The outer epilogue
uses RETF 0Ah.

The :008E stub for +1869 uses a synthetic host with the original frame
and RETF 6. Dice +0DE3, append +0E52 and removal +0026 compose the
existing raw models. Their limits remain in force, including actual
reached +0026 SP 0040h..FFF2h after any host frame changes. Removal
stops before its dynamic handler call. Flat 1 MiB A20-off RAM,
separate state, immutable code and stack-contained reached IP/CS pairs
are required. Original probe effects and live gameplay reachability
remain unverified.

Twenty-seven pinned original-byte comparisons reached all 61 caller
instruction starts. They matched full RAM, reached host frames and
CPU14, with one inherited AF-only difference at the removal dispatcher
boundary (DOSBox-X normal/386 SHL profile versus Unicorn). Cases cover
kind and rank gates, removal of head or tail, nil search, an alias that
changes the removal pointer, relocated frames, and actual removal
entry SP 0040h and 003Fh. The +23EC shared-dice regression passed 24
comparisons with exact flags.
