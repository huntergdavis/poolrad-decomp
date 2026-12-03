# U38 +0x170B slot 70 handler

`pr_u38_handler_170b_cpu` in `src/recovered/overlay_u38_handler_165d_cpu.c`
models U38 public entry 58. U9E dispatch slot 70 at DS:[6940]
identifies it through stub `0041:0142`.

The 20-byte body at U38 `[0x170B,0x171F)` occurs once in `GAME.OVR`.
It starts at file offset `0x10366` and has SHA-256
`5ff6463838c72c14106089f29b2597937be84bfcd4b705deac3da64b5768c777`.
The input SHA-256 is
`872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.
The preceding +0x16E6 model ends at +0x170B.

The wrapper forwards SS:[BP+0Ch/+0Eh], sets AL to FEh while
preserving AH and FLAGS, and calls +0x1545 with a far frame and
return IP 171Bh. After the callee's RETF 6, it restores BP and
executes RETF 0Ah. The original +0x1545 forwards the selector
through `00B0:0043` to U9E +0x0D63, where the ordinary roll
path sign-extends it to −2 and adds it to the roll adjustment.
That path and the dedicated dispatcher slot support gameplay
ownership. The historical registry label remains
`game_or_other_library_unresolved`.

The shared module retains its flat A20-off RAM census classification.
The host supplies the +0x1545 effects and callee return. Three
original-byte comparisons matched each entry's CPU, call frame, and
full RAM for +0x170B and existing siblings +0x165D, +0x1671, and +0x1685.
Missing and changed-return checks passed for all four. Full +0x1545
effects and live route reachability remain unverified.
