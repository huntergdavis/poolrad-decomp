#include "internal.h"

static bool roll_clear(BContext *c, uint8_t limit, uint8_t first, uint8_t second)
{
    BReply roll;
    if (!dice(c, 1, 100, &roll))
        return false;
    if (roll.byte > limit)
        return true;
    return invoke(c, B_CLEAR_KEY, (BRequest){.key=first}, 0) &&
           invoke(c, B_CLEAR_KEY, (BRequest){.key=second}, 0);
}

bool bp_38_2de4(BContext *c) { return roll_clear(c, 30, 0x0b, 0x35); }
bool bp_38_2992(BContext *c) { return roll_clear(c, 90, 0x35, 0x0b); }

bool bp_38_2976(BContext *c)
{ return invoke(c, B_CLASS_ROLL, (BRequest){.key=50}, 0); }

bool bp_38_017f(BContext *c, BRef member)
{
    return notice(c, member, B_TRAINING) &&
           append(c, binding(c, B_MEMBER), 7, 0xa8c0, 0xff, 1);
}

bool bp_38_1472(BContext *c, BRef member)
{ return append(c, member, 0x62, 0, 0xff, 0); }

bool bp_38_3134(BContext *c)
{
    if (!bind(c, B_SAVED, binding(c, B_ITEM)))
        return false;
    if (state(c, B_GATE) || field(c, B_STATUS_10, binding(c, B_MEMBER)) >= 0x13)
        return good(c);
    BReply r;
    return put(c, B_BYTE_34, binding(c, B_SAVED), 0) &&
           invoke(c, B_LOAD_NOTICE, (BRequest){.label=B_GATED_CLEANUP}, &r) &&
           invoke(c, B_DISPLAY_NOTICE, r.carried, 0);
}

bool bp_38_2866(BContext *c, BRef member)
{
    BReply result;
    const uint8_t selector = field(c, B_BYTE_32, member);
    if (!invoke(c, B_QUERY_GET_UP, (BRequest){.subject=member,.key=selector}, &result))
        return false;
    if (result.byte != 0)
        return true;
    member = binding(c, B_MEMBER);
    uint8_t payload = field(c, B_PAYLOAD, binding(c, B_ITEM));
    return invoke(c, B_REQUEST_EFFECT, (BRequest){.subject=member,.key=0x66,.a=payload,.value=1},
                  &result) && set(c, B_REPLY_BYTE, result.byte);
}

bool bp_38_27d9(BContext *c)
{
    if ((state(c, B_DAMAGE_FLAGS) & 1u) || (state(c, B_DAMAGE_FLAGS) & 0x10u))
        return good(c);
    BReply result;
    BRequest rolled = {.subject=binding(c, B_MEMBER),.key=0x66,.a=3,.b=6};
    if (!invoke(c, B_ROLL_FOR_APPEND, rolled, &result))
        return false;
    return append(c, result.carried.subject, result.carried.key, result.byte, 0xff, 1);
}

bool bp_38_12b2(BContext *c)
{
    uint8_t bit = (uint8_t)((field(c, B_PAYLOAD, binding(c, B_ITEM)) >> 4) & 1u);
    if (!set(c, B_LOCAL_BIT, bit))
        return false;
    BRef member = binding(c, B_MEMBER);
    uint8_t compare = field(c, B_BYTE_10E, member);
    if (compare == state(c, B_LOCAL_BIT)) {
        BRef item = binding(c, B_ITEM);
        uint8_t forwarded = state(c, B_INPUT_A);
        return invoke(c, B_INCREMENT_CHECKS,
                      (BRequest){.subject=member,.other=item,.key=forwarded}, 0);
    }
    uint8_t count = state(c, B_CHECK_COUNTER);
    if (!set(c, B_CHECK_COUNTER, (uint8_t)(count - 1)))
        return false;
    count = state(c, B_CHECK_PARTNER);
    return set(c, B_CHECK_PARTNER, (uint8_t)(count - 1));
}

bool bp_38_1086(BContext *c)
{
    BReply target;
    if (!invoke(c, B_SELECT_TARGET, (BRequest){0}, &target))
        return false;
    if (empty(target.subject))
        return true;
    if (!invoke(c, B_SELECT_TARGET, (BRequest){0}, &target))
        return false;
    if (field(c, B_BYTE_32, target.subject) != 0)
        return good(c);
    return invoke(c, B_AVOIDANCE, (BRequest){.key=100,.subject=target.subject}, 0);
}

bool bp_38_1699(BContext *c, BRef member)
{
    BReply roll;
    if (!invoke(c, B_ROLL, (BRequest){.subject=member,.a=2,.b=8}, &roll))
        return false;
    return invoke(c, B_APPLY_PARALYSIS,
                  (BRequest){.subject=roll.carried.subject,.value=roll.byte}, 0);
}

bool bp_38_2ae6(BContext *c)
{
    BReply target;
    if (!invoke(c, B_SELECT_TARGET, (BRequest){0}, &target))
        return false;
    if (empty(target.subject) || sb(field(c, B_BYTE_32, target.subject)) <= 0)
        return good(c);
    const uint8_t amount = state(c, B_PENDING_DAMAGE);
    return set(c, B_PENDING_DAMAGE, (uint8_t)(amount / 2u));
}

bool bp_38_1168(BContext *c, BRef member)
{
    BReply reply;
    uint8_t payload = field(c, B_PAYLOAD, binding(c, B_ITEM));
    if (!invoke(c, B_REQUEST_EFFECT, (BRequest){.subject=member,.key=0x2c,.a=payload,.value=10},
                &reply))
        return false;
    if (reply.byte == 0)
        return true;
    member = binding(c, B_MEMBER);
    if (field(c, B_BYTE_11B, member) > 1) {
        if (!set(c, B_DAMAGE_FLAGS, 0))
            return false;
        member = binding(c, B_MEMBER);
        if (!invoke(c, B_CHANGE_LINKED_STATE, (BRequest){.subject=member,.key=1}, 0))
            return false;
        return state(c, B_GAME_MODE) == 5 ? good(c) : simple(c, B_REFRESH_LINKED_STATE);
    }
    if (!probe(c, member, 0x1f, &reply))
        return false;
    return reply.byte ? true : append(c, binding(c, B_MEMBER), 0x1f, 0, 0xff, 0);
}

bool bp_38_1276(BContext *c)
{
    BRef active = binding(c, B_ACTIVE);
    if (field(c, B_BYTE_9F, active) != 1)
        return good(c);
    BReply cmp;
    if (!invoke(c, B_COMPARE_LITERAL, (BRequest){.subject=active,.label=B_MATCH_FIRST}, &cmp))
        return false;
    if (!cmp.equal && !invoke(c, B_COMPARE_LITERAL,
                              (BRequest){.subject=binding(c, B_ACTIVE),.label=B_MATCH_SECOND}, &cmp))
        return false;
    if (!cmp.equal)
        return true;
    uint8_t count = state(c, B_CHECK_COUNTER);
    return set(c, B_CHECK_COUNTER, (uint8_t)(count - 4));
}

bool bp_38_2610(BContext *c, BRef node)
{
    if (!put(c, B_PAYLOAD_FLAG, node, 0))
        return false;
    BRef member = binding(c, B_MEMBER);
    if (!field(c, B_BYTE_10D, member))
        return good(c);
    BReply ready;
    return invoke(c, B_LOAD_NOTICE, (BRequest){.subject=member,.key=6,.label=B_FALL}, &ready) &&
           invoke(c, B_RUN_NOTICE_EFFECT, ready.carried, 0);
}
