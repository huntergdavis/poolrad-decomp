#include "spells.h"

/* Derived from pinned src/recovered/overlay_*_dos16.c. The names of cells
 * and requests do not assert identities for unresolved original fields. */
static const PfRef root = { 0, PF_ROOT };

static PfStatus latch(PfHost *h, PfStatus status)
{
    if (h->status == PF_OK)
        h->status = status == PF_OK || status == PF_STOP ? status : PF_REFUSED;
    return h->status;
}

static PfScalar word(uint16_t value)
{
    return (PfScalar){ value, 1 };
}

static PfStatus read_scalar(PfHost *h, PfField field, PfRef at, uint16_t index,
                            uint16_t limit, uint16_t *out)
{
    PfValue v = {0};
    if (h->status != PF_OK || latch(h, h->read(h->user, field, at, index, &v)) != PF_OK)
        return h->status;
    if (v.scalar.present != 1 || v.scalar.value > limit ||
        v.ref.token || v.ref.role != PF_ROOT)
        return latch(h, PF_REFUSED);
    *out = v.scalar.value;
    return PF_OK;
}

static PfStatus read_ref(PfHost *h, PfField field, PfRef at, uint16_t index,
                         PfRole role, PfRef *out)
{
    PfValue v = {0};
    if (h->status != PF_OK || latch(h, h->read(h->user, field, at, index, &v)) != PF_OK)
        return h->status;
    if (v.scalar.present || v.scalar.value || v.ref.role != role)
        return latch(h, PF_REFUSED);
    *out = v.ref;
    return PF_OK;
}

static PfStatus write_value(PfHost *h, PfField field, PfRef at,
                            uint16_t index, PfValue value)
{
    if (h->status != PF_OK)
        return h->status;
    return latch(h, h->write(h->user, field, at, index, &value));
}

static PfStatus request(PfHost *h, PfService service, PfRequest input,
                        uint16_t limit, uint16_t *out)
{
    PfValue v = {0};
    if (h->status != PF_OK || latch(h, h->service(h->user, service, &input, &v)) != PF_OK)
        return h->status;
    if (v.ref.token || v.ref.role != PF_ROOT ||
        (out ? v.scalar.present != 1 || v.scalar.value > limit
             : v.scalar.present || v.scalar.value))
        return latch(h, PF_REFUSED);
    if (out)
        *out = v.scalar.value;
    return PF_OK;
}

#define TRY(expr) do { PfStatus st_ = (expr); if (st_ != PF_OK) return st_; } while (0)
#define BYTE(field, at, out) TRY(read_scalar(h, field, at, 0, UINT8_MAX, &(out)))
#define WORD(field, at, out) TRY(read_scalar(h, field, at, 0, UINT16_MAX, &(out)))
#define INDEX_BYTE(field, at, index, out) TRY(read_scalar(h, field, at, index, UINT8_MAX, &(out)))
#define INDEX_WORD(field, at, index, out) TRY(read_scalar(h, field, at, index, UINT16_MAX, &(out)))
#define REF(field, at, role, out) TRY(read_ref(h, field, at, 0, role, &(out)))
#define INDEX_REF(field, at, index, role, out) TRY(read_ref(h, field, at, index, role, &(out)))
#define STORE(field, at, value) TRY(write_value(h, field, at, 0, (PfValue){.scalar = word(value)}))
#define INDEX_STORE(field, at, index, value) TRY(write_value(h, field, at, index, (PfValue){.scalar = word(value)}))
#define LINK(field, at, value) TRY(write_value(h, field, at, 0, (PfValue){.ref = value}))
#define CALL(service, ...) TRY(request(h, service, (PfRequest){__VA_ARGS__}, 0, 0))
#define BYTE_CALL(service, out, ...) TRY(request(h, service, (PfRequest){__VA_ARGS__}, UINT8_MAX, &(out)))
#define WORD_CALL(service, out, ...) TRY(request(h, service, (PfRequest){__VA_ARGS__}, UINT16_MAX, &(out)))

static PfStatus test_payload(PfHost *h, uint16_t slot, uint16_t reason, uint16_t *allowed)
{
    PfRef record, payload;
    uint16_t byte;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    REF(PF_PAYLOAD_ARG, root, PF_PAYLOAD, payload);
    BYTE(PF_PAYLOAD_BYTE, payload, byte);
    BYTE_CALL(PF_TEST_PAYLOAD, *allowed, .object = record, .key = word(slot),
              .first = word(byte), .second = word(reason));
    return PF_OK;
}

static PfStatus slot_15(PfHost *h)
{
    PfRef record, member;
    uint16_t allowed, gate, mode;
    TRY(test_payload(h, 0x0f, 0x0a, &allowed));
    if (!allowed)
        return PF_OK;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    BYTE(PF_RECORD_GATE, record, gate);
    if (gate <= 1)
        return PF_OK;
    STORE(PF_DAMAGE_FLAGS, root, 0);
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    CALL(PF_NOTIFY_RECORD, .object = record, .first = word(1),
         .second = word(0), .third = word(0));
    BYTE(PF_GAME_MODE, root, mode);
    if (mode != 5) {
        REF(PF_LIVE_MEMBER, root, PF_MEMBER, member);
        CALL(PF_NOTIFY_LIVE_MEMBER, .object = member);
    }
    return PF_OK;
}

static PfStatus slot_62(PfHost *h)
{
    PfRef record;
    uint16_t allowed, healed;
    TRY(test_payload(h, 0x3e, 0x3c, &allowed));
    if (!allowed)
        return PF_OK;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    BYTE_CALL(PF_APPLY_HEALING, healed, .object = record, .first = word(1), .second = word(1));
    if (healed) {
        REF(PF_RECORD_ARG, root, PF_RECORD, record);
        CALL(PF_NOTIFY_HEALED, .object = record);
    }
    return PF_OK;
}

static PfStatus apply_tag_pair(PfHost *h)
{
    for (uint16_t key = 0x2b; key <= 0x2c; ++key) {
        uint16_t a, b, c, d, mode;
        WORD(PF_TAG_FIRST, root, a);
        WORD(PF_TAG_SECOND, root, b);
        WORD(PF_TAG_THIRD, root, c);
        WORD(PF_TAG_FOURTH, root, d);
        BYTE(PF_TAG_INPUT, root, mode);
        CALL(PF_APPLY_TAG, .key = word(key), .amount = word(mode), .first = word(a),
             .second = word(b), .third = word(c), .fourth = word(d));
    }
    return PF_OK;
}

static PfStatus fields_of_record(PfHost *h, PfRef *fields)
{
    PfRef record;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    REF(PF_RECORD_FIELDS, record, PF_FIELDS, *fields);
    return PF_OK;
}

static PfStatus target_of_record(PfHost *h, PfRef *target)
{
    PfRef fields;
    TRY(fields_of_record(h, &fields));
    REF(PF_FIELDS_TARGET, fields, PF_TARGET, *target);
    return PF_OK;
}

static PfStatus drain(PfHost *h, uint16_t mode)
{
    PfRef target;
    TRY(target_of_record(h, &target));
    CALL(PF_DRAIN_POINTS, .object = target, .key = word(mode));
    return PF_OK;
}

static PfStatus slot_2901(PfHost *h)
{
    PfRef record;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    CALL(PF_APPLY_FIXED_RECORD_EFFECT, .object = record, .key = word(0x3c));
    return PF_OK;
}

static PfStatus slot_1a19(PfHost *h)
{
    PfRef target;
    uint16_t value;
    STORE(PF_DAMAGE_FLAGS, root, 9);
    TRY(target_of_record(h, &target));
    WORD_CALL(PF_LOOKUP_FIELD_TARGET, value, .object = target, .first = word(2), .second = word(0x0a));
    CALL(PF_NOTIFY_LOOKUP_RESULT, .amount = word(value), .first = word(0), .second = word(0));
    return PF_OK;
}

static PfStatus publish_linked_target(PfHost *h)
{
    PfRef target;
    TRY(target_of_record(h, &target));
    LINK(PF_CURRENT_TARGET, root, target);
    return PF_OK;
}

static PfStatus append_linked_effects(PfHost *h, uint16_t key, uint16_t amount)
{
    PfRef record, target;
    uint16_t value;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    CALL(PF_STAGE_RECORD_EFFECT, .object = record, .key = word(key), .amount = word(amount));
    REF(PF_CURRENT_TARGET, root, PF_TARGET, target);
    WORD_CALL(PF_LOOKUP_CURRENT_TARGET, value, .object = target);
    CALL(PF_APPLY_LOOKUP_EFFECT, .amount = word(value), .first = word(1));
    REF(PF_CURRENT_TARGET, root, PF_TARGET, target);
    CALL(PF_APPLY_CURRENT_TARGET_EFFECT, .object = target, .key = word(0x3a),
         .first = word(0), .second = word(0xff), .third = word(0));
    REF(PF_CURRENT_TARGET, root, PF_TARGET, target);
    CALL(PF_TAG_CURRENT_TARGET, .object = target, .key = word(0x3a),
         .other = {0, PF_TARGET}, .first = word(0));
    return PF_OK;
}

