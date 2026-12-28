#include "internal.h"

static bool dispatch_notice(BContext *c, BRequest request)
{
    BReply prepared;
    return invoke(c, B_LOAD_DISPATCH_NOTICE, request, &prepared) &&
           invoke(c, B_DISPATCH_NOTICE, prepared.carried, 0);
}

bool bp_86_10e9(BContext *c, uint8_t spell)
{ return dispatch_notice(c, (BRequest){.key=spell,.label=B_DETECTION}); }

bool bp_86_2f99(BContext *c, uint8_t spell)
{ return dispatch_notice(c, (BRequest){.key=spell,.label=B_PARALYSIS}); }

bool bp_86_1190(BContext *c, uint8_t spell)
{
    BReply multiplier;
    if (!invoke(c, B_SPELL_MULTIPLIER, (BRequest){.key=spell,.label=B_RESULT_NOTICE}, &multiplier))
        return false;
    BRequest ready = multiplier.carried;
    ready.value = multiplier.word;
    ready.d = 9;
    return dispatch_notice(c, ready);
}

bool bp_38_31a2(BContext *c)
{
    /* Each entry names its own registered handler binding. Slot 88 belongs
     * to a different installer, and must not be cleared or assigned here. */
    for (uint16_t slot = 1; slot <= 139; ++slot) {
        if (slot != 88 && !invoke(c, B_INSTALL_HANDLER, (BRequest){.value=slot}, 0))
            return false;
    }
    return true;
}

static bool curse_inventory_found(BContext *c)
{
    BRef member = binding(c, B_ACTIVE);
    if (!bind(c, B_VISITOR, field_ref(c, B_INVENTORY_HEAD, member)))
        return false;
    while (walk(c)) {
        BRef node = binding(c, B_VISITOR);
        if (empty(node) || state(c, B_WALK_FOUND))
            return good(c);
        if (field(c, B_INVENTORY_MARK, node) && !set(c, B_WALK_FOUND, 1))
            return false;
        node = binding(c, B_VISITOR);
        if (!bind(c, B_VISITOR, field_ref(c, B_INVENTORY_NEXT, node)))
            return false;
    }
    return false;
}

static bool confirm(BContext *c, BLabel prompt, uint16_t amount)
{
    BReply answer, prepared;
    if (!invoke(c, B_LOAD_NOTICE, (BRequest){.label=prompt}, &prepared))
        return false;
    BRequest request = prepared.carried;
    request.amount = amount;
    return invoke(c, amount == 0 ? B_READ_ANSWER : B_CONFIRM_COST, request, &answer) &&
           set(c, B_ANSWER, answer.byte);
}

bool bp_1e_083a(BContext *c)
{
    if (!set(c, B_PROMPT_AUX, 0) || !set(c, B_ANSWER, 'Y') || !set(c, B_WALK_FOUND, 0) ||
        !curse_inventory_found(c))
        return false;
    if (!state(c, B_WALK_FOUND)) {
        BReply found;
        if (!probe(c, binding(c, B_ACTIVE), 0x24, &found))
            return false;
        if (!found.byte && !confirm(c, B_CURSE_PROMPT, 0))
            return false;
    }
    if (state(c, B_ANSWER) != 'Y')
        return good(c);
    if (!confirm(c, B_CURSE_CONFIRM, 0x0dac))
        return false;
    if (state(c, B_ANSWER) != 'Y')
        return good(c);
    return bind(c, B_TARGET, binding(c, B_ACTIVE)) && simple(c, B_FINISH_TREATMENT);
}

bool bp_86_12a5(BContext *c)
{
    BReply multiplier, update, rolled;
    static const uint8_t pair_value[6] = {0, 1, 0x33, 0x4c, 0x5b, 0x64};
    if (!set(c, B_PAIR_FIRST, 0x12) ||
        !invoke(c, B_SPELL_MULTIPLIER, (BRequest){.key=state(c, B_SPELL_ID)}, &multiplier))
        return false;
    if (multiplier.byte >= 1 && multiplier.byte <= 6 &&
        !set(c, B_PAIR_SECOND, pair_value[multiplier.byte - 1u]))
        return false;
    BRef target = binding(c, B_TARGET);
    uint8_t first = state(c, B_PAIR_FIRST);
    uint8_t second = state(c, B_PAIR_SECOND);
    if (!invoke(c, B_APPLY_PAIR, (BRequest){.subject=target,.a=first,.b=second}, &update))
        return false;
    if (update.byte && !notice(c, binding(c, B_TARGET), B_PAIR_NOTICE))
        return false;
    target = binding(c, B_TARGET);
    uint8_t spell = state(c, B_SPELL_ID);
    if (!invoke(c, B_SPELL_VALUE_FOR_APPEND, (BRequest){.subject=target,.key=0x0c,.a=spell}, &rolled))
        return false;
    uint8_t result = state(c, B_REPLY_BYTE);
    return append(c, rolled.carried.subject, rolled.carried.key, rolled.word, result, 1);
}

