#include "typed.h"

static bool service(pr_effect_context *ctx, unsigned op, pilot_request req, uint16_t *answer)
{
    pilot_reply reply;
    if (!ctx->invoke(ctx->user, op, &req, &reply))
        return false;
    if (answer)
        *answer = reply.value;
    return true;
}

static bool current(pr_effect_context *ctx, unsigned which, pr_effect_far *out)
{
    return ctx->resolve(ctx->user, which, out);
}

bool pilot_0038_0400(pr_effect_context *ctx, pr_effect_member *member,
                     pr_effect_charm_prefix *arg, uint8_t selector)
{
    if (selector) {
        member->CHARACTER_COMBAT_SIDE = (uint8_t)((arg->EFFECT_CHARM_SIDE_STATE >> 6) & 1u);
        const pr_effect_member *morale = ctx->bind(ctx->user, MEMBER_MORALE_R);
        if (!morale)
            return false;
        if (morale->CHARACTER_NPC_MORALE == UINT8_C(0xb3)) {
            pr_effect_member *target = ctx->bind(ctx->user, MEMBER_MORALE_W);
            if (!target)
                return false;
            target->CHARACTER_NPC_MORALE = 0;
        }
        return true;
    }
    if ((arg->EFFECT_CHARM_SIDE_STATE & UINT8_C(0x20)) == 0) {
        /* In a low-byte sum the unsigned and sign-extended << 6 agree. */
        const unsigned delta = 0x20u + 64u * member->CHARACTER_COMBAT_SIDE;
        const pr_effect_charm_prefix *packed = ctx->bind(ctx->user, CHARM_R);
        if (!packed)
            return false;
        const uint8_t encoded = (uint8_t)(packed->EFFECT_CHARM_SIDE_STATE + delta);
        pr_effect_charm_prefix *packed_target = ctx->bind(ctx->user, CHARM_W);
        if (!packed_target)
            return false;
        packed_target->EFFECT_CHARM_SIDE_STATE = encoded;
        const pr_effect_charm_prefix *updated = ctx->bind(ctx->user, CHARM_R);
        if (!updated)
            return false;
        const uint8_t side = (uint8_t)(updated->EFFECT_CHARM_SIDE_STATE >> 7);
        pr_effect_member *target = ctx->bind(ctx->user, MEMBER_SIDE_W);
        if (!target)
            return false;
        target->CHARACTER_COMBAT_SIDE = side;
        pr_effect_member *opaque = ctx->bind(ctx->user, MEMBER_OPAQUE_W);
        if (!opaque)
            return false;
        opaque->pad_10f = 1;
        const pr_effect_member *morale = ctx->bind(ctx->user, MEMBER_MORALE_R);
        if (!morale)
            return false;
        if (morale->CHARACTER_NPC_MORALE <= UINT8_C(0x7f)) {
            pr_effect_member *destination = ctx->bind(ctx->user, MEMBER_MORALE_W);
            if (!destination)
                return false;
            destination->CHARACTER_NPC_MORALE = UINT8_C(0xb3);
        }
        if (!ctx->clear_pair(ctx->user) || !service(ctx, COUNT_PARTY, (pilot_request){0}, NULL))
            return false;
    }
    pr_effect_ds_6816 *ds = ctx->bind(ctx->user, SAVING_WINDOW);
    if (!ds)
        return false;
    ds->MORALE_SCORE = UINT8_C(0x64);
    return true;
}

bool pilot_0038_0775(pr_effect_context *ctx, pr_effect_far character)
{
    uint16_t found;
    if (!service(ctx, LOOKUP_37, (pilot_request){.subject=character, .id=0x37}, &found))
        return false;
    if ((uint8_t)found != 0) {
        if (!current(ctx, CHARACTER_ARG, &character) ||
            !service(ctx, TEXT_0775, (pilot_request){.subject=character, .id=6}, NULL) ||
            !service(ctx, NOTICE_0775, (pilot_request){0}, NULL))
            return false;
    }
    pr_effect_ds_6816 *ds = ctx->bind(ctx->user, SAVING_WINDOW);
    if (!ds)
        return false;
    ds->REMOVAL_FLAG = 1;
    if (!current(ctx, CHARACTER_ARG, &character) ||
        !service(ctx, DISPATCH_0775, (pilot_request){.subject=character, .id=0x0f}, NULL))
        return false;
    ds = ctx->bind(ctx->user, SAVING_WINDOW);
    if (!ds)
        return false;
    ds->REMOVAL_FLAG = 0;
    return true;
}

bool pilot_0038_0c4b(pr_effect_context *ctx, pr_effect_far character, uint8_t *arg_03)
{
    if ((*arg_03 & UINT8_C(0x10)) == 0) {
        const uint8_t *packed = ctx->bind(ctx->user, ARG03_R);
        if (!packed)
            return false;
        const uint8_t marked = (uint8_t)(*packed + UINT8_C(0x10));
        uint8_t *target = ctx->bind(ctx->user, ARG03_W);
        if (!target)
            return false;
        *target = marked;
        if (!current(ctx, CHARACTER_ARG, &character) ||
            !service(ctx, TEXT_0C4B, (pilot_request){.subject=character}, NULL) ||
            !service(ctx, NOTICE_0C4B, (pilot_request){.a=0x0a, .b=1}, NULL))
            return false;
        uint16_t count;
        if (!current(ctx, CHARACTER_ARG, &character) || !ctx->opaque_word(ctx->user, character, false, &count))
            return false;
        ++count;
        if (!ctx->opaque_word(ctx->user, character, true, &count))
            return false;
    }
    pr_effect_ds_6816 *ds = ctx->bind(ctx->user, SAVING_WINDOW);
    if (!ds)
        return false;
    ds->pad_681a = (uint8_t)(2u * ds->pad_681a);
    return true;
}