static PfStatus slot_18b5(PfHost *h)
{
    TRY(publish_linked_target(h));
    return append_linked_effects(h, 0x4b, 0xcf);
}

static PfStatus linked_byte_10_gated_pair_append_and_dispatch(PfHost *h)
{
    PfRef target, text;
    uint16_t gate;
    TRY(publish_linked_target(h));
    REF(PF_CURRENT_TARGET, root, PF_TARGET, target);
    BYTE(PF_TARGET_GATE, target, gate);
    if (gate >= 0x13)
        return PF_OK;
    TRY(append_linked_effects(h, 0x4a, 0));
    REF(PF_CURRENT_TARGET, root, PF_TARGET, target);
    REF(PF_TEXT_LOCAL, root, PF_LOCAL_TEXT, text);
    CALL(PF_COPY_LINKED_TEXT, .object = target, .other = text);
    CALL(PF_SHOW_LINKED_TEXT, .first = word(0x0a), .second = word(1));
    return PF_OK;
}

static PfStatus slot_2730(PfHost *h)
{
    PfRef record, fields, payload;
    uint16_t state, value, count, allowed;
    STORE(PF_COUNT_LOCAL, root, 0);
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    BYTE(PF_RECORD_STATE, record, state);
    if (state == 5) {
        TRY(fields_of_record(h, &fields));
        BYTE(PF_FIELDS_COUNT, fields, value);
        if (value < 6) {
            TRY(fields_of_record(h, &fields));
            BYTE(PF_FIELDS_COUNT, fields, value);
            STORE(PF_COUNT_LOCAL, root, (uint8_t)(6u - value));
        }
    }
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    BYTE(PF_RECORD_STATE, record, state);
    if (state == 4)
        STORE(PF_COUNT_LOCAL, root, 6);
    BYTE(PF_COUNT_LOCAL, root, count);
    if (!count)
        return PF_OK;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    BYTE(PF_COUNT_LOCAL, root, count);
    BYTE_CALL(PF_SET_RECORD_EFFECT, allowed, .object = record, .amount = word(count));
    if (!allowed)
        return PF_OK;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    CALL(PF_STAGE_RECORD_EFFECT, .object = record, .key = word(0x5f));
    BYTE_CALL(PF_READ_DICE, value, .first = word(1), .second = word(4));
    CALL(PF_APPLY_STAGED_RECORD_EFFECT, .amount = word((uint16_t)(value + 1u)),
         .first = word(0xff), .second = word(1));
    REF(PF_PAYLOAD_ARG, root, PF_PAYLOAD, payload);
    STORE(PF_PAYLOAD_ACTIVE, payload, 0);
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    REF(PF_PAYLOAD_ARG, root, PF_PAYLOAD, payload);
    CALL(PF_ROUTE_PAYLOAD_EFFECT, .object = record, .other = payload, .key = word(0x63));
    return PF_OK;
}

static PfStatus slot_2c09(PfHost *h)
{
    PfRef record, text;
    uint16_t selection;
    REF(PF_SELECTED_RECORD, root, PF_RECORD, record);
    WORD_CALL(PF_QUERY_SELECTED_EFFECT, selection, .object = record, .key = word(0x27));
    REF(PF_TEXT_LOCAL, root, PF_LOCAL_TEXT, text);
    CALL(PF_STAGE_SELECTED_TEXT, .object = text, .amount = word(selection));
    CALL(PF_USE_SELECTED_TEXT, .key = {0});
    return PF_OK;
}

static PfStatus slot_2e4d(PfHost *h)
{
    PfRef record, text;
    uint16_t gate, value;
    REF(PF_EFFECT_RECORD, root, PF_RECORD, record);
    BYTE_CALL(PF_TEST_RECORD_EFFECT, gate, .object = record, .key = word(0x37));
    if (gate) {
        STORE(PF_EFFECT_GATE, root, 1);
        REF(PF_EFFECT_RECORD, root, PF_RECORD, record);
        CALL(PF_ROUTE_PAYLOAD_EFFECT, .object = record, .other = {0, PF_PAYLOAD},
             .key = word(0x16));
        STORE(PF_EFFECT_GATE, root, 0);
        return PF_OK;
    }
    BYTE_CALL(PF_TEST_EXISTING_EFFECT, gate, .key = {0});
    if (gate)
        return PF_OK;
    REF(PF_EFFECT_RECORD, root, PF_RECORD, record);
    CALL(PF_STAGE_HEALING, .object = record);
    BYTE_CALL(PF_READ_DICE, value, .first = word(1), .second = word(4));
    BYTE_CALL(PF_APPLY_STAGED_HEALING, gate, .amount = word((uint16_t)(value + 8u)), .first = word(0));
    if (gate) {
        REF(PF_EFFECT_RECORD, root, PF_RECORD, record);
        REF(PF_TEXT_LOCAL, root, PF_LOCAL_TEXT, text);
        CALL(PF_STAGE_HEALED_TEXT, .object = record, .other = text, .key = word(1));
        CALL(PF_SHOW_HEALED_TEXT, .key = {0});
    }
    return PF_OK;
}

static PfStatus slot_1081(PfHost *h, PfScalar *result)
{
    PfRef target, output, text;
    uint16_t mode, found, value;
    STORE(PF_RESULT_LOCAL, root, 0);
    REF(PF_TARGET_ARG, root, PF_TARGET, target);
    BYTE(PF_MODE_ARG, root, mode);
    REF(PF_OUTPUT_LOCAL, root, PF_LOCAL_OUTPUT, output);
    BYTE_CALL(PF_FIND_OUTPUT_TARGET, found, .object = target, .other = output, .key = word(mode));
    if (found) {
        REF(PF_TARGET_ARG, root, PF_TARGET, target);
        REF(PF_TEXT_LOCAL, root, PF_LOCAL_TEXT, text);
        CALL(PF_STAGE_EDIT_TEXT, .object = target, .other = text);
        CALL(PF_SHOW_EDIT_TEXT, .first = word(0x0a), .second = word(1));
        REF(PF_TARGET_ARG, root, PF_TARGET, target);
        BYTE(PF_MODE_ARG, root, mode);
        REF(PF_OUTPUT_TARGET, root, PF_TARGET, output);
        CALL(PF_SEND_EDIT_TARGET, .object = target, .other = output, .key = word(mode));
        STORE(PF_RESULT_LOCAL, root, 1);
    }
    BYTE(PF_RESULT_LOCAL, root, value);
    *result = word(value);
    return PF_OK;
}

static PfStatus step(PfHost *h)
{
    if (!h->step)
        return latch(h, PF_REFUSED);
    if (h->status != PF_OK)
        return h->status;
    return latch(h, h->step(h->user) == PF_OK ? PF_OK : PF_REFUSED);
}

static uint16_t signed_index(uint16_t byte)
{
    return byte < 0x80 ? byte : (uint16_t)(byte - 0x100);
}

static PfStatus record_byte(PfHost *h, PfField field, uint16_t *out)
{
    PfRef record;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    BYTE(field, record, *out);
    return PF_OK;
}

static PfStatus store_record_byte(PfHost *h, PfField field, uint16_t value)
{
    PfRef record;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    STORE(field, record, value);
    return PF_OK;
}

static PfStatus notice(PfHost *h, PfNotice label)
{
    PfRef record, text;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    REF(PF_TEXT_LOCAL, root, PF_LOCAL_TEXT, text);
    CALL(PF_STAGE_NOTICE, .object = record, .other = text, .key = word(label));
    CALL(PF_SHOW_NOTICE, .first = word(0x0a), .second = word(1));
    return PF_OK;
}

static PfStatus read_level(PfHost *h, uint16_t i, uint16_t *out)
{
    PfRef record;
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    INDEX_BYTE(PF_RECORD_LEVEL, record, signed_index(i), *out);
    return PF_OK;
}

static PfStatus compute_weight(PfHost *h, uint16_t *out)
{
    uint16_t i, level, con, addend, weight;
    STORE(PF_INDEX_LOCAL, root, 0);
    for (;;) {
        TRY(step(h));
        BYTE(PF_INDEX_LOCAL, root, i);
        TRY(read_level(h, i, &level));
        if (level && level < 0x80) {
            BYTE(PF_INDEX_LOCAL, root, i);
            if (i == 2) {
                TRY(read_level(h, i, &level));
                TRY(record_byte(h, PF_RECORD_CON, &con));
                addend = (uint8_t)(((int)con - 15) * (level < 0x80 ? (int)level : (int)level - 256));
            } else {
                TRY(record_byte(h, PF_RECORD_CON, &con));
                BYTE(PF_INDEX_LOCAL, root, i);
                TRY(read_level(h, i, &level));
                addend = (uint8_t)(con > 15 ? 2u * level : level);
            }
            BYTE(PF_WEIGHT_LOCAL, root, weight);
            STORE(PF_WEIGHT_LOCAL, root, (uint8_t)(weight + addend));
        }
        BYTE(PF_INDEX_LOCAL, root, i);
        if (i == 7)
            break;
        BYTE(PF_INDEX_LOCAL, root, i);
        STORE(PF_INDEX_LOCAL, root, (uint8_t)(i + 1u));
    }
    BYTE(PF_WEIGHT_LOCAL, root, weight);
    if (!weight)
        STORE(PF_WEIGHT_LOCAL, root, 1);
    BYTE(PF_WEIGHT_LOCAL, root, *out);
    return PF_OK;
}

