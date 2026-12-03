# U1E +0751 Neutralize Poison

Census row 70, `OVL_001E_0751`, is modeled by
`pr_u1e_neutralize_poison_0751_cpu` in
`src/recovered/overlay_u1e_stone_to_flesh_0928_cpu.c`.
The original U1E +09D7 menu reaches it through option 5 at +0BCB
PUSH CS and +0BCC CALL and returns to +0BCF. The unique spell
prompt, current-character lookup and ordered sidecar releases
establish game ownership.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U1E [0751h,081Eh), GAME.OVR offset 19656 | `9a1cc69bbec57645539fe423b37b86849852122db0127ae77ff4b0442451d7ae` |

The 205-byte body has 77 starts and six relocations. Its
argument-free RETF at +081D precedes two Pascal literals used
by +083A. It calls resident :2199 for sidecar type 37h and uses
raw StrLoad for the reached prompts. A lookup miss reaches the
+0013 notice. A hit or uppercase Y from the notice reaches the
+00BF confirmation with fee word 1000.

On uppercase Y from confirmation, the caller sets DS:[681Fh] to
1 and passes the live member and nil item to U9E +0026 in type
order 37h, 16h, 0Fh. It resolves the reached :002A stub and
clears DS:[681Fh] after all three expected returns. A stop
retains the reached RAM and CPU, including a pending-dispatch
frame before the indirect call at +001Eh. The lookup and list
caps retain their modeled loopback stops. FreeMem stops retain
the reached callee state.

The model uses flat A20-off RAM, immutable relocated code, and
stack-contained return pairs. Every reached +0026 frame must
have actual SP 0040h..FFF2h, including after host changes.
The two UI calls use synthetic effects with RETF 4 and RETF 6
frames. Payment, dynamic dispatch, and live gameplay
reachability remain outside the verified slice.

Forty-two original-byte comparisons execute the caller, lookup,
StrLoad, release, dispatcher prefix, and FreeMem. They reach all
77 caller starts. CPU14, full RAM, and ordered host frames match
with three inherited AF-only differences at pending dispatch.
Cases exercise prompt paths, word SUB
flags at a binding stop, each release and its pending stop,
list and heap bounds, live member and stack changes, and A20 wrap.
Both U1E siblings passed 64 comparisons. The existing lookup,
release, and string CTests passed.