bool pilot_0038_12fb(pr_effect_context *ctx, pr_effect_far character, uint8_t arg_03)
{
    uint16_t accepted;
    if (!service(ctx, GATE_12FB, (pilot_request){.subject=character, .id=0x32, .a=arg_03, .amount=0x3840}, &accepted))
        return false;
    if ((uint8_t)accepted == 0)
        return true;
    if (!current(ctx, CHARACTER_ARG, &character) ||
        !service(ctx, APPLY_12FB, (pilot_request){.subject=character, .a=1, .b=1}, &accepted))
        return false;
    return (uint8_t)accepted == 0 || (current(ctx, CHARACTER_ARG, &character) &&
                                    service(ctx, TAIL_12FB, (pilot_request){.subject=character}, NULL));
}

bool pilot_0038_1490(pr_effect_context *ctx, pr_effect_ds_6816 *ds)
{
    if (!(ds->DAMAGE_EFFECT_FLAGS & 1u))
        return true;
    const unsigned steps = ds->DAMAGE_DICE_COUNT;
    for (unsigned step = 0; step < steps; ++step) {
        const uint8_t next = (uint8_t)(ds->PENDING_DAMAGE - 2u);
        ds->PENDING_DAMAGE = next;
        if (next < ds->DAMAGE_DICE_COUNT)
            ds->PENDING_DAMAGE = ds->DAMAGE_DICE_COUNT;
    }
    ds->SAVING_THROW_ROLL = (uint8_t)(ds->SAVING_THROW_ROLL + 4u);
    return (ds->DAMAGE_EFFECT_FLAGS & 8u) != 0 || service(ctx, FOLLOW_1490, (pilot_request){0}, NULL);
}

bool pilot_0038_28bf(pr_effect_context *ctx, pr_effect_far character, uint8_t *arg_04)
{
    *arg_04 = 0;
    if (!current(ctx, CHARACTER_ARG, &character) ||
        !service(ctx, REQUEST_28BF, (pilot_request){.subject=character, .a=3}, NULL) ||
        !current(ctx, CHARACTER_ARG, &character) ||
        !service(ctx, TEXT_28BF, (pilot_request){.subject=character, .id=3}, NULL))
        return false;
    return service(ctx, NOTICE_28BF, (pilot_request){0}, NULL);
}

bool pilot_0086_14c7(pr_effect_context *ctx, uint8_t spell_id)
{
    uint16_t answer;
    if (!service(ctx, LEVEL_14C7, (pilot_request){.id=spell_id}, &answer))
        return false;
    const uint16_t level = (uint8_t)answer;
    const pilot_request dice = {.amount=level, .a=1, .b=8};
    pilot_reply roll;
    if (!ctx->invoke(ctx->user, ROLL_14C7, &dice, &roll))
        return false;
    const uint16_t sum = (uint16_t)(roll.amount_after_service + (uint8_t)roll.value);
    if (!service(ctx, TEXT_14C7, (pilot_request){.amount=sum,.c=0x0c}, NULL))
        return false;
    return service(ctx, APPLY_14C7, (pilot_request){0}, NULL);
}

bool pilot_0086_2892(pr_effect_context *ctx, const pr_effect_member *live)
{
    const uint8_t side = live->CHARACTER_COMBAT_SIDE;
    if (!service(ctx, TEXT_2892, (pilot_request){.id=0x2a, .a=side}, NULL))
        return false;
    return service(ctx, APPLY_2892, (pilot_request){0}, NULL);
}

bool pilot_0086_2e02(pr_effect_context *ctx, pr_effect_far target)
{
    uint16_t result;
    if (!service(ctx, REQUEST_2E02, (pilot_request){.subject=target, .id=0x2a}, &result))
        return false;
    if ((uint8_t)result != 0)
        return true;
    const pr_effect_ds_6816 *ds = ctx->bind(ctx->user, SAVING_WINDOW);
    if (!ds || !service(ctx, TEXT_2E02, (pilot_request){.id=ds->CURRENT_SPELL_ID}, NULL))
        return false;
    return service(ctx, APPLY_2E02, (pilot_request){0}, NULL);
}

bool pilot_0086_2ee5(pr_effect_context *ctx)
{
    uint16_t reply, encoded;
    pr_effect_far target;
    if (!current(ctx, TARGET_GLOBAL, &target) ||
        !service(ctx, QUERY_2EE5, (pilot_request){.subject=target, .a=0x15}, &reply))
        return false;
    if ((uint8_t)reply != 0 &&
        (!current(ctx, TARGET_GLOBAL, &target) ||
         !service(ctx, TEXT_2EE5, (pilot_request){.subject=target}, NULL) ||
         !service(ctx, NOTICE_2EE5, (pilot_request){.a=0x0a, .b=1}, NULL)))
        return false;
    if (!current(ctx, TARGET_GLOBAL, &target))
        return false;
    const pr_effect_ds_6816 *ds = ctx->bind(ctx->user, SAVING_WINDOW);
    if (!ds || !service(ctx, COMPUTE_2EE5, (pilot_request){.subject=target, .id=ds->CURRENT_SPELL_ID, .a=0x26}, &encoded))
        return false;
    const uint8_t *out_value = ctx->bind(ctx->user, EFFECT_OUT_R);
    return out_value && service(ctx, ATTACH_2EE5, (pilot_request){.subject=target, .amount=encoded, .a=*out_value, .b=1}, NULL);
}
