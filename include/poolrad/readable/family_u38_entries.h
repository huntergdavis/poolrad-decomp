/* Templates for two families of unit 38h effect entries (docs/readable/FAMILIES.md, FAMILY_TEMPLATE.md).
 * Each member is one line that names its parameters; the template holds the code ONCE.
 * Every member compiles to the same machine code as its recovered original
 * (tools/readable/same_code.py, docs/readable/FAMILY_TEMPLATE.md has the results).
 * The templates are macros that expand to the original's text, so nothing about outlining or
 * scheduling changes. Include "dos16.h" and dos_helpers.h first. */
#ifndef POOLRAD_READABLE_FAMILY_U38_ENTRIES_H
#define POOLRAD_READABLE_FAMILY_U38_ENTRIES_H

/* Family 1: "call a near routine with the record pointer and one byte".
 *   PUSH the record far pointer kept in the frame, AL = VALUE, PUSH AX, call the near routine,
 *   return far removing RETURN_BYTES of arguments.
 *   NAME          the C name of the routine
 *   ENTRY         its entry offset in unit 38h
 *   NEAR_CALL     call_near_XXXX, the near routine (declare it with DOS16_CALL_NEAR(XXXX))
 *   VALUE         the byte put in AL
 *   RETURN_IP     the offset after the call instruction
 *   RECORD_SLOT   frame offset of the record's far pointer (offset word; the segment word is +2)
 *   RETURN_BYTES  RETF n */
#define U38_RECORD_VALUE_ENTRY(NAME, ENTRY, NEAR_CALL, VALUE, RETURN_IP, RECORD_SLOT, RETURN_BYTES)  \
    static bool NAME##_body(machine *m, cpu *c)                                                      \
    {                                                                                                \
        PUSH_FAR_POINTER_AT(m, c, c->ss, (uint16_t)(c->bp + (RECORD_SLOT)));                         \
        set_al(c, (VALUE));                                                                          \
        push16(m, c, c->ax);                                                                         \
        return NEAR_CALL(m, c, (RETURN_IP));                                                         \
    }                                                                                                \
    static void NAME(machine *m, cpu *c)                                                             \
    {                                                                                                \
        push16(m, c, c->bp);                                                                         \
        c->bp = c->sp;                                                                               \
        if (!NAME##_body(m, c))                                                                      \
            return;                                                                                  \
        c->bp = pop16(m, c);                                                                         \
        retf(m, c, (RETURN_BYTES));                                                                  \
    }                                                                                                \
    DOS16_HANDLER(pr_##NAME, ENTRY, NAME)

/* Family 2: "roll dice, then call a near routine with the record pointer and the result".
 *   PUSH the record pointer, AL = DICE_COUNT, PUSH AX, AL = DICE_SIDES, PUSH AX, far call
 *   00B0:0048 (roll_dice); AH = 0; optionally ADD AX,BONUS; PUSH AX; AL = MODE; PUSH AX; call the
 *   near routine; return far removing RETURN_BYTES.
 *   HAS_BONUS     1 if the ADD AX,BONUS is there, 0 if not (BONUS is then ignored)
 *   ROLL_RETURN_IP, RETURN_IP   the offsets after the two call instructions */
#define U38_DICE_THEN_NEAR_ENTRY(NAME, ENTRY, NEAR_CALL, DICE_COUNT, DICE_SIDES, HAS_BONUS, BONUS, MODE, \
                                 ROLL_RETURN_IP, RETURN_IP, RECORD_SLOT, RETURN_BYTES)                    \
    static void NAME(machine *m, cpu *c)                                                                  \
    {                                                                                                     \
        push16(m, c, c->bp);                                                                              \
        c->bp = c->sp;                                                                                    \
        PUSH_FAR_POINTER_AT(m, c, c->ss, (uint16_t)(c->bp + (RECORD_SLOT)));                              \
        set_al(c, (DICE_COUNT));                                                                          \
        push16(m, c, c->ax);                                                                              \
        set_al(c, (DICE_SIDES));                                                                          \
        push16(m, c, c->ax);                                                                              \
        if (!call_roll_dice(m, c, (ROLL_RETURN_IP)))                                                      \
            return;                                                                                       \
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));                                                         \
        if (HAS_BONUS)                                                                                    \
            c->ax = add16(c, c->ax, (BONUS));                                                             \
        push16(m, c, c->ax);                                                                              \
        set_al(c, (MODE));                                                                                \
        push16(m, c, c->ax);                                                                              \
        if (!NEAR_CALL(m, c, (RETURN_IP)))                                                                \
            return;                                                                                       \
        c->bp = pop16(m, c);                                                                              \
        retf(m, c, (RETURN_BYTES));                                                                       \
    }                                                                                                     \
    DOS16_HANDLER(pr_##NAME, ENTRY, NAME)

#endif
