# U9E effect-pair release at +1041

Census row 571 identifies one game-owned callable, `OVL_009E_1041`.
The relocation-backed far call at U0031:+10F4 reaches stub 00B0:0066
and passes a member pointer. The stub enters U009E:+1041. Sheep Recall
353572 records ingress, effect-key ownership and the corrected extent.

The body is U009E [1041,1078), GAME.OVR [2BF2B,2BF62), 55 bytes and
24 instruction starts through RETF 4 at +1075. SHA-256
`2ba9550f41308c309e00b9255fe42c17eb6e232717f27ab68b4379e94c8bae0f`.
The next nine bytes are literal data for the following routine.

`src/recovered/overlay_u9e_effect_pair_release_1041_cpu.c` loads the
member pointer and current effect key from live RAM on each attempt.
Normally the keys at DS:0C24/0C25 are 4Ah and 4Bh. It enters the merged
+0026 model with a nil item pointer, composing its list and FreeMem
effects and propagating its reached stops. The caller rereads its
counter after each return. The public contract bounds call attempts
and applies the inherited list and heap budgets at each reached call.

Original-byte replay matched CPU, FLAGS and full RAM in 28 focused
cases, covering all 24 caller starts, 46 release calls and 191 distinct
starts across the composed chain. Cases cover missing keys, removal
order, live table/stack alias, relocation, A20 wrap, reached guards,
FreeMem error and pending handler dispatch. Three pending cases use
the inherited DOSBox-X/Unicorn SHL AF comparison. A strict C11 public
consumer compiled, linked and ran.

Replay begins at the loaded entry with flat A20-off RAM, immutable
code, nonwrapping reached stack frames and no IRQs or EGA. The
dynamic handler stops before the indirect call and native activation
remains unverified. One bounded callable is eligible on merge. The
stub and the reused release and FreeMem bodies add zero. Strict
full-C credit is unchanged.
