/* RES_00BA_2F57: spell-selection predicate for a far character pointer
 * and a signed byte index into the level bytes. Return AL = 1 for a
 * positive signed level matching the class, index and Strength rules,
 * otherwise AL = 0. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_LEVEL_INDEX = 6,
    ARG_CHARACTER = 8,
    LOCAL_MATCH = -1,
    LOCAL_LEVEL = -2,
    LOCAL_CHARACTER_SEGMENT = -4,
    LOCAL_CHARACTER = -6,
    FIELD_STRENGTH = 0x10,
    FIELD_CLASS = 0x2E,
    FIELD_LEVELS = 0x96,
};

static void load_indexed_level(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, ARG_CHARACTER));
    frame_store16(m, c, LOCAL_CHARACTER, c->di);
    frame_store16(m, c, LOCAL_CHARACTER_SEGMENT, c->es);

    /* Sign-extend the index before adding it to the saved character offset. */
    set_al(c, frame_byte(m, c, ARG_LEVEL_INDEX));
    cbw(c);
    c->di = les(m, c, c->ss, frame_address(c, LOCAL_CHARACTER));
    c->di = add16(c, c->di, c->ax);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + FIELD_LEVELS)));
    frame_store8(m, c, LOCAL_LEVEL, get_al(c));
}

static bool index_is(machine *m, cpu *c, uint8_t expected)
{
    uint8_t index = frame_byte(m, c, ARG_LEVEL_INDEX);
    cmp8(c, index, expected);
    return index == expected;
}

static bool level_is(machine *m, cpu *c, uint8_t expected)
{
    uint8_t level = frame_byte(m, c, LOCAL_LEVEL);
    cmp8(c, level, expected);
    return level == expected;
}

static uint8_t read_strength(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, LOCAL_CHARACTER));
    return rd8(m, c->es, (uint16_t)(c->di + FIELD_STRENGTH));
}

static bool strength_below(machine *m, cpu *c, uint8_t limit)
{
    uint8_t strength = read_strength(m, c);
    cmp8(c, strength, limit);
    return strength < limit;
}

/* At Strength 17 the higher level matches. Below 17 the lower level matches.
 * A failed equality test still leads to a fresh read of the level. */
static bool matches_level_pair(machine *m, cpu *c, uint8_t higher, uint8_t lower)
{
    if (level_is(m, c, higher)) {
        uint8_t strength = read_strength(m, c);
        cmp8(c, strength, 17);
        if (strength == 17)
            return true;
    }
    return level_is(m, c, lower) && strength_below(m, c, 17);
}

static bool matches_class_rule(machine *m, cpu *c)
{
    uint8_t level = frame_byte(m, c, LOCAL_LEVEL);
    cmp8(c, level, 0);
    if ((int8_t)level <= 0)
        return false;

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, LOCAL_CHARACTER), FIELD_CLASS);
    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1)
        return index_is(m, c, 2) && matches_level_pair(m, c, 8, 7);

    cmp8(c, get_al(c), 2);
    if (get_al(c) == 2)
        return index_is(m, c, 2) &&
               (level_is(m, c, 7) || matches_level_pair(m, c, 6, 5));

    cmp8(c, get_al(c), 3);
    if (get_al(c) == 3)
        return index_is(m, c, 2) &&
               (level_is(m, c, 6) || (level_is(m, c, 5) && strength_below(m, c, 18)));

    cmp8(c, get_al(c), 4);
    if (get_al(c) == 4) {
        /* Class 4 alone also accepts index zero at level five. */
        if (index_is(m, c, 0) && level_is(m, c, 5))
            return true;
        return index_is(m, c, 2) &&
               (level_is(m, c, 8) || matches_level_pair(m, c, 7, 6));
    }

    cmp8(c, get_al(c), 5);
    if (get_al(c) == 5)
        return index_is(m, c, 2) &&
               (level_is(m, c, 6) || matches_level_pair(m, c, 5, 4));

    return false;
}

static void res_00ba_2f57(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    frame_store8(m, c, LOCAL_MATCH, 0);
    load_indexed_level(m, c);
    if (matches_class_rule(m, c))
        frame_store8(m, c, LOCAL_MATCH, 1);
    set_al(c, frame_byte(m, c, LOCAL_MATCH));
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_test_spell_level_rule_by_class_index_and_strength, 0x2F57u, res_00ba_2f57)
