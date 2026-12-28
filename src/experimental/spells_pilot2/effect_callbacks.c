#include "spells_internal.h"

static bool filter_pending_key(P2Context *c, uint8_t key)
{
    return p2_service(c, P2_FILTER_PENDING_KEY, (P2Request){.key = key}, 0);
}

bool p2_clear_on_keys_0b_or_35(P2Context *c)
{
    return filter_pending_key(c, 0x0b) && filter_pending_key(c, 0x35);
}

bool p2_shared_noop(void)
{
    return true;
}

bool p2_clear_if_damage_flag_0(P2Context *c, uint8_t flags)
{
    return !(flags & 1u) ? p2_ok(c) : filter_pending_key(c, 0);
}

bool p2_clear_if_damage_flag_1(P2Context *c, uint8_t flags)
{
    return !(flags & 2u) ? p2_ok(c) : filter_pending_key(c, 0);
}

bool p2_clear_if_adjusted_roll_15(P2Context *c)
{
    return p2_service(c, P2_FILTER_PENDING_ROLL, (P2Request){.amount = 15}, 0);
}

bool p2_clear_on_key_34(P2Context *c)
{
    return filter_pending_key(c, 0x34);
}

bool p2_poison_mode_4(P2Context *c, P2Ref member)
{
    return p2_service(c, P2_POISON_WORKER, (P2Request){.subject = member, .key = 4}, 0);
}

bool p2_scale_pending_damage(P2Context *c)
{
    P2Reply target;
    if (!p2_service(c, P2_SELECT_LINKED_TARGET, (P2Request){0}, &target))
        return false;
    if (p2_nil(target.subject))
        return p2_set(c, P2_PENDING_DAMAGE, 0);
    if (p2_byte(c, P2_TARGET_BYTE_32, target.subject, 0) != 0)
        return p2_ok(c);
    if (p2_byte(c, P2_TARGET_BYTE_31, target.subject, 0) != 0xb1)
        return p2_set(c, P2_PENDING_DAMAGE, 0);
    uint8_t amount = p2_state(c, P2_PENDING_DAMAGE);
    return p2_set(c, P2_PENDING_DAMAGE, (uint8_t)(amount / 2u));
}

bool p2_avoidance_for_link_kind(P2Context *c, uint16_t first, uint16_t second)
{
    P2Ref actor = p2_binding(c, P2_CURRENT_MEMBER);
    P2Ref target = p2_ref(c, P2_MEMBER_LINK, actor);
    if (p2_nil(target))
        return p2_ok(c);
    uint8_t kind = p2_byte(c, P2_LINK_DISCRIMINANT, target, 0);
    if (kind != 0x57 && kind != 0x58)
        return p2_ok(c);
    return p2_service(c, P2_FILTER_PENDING_MEMBER_ROLL,
                      (P2Request){.value = first, .key = 50, .amount = second,
                                  .subject = target}, 0);
}

bool p2_request_effect_if_not_up(P2Context *c, P2Ref member)
{
    P2Reply result;
    uint8_t selector = p2_byte(c, P2_MEMBER_FLAG_11B, member, 0);
    if (!p2_service(c, P2_QUERY_GET_UP, (P2Request){.subject = member, .key = selector},
                    &result))
        return false;
    if (result.byte != 0)
        return true;

    /* The query may change either reference. Rebind both on this arm. */
    member = p2_binding(c, P2_INPUT_MEMBER);
    P2Ref item = p2_binding(c, P2_INPUT_ITEM);
    uint8_t payload = p2_byte(c, P2_EFFECT_PAYLOAD, item, 0);
    if (!p2_service(c, P2_REQUEST_MEMBER_EFFECT,
                    (P2Request){.subject = member, .key = 0x4e, .option_a = payload,
                                .value = 1}, &result))
        return false;
    return p2_set(c, P2_EFFECT_REQUEST_RESULT, result.byte);
}