static PfStatus slot_0233(PfHost *h)
{
    PfRef record;
    uint16_t con, base, current, delta, weight, level;
    TRY(notice(h, PF_NOTICE_0233));
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    BYTE(PF_RECORD_CON, record, con);
    STORE(PF_RECORD_CON, record, (uint8_t)(con + 1u));
    TRY(record_byte(h, PF_RECORD_CON, &con));
    if (con >= 0x14) {
        REF(PF_RECORD_ARG, root, PF_RECORD, record);
        CALL(PF_APPEND_EFFECT, .object = record, .key = word(0x3e), .amount = word(0x3c),
             .first = word(0xff), .second = word(1));
        return PF_OK;
    }
    TRY(record_byte(h, PF_RECORD_BASE, &base));
    TRY(record_byte(h, PF_RECORD_VALUE, &current));
    STORE(PF_DELTA_LOCAL, root, (uint8_t)(current - base));
    STORE(PF_WEIGHT_LOCAL, root, 0);
    TRY(record_byte(h, PF_RECORD_CON, &con));
    if (con < 15)
        return PF_OK;
    TRY(compute_weight(h, &weight));
    if (!weight)
        return latch(h, PF_REFUSED);
    BYTE(PF_DELTA_LOCAL, root, delta);
    STORE(PF_DELTA_LOCAL, root, (uint8_t)(delta / weight));
    TRY(record_byte(h, PF_RECORD_CON, &con));
    if (con >= 17) {
        TRY(read_level(h, 2, &level));
        if (!level || level >= 0x80)
            return PF_OK;
    }
    BYTE(PF_DELTA_LOCAL, root, delta);
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    BYTE(PF_RECORD_VALUE, record, current);
    STORE(PF_RECORD_VALUE, record, (uint8_t)(current + delta));
    BYTE(PF_DELTA_LOCAL, root, delta);
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    BYTE(PF_RECORD_GATE, record, current);
    STORE(PF_RECORD_GATE, record, (uint8_t)(current + delta));
    return PF_OK;
}

static PfStatus slot_09c0(PfHost *h)
{
    PfRef payload, record;
    uint16_t value;
    CALL(PF_STAGE_DICE_INPUT, .first = word(1));
    REF(PF_PAYLOAD_ARG, root, PF_PAYLOAD, payload);
    BYTE(PF_PAYLOAD_BYTE, payload, value);
    BYTE_CALL(PF_READ_DICE, value, .second = word((uint16_t)(value + 1u)));
    if (value <= 1)
        return PF_OK;
    BYTE(PF_CURRENT_SPELL, root, value);
    if (!value)
        return PF_OK;
    BYTE(PF_PAYLOAD_GATE, root, value);
    if (value)
        return PF_OK;
    CALL(PF_RESET_SPELL_STATE, .first = word(0));
    TRY(notice(h, PF_NOTICE_09C0));
    REF(PF_PAYLOAD_ARG, root, PF_PAYLOAD, payload);
    BYTE(PF_PAYLOAD_BYTE, payload, value);
    STORE(PF_PAYLOAD_BYTE, payload, (uint8_t)(value - 1u));
    REF(PF_PAYLOAD_ARG, root, PF_PAYLOAD, payload);
    BYTE(PF_PAYLOAD_BYTE, payload, value);
    if (!value) {
        REF(PF_RECORD_ARG, root, PF_RECORD, record);
        CALL(PF_ROUTE_PAYLOAD_EFFECT, .object = record, .other = {0, PF_PAYLOAD}, .key = word(0x1c));
    }
    return PF_OK;
}

static PfStatus slot_0a65(PfHost *h)
{
    PfRef fields, record, selected;
    uint16_t value;
    TRY(fields_of_record(h, &fields));
    BYTE(PF_FIELDS_SECOND, fields, value);
    if (value)
        TRY(notice(h, PF_NOTICE_0A65));
    TRY(fields_of_record(h, &fields));
    STORE(PF_FIELDS_SECOND, fields, 0);
    TRY(fields_of_record(h, &fields));
    STORE(PF_FIELDS_FIRST, fields, 0);
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    CALL(PF_UPDATE_RECORD, .object = record);
    TRY(record_byte(h, PF_RECORD_LIMIT, &value));
    if (value <= 0x34) {
        TRY(store_record_byte(h, PF_RECORD_LIMIT, 0x32));
    } else {
        REF(PF_RECORD_ARG, root, PF_RECORD, record);
        BYTE(PF_RECORD_LIMIT, record, value);
        STORE(PF_RECORD_LIMIT, record, (uint8_t)(value - 2u));
    }
    TRY(record_byte(h, PF_RECORD_LIMIT, &value));
    TRY(store_record_byte(h, PF_RECORD_LIMIT_MIRROR, value));
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    REF(PF_SELECTED_RECORD, root, PF_RECORD, selected);
    TRY(request(h, PF_SAME_REFERENCE, (PfRequest){.object = record, .other = selected}, 1, &value));
    if (value) {
        REF(PF_RECORD_ARG, root, PF_RECORD, record);
        CALL(PF_REFRESH_SELECTED, .object = record);
    }
    return PF_OK;
}

static PfStatus slot_0b1b(PfHost *h)
{
    PfRef payload, record, text;
    uint16_t value;
    REF(PF_PAYLOAD_ARG, root, PF_PAYLOAD, payload);
    STORE(PF_PAYLOAD_ACTIVE, payload, 0);
    BYTE(PF_EFFECT_GATE, root, value);
    if (!value) {
        REF(PF_RECORD_ARG, root, PF_RECORD, record);
        REF(PF_TEXT_LOCAL, root, PF_LOCAL_TEXT, text);
        CALL(PF_STAGE_NOTICE, .object = record, .other = text, .key = word(PF_NOTICE_0B1B),
             .first = word(6));
        CALL(PF_APPLY_PREPARED_TEXT, .key = {0});
    }
    REF(PF_PAYLOAD_ARG, root, PF_PAYLOAD, payload);
    BYTE(PF_PAYLOAD_BYTE, payload, value);
    TRY(store_record_byte(h, PF_RECORD_NIBBLE, value >> 4));
    TRY(store_record_byte(h, PF_RECORD_TOGGLE, 1));
    TRY(store_record_byte(h, PF_RECORD_MARK, 0));
    TRY(read_level(h, 2, &value));
    TRY(store_record_byte(h, PF_RECORD_LEVEL_COPY, value));
    TRY(store_record_byte(h, PF_RECORD_SIZE, 0x0c));
    TRY(record_byte(h, PF_RECORD_SENTINEL, &value));
    if (value == 0xb3)
        TRY(store_record_byte(h, PF_RECORD_SENTINEL, 0));
    return store_record_byte(h, PF_RECORD_CLEAR, 0);
}

static PfStatus process_bonus_node(PfHost *h)
{
    PfRef node, text;
    uint16_t key, value, bonus;
    STORE(PF_BONUS_LOCAL, root, 0);
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    BYTE(PF_NODE_KEY, node, key);
    INDEX_BYTE(PF_BONUS_TABLE, root, signed_index(key), value);
    if (value >= 6) {
        BYTE(PF_BONUS_LOCAL, root, bonus);
        STORE(PF_BONUS_LOCAL, root, (uint8_t)(bonus + 1u));
    }
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    BYTE(PF_NODE_KIND, node, value);
    if (value == 7) {
        BYTE(PF_BONUS_LOCAL, root, bonus);
        STORE(PF_BONUS_LOCAL, root, (uint8_t)(bonus + 2u));
    }
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    BYTE(PF_BONUS_LOCAL, root, bonus);
    BYTE_CALL(PF_COMPUTE_NODE_BONUS, value, .object = node, .first = word(0), .amount = word(bonus));
    STORE(PF_SAVED_LOCAL, root, value);
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    CALL(PF_STAGE_NODE_EFFECT, .object = node, .key = word(0x34));
    BYTE_CALL(PF_READ_DICE, value, .first = word(1), .second = word(4));
    BYTE(PF_SAVED_LOCAL, root, bonus);
    REF(PF_TEXT_LOCAL, root, PF_LOCAL_TEXT, text);
    CALL(PF_STAGE_NODE_TEXT, .object = text, .key = word(PF_NOTICE_1BA8), .amount = word(value),
         .first = word(0x0c), .second = word(0), .third = word(1), .fourth = word(bonus));
    CALL(PF_APPLY_NODE_EFFECT, .key = {0});
    return PF_OK;
}

