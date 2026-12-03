# Unit 0x38 +0x12FB slot 50 handler

`OVL_0038_12FB` is translated by `pr_u38_handler_12fb_cpu` in
[src/recovered/overlay_u38_handler_12fb_cpu.c](../../src/recovered/overlay_u38_handler_12fb_cpu.c).
U9E dispatcher slot 50 names public entry 42 at stub `0041:00F2`.
The adjoining `[12B2,12FB)` model ends before this entry.

| Original input or span | Evidence |
| --- | --- |
| GAME.OVR | SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| Unit 0x38 [0x12FB, 0x133F) | File offset 65366, 68 bytes, SHA-256 `350c468c5c14d41f120f72f8ae62746b6e837767389a38ff1fabc1c956a8aeda` |

The caller passes the record, key `32h`, the other record's byte
`+3`, and payload `3840h` to the existing raw `+001F` gate. A
nonzero AL calls `00B0:0089` (U9E `+175D`) with the record and
two low-byte values of 1. A second nonzero AL rereads the record
and calls resident `00BA:234A`. Both checks use `OR AL,AL` and
the epilogue executes `RETF 0Ah`.

The model uses the gate's flat RAM and frame contract. The host
supplies the two unresolved far-callee effects and returns using
the relocated segments. Stops retain the reached state. Four
original-byte comparisons with identical callee doubles matched
CPU, full RAM, and ordered calls, including a record-pointer
change. The existing gate regression passed 3,082 checks. Live
game reachability remains unverified.
