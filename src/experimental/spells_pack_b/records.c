#include "internal.h"

bool bp_9e_10e4(BContext *c, uint8_t alternate, uint8_t selector, uint16_t *encoded)
{
    uint16_t value = (uint16_t)(selector + 100u);
    if (!set(c, B_LOCAL_RESULT, (uint8_t)value))
        return false;
    if (state(c, B_SELECTOR) == 0x12) {
        value = (uint16_t)(alternate + 1u);
        if (!set(c, B_LOCAL_RESULT, (uint8_t)value))
            return false;
    }
    *encoded = value;
    return good(c);
}

bool bp_5e_0123(BContext *c, BRef member, uint8_t *result)
{
    uint8_t value = field(c, B_BYTE_11C, member);
    if (!set(c, B_SAVED_BYTE, value))
        return false;
    member = binding(c, B_MEMBER);
    if (field(c, B_BYTE_10E, member) == 0) {
        value = state(c, B_SAVED_BYTE);
        uint16_t add = word(c, B_ADJUSTMENT, binding(c, B_CONFIG), 0);
        if (!set(c, B_SAVED_BYTE, (uint8_t)(value + add)))
            return false;
    }
    if (!set(c, B_ADJUST_FLAG, 1))
        return false;
    value = state(c, B_SAVED_BYTE);
    if ((value == 0 || value > 0x60) && !set(c, B_SAVED_BYTE, 1))
        return false;
    value = state(c, B_SAVED_BYTE);
    if (!set(c, B_ADJUSTED_VALUE, (uint8_t)(2u * value)))
        return false;
    member = binding(c, B_MEMBER);
    if (!invoke(c, B_DISPATCH_PAIR_EFFECTS, (BRequest){.subject=member,.key=0x12}, 0) ||
        !set(c, B_ADJUST_FLAG, 0))
        return false;
    value = state(c, B_ADJUSTED_VALUE);
    if (!set(c, B_REPLY_BYTE, value))
        return false;
    *result = state(c, B_REPLY_BYTE);
    return good(c);
}

static bool find_displaced_node(BContext *c)
{
    if (!bind(c, B_FOUND, nil()))
        return false;
    BRef member = binding(c, B_MEMBER);
    if (!bind(c, B_VISITOR, field_ref(c, B_EFFECT_HEAD, member)))
        return false;
    while (walk(c)) {
        BRef node = binding(c, B_VISITOR);
        if (empty(node) || !empty(binding(c, B_FOUND)))
            return good(c);
        uint8_t key = field(c, B_NODE_KEY, node);
        if ((key == 0x0c || key == 0x26) && field(c, B_PAYLOAD, node) < 0x80 &&
            !bind(c, B_FOUND, node))
            return false;
        node = binding(c, B_VISITOR);
        if (!bind(c, B_VISITOR, field_ref(c, B_NODE_NEXT, node)))
            return false;
    }
    return false;
}

static bool encode_pair(BContext *c, BLabel stage, uint8_t selector, uint8_t alternate, BReply *r)
{
    return invoke(c, B_ENCODE_PAIR, (BRequest){.label=stage,.a=selector,.b=alternate}, r);
}

static bool store_code(BContext *c, uint8_t code)
{ return put(c, B_LOCAL_RESULT, binding(c, B_OUTPUT_REF), code); }

