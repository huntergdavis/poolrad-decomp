#include "spells_internal.h"

enum { YES = 0x59 };

static bool treatment_prompt(P2Context *c, P2Label label, uint16_t price)
{
    P2Reply answer;
    P2Service ask = price == 0 ? P2_ASK_TREATMENT : P2_CONFIRM_TREATMENT;
    return p2_notice(c, label) &&
           p2_service(c, ask, (P2Request){.label = label, .amount = price}, &answer) &&
           p2_set(c, P2_TREATMENT_ANSWER, answer.byte);
}

static bool remove_key(P2Context *c, uint8_t key)
{
    /* The service acquires the then-current record for each call, not once
     * before the first call. Nil node means search by key. */
    return p2_service(c, P2_REMOVE_TREATMENT_KEY, (P2Request){.key = key}, 0);
}

bool p2_treat_poison(P2Context *c)
{
    P2Reply found;
    if (!p2_set(c, P2_TREATMENT_FOUND, 0) ||
        !p2_set(c, P2_TREATMENT_AUXILIARY, 0) ||
        !p2_set(c, P2_TREATMENT_ANSWER, YES) ||
        !p2_service(c, P2_PROBE_TREATMENT_KEY, (P2Request){.key = 0x37}, &found))
        return false;
    if (found.byte != 0 && !p2_set(c, P2_TREATMENT_FOUND, 1))
        return false;
    if (p2_state(c, P2_TREATMENT_FOUND) == 0 &&
        !treatment_prompt(c, P2_POISON_PROMPT, 0))
        return false;
    if (p2_state(c, P2_TREATMENT_ANSWER) != YES)
        return p2_ok(c);
    if (!treatment_prompt(c, P2_POISON_CONFIRM, 1000))
        return false;
    if (p2_state(c, P2_TREATMENT_ANSWER) != YES)
        return p2_ok(c);

    return p2_set(c, P2_EFFECT_IN_PROGRESS, 1) &&
           remove_key(c, 0x37) && remove_key(c, 0x16) && remove_key(c, 0x0f) &&
           p2_set(c, P2_EFFECT_IN_PROGRESS, 0);
}

bool p2_treat_blindness(P2Context *c)
{
    P2Reply found;
    if (!p2_set(c, P2_TREATMENT_AUXILIARY, 0) ||
        !p2_set(c, P2_TREATMENT_ANSWER, YES) ||
        !p2_service(c, P2_PROBE_TREATMENT_KEY, (P2Request){.key = 0x21}, &found))
        return false;
    if (found.byte == 0 && !treatment_prompt(c, P2_BLINDNESS_PROMPT, 0))
        return false;
    if (p2_state(c, P2_TREATMENT_ANSWER) != YES)
        return p2_ok(c);
    if (!treatment_prompt(c, P2_BLINDNESS_CONFIRM, 1000))
        return false;
    if (p2_state(c, P2_TREATMENT_ANSWER) != YES)
        return p2_ok(c);
    return remove_key(c, 0x21);
}

bool p2_treat_stone(P2Context *c)
{
    const uint8_t stone_status = 7;
    if (!p2_set(c, P2_TREATMENT_AUXILIARY, 0) ||
        !p2_set(c, P2_TREATMENT_ANSWER, YES))
        return false;
    P2Ref member = p2_binding(c, P2_CURRENT_MEMBER);
    if (p2_byte(c, P2_TREATMENT_STATUS, member, 0) != stone_status &&
        !treatment_prompt(c, P2_STONE_PROMPT, 0))
        return false;
    if (p2_state(c, P2_TREATMENT_ANSWER) != YES)
        return p2_ok(c);
    if (!treatment_prompt(c, P2_STONE_CONFIRM, 2000))
        return false;
    if (p2_state(c, P2_TREATMENT_ANSWER) != YES)
        return p2_ok(c);
    member = p2_binding(c, P2_CURRENT_MEMBER);
    if (p2_byte(c, P2_TREATMENT_STATUS, member, 0) != stone_status)
        return p2_ok(c);
    if (!p2_put_byte(c, P2_TREATMENT_STATUS, member, 0, 0))
        return false;
    member = p2_binding(c, P2_CURRENT_MEMBER);
    if (!p2_put_byte(c, P2_TREATMENT_READY, member, 0, 1))
        return false;
    member = p2_binding(c, P2_CURRENT_MEMBER);
    return p2_put_byte(c, P2_MEMBER_FLAG_11B, member, 0, 1);
}
