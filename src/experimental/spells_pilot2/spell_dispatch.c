#include "spells_internal.h"

static bool apply_notice(P2Context *c, uint8_t spell, P2Label label)
{
    P2Request request = {.key = spell, .label = label};
    P2Reply prepared;
    return p2_service(c, P2_PREPARE_SPELL_NOTICE, request, &prepared) &&
           p2_service(c, P2_APPLY_SPELL_NOTICE, prepared.carried, 0);
}

bool p2_invisibility_notice(P2Context *c, uint8_t spell)
{
    return apply_notice(c, spell, P2_INVISIBILITY_NOTICE);
}

bool p2_bestow_curse_notice(P2Context *c, uint8_t spell)
{
    return apply_notice(c, spell, P2_BESTOW_CURSE_NOTICE);
}

bool p2_resist_cold_notice(P2Context *c, uint8_t spell)
{
    return apply_notice(c, spell, P2_RESIST_COLD_NOTICE);
}

bool p2_ray_of_enfeeblement_notice(P2Context *c, uint8_t spell)
{
    return apply_notice(c, spell, P2_RAY_NOTICE);
}

bool p2_curse_target_filter(P2Context *c)
{
    P2Reply predicate, prepared;
    if (!p2_service(c, P2_MEMBER_PREDICATE, (P2Request){0}, &predicate))
        return false;
    P2Request request = {.value = predicate.word, .label = P2_CURSE_FILTER_NOTICE};
    return p2_service(c, P2_PREPARE_SPELL_NOTICE, request, &prepared) &&
           p2_service(c, P2_FILTER_SPELL_TARGETS, prepared.carried, 0);
}

bool p2_rolled_spell_notice(P2Context *c, uint8_t spell)
{
    P2Reply roll, prepared;
    P2Request request = {.key = spell, .option_c = 2, .option_d = 4};
    if (!p2_service(c, P2_SPELL_NOTICE_ROLL, request, &roll))
        return false;
    request = roll.carried;
    request.amount = (uint16_t)(roll.byte + 2u);
    request.option_d = 8;
    request.label = P2_EMPTY_NOTICE;
    return p2_service(c, P2_PREPARE_SPELL_NOTICE, request, &prepared) &&
           p2_service(c, P2_APPLY_SPELL_NOTICE, prepared.carried, 0);
}

static bool roll(P2Context *c, uint8_t count, uint8_t sides, uint8_t *rolled)
{
    P2Reply reply;
    bool ok = p2_service(c, P2_ROLL_DICE, (P2Request){.option_a = count, .option_b = sides},
                         &reply);
    if (ok)
        *rolled = reply.byte;
    return ok;
}

bool p2_spell_roll_value(P2Context *c, uint8_t spell, uint16_t *value)
{
    uint8_t rolled;
    uint16_t result;
    switch (spell) {
    case 0x28:
        if (!roll(c, 1, 6, &rolled))
            return false;
        result = (uint16_t)(10u * rolled);
        break;
    case 0x39:
    case 0x3d:
        if (!roll(c, 5, 4, &rolled))
            return false;
        result = rolled;
        break;
    case 0x3b:
        if (!roll(c, 1, 4, &rolled))
            return false;
        result = (uint16_t)(10u * rolled + 40u);
        break;
    case 0x3f: {
        bool special = p2_state(c, P2_GAME_MODE) == 5;
        if (!roll(c, special ? 2 : 1, 10, &rolled))
            return false;
        result = (uint16_t)(10u * (rolled + (special ? 0u : 10u)));
        break;
    }
    case 0x43:
        result = 0x05a0;
        break;
    default: {
        P2Reply multiplier;
        if (!p2_service(c, P2_VALUE_MULTIPLIER, (P2Request){.key = spell}, &multiplier))
            return false;
        /* The table index is taken from the argument again after the helper. */
        spell = p2_state(c, P2_VALUE_SPELL);
        uint8_t scale = p2_byte(c, P2_SPELL_SCALE, p2_none(), spell);
        spell = p2_state(c, P2_VALUE_SPELL);
        uint8_t base = p2_byte(c, P2_SPELL_BASE, p2_none(), spell);
        result = (uint16_t)(base + scale * (unsigned)multiplier.byte);
        break;
    }
    }
    if (!p2_ok(c))
        return false;
    *value = result;
    return true;
}