static PfStatus slot_1ba8(PfHost *h)
{
    PfRef node, record, next;
    uint16_t value, key;
    REF(PF_LIST_HEAD, root, PF_NODE, node);
    LINK(PF_CURSOR_LOCAL, root, node);
    for (;;) {
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        if (!node.token)
            return PF_OK;
        TRY(step(h));
        CALL(PF_REMOVE_NODE_EFFECT, .object = node, .other = {0, PF_NODE}, .key = word(0x52));
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        BYTE(PF_NODE_GATE, node, value);
        if (value) {
            REF(PF_RECORD_ARG, root, PF_RECORD, record);
            BYTE_CALL(PF_QUERY_RECORD_KEY, key, .object = record);
            REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
            BYTE(PF_NODE_KEY, node, value);
            if (value == key)
                TRY(process_bonus_node(h));
        }
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        REF(PF_NODE_NEXT, node, PF_NODE, next);
        LINK(PF_CURSOR_LOCAL, root, next);
    }
}

static PfStatus scan_2f57(PfHost *h)
{
    PfRef record, node, next, output, aux;
    uint16_t value, match = 0, first, second;
    STORE(PF_DONE_LOCAL, root, 0);
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    REF(PF_RECORD_LIST, record, PF_NODE, node);
    LINK(PF_CURSOR_LOCAL, root, node);
    TRY(record_byte(h, PF_RECORD_MATCH_FIRST, &value));
    if (value == 0x12) {
        TRY(record_byte(h, PF_RECORD_MATCH_SECOND, &value));
        match = value == 0x64;
    }
    STORE(PF_MATCH_LOCAL, root, match);
    for (;;) {
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        if (!node.token)
            break;
        BYTE(PF_DONE_LOCAL, root, value);
        if (value)
            break;
        TRY(step(h));
        BYTE(PF_NODE_KEY, node, value);
        if (value == 0x26) {
            int remove = 0;
            INDEX_REF(PF_OUTPUT_LOCAL, root, 0, PF_LOCAL_OUTPUT, output);
            INDEX_REF(PF_OUTPUT_LOCAL, root, 1, PF_LOCAL_OUTPUT, aux);
            CALL(PF_READ_NODE_TRAITS, .object = node, .other = output, .output = aux);
            BYTE(PF_MATCH_LOCAL, root, match);
            if (match) {
                REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
                BYTE(PF_NODE_KEY, node, value);
                remove = value < 0x80;
            }
            if (!remove) {
                INDEX_BYTE(PF_OUTPUT_BYTE, root, 0, first);
                if (first == 0x12) {
                    INDEX_BYTE(PF_OUTPUT_BYTE, root, 1, second);
                    if (second == 0x64) {
                        BYTE(PF_MATCH_LOCAL, root, match);
                        remove = !match;
                    }
                }
            }
            if (remove) {
                REF(PF_RECORD_ARG, root, PF_RECORD, record);
                REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
                CALL(PF_REMOVE_RECORD_NODE, .object = record, .other = node, .key = word(0x26));
                STORE(PF_DONE_LOCAL, root, 1);
            }
        }
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        REF(PF_NODE_NEXT, node, PF_NODE, next);
        LINK(PF_CURSOR_LOCAL, root, next);
    }
    return PF_OK;
}

static PfStatus slot_2f57(PfHost *h)
{
    PfRef record, output;
    uint16_t value, mode;
    BYTE(PF_MODE_ARG, root, value);
    if (value)
        return scan_2f57(h);
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    REF(PF_PAIR_EFFECT_OUTPUT, root, PF_LOCAL_OUTPUT, output);
    BYTE_CALL(PF_LOOKUP_RECORD_PAIR, value, .object = record, .other = output,
              .first = word(0x12), .second = word(0x64));
    if (value) {
        BYTE(PF_GAME_MODE, root, mode);
        if (mode == 5)
            STORE(PF_GAME_MODE, root, 2);
        TRY(notice(h, PF_NOTICE_2F57));
        if (mode == 5)
            STORE(PF_GAME_MODE, root, 5);
    }
    STORE(PF_REDRAW, root, 1);
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    BYTE(PF_PAIR_EFFECT_BYTE, root, value);
    CALL(PF_APPEND_EFFECT, .object = record, .key = word(0x26), .amount = word(0),
         .first = word(value), .second = word(1));
    return PF_OK;
}

static PfStatus local_record_byte(PfHost *h, PfField field, uint16_t index, uint16_t *out)
{
    PfRef record;
    REF(PF_RECORD_LOCAL, root, PF_RECORD, record);
    INDEX_BYTE(field, record, index, *out);
    return PF_OK;
}

static PfStatus local_notice(PfHost *h, PfNotice label)
{
    PfRef record, text;
    REF(PF_RECORD_LOCAL, root, PF_RECORD, record);
    REF(PF_TEXT_LOCAL, root, PF_LOCAL_TEXT, text);
    CALL(PF_STAGE_NOTICE, .object = record, .other = text, .key = word(label));
    CALL(PF_SHOW_NOTICE, .first = word(0x0a), .second = word(1));
    return PF_OK;
}

static PfStatus local_fields(PfHost *h, PfRef *out)
{
    PfRef record;
    REF(PF_RECORD_LOCAL, root, PF_RECORD, record);
    REF(PF_RECORD_FIELDS, record, PF_FIELDS, *out);
    return PF_OK;
}

static PfStatus slot_2414(PfHost *h)
{
    PfRef record, output, aux, fields, text;
    uint16_t index, mode, value, quotient;
    REF(PF_SELECTED_RECORD, root, PF_RECORD, record);
    LINK(PF_RECORD_LOCAL, root, record);
    STORE(PF_SELECT_BYTE_LOCAL, root, 1);
    STORE(PF_SELECT_WORD_LOCAL, root, UINT16_MAX);
    REF(PF_OUTPUT_ARG, root, PF_LOCAL_OUTPUT, output);
    STORE(PF_OUTPUT_BYTE, output, 0);
    BYTE(PF_INDEX_ARG, root, index);
    STORE(PF_INDEX_LOCAL, root, index);
    BYTE(PF_INDEX_LOCAL, root, index);
    if (!index) {
        INDEX_REF(PF_OUTPUT_LOCAL, root, 0, PF_LOCAL_OUTPUT, output);
        INDEX_REF(PF_OUTPUT_LOCAL, root, 1, PF_LOCAL_OUTPUT, aux);
        BYTE_CALL(PF_CHOOSE_INDEX, index, .object = output, .other = aux,
                  .first = word(0), .second = word(1));
        STORE(PF_INDEX_LOCAL, root, index);
    }
    BYTE(PF_INDEX_LOCAL, root, index);
    if (index) {
        BYTE(PF_INDEX_LOCAL, root, index);
        INDEX_BYTE(PF_SELECTION_ENTRY, root, index, value);
        if (!value) {
            INDEX_REF(PF_TEXT_LOCAL, root, 1, PF_LOCAL_TEXT, text);
            CALL(PF_STAGE_NOTICE, .other = text, .key = word(PF_NOTICE_INVALID_INDEX));
            CALL(PF_SHOW_INVALID_INDEX, .key = {0});
            STORE(PF_INDEX_LOCAL, root, 0);
        }
    }
    BYTE(PF_MODE_ARG, root, mode);
    if (!mode) {
        CALL(PF_PREPARE_SELECTION, .key = {0});
        REF(PF_RECORD_LOCAL, root, PF_RECORD, record);
        CALL(PF_COMMIT_SELECTION, .object = record, .first = word(3), .second = word(1));
        REF(PF_RECORD_LOCAL, root, PF_RECORD, record);
        CALL(PF_REFRESH_SELECTED, .object = record);
    }
    BYTE(PF_INDEX_LOCAL, root, index);
    if (!index)
        return PF_OK;
    BYTE(PF_INDEX_LOCAL, root, index);
    INDEX_BYTE(PF_SELECTION_COST, root, index, value);
    STORE(PF_DIVISOR_LOCAL, root, value / 3u);
    BYTE(PF_DIVISOR_LOCAL, root, quotient);
    if (!quotient) {
        BYTE(PF_INDEX_LOCAL, root, index);
        BYTE(PF_MODE_ARG, root, mode);
        REF(PF_OUTPUT_ARG, root, PF_LOCAL_OUTPUT, output);
        CALL(PF_DISPATCH_SELECTION, .object = output, .key = word(index),
             .first = word(mode), .second = word(1));
        REF(PF_RECORD_LOCAL, root, PF_RECORD, record);
        BYTE_CALL(PF_QUERY_SELECTION_RESULT, value, .object = record);
        REF(PF_OUTPUT_ARG, root, PF_LOCAL_OUTPUT, output);
        STORE(PF_OUTPUT_BYTE, output, value);
        return PF_OK;
    }
    REF(PF_OUTPUT_ARG, root, PF_LOCAL_OUTPUT, output);
    STORE(PF_OUTPUT_BYTE, output, 1);
    TRY(local_notice(h, PF_NOTICE_2414));
    BYTE(PF_INDEX_LOCAL, root, index);
    TRY(local_fields(h, &fields));
    STORE(PF_FIELDS_INDEX, fields, index);
    BYTE(PF_DIVISOR_LOCAL, root, quotient);
    TRY(local_fields(h, &fields));
    BYTE(PF_FIELDS_QUANTITY, fields, value);
    if (value < 0x80 && value > quotient) {
        BYTE(PF_DIVISOR_LOCAL, root, quotient);
        TRY(local_fields(h, &fields));
        BYTE(PF_FIELDS_QUANTITY, fields, value);
        STORE(PF_FIELDS_QUANTITY, fields, (uint8_t)(value - quotient));
    } else {
        TRY(local_fields(h, &fields));
        STORE(PF_FIELDS_QUANTITY, fields, 1);
    }
    return PF_OK;
}

