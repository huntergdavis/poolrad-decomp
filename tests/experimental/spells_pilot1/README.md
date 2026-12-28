# Opt-in typed-C pilot 1

Ten experimental stable-ID typed bodies, separate from the retained DOS16 handlers. Nothing here registers a production source, changes a caller or catalogue entry, or adds a build/CI target. Names on the retained source paths in `locks.json` are bindings, not new naming decisions.

## Run from the checkout root

Use Python 3.11 or later (without `-O`), a C11 compiler named `cc`, and the Python `capstone` and `unicorn` packages used by the [registered DOS16 checker](../../recovered/check_dos16_handlers.py). NumPy is optional (accelerates RAM comparisons). Provide your own existing local DOS files; the standard ignored layout is `resources/DOS/POOLRAD/`. The runner does not fetch, copy, or write game files. The two files are authenticated with the registered checker's SHA-256 values before comparisons begin, and its loader rechecks them before authenticating each original body/call/fixup set.

```sh
python3 -B tests/experimental/spells_pilot1/run.py \
  --dos-dir resources/DOS/POOLRAD \
  --output resources/spells-pilot1-proof
```

Use a new ignored output directory for each run. This is one serial, fresh process per row (then one per negative control); compiled test libraries use temporary storage. `matrix/` and `controls/` contain only test receipts, case indices/reasons and timing, not RAM or fixture dumps. `summary.json` is produced only after the full positive, negative and media-free checks succeed. A failed worker or wrong/missing input is nonzero, not a skip or partial pass. Running `python3 -B tests/experimental/spells_pilot1/regress.py` separately uses entirely synthetic data and no original media.

## Boundaries and evidence

- The [typed bodies and context](../../../src/experimental/spells_pilot1/) are ordinary C parameters, locals, scoped views and logical requests. They do not push emulated words, index DOS RAM, model flags or read fixtures. `compare.py` alone binds logical requests to DOS arguments and outside-call stops. `objects.c` owns declared native objects; `projection.py` independently reconstructs the permitted pending slots, widths and exact exclusion addresses from the registered ABI. There is no earlier pilot binary or comparison trace as an oracle.
- Each locked case starts separately for the typed, retained C and original instruction runs. The two DOS16 paths use the registered entry and seeded outside-call model (including full replies and pokes). Retained C and original compare all captured registers, RAM, ordered helper events, and exit status exactly. The typed projection checks helper order/target, stack position, scoped pending arguments (whole words, both far halves, or the low byte as appropriate), stopped/returned status, and external RAM at helper entry and exit. The independent audit verifies that the only actual RAM differences are incidental high halves of byte pushes and the private 1490 loop bytes. This is not full machine-state equivalence for typed C; cleanup widths are registered ABI bindings, not candidate outputs.
- The registered runner authenticates and decodes every byte of each body. Starts observed in **normally returning original cases alone** must equal that body's exact decoded start set; starts seen in stopped cases are checked separately as a subset. All declared helpers must appear. That is stronger than counting starts across mixed exits, and narrower than testing every path, every input, real callees, natural game activation or original hardware.
- Ownership/extent: the `0x11D` character extent and effect-list head are documented in [DOS_CHARACTER](../../../docs/formats/DOS_CHARACTER.md) and [EFFECT_LIST_NODE](../../../docs/re/EFFECT_LIST_NODE.md). The separate member view is only for the proved live `DS:5D92` and `0400` character bindings, not a generic side/morale type. The `0400` packed argument is a four-byte *prefix*, not an object allocation size, and the origin of `28BF`'s byte is not assumed to be a node. Member and DS field IDs are scoped in the [readable catalogue](../../../docs/readable/names.csv); `pad_*` carries opaque bytes rather than inferred members. Far tokens are DOS offset/segment word halves, not native pointers or file offsets.
- A native view (including a pointer formal) is borrowed only until the next context operation or return. Consume scalars by value before rebinding. The adapter imports exact bytes into declared storage, compares exported bytes with the import baseline, and commits only validated dirty bytes before resolving a later view or calling a helper. Different DOS tokens can alias the same physical bytes; they are not necessarily the same native object. Reload at the documented context transitions; this is not a general coherent overlapping C memory model. The dirty-byte audit does not detect reads, same-value writes, writes reversed before commit, or use of a stale pointer. Authorized same-value stores still preserve external-RAM obligations. Wrap-spanning views and conflicting dirty aliases fail closed.
- Ordered sampling is scoped: a source offset that aliases a preceding segment push, a 12FB late source that aliases earlier pushes, or a 2EE5 late value that aliases preceding staging is refused, not guessed. 2EE5 checks the final logical subject against the saved typed token while leaving the actual pending words poke-sensitive. 14C7 exposes the returned carried amount and roll in one logical reply; it does not put a simulated stack in the typed body. Tests with new layouts or alias/lifetime requirements need separate evidence.

## Locked selection on the #2477 main pin

The ten complete registered case sets are unchanged from the reviewed #2476-based pilot. Eight sources and fixtures are byte-identical. In #2479, `OVL_0086_14C7` and `OVL_0086_2892` moved: each retained C file is byte-identical after restoring its former exported identifier, and each fixture changed only `source` and `symbol`. The included retained handler header was updated upstream for the landed exports; this pilot changes no shared header. The two scoped catalogue source locators `DS:681B` and `DS:681C` resolve to the same witness ranges after their own #2479 moves. No case, body, bounds, call/fixup, typed implementation, or projection change is part of this repin. `locks.json` records the current main commit and relative source, receipt, and runner/header SHA-256 pins.

The media-free controls check alias/padding preservation, a wrong subject, late alias rejection, a poke-sensitive carried amount, and false-green result handling. The locked-row controls inject one error each: 2EE5 subject, 0400 unauthorized adjacent write, or 2EE5 early out-byte sample. They require the original and retained references to agree, and independently identify which cases the wrong candidates must fail.

| Stable ID | Cases | Prescribed stops | Returning original starts | Helper events |
|---|---:|---:|---:|---:|
| `OVL_0038_0400` | 38 | 1 | 59 | 11 |
| `OVL_0038_0775` | 44 | 4 | 40 | 150 |
| `OVL_0038_0C4B` | 43 | 2 | 37 | 37 |
| `OVL_0038_12FB` | 43 | 3 | 29 | 104 |
| `OVL_0038_1490` | 11 | 1 | 36 | 5 |
| `OVL_0038_28BF` | 43 | 3 | 27 | 126 |
| `OVL_0086_14C7` | 44 | 4 | 37 | 170 |
| `OVL_0086_2892` | 42 | 2 | 20 | 83 |
| `OVL_0086_2E02` | 43 | 3 | 32 | 62 |
| `OVL_0086_2EE5` | 45 | 5 | 46 | 201 |
| Total | 396 | 28 | 363 row-local | 949 |

This pilot uses behavior-only wording: `1490` performs a wrapped subtraction before comparison, `28BF` only assumes its scoped byte origin, `2E02` issues a request with key `2A`, and `2EE5` passes a fixed pair and requests effect attachment. Landed path and symbol bindings are not naming changes by this pilot, integration decisions or credit claims.
