# U7D +0871 periodic party healing

Census row 449, `OVL_007D_0871`, is modeled by `pr_u7d_heal_0871_cpu`
in `src/recovered/overlay_u7d_heal_0871_cpu.c`. Its private entry comes
from the rest controller at +0C9A, after the five-minute clock advance.
`PUSH CS` at +0DBE and `CALL` at +0DBF enter this body and resume at
+0DC2. The 166 executable bytes contain 61 instruction starts and end
with `RETF` at +0916. The 14 bytes from +0917 are a separate literal
used by the following +0925 routine.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U7D [0871h,0917h), GAME.OVR [2463Dh,246E3h) | `6589d27e9ba74fb829940c9dbd9caf7c21e5e3df1d243caeea51d1c38fdea346` |

The caller increments the word at DS:6DD8. From zero, 0120h ticks
represent 24 in-game hours. On reaching the unsigned threshold it walks
the live party list at DS:5D96/5D98 and reads each member's next link
after U9E +175D returns. It aggregates nonzero AL from that helper.
Every completed threshold pass redraws rest time and prints the
message, including passes with an empty party. The active-character
refresh uses the live saved flag and DS:5D92/5D94. Delay and clear
precede the counter reset.

The profile uses flat A20-off RAM with EGA absent, with immutable code
and non-wrapping stack frames. The caller composes raw StrLoad and
+0DBE CRT delay. The member walk and delay have explicit budgets.
The U9E healing helper, rest display, print, active-character refresh
and clear use reached host frames. Live HP changes, rest-menu
activation, hardware timing and EGA behavior remain unverified.

The Unicorn replay matched CPU, flags, full RAM and 140 synthetic
host frames in 36 cases covering every one of the 61 caller starts.
The original side ran StrLoad, the delay wrapper and CRT Delay bytes.
Cases cover threshold and tick rollover, member order and link offsets,
live frame relocation and rereads of the member, flag and active
character, stops and transfers at each host site, and both walk and
delay budget stops. Existing StrLoad and delay regressions each passed
24 checks.