static int positive_byte(uint16_t value)
{
    return value && value < 0x80;
}

static PfStatus roll_into_local(PfHost *h, uint16_t sides)
{
    uint16_t roll;
    BYTE_CALL(PF_READ_DICE, roll, .first = word(1), .second = word(sides));
    STORE(PF_ROLL_LOCAL, root, roll);
    return PF_OK;
}

static PfStatus slot_1f41(PfHost *h)
{
    PfRef record, output;
    uint16_t roll, threshold, bonus, v;
    STORE(PF_BONUS_LOCAL, root, 0);
    REF(PF_EFFECT_RECORD, root, PF_RECORD, record);
    LINK(PF_RECORD_LOCAL, root, record);
    TRY(local_record_byte(h, PF_RECORD_LEVEL, 5, &v));
    if (positive_byte(v))
        TRY(roll_into_local(h, 4));
    TRY(local_record_byte(h, PF_RECORD_LEVEL, 0, &v));
    if (!positive_byte(v))
        TRY(local_record_byte(h, PF_RECORD_LEVEL, 6, &v));
    if (positive_byte(v))
        TRY(roll_into_local(h, 6));
    TRY(local_record_byte(h, PF_RECORD_LEVEL, 2, &v));
    if (positive_byte(v))
        TRY(roll_into_local(h, 8));
    BYTE(PF_ROLL_LOCAL, root, roll);
    TRY(local_record_byte(h, PF_RECORD_MATCH_FIRST, 0, &threshold));
    STORE(PF_LIMIT_LOCAL, root, (uint8_t)(threshold + roll));
    BYTE(PF_LIMIT_LOCAL, root, threshold);
    if (threshold > 0x12) {
        TRY(local_record_byte(h, PF_RECORD_LEVEL, 2, &v));
        if (positive_byte(v)) {
            BYTE(PF_LIMIT_LOCAL, root, threshold);
            TRY(local_record_byte(h, PF_RECORD_MATCH_SECOND, 0, &bonus));
            STORE(PF_BONUS_LOCAL, root, (uint8_t)(10 * ((int)threshold - 0x12) + bonus));
            BYTE(PF_BONUS_LOCAL, root, bonus);
            if (bonus > 0x64)
                STORE(PF_BONUS_LOCAL, root, 0x64);
        }
        STORE(PF_LIMIT_LOCAL, root, 0x12);
    }
    REF(PF_RECORD_LOCAL, root, PF_RECORD, record);
    BYTE(PF_LIMIT_LOCAL, root, threshold);
    BYTE(PF_BONUS_LOCAL, root, bonus);
    REF(PF_OUTPUT_LOCAL, root, PF_LOCAL_OUTPUT, output);
    BYTE_CALL(PF_LOOKUP_RECORD_PAIR, v, .object = record, .other = output,
              .first = word(threshold), .second = word(bonus));
    if (v)
        TRY(local_notice(h, PF_NOTICE_1F41));
    REF(PF_RECORD_LOCAL, root, PF_RECORD, record);
    CALL(PF_STAGE_SPELL_APPEND, .object = record, .key = word(0x26));
    BYTE(PF_CURRENT_SPELL, root, v);
    WORD_CALL(PF_QUERY_SPELL_AMOUNT, roll, .key = word(v));
    BYTE(PF_OUTPUT_BYTE, root, v);
    CALL(PF_FINISH_SPELL_APPEND, .amount = word(roll), .first = word(v), .second = word(1));
    return PF_OK;
}

static PfStatus spell_target_count(PfHost *h, uint16_t *out)
{
    uint16_t spell;
    BYTE(PF_CURRENT_SPELL, root, spell);
    BYTE_CALL(PF_SPELL_TARGET_COUNT, *out, .key = word(spell));
    return PF_OK;
}

static PfStatus write_node_byte(PfHost *h, PfField field, uint16_t value)
{
    PfRef node;
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    STORE(field, node, value);
    return PF_OK;
}

static PfStatus update_node_206f(PfHost *h)
{
    PfRef node, selected, fields, text;
    uint16_t v, key, i;
    TRY(spell_target_count(h, &v));
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    BYTE(PF_RECORD_NIBBLE, node, key);
    STORE(PF_DELTA_LOCAL, root, (uint8_t)(16u * key + v));
    REF(PF_SELECTED_RECORD, root, PF_RECORD, selected);
    BYTE(PF_RECORD_NIBBLE, selected, v);
    TRY(write_node_byte(h, PF_RECORD_NIBBLE, v));
    TRY(write_node_byte(h, PF_RECORD_TOGGLE, 1));
    TRY(write_node_byte(h, PF_RECORD_MARK, 2));
    TRY(write_node_byte(h, PF_RECORD_LEVEL_COPY, 0));
    TRY(write_node_byte(h, PF_RECORD_SIZE, 6));
    STORE(PF_INDEX_LOCAL, root, 0);
    for (;;) {
        TRY(step(h));
        BYTE(PF_INDEX_LOCAL, root, i);
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        INDEX_STORE(PF_RECORD_CLEAR_RANGE, node, i, 0);
        BYTE(PF_INDEX_LOCAL, root, i);
        if (i == 0x14)
            break;
        BYTE(PF_INDEX_LOCAL, root, i);
        STORE(PF_INDEX_LOCAL, root, (uint8_t)(i + 1u));
    }
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    BYTE(PF_RECORD_SENTINEL, node, v);
    TRY(write_node_byte(h, PF_RECORD_SENTINEL, v > 0x7f ? 0xb2 : 0xb3));
    TRY(write_node_byte(h, PF_RECORD_CLEAR, 4));
    BYTE(PF_GAME_MODE, root, v);
    if (v == 5) {
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        REF(PF_RECORD_FIELDS, node, PF_FIELDS, fields);
        LINK(PF_FIELDS_TARGET, fields, ((PfRef){0, PF_TARGET}));
    }
    BYTE(PF_REMAINING_LOCAL, root, v);
    STORE(PF_REMAINING_LOCAL, root, (uint8_t)(v - 1u));
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    BYTE(PF_RECORD_VALUE, node, v);
    BYTE_CALL(PF_NODE_EFFECT_GATE, v, .object = node, .amount = word(v));
    if (v) {
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        BYTE(PF_DELTA_LOCAL, root, v);
        REF(PF_TEXT_LOCAL, root, PF_LOCAL_TEXT, text);
        CALL(PF_STAGE_NODE_TEXT, .object = node, .other = text, .key = word(PF_NOTICE_206F),
             .amount = word(v), .first = word(0x20), .second = word(1),
             .third = word(0), .fourth = word(0));
        CALL(PF_APPLY_NODE_EFFECT, .key = {0});
        TRY(write_node_byte(h, PF_RECORD_STATE, 1));
    }
    return PF_OK;
}

static PfStatus slot_206f(PfHost *h)
{
    PfRef node, next;
    uint16_t v, w;
    STORE(PF_PAYLOAD_GATE, root, 1);
    TRY(spell_target_count(h, &v));
    STORE(PF_REMAINING_LOCAL, root, v);
    STORE(PF_TARGET_COUNT, root, 0);
    REF(PF_LIST_HEAD, root, PF_NODE, node);
    LINK(PF_CURSOR_LOCAL, root, node);
    for (;;) {
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        if (!node.token)
            return PF_OK;
        BYTE(PF_REMAINING_LOCAL, root, v);
        if (!v)
            return PF_OK;
        TRY(step(h));
        BYTE(PF_RECORD_STATE, node, v);
        if (v == 6) {
            REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
            BYTE(PF_RECORD_CLEAR, node, v);
            if (!v) {
                CALL(PF_STAGE_NODE_CHECK, .object = node);
                REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
                WORD_CALL(PF_NODE_CHECK_FIRST, w, .object = node);
                REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
                WORD_CALL(PF_NODE_CHECK_SECOND, w, .object = node, .amount = word(w));
                BYTE_CALL(PF_NODE_CHECK_FINAL, v, .amount = word(w), .first = word(1));
                if (v)
                    TRY(update_node_206f(h));
            }
        }
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        REF(PF_NODE_NEXT, node, PF_NODE, next);
        LINK(PF_CURSOR_LOCAL, root, next);
    }
}