static bool standard_notice(P2Context *c, P2Ref member, P2Label label)
{
    P2Request notice = {.subject = member, .label = label};
    return p2_service(c, P2_LOAD_NOTICE, notice, 0) &&
           p2_service(c, P2_SHOW_STANDARD_NOTICE, notice, 0);
}

bool p2_silence_target(P2Context *c, P2Ref member)
{
    P2Ref linked = p2_ref(c, P2_CHECK_LINK, member);
    if (p2_byte(c, P2_LINK_FLAG_2, linked, 0) &&
        !standard_notice(c, member, P2_SILENCE_NOTICE))
        return false;
    /* Separate transitions: the first write may alias a reference binding. */
    member = p2_binding(c, P2_INPUT_MEMBER);
    linked = p2_ref(c, P2_CHECK_LINK, member);
    if (!p2_put_byte(c, P2_LINK_FLAG_2, linked, 0, 0))
        return false;
    member = p2_binding(c, P2_INPUT_MEMBER);
    linked = p2_ref(c, P2_CHECK_LINK, member);
    return p2_put_byte(c, P2_LINK_FLAG_1, linked, 0, 0);
}

bool p2_rot_charisma_and_restage(P2Context *c, P2Ref member)
{
    if (p2_state(c, P2_EFFECT_IN_PROGRESS))
        return p2_ok(c);
    if (!standard_notice(c, member, P2_ROT_NOTICE))
        return false;

    member = p2_binding(c, P2_INPUT_MEMBER);
    uint8_t charisma = p2_byte(c, P2_MEMBER_CHARISMA, member, 0);
    charisma = charisma <= 2 ? 0 : (uint8_t)(charisma - 2u);
    if (!p2_put_byte(c, P2_MEMBER_CHARISMA, member, 0, charisma))
        return false;
    member = p2_binding(c, P2_INPUT_MEMBER);
    if (p2_byte(c, P2_MEMBER_CHARISMA, member, 0) < 3 &&
        !p2_put_byte(c, P2_MEMBER_CHARISMA, member, 0, 3))
        return false;

    P2Ref item = p2_binding(c, P2_INPUT_ITEM);
    uint8_t payload = p2_byte(c, P2_EFFECT_PAYLOAD, item, 0);
    if ((payload >> 4) > 1) {
        if (!p2_put_byte(c, P2_EFFECT_PAYLOAD, item, 0, (uint8_t)(payload - 0x10)))
            return false;
        member = p2_binding(c, P2_INPUT_MEMBER);
        item = p2_binding(c, P2_INPUT_ITEM);
        payload = p2_byte(c, P2_EFFECT_PAYLOAD, item, 0);
        return p2_service(c, P2_REQUEST_MEMBER_EFFECT,
                          (P2Request){.subject = member, .key = 0x39,
                                      .option_a = payload, .value = 0xa8c0}, 0);
    }
    P2Request removal = {.subject = p2_binding(c, P2_INPUT_MEMBER),
                         .label = P2_ROT_REMOVAL_NOTICE, .key = 8};
    P2Reply notice;
    if (!p2_service(c, P2_LOAD_NOTICE, removal, &notice))
        return false;
    return p2_service(c, P2_RUN_EFFECT_REMOVAL, notice.carried, 0);
}