bool bp_9e_115c(BContext *c, uint8_t *result)
{
    uint8_t old_a = field(c, B_STATUS_10, binding(c, B_MEMBER));
    if (!set(c, B_LOCAL_A, old_a))
        return false;
    uint8_t old_b = field(c, B_STATUS_16, binding(c, B_MEMBER));
    if (!set(c, B_LOCAL_B, old_b))
        return false;
    uint8_t selector = state(c, B_INPUT_C);
    old_a = state(c, B_LOCAL_A);
    bool reject = selector < old_a;
    if (!reject && state(c, B_INPUT_C) == 0x12) {
        uint8_t alternate = state(c, B_INPUT_A);
        old_b = state(c, B_LOCAL_B);
        reject = alternate < old_b;
    }
    BReply code;
    if (reject) {
        if (!set(c, B_REPLY_BYTE, 0))
            return false;
        selector = state(c, B_INPUT_C);
        uint8_t alternate = state(c, B_INPUT_A);
        if (!encode_pair(c, B_ENCODE_REJECT, selector, alternate, &code) ||
            !store_code(c, (uint8_t)(code.byte + 0x80u)))
            return false;
    } else {
        if (!find_displaced_node(c))
            return false;
        if (!empty(binding(c, B_FOUND))) {
            old_a = state(c, B_LOCAL_A);
            old_b = state(c, B_LOCAL_B);
            if (!encode_pair(c, B_ENCODE_DISPLACED, old_a, old_b, &code) ||
                !set(c, B_LOCAL_OLD_CODE, code.byte) ||
                !invoke(c, B_RESTORE_PAIR, (BRequest){.subject=binding(c, B_FOUND)}, 0))
                return false;
            uint8_t saved = state(c, B_LOCAL_OLD_CODE);
            if (!put(c, B_PAYLOAD, binding(c, B_FOUND), (uint8_t)(saved + 0x80u)))
                return false;
        }
        selector = state(c, B_INPUT_C);
        if (!put(c, B_STATUS_10, binding(c, B_MEMBER), selector))
            return false;
        uint8_t alternate = state(c, B_INPUT_A);
        if (!put(c, B_STATUS_16, binding(c, B_MEMBER), alternate) ||
            !invoke(c, B_REFRESH_CHARACTER, (BRequest){.subject=binding(c, B_MEMBER)}, 0))
            return false;
        old_a = state(c, B_LOCAL_A);
        old_b = state(c, B_LOCAL_B);
        if (!encode_pair(c, B_ENCODE_OUTPUT, old_a, old_b, &code) ||
            !store_code(c, code.byte) || !set(c, B_REPLY_BYTE, 1))
            return false;
    }
    *result = state(c, B_REPLY_BYTE);
    return good(c);
}

static bool replace_found(BContext *c)
{
    BRef entry = binding(c, B_FOUND);
    if (word(c, B_NODE_WORD, entry, 0) > 0) {
        uint16_t offered = word(c, B_INPUT_VALUE, nil(), 0);
        entry = binding(c, B_FOUND);
        if (offered > word(c, B_NODE_WORD, entry, 0))
            return true;
    }
    return word(c, B_INPUT_VALUE, nil(), 0) == 0;
}

bool bp_9e_1656(BContext *c, BRef text)
{
    if (!invoke(c, B_COPY_ATTACH_TEXT, (BRequest){.subject=text,.amount=0x28}, 0))
        return false;
    uint8_t key = state(c, B_INPUT_KEY);
    if (!set(c, B_PENDING_EFFECT, key) ||
        !invoke(c, B_PREPARE_ATTACHMENT, (BRequest){.subject=binding(c, B_MEMBER),.key=9}, 0))
        return false;
    if (state(c, B_PENDING_EFFECT) == 0 ||
        (state(c, B_INPUT_A) && state(c, B_INPUT_C) == 1))
        return notice(c, binding(c, B_MEMBER), B_ATTACHED_NOTICE);

    BReply found;
    BRef member = binding(c, B_MEMBER);
    key = state(c, B_INPUT_KEY);
    if (!probe(c, member, key, &found))
        return false;
    if (found.byte && replace_found(c)) {
        member = binding(c, B_MEMBER);
        key = state(c, B_INPUT_KEY);
        if (!invoke(c, B_REMOVE_EFFECT, (BRequest){.subject=member,.other=binding(c, B_FOUND),.key=key}, 0))
            return false;
    }
    member = binding(c, B_MEMBER);
    key = state(c, B_INPUT_KEY);
    uint16_t value = word(c, B_INPUT_VALUE, nil(), 0);
    uint8_t a = state(c, B_INPUT_D), b = state(c, B_INPUT_B);
    if (!append(c, member, key, value, a, b))
        return false;

    if (!state(c, B_LOCAL_TEXT_LEN))
        return good(c);
    return invoke(c, B_REPORT_ATTACHMENT, (BRequest){.subject=binding(c, B_MEMBER),.key=1}, 0) &&
           simple(c, B_FINISH_ATTACHMENT);
}

