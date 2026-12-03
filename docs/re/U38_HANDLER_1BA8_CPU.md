# U38 +0x1BA8 slot 82 handler

`pr_u38_handler_1ba8_cpu` in `src/recovered/overlay_u38_handler_176f_cpu.c`
models U38 public entry 68. U9E dispatch slot 82 at DS:[6970] maps
through `0041:0174`. The registry identifies a distinct game-evidenced
party callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x1BA8,0x1C8D), file offset 67587 | `b9c8e02ab99754575487bd7a3231c91f6ea3f21e9c226beb9f157c972058ac64` |
| Pascal literal [0x1B91,0x1BA8) | `d82983ed48a6e9a0e7fc2dc85ea64a0c850df02d27f913eb19710351c7d00a5a` |

The body occurs once and has 229 executable bytes, 86 instruction
starts, and six far-call segment fixups. The following 32 data bytes
end at the next public entry, +0x1CAD. The wrapper traverses the live
list at DS:[5D96/5D98] via record +104h/+106h. It first releases item
type 52h through U9E :002A/+0026, including on unmarked records. On
marked records whose +10Eh matches the resident +23B7 result, the
selector adds one for DS:[6814h + sign-extended +10Eh] at least 6 and
two for record byte +2Eh equal to 7. U9E :0043 supplies a result byte.
The wrapper rolls 1d4 through :0048/+0DE3, copies the literal through
SYSTEM StrLoad, and invokes :0084 with the roll and saved result. A
nil link restores BP/SP and returns with RETF 0Ah.

Flat A20-off RAM, immutable relocated code and literals, and
nonwrapping reached return IP/CS pairs are required. With balanced
calls, release entry SP is outer SP minus 2Eh and resident entry SP
is outer SP minus 28h, modulo 64 KiB. The inherited windows apply to
actual reached SP, including after host frame changes. Release +0026
accepts [0040h,FFF2h] and resident +23B7 accepts [0004h,FFF8h].
Release and dice use their existing raw limits and stop states.
A release pending indirect dispatch stops at U9E +001E. A rejected
loaded release or dice stub stops at the caller site with arguments
stacked. The outer budget stops before releasing the next non-null
record at +1BC6. U9E :0043 and :0084 effects and live gameplay
reachability remain unverified.

Twenty-nine Unicorn comparisons matched CPU14, full 1 MiB RAM, and
ordered host frames, reaching all 86 caller instruction starts.
They include type 52h removal and FreeMem, all selector values,
both release SP endpoints and their adjacent stops, a moved host
frame, A20 aliases, record/dice/release limits, malformed stubs,
host refusal, and changed returns. The pending release case allows
the inherited undefined SHL auxiliary flag difference from Unicorn
(DOSBox-X normal/386 sets it). The other comparisons use unmasked
flags. The oracle runs the pinned caller and raw callees with
synthetic :0043 and :0084 effects. Sixty-nine existing shared-module
and resident-bound comparisons also passed.
