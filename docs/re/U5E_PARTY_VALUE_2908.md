# Unit 0x5E +0x2908 party-derived maximum

`OVL_005E_2908` is translated by `pr_u5e_party_value_2908` in
[src/recovered/overlay_u5e_party_value_2879.c](../../src/recovered/overlay_u5e_party_value_2879.c).

| Original input or span | Evidence |
| --- | --- |
| GAME.OVR | SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| Unit 0x5E [0x2908, 0x298A) | File offset 86275, 130 bytes, SHA-256 `4ab8fee2738dbc71a8566a89ae3edf4c3c171da1ee83cb8e708db9a6977ae2ed` |

Stub `0068:0084` maps to this routine. The static caller at unit
`0x31:+0x11F6` establishes an incoming call. The upstream route root
remains unresolved.

The routine walks the far list headed at `DS:0x5D96/0x5D98`, following
node links at `+0x104/+0x106`. It compares the return byte from
`00BA:23B7` with node byte `+0x10E` and requires nonzero `+0x10D`.
For each qualifying node it calls unit 0x5E `+0x0123`, halves AL,
and keeps the unsigned maximum. It returns the maximum in AL with
`RETF 4`.

The C model shares A20-off RAM with both existing callee models. The
host bounds traversal and supplies the existing `+0x0123` downstream
`00B0:002F` hook. The focused synthetic cases cover an empty list,
selection and rejection, the host limit, and the missing-hook stop.

Independent native review A `139ab0a9-79b4-4f62-846d-f0bbf5c99664`
and independent recheck `a6a2f1b3-8716-4a61-b30f-58a6a7f29f39`
cleared implementation commit `2b19d26cae19092452bb0288ec935dad4373eae4`.