static PfStatus filter_targets(PfHost *h, int filter)
{
    PfRef record;
    uint16_t i, n, key, expected, rem;
    BYTE(PF_TARGET_COUNT, root, n);
    STORE(PF_LIMIT_LOCAL, root, n);
    BYTE(PF_LIMIT_LOCAL, root, n);
    if (!n)
        return PF_OK;
    STORE(PF_INDEX_LOCAL, root, 1);
    for (;;) {
        TRY(step(h));
        BYTE(PF_INDEX_LOCAL, root, i);
        INDEX_REF(PF_TARGET_TABLE, root, i, PF_RECORD, record);
        if (filter) {
            int clear;
            BYTE(PF_RECORD_NIBBLE, record, key);
            BYTE(PF_MODE_ARG, root, expected);
            clear = key != expected;
            if (!clear) {
                BYTE(PF_REMAINING_LOCAL, root, rem);
                if (!rem) {
                    clear = 1;
                } else {
                    STORE(PF_REMAINING_LOCAL, root, (uint8_t)(rem - 1u));
                    BYTE(PF_INDEX_LOCAL, root, i);
                    INDEX_REF(PF_TARGET_TABLE, root, i, PF_RECORD, record);
                    BYTE(PF_SELECTOR_ARG, root, key);
                    BYTE_CALL(PF_TEST_TARGET_KEY, key, .object = record, .key = word(key));
                    clear = key != 0;
                }
            }
            if (clear) {
                BYTE(PF_INDEX_LOCAL, root, i);
                TRY(write_value(h, PF_TARGET_TABLE, root, i, (PfValue){.ref = {0, PF_RECORD}}));
            }
        } else if (record.token) {
            BYTE(PF_INDEX_LOCAL, root, i);
            INDEX_REF(PF_TARGET_TABLE, root, i, PF_RECORD, record);
            CALL(PF_NOTIFY_TABLE_TARGET, .object = record, .key = word(0x12));
        }
        BYTE(PF_INDEX_LOCAL, root, i);
        BYTE(PF_LIMIT_LOCAL, root, n);
        if (i == n)
            break;
        STORE(PF_INDEX_LOCAL, root, (uint8_t)(i + 1u));
    }
    return PF_OK;
}

static PfStatus slot_2764(PfHost *h)
{
    PfRef input, text;
    uint16_t value;
    REF(PF_COPY_ARG, root, PF_TEXT, input);
    REF(PF_COPY_LOCAL, root, PF_LOCAL_TEXT, text);
    CALL(PF_COPY_TEXT_BLOCK, .object = input, .other = text, .amount = word(0x28));
    STORE(PF_PAYLOAD_GATE, root, 1);
    TRY(spell_target_count(h, &value));
    STORE(PF_REMAINING_LOCAL, root, value);
    TRY(filter_targets(h, 1));
    BYTE(PF_CURRENT_SPELL, root, value);
    REF(PF_COPY_LOCAL, root, PF_LOCAL_TEXT, text);
    CALL(PF_APPLY_TARGETS, .object = text, .key = word(value), .first = word(0),
         .second = word(0), .third = word(0), .fourth = word(0));
    return filter_targets(h, 0);
}

static PfStatus slot_02fa(PfHost *h)
{
    /* Counts precede entries; zero is not a fabricated end marker. */
    static const uint8_t entries[20][17] = {
        {1,0x7e}, {4,0x3f,0x25,0x19,0x47},
        {9,0x55,0x56,0x57,0x44,0x4f,0x50,0x4c,0x49,0x4d},
        {11,0x40,0x41,0x42,0x43,0x44,0x45,0x46,0x4f,0x55,0x56,0x57},
        {3,0x1d,0x03,0x06},
        {14,0x1c,0x29,0x68,0x78,0x65,0x73,0x74,0x77,0x7b,0x60,0x5e,0x3c,0x7a,0x75},
        {16,0x71,0x3d,0x7a,0x3c,0x5b,0x0a,0x14,0x69,0x6a,0x70,0x72,0x76,0x11,0x5d,0x65,0x1c},
        {4,0x33,0x34,0x35,0x1f}, {6,0x63,0x51,0x52,0x59,0x48,0x38},
        {10,0x69,0x6a,0x6b,0x6c,0x6d,0x6e,0x6f,0x70,0x7c,0x7d},
        {9,0x01,0x02,0x21,0x24,0x31,0x03,0x06,0x12,0x1a},
        {7,0x21,0x11,0x08,0x09,0x2d,0x2e,0x1e},
        {15,0x08,0x09,0x0a,0x11,0x14,0x21,0x24,0x2d,0x2e,0x31,0x3d,0x6f,0x7d,0x5a,0x61},
        {5,0x63,0x64,0x67,0x4b,0x4a}, {4,0x53,0x54,0x58,0x79},
        {5,0x15,0x1e,0x4a,0x4b,0x0b}, {6,0x19,0x47,0x25,0x2f,0x30,0x59},
        {3,0x01,0x02,0x0b}, {3,0x27,0x2a,0x3a}, {5,0x62,0x17,0x48,0x38,0x0b}
    };
    PfRef target;
    uint16_t selector;
    BYTE(PF_SELECTOR_ARG, root, selector);
    if (selector >= sizeof entries / sizeof entries[0])
        return PF_OK;
    for (unsigned i = 1; i <= entries[selector][0]; ++i) {
        REF(PF_TARGET_ARG, root, PF_TARGET, target);
        CALL(PF_APPLY_SELECTOR_ENTRY, .object = target, .key = word(entries[selector][i]));
    }
    return PF_OK;
}

enum { OPTION_FLAGS, OPTION_MODE, OPTION_EFFECT, OPTION_BUDGET };

static PfStatus target_08c3(PfHost *h)
{
    PfRef node, selected, text;
    uint16_t i, index, gate, kind, flag, mode, amount, budget, effect;
    BYTE(PF_INDEX_LOCAL, root, i);
    INDEX_REF(PF_TARGET_TABLE, root, i, PF_NODE, node);
    if (!node.token)
        return PF_OK;
    BYTE(PF_INDEX_LOCAL, root, i);
    INDEX_REF(PF_TARGET_TABLE, root, i, PF_NODE, node);
    LINK(PF_CURSOR_LOCAL, root, node);
    BYTE(PF_INDEX_ARG, root, index);
    INDEX_BYTE(PF_TARGET_BONUS_GATE, root, index, gate);
    if (!gate) {
        flag = 0;
    } else {
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        BYTE(PF_INDEX_ARG, root, index);
        INDEX_BYTE(PF_TARGET_BONUS_TYPE, root, index, kind);
        BYTE_CALL(PF_COMPUTE_NODE_BONUS, flag, .object = node, .first = word(kind), .amount = word(0));
    }
    STORE(PF_FLAG_LOCAL, root, flag);
    BYTE(PF_CURRENT_SPELL, root, index);
    INDEX_BYTE(PF_BASE_RANGE, root, index, gate);
    if (gate == 0xff) {
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        CALL(PF_UPDATE_RECORD, .object = node);
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        CALL(PF_NOTIFY_TABLE_TARGET, .object = node, .key = word(0x0b));
        REF(PF_SELECTED_RECORD, root, PF_RECORD, selected);
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        BYTE(PF_RECORD_LIMIT_MIRROR, node, mode);
        BYTE_CALL(PF_ACCEPT_SELECTED_TARGET, gate, .object = selected, .other = node, .key = word(mode));
        if (!gate) {
            INDEX_STORE(PF_OPTION_ARG, root, OPTION_MODE, 0);
            STORE(PF_FLAG_LOCAL, root, 1);
        }
    }
    INDEX_BYTE(PF_OPTION_ARG, root, OPTION_MODE, mode);
    if (mode) {
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        CALL(PF_STAGE_TARGET_MODE, .object = node, .first = word(mode));
        BYTE(PF_INDEX_ARG, root, index);
        INDEX_BYTE(PF_TARGET_BONUS_GATE, root, index, gate);
        BYTE(PF_FLAG_LOCAL, root, flag);
        CALL(PF_NOTIFY_TARGET, .second = word(gate), .third = word(flag));
    }
    BYTE(PF_INDEX_ARG, root, index);
    INDEX_BYTE(PF_TARGET_EFFECT, root, index, effect);
    if (!effect)
        return PF_OK;
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    CALL(PF_STAGE_TARGET_INPUT, .object = node);
    BYTE(PF_INDEX_ARG, root, index);
    INDEX_BYTE(PF_TARGET_EFFECT, root, index, effect);
    BYTE(PF_INDEX_ARG, root, index);
    WORD_CALL(PF_QUERY_SPELL_AMOUNT, amount, .key = word(index), .first = word(effect));
    BYTE(PF_SAVED_LOCAL, root, budget);
    INDEX_BYTE(PF_OPTION_ARG, root, OPTION_EFFECT, mode);
    BYTE(PF_INDEX_ARG, root, index);
    INDEX_BYTE(PF_TARGET_BONUS_GATE, root, index, gate);
    BYTE(PF_FLAG_LOCAL, root, flag);
    REF(PF_COPY_LOCAL, root, PF_LOCAL_TEXT, text);
    CALL(PF_APPLY_TARGET_TEXT, .object = text, .amount = word(amount), .first = word(budget),
         .second = word(mode), .third = word(gate), .fourth = word(flag));
    return PF_OK;
}

