# U77 +1734 item Trade

Census row 428, `OVL_0077_1734`, is modeled by `pr_u77_trade_1734_cpu`
in `src/recovered/overlay_u77_trade_1734_cpu.c`. The U77 +0EF8 item menu
dispatches its Trade arm through `PUSH CS` at +1346 and near `CALL` at
+1347. This private entry has one caller and no stub alias. Its 168 bytes
contain 61 instruction starts and end with `RETF 4` at +17D9. The
adjacent Pascal literal at +17DC belongs to the separate +17ED slice.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U77 [1734h,17DCh), GAME.OVR [2276Eh,22816h) | `fa7de3611559b125992f89a9dbdf038f8f15279d594ef79a14f9e9617f1d9bbb` |

Trade snapshots the recipient pointer at DS:471A/471C, prepares the screen,
and passes the +1718 prompt and a live local recipient slot to +2C48.
A null recipient cancels. Otherwise it writes the selection back and
calls the existing +275B capacity model. Overload shows the +1729 prompt.
An accepted transfer appends to the recipient, rereads the active source at
DS:5D92/5D94 before removal, and rereads the local recipient before raw
+0BB8 refresh. The raw +0B0B model copies both prompts from loaded code.

The caller uses flat A20-off RAM with EGA absent, immutable code and
non-wrapping stack frames. Outer SP is 0030h..FFF8h. The reached +275B
entry requires SP 0080h..FFF8h even after host frame relocation.
Preparation, selection, the notice and item append/remove are host
boundaries. Host stops and transfers preserve effects already reached.
Native UI, allocator behavior and live item-menu execution remain
unverified.

The original-byte Unicorn comparison matched CPU, flags, full RAM and
104 synthetic host frames in 33 cases across all 61 Trade starts.
The original side ran the real +0B0B, +275B, +0BB8 and +13AB bytes.
Cases covered cancellation, a 15-to-16-item overload boundary, weighted
items, live pointer reloads, and every host stop and transfer site.
The harness stopped at reached +275B SP 007Fh and ran SP 0080h, with
and without relocation. A zero refresh budget stopped before +0BB8.
Existing capacity, live segment and string leaf tests passed.
