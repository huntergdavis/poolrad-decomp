# Evidence for record fields (the ES:DI accesses of the dos16 routines)

**Generated** by `tools/readable/derive_names.py --write`; do not edit by hand. Offsets read or written through `ES:DI` in `src/recovered/*_dos16.c`, with the anchored routines that touch them. The record type behind ES:DI is not established by the code, so an offset here may belong to a character record or to another record.

Rule: a name for a field needs at least TWO independent anchors (routines with different documents) or one existing document. A field that an existing document names differently stays a conflict and keeps its address. Nothing below is a name; `common words` is only what the anchors share.

| Offset | Routines touching it | Anchored among them | Common words | Status |
|---|---:|---|---|---|
| +02Ah | 9 | 001E_083A: Remove Curse; 0020_0B14: Items: ; 0020_1527: Press any key to continue; 0038_1CAD: gazes...; 006F_0010: * ; 0086_2540: Remove Curse caller | - | evidence only: 4 independent anchors, nothing in common |
| +02Ch | 11 | 001E_083A: Remove Curse; 0020_0B14: Items: ; 0020_1527: Press any key to continue; 0038_1CAD: gazes...; 006F_0010: * ; 0086_2540: Remove Curse caller | - | evidence only: 4 independent anchors, nothing in common |
| +02Eh | 2 |  | - | unknown (fewer than 2 anchors) |
| +032h | 5 | 0038_0233: is hardier; 0086_206F: is animated; 00BA_234A: is fully healed / is partially healed | - | evidence only: 3 independent anchors, nothing in common |
| +034h | 3 | 0038_1CAD: gazes...; 0077_0D70:  was going to scribe from that scroll | - | unknown (fewer than 2 anchors) |
| +036h | 2 | 001E_083A: Remove Curse; 0086_2540: Remove Curse caller | curse, remove | candidate: 2 independent anchors share the words 'curse remove' |
| +03Ch | 2 | 0077_0D70:  was going to scribe from that scroll; 0077_1A8A: Item: | - | unknown (fewer than 2 anchors) |
| +03Dh | 4 | 0038_2EDA: eight incoming slots, unresolved dynamic closure; 0077_0D70:  was going to scribe from that scroll; 0077_1A8A: Item: | - | evidence only: 2 independent anchors, nothing in common |
| +03Eh | 3 | 0077_0D70:  was going to scribe from that scroll; 0077_1A8A: Item: | - | unknown (fewer than 2 anchors) |
| +06Bh | 3 | 005E_0000: party member setup; 0086_206F: is animated | - | evidence only: 2 independent anchors, nothing in common |
| +072h | 2 | 0086_206F: is animated | - | unknown (fewer than 2 anchors) |
| +076h | 2 | 0086_206F: is animated | - | unknown (fewer than 2 anchors) |
| +07Fh | 2 | 0038_2F57: is stronger | - | document: CHAR_EFFECT_LIST_HEAD (proven) |
| +081h | 2 | 0038_2F57: is stronger | - | unknown (fewer than 2 anchors) |
| +084h | 7 | 0020_12E8:  takes and hides his share.; 0031_0FC1: Magic Off; 005E_2998: Attack Ally: ; 0086_206F: is animated | - | evidence only: 4 independent anchors, nothing in common |
| +096h | 5 | 002F_0666: Cast ; 0038_0233: is hardier; 0086_1F41: is stronger | - | evidence only: 2 independent anchors, nothing in common |
| +098h | 3 | 0038_0233: is hardier; 0086_1F41: is stronger | - | unknown (fewer than 2 anchors) |
| +09Fh | 4 | 0086_11DD: Charm Person caller; 0086_190F: Snake Charm caller; 0086_206F: is animated | - | evidence only: 3 independent anchors, nothing in common |
| +0BFh | 5 | 006F_0482: CBODY | - | unknown (fewer than 2 anchors) |
| +0C0h | 2 | 006F_0482: CBODY | - | unknown (fewer than 2 anchors) |
| +0C8h | 4 | 001E_083A: Remove Curse; 0038_1CAD: gazes...; 0086_2540: Remove Curse caller | - | evidence only: 3 independent anchors, nothing in common |
| +0CAh | 4 | 001E_083A: Remove Curse; 0038_1CAD: gazes...; 0086_2540: Remove Curse caller | - | evidence only: 3 independent anchors, nothing in common |
| +104h | 19 | 0020_12E8:  takes and hides his share.; 002F_0880: Continue Battle:; 002F_0FFF: is bandaged; 0031_0FC1: Magic Off; 0033_1E31: A battle begins...; 0038_1AAA: is paralyzed with fear; 005E_2998: Attack Ally: ; 005E_3B93: STING; 006F_0010: * ; 007D_0871: periodic  | - | evidence only: 7 independent anchors, nothing in common |
| +106h | 18 | 002F_0880: Continue Battle:; 002F_0FFF: is bandaged; 0031_0FC1: Magic Off; 0033_1E31: A battle begins...; 0038_1AAA: is paralyzed with fear; 005E_2998: Attack Ally: ; 005E_3B93: STING; 006F_0010: * ; 007D_0871: periodic party healing; 007D_0C9A: Stop Resting?  | - | evidence only: 7 independent anchors, nothing in common |
| +10Ch | 16 | 001E_0928: Stone to Flesh; 0020_12E8:  takes and hides his share.; 0025_20CC:   ; 002F_0880: Continue Battle:; 002F_0FFF: is bandaged; 0031_0FC1: Magic Off; 005E_2998: Attack Ally: ; 005E_3B93: STING; 006A_036C: cannot cast spells in this area; 0086_185B: Slow | - | evidence only: 5 independent anchors, nothing in common |
| +10Dh | 15 | 001E_0928: Stone to Flesh; 0038_176F: Sucks some Blood; 0038_1AAA: is paralyzed with fear; 0038_2610: Falls dead; 005E_0000: party member setup; 005E_39D2: combat effect 73; 005E_3B93: STING; 006A_036C: cannot cast spells in this area; 006C_1F37:  bids you far | - | evidence only: 6 independent anchors, nothing in common |
| +10Eh | 16 | 002F_0FFF: is bandaged; 0038_1AAA: is paralyzed with fear; 0038_1E77: Gazes...; 005E_0000: party member setup; 005E_2998: Attack Ally: ; 005E_3B93: STING; 0086_0F4F: Bless and Curse target filter; 0086_11DD: Charm Person caller; 0086_206F: is animated; 0086_24 | - | document: CHAR_FIELD_10Eh (unknown) |
| +10Fh | 5 | 0031_0FC1: Magic Off; 005E_2998: Attack Ally: ; 0077_1A8A: Item:; 0086_206F: is animated | - | evidence only: 4 independent anchors, nothing in common |
| +111h | 3 | 0038_0A65: is coughing | - | unknown (fewer than 2 anchors) |
| +114h | 2 | 005E_0000: party member setup; 005E_39D2: combat effect 73 | - | evidence only: 2 independent anchors, nothing in common |
| +11Bh | 12 | 001E_0928: Stone to Flesh; 0025_20CC:   ; 0038_0233: is hardier; 0086_185B: Slow Poison caller; 0086_190F: Snake Charm caller; 009E_1869: gets back up; 00BA_234A: is fully healed / is partially healed | - | document: CHAR_FIELD_11Bh (conflict) |
| +186h | 4 | 0068_0818: The river's stench drives you back.; 00BA_290B:  camping | - | evidence only: 2 independent anchors, nothing in common |
| +188h | 4 | 0068_0818: The river's stench drives you back.; 00BA_290B:  camping | - | evidence only: 2 independent anchors, nothing in common |
| +18Ah | 2 | 001C_0C74: BACPAC; 03BD_10C7: .dax | - | evidence only: 2 independent anchors, nothing in common |
| +1CAh | 3 | 002F_0666: Cast ; 006A_036C: cannot cast spells in this area | cast | candidate: 2 independent anchors share the words 'cast' |
| +1CCh | 7 | 001C_0856: PIC; 001C_0C74: BACPAC; 001C_179B: BACPAC | - | evidence only: 3 independent anchors, nothing in common |
| +1F6h | 2 | 00BA_290B:  camping | - | unknown (fewer than 2 anchors) |
| +344h | 2 | 0068_0818: The river's stench drives you back. | - | unknown (fewer than 2 anchors) |
| +582h | 2 | 001C_179B: BACPAC | - | unknown (fewer than 2 anchors) |
| +594h | 3 | 001C_179B: BACPAC; 00BA_290B:  camping | - | evidence only: 2 independent anchors, nothing in common |
| +666h | 2 | 0033_1E31: A battle begins...; 005E_2998: Attack Ally:  | - | evidence only: 2 independent anchors, nothing in common |
| +6E4h | 2 | 0020_1527: Press any key to continue | - | unknown (fewer than 2 anchors) |
