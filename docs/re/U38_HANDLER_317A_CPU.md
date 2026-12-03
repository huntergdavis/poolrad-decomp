# U38 +0x317A type-17h sidecar removal

`pr_u38_handler_317a_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 115, next after +30A5 in corrected #1019
order (audit 7138557725, correction 7138832812). The original
U38 +31A2 installer writes `0041:025F` to U9E dispatch slot 137
at `DS:6A4Ch`. This entry removes a game-specific character sidecar.
The historical ownership ledger labels the entry unresolved. The
older callback wrapper at `2c529c5cc861c546962b69a11ac3f6def04e2f12`
remains on its separate branch. This implementation composes the
raw release model from main.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [317Ah,319Bh), file offset 73173 | `6fea300fcdcd481e8db60540c7d32abbbf2d0102b2c806648b05a086782788ad` |

The unique 33-byte caller has one fixup at +3195 and returns with
RETF 0Ah. A zero low mode byte skips release. Otherwise it passes
the live member pointer, a type word with low byte 17h, and a nil
item through U9E :002A to raw +0026. The raw model looks up and
releases the matching sidecar or stops at pending dispatch with
the original frame still live, before the indirect call at +001Eh.

The model uses flat A20-off RAM, immutable loaded code, and
stack-contained return pairs. The actual +0026 entry SP is caller
entry SP minus 10h modulo 64 KiB and inherits 0040h..FFF2h.
Caller binding and nested stops preserve reached CPU and RAM.
The pending handler and live gameplay reachability remain outside
the verified slice.

Twenty-five comparisons with the pinned original caller, release,
dispatcher prefix, and FreeMem bodies reached all 15 caller starts.
CPU14 and full RAM matched with two inherited AF-only differences
at pending dispatch. Cases included both reached SP limits and their
adjacent stops, list and heap budgets, loaded bindings, odd SP and
A20 wrap. Sibling +30A5 and +2F57 passed 52 comparisons, and the
existing U9E +0026 CTest passed.
