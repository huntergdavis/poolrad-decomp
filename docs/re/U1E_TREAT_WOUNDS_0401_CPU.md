# U1E +0401 wound treatment

Census row 68, `OVL_001E_0401`, maps to
`pr_u1e_treat_wounds_0401_cpu` in
`src/recovered/overlay_u1e_stone_to_flesh_0928_cpu.c`.
The original U1E +09D7 menu routes options 2, 3, and 4 through
PUSH AX, PUSH CS, and the CALLs at +0BA5, +0BB3, and +0BC1.
They pass selectors 1, 2, and 3 to the same entry and return at
+0BA8, +0BB6, and +0BC4. The prompts, fees, and selected member
establish game ownership. The three routes share one callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U1E [0401h,04F8h), GAME.OVR offset 18808 | `7ae333b82d36d8037a39f8c624e63368e90b91ddfc2d0785095aa8d350b0653c` |
| U9E [175Dh,1869h) healing callee | `65205f22056e7a059fae55d3e7e839a3d3a4e387179e9ef86694f2a38c23b438` |

The 247-byte body has 103 instruction starts and nine far
relocations. The low selector byte chooses fee and requested
healing amount. The three tiers charge 100 for 1d8, 350 for
2d8+1, or 600 for 3d8+3.
Other selectors skip treatment. All ordinary exits use RETF 2.
Raw StrLoad copies the selected prompt onto the stack. Same-CS
+00BF enters the payment host boundary with a RETF 6 frame.
Only uppercase Y proceeds to the relocated U9E :0048 stub
and +0DE3 dice routine with raw SYSTEM Random. The SYSTEM-call
cap retains the reached state at +0E0E before the next call.
Code binding failures and transfers retain their reached
state. The caller pushes the current DS:[5D92h] member before
reloading the saved amount, then pushes mode zero. The U9E
:0089 stub for +175D enters the healing host boundary with a
RETF 8 frame, confirmed by the original return at +1845.
Expected host returns use the reached frame and healing AL
is written to the current local byte at BP-3.

The profile uses flat A20-off RAM, immutable loaded code, and
stack-contained return pairs. The replay executes the original
caller, StrLoad, dice routine, and Random. Payment and healing
boundary effects are synthetic. Actual UI, debit, healing
effects, and live gameplay reachability remain outside this
slice.

The 48 target comparisons covered all 103 caller starts and
all eight die faces. CPU state including every flags bit,
full RAM, and ordered reached call frames matched. Cases
included the three prices and declines, host relocation of
frames and RNG, a member push aliasing the saved amount,
reached binding and transfer stops, and dice budgets at
each tier. Five existing U1E sibling suites passed 192
comparisons with eight previously documented AF-only
observations. The existing StrLoad and U9E dice dependency
CTests passed.