static PfStatus slot_08c3(PfHost *h)
{
    PfRef input, text;
    uint16_t mode, flag = 0, i, n, key, value;
    REF(PF_COPY_ARG, root, PF_TEXT, input);
    REF(PF_COPY_LOCAL, root, PF_LOCAL_TEXT, text);
    CALL(PF_COPY_TEXT_BLOCK, .object = input, .other = text, .amount = word(0x28));
    INDEX_BYTE(PF_OPTION_ARG, root, OPTION_MODE, mode);
    if (mode)
        INDEX_BYTE(PF_OPTION_ARG, root, OPTION_FLAGS, flag);
    STORE(PF_DAMAGE_FLAGS, root, flag);
    BYTE(PF_TARGET_COUNT, root, n);
    if (!n)
        return PF_OK;
    INDEX_BYTE(PF_OPTION_ARG, root, OPTION_BUDGET, value);
    if (!value) {
        BYTE(PF_INDEX_ARG, root, key);
        BYTE_CALL(PF_SPELL_TARGET_COUNT, value, .key = word(key));
    }
    STORE(PF_SAVED_LOCAL, root, value);
    BYTE(PF_TARGET_COUNT, root, n);
    STORE(PF_LIMIT_LOCAL, root, n);
    BYTE(PF_LIMIT_LOCAL, root, n);
    if (n) {
        STORE(PF_INDEX_LOCAL, root, 1);
        for (;;) {
            TRY(step(h));
            TRY(target_08c3(h));
            BYTE(PF_INDEX_LOCAL, root, i);
            BYTE(PF_LIMIT_LOCAL, root, n);
            if (i == n)
                break;
            STORE(PF_INDEX_LOCAL, root, (uint8_t)(i + 1u));
        }
    }
    STORE(PF_DAMAGE_FLAGS, root, 0);
    return PF_OK;
}

static PfStatus same_ref(PfHost *h, PfRef a, PfRef b, uint16_t *same)
{
    return request(h, PF_SAME_REFERENCE, (PfRequest){.object = a, .other = b}, 1, same);
}

static PfStatus slot_0026(PfHost *h)
{
    PfRef record, node, scan, next, head;
    uint16_t key, wanted, marker, same;
    REF(PF_TARGET_ARG, root, PF_NODE, node);
    LINK(PF_CURSOR_LOCAL, root, node);
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    if (!node.token) {
        REF(PF_RECORD_ARG, root, PF_RECORD, record);
        REF(PF_RECORD_LIST, record, PF_NODE, head);
        LINK(PF_CURSOR_LOCAL, root, head);
        for (;;) {
            REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
            if (!node.token)
                break;
            TRY(step(h));
            BYTE(PF_NODE_KEY, node, key);
            BYTE(PF_MODE_ARG, root, wanted);
            if (key == wanted)
                break;
            REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
            REF(PF_NODE_NEXT, node, PF_NODE, next);
            LINK(PF_CURSOR_LOCAL, root, next);
        }
    }
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    if (!node.token)
        return PF_OK;
    BYTE(PF_NODE_GATE, node, marker);
    if (marker) {
        BYTE(PF_MODE_ARG, root, wanted);
        REF(PF_RECORD_ARG, root, PF_RECORD, record);
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        CALL(PF_NOTIFY_UNLINK, .object = record, .other = node, .key = word(wanted), .first = word(1));
    }
    REF(PF_RECORD_ARG, root, PF_RECORD, record);
    REF(PF_RECORD_LIST, record, PF_NODE, head);
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    TRY(same_ref(h, head, node, &same));
    if (same) {
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        REF(PF_NODE_NEXT, node, PF_NODE, next);
        REF(PF_RECORD_ARG, root, PF_RECORD, record);
        LINK(PF_RECORD_LIST, record, next);
    } else {
        LINK(PF_SCAN_LOCAL, root, head);
        for (;;) {
            REF(PF_SCAN_LOCAL, root, PF_NODE, scan);
            if (!scan.token)
                break;
            TRY(step(h));
            REF(PF_NODE_NEXT, scan, PF_NODE, next);
            REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
            TRY(same_ref(h, next, node, &same));
            if (same)
                break;
            REF(PF_SCAN_LOCAL, root, PF_NODE, scan);
            REF(PF_NODE_NEXT, scan, PF_NODE, next);
            LINK(PF_SCAN_LOCAL, root, next);
        }
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        REF(PF_NODE_NEXT, node, PF_NODE, next);
        /* The retained C performs this write even on an exhausted scan. */
        REF(PF_SCAN_LOCAL, root, PF_NODE, scan);
        LINK(PF_NODE_NEXT, scan, next);
    }
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    CALL(PF_DISPOSE_NODE, .object = node, .amount = word(9));
    return PF_OK;
}

static PfStatus allocate_area_node(PfHost *h, PfRef *out)
{
    PfValue v = {0};
    PfRequest input = {.amount = {0x13, 1}};
    if (h->status != PF_OK || latch(h, h->service(h->user, PF_ALLOCATE_NODE, &input, &v)) != PF_OK)
        return h->status;
    if (v.scalar.value || v.scalar.present || v.ref.role != PF_NODE)
        return latch(h, PF_REFUSED);
    *out = v.ref;
    return PF_OK;
}

static PfStatus append_area_node(PfHost *h)
{
    PfRef head, node, next, owner, record;
    uint16_t same, count;
    REF(PF_SPECIAL_HEAD, root, PF_NODE, head);
    LINK(PF_CURSOR_LOCAL, root, head);
    REF(PF_SPECIAL_HEAD, root, PF_NODE, head);
    if (!head.token) {
        TRY(allocate_area_node(h, &next));
        LINK(PF_SPECIAL_HEAD, root, next);
        REF(PF_SPECIAL_HEAD, root, PF_NODE, next);
    } else {
        for (;;) {
            TRY(step(h));
            REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
            REF(PF_NODE_NEXT, node, PF_NODE, next);
            if (!next.token)
                break;
            REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
            REF(PF_NODE_OWNER, node, PF_RECORD, owner);
            REF(PF_SELECTED_RECORD, root, PF_RECORD, record);
            TRY(same_ref(h, owner, record, &same));
            if (same) {
                BYTE(PF_COUNT_LOCAL, root, count);
                STORE(PF_COUNT_LOCAL, root, (uint8_t)(count + 1u));
            }
            REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
            REF(PF_NODE_NEXT, node, PF_NODE, next);
            LINK(PF_CURSOR_LOCAL, root, next);
        }
        TRY(allocate_area_node(h, &next));
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        LINK(PF_NODE_NEXT, node, next);
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        REF(PF_NODE_NEXT, node, PF_NODE, next);
    }
    LINK(PF_CURSOR_LOCAL, root, next);
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    CALL(PF_CLEAR_NODE, .object = node, .amount = word(0x13), .first = word(0));
    return PF_OK;
}

static PfStatus area_coord(PfHost *h, int y, uint16_t *out)
{
    uint16_t dir, delta, base;
    BYTE(PF_DIRECTION_LOCAL, root, dir);
    INDEX_BYTE(y ? PF_DELTA_Y_TABLE : PF_DELTA_X_TABLE, root, dir, delta);
    BYTE(y ? PF_BASE_Y : PF_BASE_X, root, base);
    *out = (uint16_t)(signed_index(base) + signed_index(delta));
    return PF_OK;
}

static PfStatus scan_coord(PfHost *h, int y, uint16_t *out)
{
    PfRef node;
    uint16_t i, dir, delta, base;
    BYTE(PF_IDS_LOCAL, root, i);
    INDEX_BYTE(PF_DIRECTION_TABLE, root, i, dir);
    INDEX_BYTE(y ? PF_DELTA_Y_TABLE : PF_DELTA_X_TABLE, root, dir, delta);
    REF(PF_SCAN_LOCAL, root, PF_NODE, node);
    BYTE(y ? PF_NODE_Y : PF_NODE_X, node, base);
    *out = (uint16_t)(signed_index(base) + signed_index(delta));
    return PF_OK;
}

static PfStatus resolve_area_1e(PfHost *h)
{
    PfRef node, current, next;
    uint16_t same, i, v, a, b;
    REF(PF_SPECIAL_HEAD, root, PF_NODE, node);
    LINK(PF_SCAN_LOCAL, root, node);
    for (;;) {
        REF(PF_SCAN_LOCAL, root, PF_NODE, node);
        if (!node.token)
            return PF_OK;
        TRY(step(h));
        REF(PF_CURSOR_LOCAL, root, PF_NODE, current);
        TRY(same_ref(h, node, current, &same));
        if (!same) {
            STORE(PF_IDS_LOCAL, root, 1);
            for (;;) {
                TRY(step(h));
                BYTE(PF_IDS_LOCAL, root, i);
                REF(PF_SCAN_LOCAL, root, PF_NODE, node);
                INDEX_BYTE(PF_NODE_GATE, node, i, v);
                if (v) {
                    TRY(area_coord(h, 0, &a));
                    TRY(scan_coord(h, 0, &b));
                    if (a == b) {
                        TRY(area_coord(h, 1, &a));
                        TRY(scan_coord(h, 1, &b));
                        if (a == b) {
                            BYTE(PF_IDS_LOCAL, root, i);
                            REF(PF_SCAN_LOCAL, root, PF_NODE, node);
                            INDEX_BYTE(PF_NODE_KEY, node, i, v);
                            if (v != 0x1e) {
                                BYTE(PF_IDS_LOCAL, root, i);
                                REF(PF_SCAN_LOCAL, root, PF_NODE, node);
                                INDEX_BYTE(PF_NODE_KEY, node, i, v);
                                STORE(PF_CELL_LOCAL, root, v);
                            }
                        }
                    }
                }
                BYTE(PF_IDS_LOCAL, root, i);
                if (i == 4)
                    break;
                STORE(PF_IDS_LOCAL, root, (uint8_t)(i + 1u));
            }
        }
        REF(PF_SCAN_LOCAL, root, PF_NODE, node);
        REF(PF_NODE_NEXT, node, PF_NODE, next);
        LINK(PF_SCAN_LOCAL, root, next);
    }
}

