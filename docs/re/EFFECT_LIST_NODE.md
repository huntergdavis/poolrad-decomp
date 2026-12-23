# The effect list of a character record and its nodes

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`, START.EXE SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`. This document gives no credit and no identity. It defines a structure that rows may cite.

## The list

C+7Fh/C+81h of a character record is a far pointer, null or the first node of a singly linked list. [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv) verifies the pointer. Three routines define the list:

- `OVL_009E_0E52`, stub `00B0:0052`, allocates nine bytes and appends the node ([U9E_LIST_APPEND_0E52_CPU.md](U9E_LIST_APPEND_0E52_CPU.md), strict credit).
- `RES_00BA_2199` searches the list of a record for the first node whose byte +0 equals a key byte. The pointer goes to the caller's cell: the first node at 21B2h, each next one at 21F0h, so the cell ends with the node found, or null. AL is 1 if a node was found, else 0 (21FFh) ([RESIDENT_SIDECAR_LOOKUP_2199_CPU.md](RESIDENT_SIDECAR_LOOKUP_2199_CPU.md), strict credit).
- `OVL_009E_0026`, stub `00B0:002A`, takes a record, a key byte and a node pointer. If the pointer is null it searches the record's list for the key (+0040h..+0076h). If the pointer is not null it uses that pointer at once (+003Eh to +0078h): it compares neither the key nor the list. With a pointer that is not null it then does three things. If byte +4 behind it is not 0, it calls the dispatcher with the key argument (+0086h..+00A1h). It compares the pointer with the record's list: if it is the head, C+7Fh/C+81h gets the pointer at +5 behind it (+00A4h..+00CCh); otherwise it walks to a node whose next pointer equals it and gives that node the same value (+00D3h..+0127h). It frees nine bytes at the pointer (+012Bh..+0135h). It does not check that the walk found such a node: at the end of the list it writes the two words through a null pointer. So it removes a node from the list only if the pointer is in that list when the walk runs. For a supplied pointer the caller must ensure that ([U9E_LIST_RELEASE_0026_CPU.md](U9E_LIST_RELEASE_0026_CPU.md)).

## The node

| Offset | Bytes | What the code does with it |
|---|---|---|
| +0 | 1 | The effect number. `OVL_009E_0E52` stores it at +0EDFh, `RES_00BA_2199` compares it at 21D4h, `OVL_009E_0026` at +0060h. For a node found by its number, it is also the index the dispatcher gets, see below |
| +1 | 2 | A word that `OVL_009E_0E52` stores at +0EE8h. Its meaning is not shown here |
| +3 | 1 | A byte that `OVL_009E_0E52` stores at +0EFCh. Its meaning is not shown here |
| +4 | 1 | Tells `OVL_009E_0026` whether to call the dispatcher first: it compares the byte with 0 at +0086h and skips the call if it is 0. `OVL_009E_0E52` stores it at +0EF2h |
| +5 | 4 | Far pointer to the next node, or null |

## The effect number and the handler's index

`OVL_0038_31A2` stores the handlers in a table of far pointers; handler n is at `DS:6828h` + 4n ([OVL_009E_0000_HANDLERS.md](OVL_009E_0000_HANDLERS.md)). The dispatcher `OVL_009E_0000`, stub `00B0:0025`, calls handler n and passes four words and a byte on unchanged. In the handler, `[BP+0Ch]/[BP+0Eh]` is the record, `[BP+8]/[BP+0Ah]` a second far pointer and `[BP+6]` the byte.

- **Removal.** With byte +4 of the node not 0, `OVL_009E_0026` calls the dispatcher at +00A1h. The index is its own key argument `[BP+0Ah]` (+008Dh), not byte +0 of the node. It passes the record, the node (+0097h, +009Ah) and 1.
- **Use.** `OVL_0086_11DD` asks `RES_00BA_2199` for the target's node with key 0Bh (+1265h..+1273h). If there is one, it calls the dispatcher with index 0Bh, the target, that node and 0 (+127Ch..+1290h). The search takes the target pointer that the routine saved in its frame; the dispatcher gets the target read again from `DS:6C95/6C97` (+127Fh, +1283h). That both are the same record is not shown here.

What follows for handler n:

- **The node was found by a search** (`OVL_009E_0026` called with a null pointer, or `RES_00BA_2199`): `[BP+8]` is a node whose byte +0 is n, and it is in the list of the record that was searched.
- **`OVL_009E_0026` was given the pointer:** the code shows neither. A row that rests on such a call must show, at the caller, that the key equals byte +0 of the node and that the node is in that record's list.

## The second pointer is not always a node

- It is null in the calls of `OVL_0038_18B5` +191Fh, `OVL_0038_1935` +19ACh, `OVL_0038_2EDA` +2F40h, `OVL_0086_185B` +18E3h, `OVL_0086_19C3` +1A00h and `OVL_009E_175D` +1838h.
- In `OVL_009E_0AE7` (+0BF7h, +0C46h) it is what the search at +0B92h left behind when it found no node. That is null, because `RES_00BA_2199` then stops at the end of the list.
- In `OVL_0077_14D0` (+1543h, +1663h) it is another object, whose byte +3Eh gives the index.
- `OVL_0038_0BCF` passes its own second pointer on to handlers 2Bh and 2Ch.

A handler that reads or writes +3 or +4 behind `[BP+8]` therefore works on the node fields above when it is called with a node. A handler that uses an offset above +8, such as `OVL_0038_2EDA` with +3Dh, does not work on a node.

## Limits

- The evidence is static. It does not show which effects occur in play, or what any effect number means.
- "Effect list" is a name for the list whose entries choose a handler of the table. The original has no such text.
- The source of the pointer in `OVL_009E_0160` +02F1h is not traced here.