bool p2_scan_linked_strings(P2Context *c, P2Ref member)
{
    P2Ref link = p2_ref(c, P2_CHECK_LINK, member);
    P2Ref subject = p2_ref(c, P2_CHECK_SUBJECT, link);
    if (!p2_bind(c, P2_CHECK_SCRATCH, subject))
        return false;

    subject = p2_binding(c, P2_CHECK_SCRATCH);
    if (p2_byte(c, P2_CHECK_BYTE_9F, subject, 0) != 1)
        return p2_ok(c);
    subject = p2_binding(c, P2_CHECK_SCRATCH);
    if (p2_byte(c, P2_CHECK_BYTE_6C, subject, 0) != 1)
        return p2_ok(c);

    p2_set(c, P2_CHECK_INDEX, 1);
    while (p2_walk(c)) {
        subject = p2_binding(c, P2_CHECK_SCRATCH);
        uint8_t index = p2_state(c, P2_CHECK_INDEX);
        P2Reply comparison;
        if (!p2_service(c, P2_COMPARE_CHECK_STRING,
                        (P2Request){.subject = subject, .key = index}, &comparison))
            return false;
        if (comparison.matched) {
            uint8_t count = p2_state(c, P2_MODIFIED_CHECK);
            if (!p2_set(c, P2_MODIFIED_CHECK, (uint8_t)(count + 1u)))
                return false;
        }
        /* The check counter and progress byte may be the same backing byte. */
        index = p2_state(c, P2_CHECK_INDEX);
        if (index == 8)
            return p2_ok(c);
        p2_set(c, P2_CHECK_INDEX, (uint8_t)(index + 1u));
    }
    return false;
}

bool p2_roll_paralysis(P2Context *c, P2Ref member)
{
    P2Reply dice;
    if (!p2_service(c, P2_ROLL_DICE,
                    (P2Request){.subject = member, .option_a = 1, .option_b = 9}, &dice))
        return false;
    return p2_service(c, P2_APPLY_PARALYSIS,
                      (P2Request){.subject = dice.carried.subject, .key = 0xfe,
                                  .amount = (uint16_t)(dice.byte + 10u)}, 0);
}

static bool dispatch_variant(P2Context *c, int32_t kind)
{
    P2Label label;
    uint8_t key;
    if (kind >= 0 && kind <= 3) {
        label = P2_PARTY_VARIANT_0_TO_3;
        key = 0x34;
    } else if (kind == 4 || kind == 5) {
        label = P2_PARTY_VARIANT_4_TO_5;
        key = 2;
    } else {
        return true;
    }

    P2Ref subject = p2_binding(c, P2_PARTY_CURSOR);
    uint8_t variant_flag = p2_state(c, P2_PARTY_VARIANT_FLAG);
    P2Request request = {.subject = subject, .label = label, .key = key,
                         .option_a = 0x0c, .option_c = 1, .option_d = variant_flag};
    P2Reply prepared;
    return p2_service(c, P2_LOAD_VARIANT_NOTICE, request, &prepared) &&
           p2_service(c, P2_DISPATCH_VARIANT, prepared.carried, 0);
}

bool p2_dispatch_effect_variants(P2Context *c)
{
    P2Ref node = p2_binding(c, P2_PARTY_HEAD);
    p2_bind(c, P2_PARTY_CURSOR, node);
    while (p2_walk(c)) {
        node = p2_binding(c, P2_PARTY_CURSOR);
        if (p2_nil(node))
            return p2_ok(c);
        if (p2_byte(c, P2_PARTY_ELIGIBILITY, node, 0)) {
            P2Reply match;
            P2Ref member = p2_binding(c, P2_INPUT_MEMBER);
            if (!p2_service(c, P2_MEMBER_PREDICATE, (P2Request){.subject = member}, &match))
                return false;
            node = p2_binding(c, P2_PARTY_CURSOR);
            if (p2_byte(c, P2_PARTY_MATCH_KEY, node, 0) == match.byte) {
                P2Reply flag;
                if (!p2_service(c, P2_QUERY_VARIANT_FLAG,
                                (P2Request){.subject = node, .key = 4}, &flag) ||
                    !p2_set(c, P2_PARTY_VARIANT_FLAG, flag.byte))
                    return false;
                node = p2_binding(c, P2_PARTY_CURSOR);
                int32_t kind = p2_signed_byte(p2_byte(c, P2_PARTY_KIND, node, 0));
                if (!dispatch_variant(c, kind))
                    return false;
            }
        }
        node = p2_binding(c, P2_PARTY_CURSOR);
        P2Ref next = p2_ref(c, P2_PARTY_NEXT, node);
        if (!p2_bind(c, P2_PARTY_CURSOR, next))
            return false;
    }
    return false;
}