static PfStatus resolve_area_1f(PfHost *h)
{
    uint16_t i, limit, a, b;
    BYTE(PF_TILE_COUNT, root, limit);
    STORE(PF_LIMIT_LOCAL, root, limit);
    if (!limit)
        return PF_OK;
    STORE(PF_IDS_LOCAL, root, 1);
    for (;;) {
        TRY(step(h));
        TRY(area_coord(h, 0, &a));
        BYTE(PF_IDS_LOCAL, root, i);
        INDEX_BYTE(PF_TILE_X, root, i, b);
        if (a == signed_index(b)) {
            TRY(area_coord(h, 1, &a));
            BYTE(PF_IDS_LOCAL, root, i);
            INDEX_BYTE(PF_TILE_Y, root, i, b);
            if (a == signed_index(b)) {
                BYTE(PF_IDS_LOCAL, root, i);
                INDEX_BYTE(PF_TILE_VALUE, root, i, b);
                STORE(PF_CELL_LOCAL, root, b);
            }
        }
        BYTE(PF_IDS_LOCAL, root, i);
        BYTE(PF_LIMIT_LOCAL, root, limit);
        if (i == limit)
            return PF_OK;
        STORE(PF_IDS_LOCAL, root, (uint8_t)(i + 1u));
    }
}

static PfStatus area_tags(PfHost *h)
{
    PfRef node, id_out, cell_out, grid;
    uint16_t i, dir, x, y, cell, present;
    STORE(PF_INDEX_LOCAL, root, 1);
    for (;;) {
        TRY(step(h));
        BYTE(PF_INDEX_LOCAL, root, i);
        INDEX_BYTE(PF_DIRECTION_TABLE, root, i, dir);
        STORE(PF_DIRECTION_LOCAL, root, dir);
        TRY(area_coord(h, 0, &x));
        TRY(area_coord(h, 1, &y));
        BYTE(PF_INDEX_LOCAL, root, i);
        INDEX_REF(PF_OUTPUT_LOCAL, root, i, PF_LOCAL_OUTPUT, id_out);
        REF(PF_AREA_CELL_OUTPUT, root, PF_LOCAL_OUTPUT, cell_out);
        CALL(PF_LOOKUP_TILE, .object = id_out, .other = cell_out, .first = word(x), .second = word(y));
        BYTE(PF_CELL_LOCAL, root, cell);
        present = 0;
        if (cell) {
            INDEX_BYTE(PF_CELL_TYPE_TABLE, root, cell, present);
            present = present < 0xff;
        }
        BYTE(PF_INDEX_LOCAL, root, i);
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        INDEX_STORE(PF_NODE_GATE, node, i, present);
        BYTE(PF_CELL_LOCAL, root, cell);
        if (cell == 0x1e)
            TRY(resolve_area_1e(h));
        else if (cell == 0x1f)
            TRY(resolve_area_1f(h));
        BYTE(PF_CELL_LOCAL, root, cell);
        BYTE(PF_INDEX_LOCAL, root, i);
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        INDEX_STORE(PF_NODE_KEY, node, i, cell);
        BYTE(PF_INDEX_LOCAL, root, i);
        REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
        INDEX_BYTE(PF_NODE_GATE, node, i, present);
        if (present) {
            TRY(area_coord(h, 0, &x));
            TRY(area_coord(h, 1, &y));
            REF(PF_MAP_GRID, root, PF_TABLE, grid);
            INDEX_STORE(PF_GRID_CELL, grid, (uint16_t)(50u * y + x), 0x1e);
        }
        BYTE(PF_INDEX_LOCAL, root, i);
        if (i == 4)
            return PF_OK;
        STORE(PF_INDEX_LOCAL, root, (uint8_t)(i + 1u));
    }
}

static PfStatus slot_1b11(PfHost *h)
{
    PfRef record, node, text, entry;
    uint16_t v, count, x, y, i;
    STORE(PF_PAYLOAD_GATE, root, 1);
    TRY(spell_target_count(h, &v));
    STORE(PF_SAVED_LOCAL, root, v);
    STORE(PF_COUNT_LOCAL, root, 0);
    TRY(append_area_node(h));
    REF(PF_SELECTED_RECORD, root, PF_RECORD, record);
    BYTE(PF_SAVED_LOCAL, root, v);
    BYTE(PF_COUNT_LOCAL, root, count);
    CALL(PF_APPEND_EFFECT, .object = record, .key = word(0x28), .amount = word(v),
         .first = word((uint16_t)(16u * count + v)), .second = word(1));
    REF(PF_SELECTED_RECORD, root, PF_RECORD, record);
    REF(PF_CURSOR_LOCAL, root, PF_NODE, node);
    LINK(PF_NODE_OWNER, node, record);
    BYTE(PF_COUNT_LOCAL, root, count);
    TRY(write_node_byte(h, PF_NODE_COUNT, count));
    BYTE(PF_BASE_X, root, x);
    TRY(write_node_byte(h, PF_NODE_X, x));
    BYTE(PF_BASE_Y, root, y);
    TRY(write_node_byte(h, PF_NODE_Y, y));
    TRY(area_tags(h));
    REF(PF_SELECTED_RECORD, root, PF_RECORD, record);
    REF(PF_TEXT_LOCAL, root, PF_LOCAL_TEXT, text);
    CALL(PF_STAGE_NOTICE, .object = record, .other = text, .key = word(PF_NOTICE_1B11));
    CALL(PF_SHOW_NOTICE, .first = word(0x0a), .second = word(0));
    BYTE(PF_BASE_X, root, x);
    BYTE(PF_BASE_Y, root, y);
    CALL(PF_SHOW_AREA, .first = word(x), .second = word(y), .third = word(0xff), .fourth = word(8));
    CALL(PF_ADVANCE_AREA, .key = {0});
    CALL(PF_REFRESH_AREA, .key = {0});
    STORE(PF_INDEX_LOCAL, root, 1);
    for (;;) {
        TRY(step(h));
        BYTE(PF_INDEX_LOCAL, root, i);
        INDEX_BYTE(PF_IDS_LOCAL, root, i, v);
        if (v) {
            INDEX_REF(PF_TRIGGER_TABLE, root, v, PF_RECORD, entry);
            CALL(PF_TRIGGER_ENTRY, .object = entry);
        }
        BYTE(PF_INDEX_LOCAL, root, i);
        if (i == 4)
            return PF_OK;
        STORE(PF_INDEX_LOCAL, root, (uint8_t)(i + 1u));
    }
}

/* No production table, linkage, or case runner consumes this dispatch. */
PfStatus pf_run(PfHost *h, PfRoutine routine, PfScalar *result)
{
    if (!result)
        return h ? latch(h, PF_REFUSED) : PF_REFUSED;
    *result = (PfScalar){0};
    if (!h)
        return PF_REFUSED;
    if (h->status != PF_OK)
        return h->status == PF_STOP ? PF_STOP : PF_REFUSED;
    if (routine == PF_86_3092)
        return PF_OK;
    if (!h->read || !h->write || !h->service)
        return latch(h, PF_REFUSED);
    switch (routine) {
    case PF_38_0233: return slot_0233(h);
    case PF_38_05EB: return slot_15(h);
    case PF_38_09C0: return slot_09c0(h);
    case PF_38_0A65: return slot_0a65(h);
    case PF_38_0B1B: return slot_0b1b(h);
    case PF_38_0BCF: return apply_tag_pair(h);
    case PF_38_14EB: return slot_62(h);
    case PF_38_18B5: return slot_18b5(h);
    case PF_38_1935: return linked_byte_10_gated_pair_append_and_dispatch(h);
    case PF_38_1A19: return slot_1a19(h);
    case PF_38_1BA8: return slot_1ba8(h);
    case PF_38_23A4: return drain(h, 1);
    case PF_38_23C2: return drain(h, 2);
    case PF_38_2730: return slot_2730(h);
    case PF_38_2901: return slot_2901(h);
    case PF_38_2F57: return slot_2f57(h);
    case PF_5E_2414: return slot_2414(h);
    case PF_86_08C3: return slot_08c3(h);
    case PF_86_1B11: return slot_1b11(h);
    case PF_86_1F41: return slot_1f41(h);
    case PF_86_206F: return slot_206f(h);
    case PF_86_2764: return slot_2764(h);
    case PF_86_2C09: return slot_2c09(h);
    case PF_86_2E4D: return slot_2e4d(h);
    case PF_9E_0026: return slot_0026(h);
    case PF_9E_02FA: return slot_02fa(h);
    case PF_9E_1081: return slot_1081(h, result);
    default: return latch(h, PF_REFUSED);
    }
}