static bool fireball_targets(BContext *c)
{
    uint8_t x = state(c, B_POSITION_X), y = state(c, B_POSITION_Y);
    if (!invoke(c, B_FIND_FIREBALL_TARGETS, (BRequest){.a=x,.b=y,.value=2,.key=0xff,.c=1}, 0))
        return false;
    uint8_t count = state(c, B_CANDIDATE_COUNT);
    if (!set(c, B_SCAN_COUNT, count))
        return false;
    if (state(c, B_SCAN_COUNT)) {
        set(c, B_SCAN_INDEX, 1);
        while (walk(c)) {
            uint8_t slot = state(c, B_SCAN_INDEX);
            uint8_t code = read_cell(c, B_CANDIDATE_CODE, nil(), slot).byte;
            BRef target = read_cell(c, B_CANDIDATE_REF, nil(), code).ref;
            slot = state(c, B_SCAN_INDEX);
            if (!write_cell(c, B_TARGET_SLOT, nil(), slot, (BCell){.ref=target}))
                return false;
            slot = state(c, B_SCAN_INDEX);
            if (slot == state(c, B_SCAN_COUNT))
                break;
            if (!set(c, B_SCAN_INDEX, (uint8_t)(slot + 1u)))
                return false;
        }
    }
    count = state(c, B_CANDIDATE_COUNT);
    return set(c, B_TARGET_COUNT, count);
}

bool bp_86_266b(BContext *c)
{
    if (!set(c, B_EFFECT_BUSY, 1))
        return false;
    BReply value, roll;
    const uint8_t spell = state(c, B_SPELL_ID);
    if (spell == 0x40) {
        if (!dice(c, 1, 3, &value) || !set(c, B_LOCAL_A, (uint8_t)(2u*value.byte + 1u)))
            return false;
    } else if (!invoke(c, B_SPELL_MULTIPLIER,
                       (BRequest){.key=state(c, B_SPELL_ID)}, &value) ||
               !set(c, B_LOCAL_A, value.byte)) {
        return false;
    }
    BRef config = binding(c, B_CONFIG);
    if (!word(c, B_FLAG_WORD, config, 0) && !fireball_targets(c))
        return false;
    uint8_t x = state(c, B_POSITION_X), y = state(c, B_POSITION_Y);
    if (!invoke(c, B_SHOW_AREA, (BRequest){.a=x,.b=y,.d=8}, 0))
        return false;
    uint8_t current = state(c, B_SPELL_ID), power = state(c, B_LOCAL_A);
    if (!invoke(c, B_ROLL_SPELL_NOTICE, (BRequest){.key=current,.c=power,.d=6,.label=B_FIREBALL_NOTICE},
                &roll))
        return false;
    BRequest ready = roll.carried;
    ready.value = roll.word;
    ready.d = 9;
    return dispatch_notice(c, ready);
}

static BRef sleep_target(BContext *c)
{
    uint8_t index = state(c, B_SCAN_INDEX);
    return read_cell(c, B_TARGET_SLOT, nil(), index).ref;
}

static uint8_t sleep_cost(BContext *c)
{
    int kind = sb(field(c, B_BYTE_73, sleep_target(c)));
    switch (kind) {
    case 0: case 1: return 1;
    case 2: return 2;
    case 3: return 4;
    case 4: return 6;
    case 5: return field(c, B_BYTE_2E, sleep_target(c)) ? 20 : 10;
    default: return 20;
    }
}

static bool filter_sleep(BContext *c)
{
    if (!state(c, B_SCAN_COUNT))
        return good(c);
    set(c, B_SCAN_INDEX, 1);
    while (walk(c)) {
        uint8_t cost = sleep_cost(c);
        if (!set(c, B_PAIR_SECOND, cost))
            return false;
        bool reject = field(c, B_BYTE_10C, sleep_target(c)) == 1;
        if (!reject) {
            BReply immune;
            if (!probe(c, sleep_target(c), 0x35, &immune))
                return false;
            reject = immune.byte != 0;
            if (!reject) {
                uint8_t remaining = state(c, B_PAIR_FIRST);
                cost = state(c, B_PAIR_SECOND);
                reject = remaining < cost;
                if (!reject && !set(c, B_PAIR_FIRST, (uint8_t)(remaining - cost)))
                    return false;
            }
        }
        uint8_t index = state(c, B_SCAN_INDEX);
        if (reject && !write_cell(c, B_TARGET_SLOT, nil(), index, (BCell){0}))
            return false;
        index = state(c, B_SCAN_INDEX);
        if (index == state(c, B_SCAN_COUNT))
            return good(c);
        if (!set(c, B_SCAN_INDEX, (uint8_t)(index + 1u)))
            return false;
    }
    return false;
}

bool bp_86_151b(BContext *c)
{
    BReply budget;
    if (!set(c, B_EFFECT_BUSY, 1) || !dice(c, 4, 4, &budget) ||
        !set(c, B_PAIR_FIRST, budget.byte))
        return false;
    uint8_t count = state(c, B_TARGET_COUNT);
    if (!set(c, B_SCAN_COUNT, count) || !filter_sleep(c))
        return false;
    return dispatch_notice(c, (BRequest){.key=state(c, B_SPELL_ID),.label=B_SLEEP_NOTICE});
}
