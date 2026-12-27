# Reviewed record fields (opt-in)

`python3 -B tools/readable/names_tool.py` and `--check` validate without writing.
With no record rows and no companion table, the existing catalogue needs no new
inputs. This tool does not rename C, generate headers, register a routine or
change credit. No record data is installed by the tooling change.

## One name, many operands

`docs/readable/names.csv` remains the only spelling authority, with the same
15 columns. A new `record_field` is a proven uppercase constant (or unsuffixed
far stem). Its ID is `FAMILY+0xOFFSET`, its value the same minimal uppercase
hex displacement including `0x`, and its type the storage code below. Use no
call fields or `same_as`. Its representative site and both source/quote pairs
must match exactly one scalar, whole or offset witness. Keep a provenance note.

The supported byte bounds are CHARACTER 0x11D, ITEM 0x3F, COMBAT_RUNTIME
0x16, SPELL_DEFINITION 0x10 (one row), and LINE_STATE 0x1A (observed span).
These bound accesses, **not** record membership. Physical ranges in a family
must be disjoint. Equal offsets in different families have no implied link.
Indexed accesses within a record, unions, partial views and unresolved bases
stay out. Odd word offsets are valid.

An existing canonical proven `field` may instead own a key, with no catalogue
edit. Bind the original ID and every `same_as` alias at their own sites;
a shared spelling proves nothing. One owner per key and one key per owner.
The narrow `LEGACY` map accepts explicit signed-byte, code and boolean types
only. Plain “byte”, “word” and half-pointer descriptions stay unbound.
Neither generic layout names nor globals are owners.

## Evidence

Every adopted operand needs a row in optional `docs/readable/record_sites.csv`.
UTF-8 CSV, exact header and row widths:

```text
record_key,owner_kind,owner_id,origin_key,site,operand,role,bits,displacement,opcode,form,storage,part,pair_id,target_family,link_quote,base_witness,base_quote,source,quote,source2,quote2,note
```

* Identify the physical key, exact catalogue owner and original scoped FIELD
  key. An origin `FIELD:UNKNOWN:<site>:<operand>` is traceability only, never
  a catalogue ID. The last number is an ordinal, not an offset. Use
  `OVL_UUUU_EEEE:PPPP` or `RES_UUUU_EEEE:PPPP` (uppercase hex), one-based
  operand, role `r`/`w`/`rw`, bits `8`/`16`/`32`, minimal hex displacement,
  lowercase opcode and form `fixed`. Only the explicit memory positions and
  roles in `names_tool.ROLES` are supported. Each supported instruction has
  at most one explicit memory operand. Keep its actual ordinal (1 for TEST);
  a second claim at that site conflicts even if the ordinal differs.
* Use `scalar` with `u8`, `s8`, `code8`, `signed_code8`, `flag8`, `u16` or
  `s16`. Leave pair ID, target and link quote empty. Width alone does not
  establish signedness. Preserve exceptional uses in the note.
* A `far16:16` field reserves the stem's `_OFF` and `_SEG` names at the
  base and base+2. They are not entries. Use one `whole` 32-bit LES read
  with empty pair ID, or two 16-bit MOVs (`off` before `seg`) sharing a
  unique operation ID, routine, role, receiver evidence and relationship
  quote. Supply a separate `link_quote` from `source2` showing pointer use or
  production, even for LES. The target is a registered family, EFFECT_NODE
  or TARGET_REFERENCE (untyped, not proof of the pointee). Adjacency,
  arithmetic carry or a pair of zero stores does not prove a pointer.
* Use the credited recovered file for the primary statement or machine case.
  Give a distinct local second source, a separate base quote establishing the
  receiver path (possibly in the second file), and a note. Existing local
  path and whitespace-folded quote rules apply. Do not use annotations as
  evidence. These checks are structural, **not** a disassembler or C parser.

## Review a delta without applying it

```sh
python3 -B tools/readable/preview_record_fields.py --pin "$REVISION" inventory.csv review.json
python3 -B tools/readable/test_record_fields.py
```

Use an immutable export independently verified against the full lowercase
40-hex revision. Freeze the complete selected scope, including writers, pair
companions, legacy owners, aliases and holds, in an inventory with this header:

```text
origin_key,site,operand,role,bits,displacement,opcode,form,record_key,storage,part,pair_id,target_family,meaning,base
```

Supply a separately reviewed JSON object with exactly these keys:

* `pin`, `author`, `reviewer` (different people), `review_ref` and
  `inventory_sha256` (lowercase SHA-256 of the original CSV bytes).
* `inputs`: relative path → lowercase SHA-256 of the file bytes. Include
  `docs/readable/names.csv`, `docs/re/readable_c.csv`, the companion if present,
  all current and proposed proof sources and base files, and both catalogue
  sources for each legacy field under review.
* `legacy_refs`: exact scoped field ID → review reference for each touched
  canonical field and every alias, or an empty object.
* `decisions`: one object per inventory tuple. A `bind` has `action` set to
  `bind`, the intended `name` and every companion column as strings. Shared
  fields must agree with the inventory, with meaning `PROVEN` and base
  `ESTABLISHED`. Otherwise use only `action` = `hold`, `origin_key`, `site`,
  `operand` and a nonempty `reason`. A hold does not remove a binding.

Success prints one JSON delta: new `names` and `sites`, explicit `holds`,
`held_count` and zero `conflicts`. New groups use the lowest eligible site
and ordinal. Keys sort by family and numeric offset; proofs then sort by
site, ordinal and origin. Existing entries never move. Identical adopted
proofs yield no additions against a freshly pinned baseline. Errors go to
stderr with nonzero status, never a partial candidate. There is no apply mode.

The reviewer, not the program, establishes inventory completeness, authenticates
the pin and signoff, and checks dataflow, base identity, signed use, pointer
relationships (including no clobber) and exceptional paths. Re-review changed
inputs. Keep the reviewed inventory and hashes for later adoption checks:
an absent optional table alone cannot reveal deleted legacy-only bindings.
See `test_record_fields.py` for synthetic input construction and failure cases.
