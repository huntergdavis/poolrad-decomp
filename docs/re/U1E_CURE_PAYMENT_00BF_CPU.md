# U1E +00BF cure quotation and payment

Census row 65, `OVL_001E_00BF`, is modeled by
`pr_u1e_cure_payment_00bf_cpu` in
`src/recovered/overlay_u1e_cure_payment_00bf_cpu.c`.
Nine U1E calls share this independently entered body at
+02A7, +0378, +0422, +046E, +04BC, +0590, +07C0, +08E5,
and +0979. Each passes a far Pascal service name and a
word price and tests the returned AL for Y.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U1E [00BFh,022Ch), GAME.OVR offset 17974 | `04fe35f96c6c1bfc27dbc4c393a39a686c533f5fe4b2c3469ea9b46f33dd2667` |
| U1E [0076h,00BFh), five literals | `4b5fc4fac4c98e2197f94359b99c78b58491acbad6948f3b5a646c52e9def9c4` |

The 365-byte executable body has 137 starts and 19 far
relocations. RETF 6 starts at +0229. The trailing 29
bytes at [022Ch,0249h) belong to two Pascal literals
for the next callable.

The quote uses raw StrStore, StrLoad and StrCat with
resident +1073 unsigned word formatting. Only uppercase
Y reaches the balance checks. The member balance lookup U77
:0057 → +28BE contributes the low word to the unsigned
price comparison. If the member can cover the price,
U7F :0052 → +0130 writes the remaining amount to the
active record. Otherwise U7F :005C → +00A8 computes
the pool balance from DS:67F4h. The caller compares its
signed high word, then the unsigned low word when the
high word is zero. It subtracts the full word price via
SUB/SBB and passes the low remainder word to U7F
:0057 → +0185, which re-encodes the pool. A failed funds
check displays a warning and returns N.

The composed path uses flat A20-off RAM, immutable
loaded code and literals, and stack-contained return
pairs. The word formatter and setters use local bus
adapters with EGA absent. The actual reached formatter
SP must be 0200h..FFF0h in ordinary segments. Each setter
entry requires SP 0004h..FFFAh and takes the supplied
instruction budget. Loaded finance stubs are checked
when reached. Stops preserve the reached CPU and RAM.

The five UI boundaries use synthetic printer, selector,
warning, window-clear and success-display effects with
the original return frames. Actual rendering, input
polling, and live cure reachability remain unverified.

The 64 original-byte comparisons reached 137/137 caller
starts and 152 host frames, with exact CPU state, flags,
full RAM, and ordered host frames. The replay executed
the original formatter, lookups and setters, including
member preference, exact and insufficient funds, signed
pool balance and a high-word borrow, the low-word
setter argument, relocation, and binding and budget
stops. All six focused dependency CTests passed.