static uint8_t item_code(BContext *c)
{
    uint8_t index = state(c, B_SCAN_INDEX);
    BRef object = binding(c, B_OBJECT);
    return read_cell(c, B_ITEM_CODE, object, index).byte;
}

static bool eligible_item(BContext *c)
{
    if (state(c, B_SELECTOR) != 0 && item_code(c) > 0x80)
        return true;
    return state(c, B_SELECTOR) == 0 && item_code(c) != 0;
}

bool bp_86_044e(BContext *c)
{
    BReply found;
    if (!probe(c, binding(c, B_ACTIVE), 0x10, &found))
        return false;
    bool opens = found.byte != 0;
    if (!opens && sb(field(c, B_BYTE_96, binding(c, B_ACTIVE))) > 0) {
        uint8_t category = field(c, B_CAT_INDEX, binding(c, B_OBJECT));
        opens = read_cell(c, B_CATEGORY, nil(), category).byte == 0x0c;
    }
    if (opens && !put(c, B_ITEM_GATE, binding(c, B_OBJECT), 0))
        return false;
    if (field(c, B_ITEM_GATE, binding(c, B_OBJECT)))
        return good(c);
    set(c, B_SCAN_INDEX, 1);
    while (walk(c)) {
        if (eligible_item(c)) {
            uint8_t code = item_code(c);
            if (!invoke(c, B_APPEND_ITEM, (BRequest){.key=code}, 0))
                return false;
            BRef object = binding(c, B_OBJECT);
            uint8_t count = state(c, B_OBJECT_COUNT);
            if (!write_cell(c, B_OBJECT_SLOT, nil(), count, (BCell){.ref=object}))
                return false;
            count = state(c, B_OBJECT_COUNT); /* The write can alias the count. */
            if (!set(c, B_OBJECT_COUNT, (uint8_t)(count + 1u)))
                return false;
        }
        uint8_t i = state(c, B_SCAN_INDEX);
        if (i == 3)
            return good(c);
        if (!set(c, B_SCAN_INDEX, (uint8_t)(i + 1u)))
            return false;
    }
    return false;
}

static uint8_t delay(BContext *c, uint8_t index)
{ return read_cell(c, B_RECORD_DELAY, nil(), index).byte; }

static bool set_delay(BContext *c, uint8_t index, uint8_t new_delay)
{ return write_cell(c, B_RECORD_DELAY, nil(), index, (BCell){.byte=new_delay}); }

bool bp_7d_0b0a(BContext *c)
{
    if (!set(c, B_SCAN_INDEX, 1) || !bind(c, B_VISITOR, binding(c, B_PARTY)))
        return false;
    while (walk(c)) {
        BRef member = binding(c, B_VISITOR);
        if (empty(member))
            return good(c);
        uint8_t index = state(c, B_SCAN_INDEX);
        uint8_t remaining = delay(c, index);
        if (!set_delay(c, index, (uint8_t)(remaining - 1)))
            return false;

        index = state(c, B_SCAN_INDEX);
        if (!delay(c, index) && !field(c, B_BYTE_2C, binding(c, B_VISITOR))) {
            BReply reply;
            if (!set(c, B_EMPTY, 0) ||
                !invoke(c, B_SCRIBE_NEXT, (BRequest){.subject=binding(c, B_VISITOR)}, &reply) ||
                !set(c, B_REPLY_BYTE, reply.byte))
                return false;
            if (!state(c, B_REPLY_BYTE) &&
                (!invoke(c, B_MEMORIZE_NEXT, (BRequest){.subject=binding(c, B_VISITOR)}, &reply) ||
                 !set(c, B_REPLY_BYTE, reply.byte)))
                return false;
            uint8_t periods = state(c, B_REPLY_BYTE);
            index = state(c, B_SCAN_INDEX);
            if (!set_delay(c, index, (uint8_t)(3u*periods)))
                return false;
        }
        member = binding(c, B_VISITOR);
        if (!bind(c, B_VISITOR, field_ref(c, B_PARTY_NEXT, member)))
            return false;
        index = state(c, B_SCAN_INDEX);
        if (!set(c, B_SCAN_INDEX, (uint8_t)(index + 1u)))
            return false;
    }
    return false;
}
