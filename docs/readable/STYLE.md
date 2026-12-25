# Style rules for the readable C (one page)

Goal: make a recovered routine easy to read **without changing its machine code**. A tool decides, not you:
`python3 tools/readable/same_code.py OLD.c NEW.c` compiles both with one compiler and fixed flags (`-std=c11 -O2`, GCC) and answers
**SAME** or **DIFFERENT** with the first difference. **DIFFERENT = undo.** Never argue with the tool.

## You may change

- **Names**: local variables, enum constants, helper functions, the routine's own function name. Take shared names from `docs/readable/NAMES.md` (`include/poolrad/recovered/names.h`, prefix `PR_`). A name that is only an address (`PR_DS_681A`, `PR_CHAR_FIELD_11Ch`) means nobody knows what it is: keep it. Never invent a meaning.
- **Constants**: replace a number by a name from `names.h` or by a local `enum` of frame offsets (`ARG_...`, `LOCAL_...`). The value must stay the same, and so must its width and sign.
- **Comments**: say what the routine does for the game and why an odd instruction is there (for example "CMP sets the FLAGS the next call sees"). Do not repeat the code in words.
- **Repeated push groups** may use `include/poolrad/readable/dos_helpers.h` (list and proof: `HELPERS.md`). Lower case are functions for a routine that has its own local helper (`push_al`, `push_target`, `push_cs_pointer`, `push_frame_address16`, ...): delete the local helper and call the shared one. UPPER CASE are macros for a group the routine writes inline (`PUSH_FAR_POINTER_AT`, `PUSH_NIL_POINTER`, `ENTER_FRAME`, `LEAVE_FRAME`). Only when the tool says SAME.
- **Control flow**: nested `if` to early `return`, `if (x) {} else {}` to `if (!x) return`. Try one at a time: sometimes the tool says DIFFERENT (register allocation changes) and you undo it.

## You may NOT change (the tool will say DIFFERENT)

- The **order of memory accesses** (`rd8`/`rd16`/`wr8`/`wr16`, `push16`, `pop16`) and of calls.
- **Widths and signs**: `uint8_t` against `uint16_t`, `(uint16_t)` casts, signed against unsigned comparisons.
- The **calls**: their number, order, arguments and return addresses. Do not remove a call that "does nothing".
- **Flag-setting instructions** (`cmp8`, `or8`, `xor16`, `sub16` ...): the flags reach later calls, so keep them even if the result is unused.
- Where a helper function is **outlined**: if the original has a small `static` helper that the compiler did not inline, keep a function with the same body; if you replace it by a macro or inline it by hand, the machine code changes. Keep a local wrapper and let the wrapper call the shared macro.

## Rules of thumb that came out of the pilot

- A group written inline in the original must stay inline: use the UPPER CASE macro, never a function (GCC schedules the routine differently). A helper function in the original must stay a function: use the lower case shared one (same body, so the same outlining).
- Routines that look alike are a FAMILY (`FAMILIES.md`); `FAMILY_TEMPLATE.md` shows one template that replaces five members. Do the template once, then each member is a one-line invocation.
- A name does not change machine code; a restructure may. Do names and constants first, check, then comments, then structure.
- Check after every group of changes (not after every line, not once at the end).

## Before / after (OVL_0086_2217, the Cure Blindness spell; SAME at -O2)

Before (`src/recovered/overlay_u86_handler_2217_dos16.c`, body):

```c
    push_global_pointer(m, c);
    push_al_value(m, c, 0x21);
    if (!call_00B0_006B(m, c, 0x222D))     /* its 3 pushed words = 6 argument bytes */
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));        /* OR AL,AL: AL stays, FLAGS change */
    if (get_al(c) == 0)
        return true;                                /* JE 2250h */
    push_global_pointer(m, c);
    push_al_value(m, c, 1);
    c->di = (uint16_t)(c->bp - LOCALS);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x220F;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x224B))
        return false;
    return call_00BA_1FEB(m, c, 0x2250);
```

After (`src/readable/overlay_u86_handler_2217_dos16.c`, body):

```c
    /* Stub 00B0:006B is remove_effect_with_message: it removes effect 21h from the target
     * and shows its own text; it returns 0 when there was no such effect. */
    push_target(m, c);
    push_al(m, c, PR_EFFECT_21H);
    if (!call_remove_effect_with_message(m, c, 0x222D))
        return false;

    if (test_al(m, c) == 0)
        return true;

    /* There was one: show "can see" for the target. */
    push_target(m, c);
    push_al(m, c, 1);
    push_frame_pointer(m, c, -LOCALS);
    push_cs_pointer(m, c, PR_LITERAL_CAN_SEE);
    if (!call_str_load(m, c, 0x224B))
        return false;
    return call_display_message(m, c, 0x2250);
```

Every name above comes from `NAMES.md` with a source line; `PR_EFFECT_21H` is just the number (the document says "effect key 21h").
