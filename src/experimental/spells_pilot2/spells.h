#ifndef POOLRAD_EXPERIMENTAL_SPELLS_PILOT2_H
#define POOLRAD_EXPERIMENTAL_SPELLS_PILOT2_H

#include <stdbool.h>
#include <stdint.h>

/* Opaque identity, with zero reserved for nil. No address arithmetic here. */
typedef struct { uint32_t identity; } P2Ref;

typedef enum {
    P2_OK, P2_STOPPED, P2_UNSUPPORTED
} P2Status;

/* Narrow, independently owned fields, not an assertion of record layouts.
 * Opaque field names distinguish proven sites without assigning meaning. */
typedef enum {
    P2_DAMAGE_FLAGS, P2_PENDING_DAMAGE, P2_EFFECT_IN_PROGRESS,
    P2_MODIFIED_CHECK, P2_CURRENT_SPELL, P2_GAME_MODE,
    P2_CURRENT_MEMBER, P2_PARTY_HEAD, P2_INPUT_MEMBER, P2_INPUT_ITEM,
    P2_TREATMENT_STATUS, P2_TREATMENT_READY, P2_MEMBER_FLAG_11B,
    P2_MEMBER_LINK, P2_LINK_FLAGS, P2_LINK_FLAG_1, P2_LINK_FLAG_2,
    P2_MEMBER_CHARISMA, P2_EFFECT_PAYLOAD,
    P2_LINK_DISCRIMINANT, P2_TARGET_BYTE_31, P2_TARGET_BYTE_32,
    P2_CHECK_LINK, P2_CHECK_SUBJECT, P2_CHECK_SCRATCH, P2_CHECK_BYTE_9F,
    P2_CHECK_BYTE_6C, P2_CHECK_INDEX,
    P2_TREATMENT_ANSWER, P2_TREATMENT_FOUND, P2_TREATMENT_AUXILIARY,
    P2_EFFECT_LIST_HEAD, P2_EFFECT_NEXT, P2_EFFECT_KEY, P2_EFFECT_WORD,
    P2_EFFECT_BYTE_3, P2_EFFECT_BYTE_4,
    P2_PARTY_CURSOR, P2_PARTY_NEXT, P2_PARTY_ELIGIBILITY,
    P2_PARTY_MATCH_KEY, P2_PARTY_KIND, P2_PARTY_VARIANT_FLAG,
    P2_SPELL_ROW, P2_SPELL_COLUMN, P2_SPELL_SCALE, P2_SPELL_BASE,
    P2_BOOK_SLOT, P2_BOOK_CAPACITY, P2_BOOK_COUNT, P2_BOOK_SCAN_INDEX,
    P2_BOOK_RESULT_LOW, P2_BOOK_DONE, P2_BOOK_CONFIRM, P2_BOOK_DIRTY,
    P2_BOOK_SELECTION, P2_BOOK_SAVED_SELECTION, P2_BOOK_SLOT_STATE,
    P2_BOOK_INVENTORY_HEAD, P2_BOOK_INVENTORY_NEXT, P2_BOOK_INVENTORY_CURSOR,
    P2_BOOK_INVENTORY_SLOT, P2_BOOK_INVENTORY_INDEX, P2_BOOK_INVENTORY_FOUND,
    P2_MEMO_SCAN_INDEX, P2_MEMO_FALLBACK, P2_MEMO_RESULT, P2_MEMO_COMPLETE,
    P2_MEMO_MEMBER, P2_MEMO_FLAG, P2_VALUE_SPELL, P2_VALUE_RESULT,
    P2_EFFECT_REQUEST_RESULT,
    P2_APPEND_HEADER, P2_APPEND_NODE, P2_APPEND_CURSOR,
    P2_APPEND_INPUT_KEY, P2_APPEND_INPUT_WORD, P2_APPEND_INPUT_BYTE_3,
    P2_APPEND_INPUT_BYTE_4
} P2Field;

typedef struct {
    P2Ref object;
    int32_t index;
    P2Field field;
} P2Place;

/* Each access transfers one declared value. No borrowed DOS pointers, large
 * decoded snapshots, or simultaneous writable leases. The bridge owns any
 * alias/rebinding checks and must refuse before committing an invalid write. */
typedef struct { P2Ref ref; uint16_t word; uint8_t byte; uint8_t reserved; } P2Cell;

typedef enum {
    P2_FILTER_PENDING_KEY, P2_FILTER_PENDING_ROLL, P2_QUERY_GET_UP,
    P2_REQUEST_MEMBER_EFFECT, P2_SHOW_STANDARD_NOTICE, P2_LOAD_NOTICE,
    P2_RUN_EFFECT_REMOVAL, P2_POISON_WORKER, P2_SELECT_LINKED_TARGET,
    P2_FILTER_PENDING_MEMBER_ROLL, P2_ROLL_DICE, P2_APPLY_PARALYSIS,
    P2_PROBE_TREATMENT_KEY, P2_ASK_TREATMENT, P2_CONFIRM_TREATMENT,
    P2_REMOVE_TREATMENT_KEY, P2_COMPARE_CHECK_STRING, P2_ALLOCATE_EFFECT_NODE,
    P2_MEMBER_PREDICATE, P2_PREPARE_SPELL_NOTICE, P2_FILTER_SPELL_TARGETS,
    P2_APPLY_SPELL_NOTICE, P2_SPELL_NOTICE_ROLL, P2_VALUE_MULTIPLIER,
    P2_QUERY_VARIANT_FLAG, P2_LOAD_VARIANT_NOTICE, P2_DISPATCH_VARIANT,
    P2_OPEN_SPELL_BOOK, P2_PICK_BOOK_SLOT, P2_ASK_BOOK, P2_RESET_BOOK,
    P2_BOOK_CAN_CONTINUE, P2_BOOK_FIND_CAPACITY, P2_BOOK_AFTER_MARK,
    P2_BOOK_FINISH, P2_INVENTORY_CAN_MATCH, P2_SHOW_BOOK_NOTICE,
    P2_MEMO_ADVANCE, P2_MEMO_NOTIFY
} P2Service;

typedef enum {
    P2_NO_LABEL, P2_SILENCE_NOTICE, P2_ROT_NOTICE, P2_ROT_REMOVAL_NOTICE,
    P2_POISON_PROMPT, P2_POISON_CONFIRM, P2_BLINDNESS_PROMPT, P2_BLINDNESS_CONFIRM,
    P2_STONE_PROMPT, P2_STONE_CONFIRM, P2_RESIST_COLD_NOTICE, P2_CURSE_FILTER_NOTICE,
    P2_RAY_NOTICE, P2_BESTOW_CURSE_NOTICE, P2_INVISIBILITY_NOTICE, P2_EMPTY_NOTICE,
    P2_PARTY_VARIANT_0_TO_3, P2_PARTY_VARIANT_4_TO_5,
    P2_MEMORIZE_OPEN, P2_MEMORIZE_UNAVAILABLE, P2_MEMORIZE_CLOSE,
    P2_SCRIBE_OPEN, P2_SCRIBE_UNAVAILABLE, P2_SCRIBE_KNOWN,
    P2_SCRIBE_ALREADY_MARKED, P2_SCRIBE_NO_CAPACITY, P2_SCRIBE_CLOSE,
    P2_MEMORIZATION_COMPLETE_NOTICE
} P2Label;

typedef struct {
    P2Ref subject;
    uint16_t value;
    uint16_t amount;
    uint8_t key;
    uint8_t option_a, option_b, option_c, option_d;
    P2Label label;
} P2Request;

typedef struct {
    P2Ref subject;
    uint16_t word;
    uint8_t byte;
    bool matched;
    P2Request carried; /* In/out operands only for services declaring a carry. */
} P2Reply;

/* Requests carry values, not guest slots. A bridge can keep a service's
 * earlier operands live (e.g. across notice loading or a dice callback);
 * it must validate the carried subject/value rather than replacing the
 * typed request silently. P2_STOPPED means a helper did not return. */
typedef struct {
    void *user;
    bool (*access)(void *, P2Place, P2Cell *, bool);
    P2Status (*invoke)(void *, P2Service, const P2Request *, P2Reply *);
    bool (*continue_walk)(void *);
    P2Status status;
} P2Context;

bool p2_request_effect_if_not_up(P2Context *, P2Ref member);
bool p2_silence_target(P2Context *, P2Ref member);
bool p2_clear_on_keys_0b_or_35(P2Context *);
bool p2_shared_noop(void);
bool p2_clear_if_damage_flag_0(P2Context *, uint8_t flags);
bool p2_clear_if_damage_flag_1(P2Context *, uint8_t flags);
bool p2_clear_if_adjusted_roll_15(P2Context *);
bool p2_scale_pending_damage(P2Context *);
bool p2_clear_on_key_34(P2Context *);
bool p2_poison_mode_4(P2Context *, P2Ref member);
bool p2_avoidance_for_link_kind(P2Context *, uint16_t first, uint16_t second);
bool p2_rot_charisma_and_restage(P2Context *, P2Ref member);
bool p2_scan_linked_strings(P2Context *, P2Ref member);
bool p2_dispatch_effect_variants(P2Context *);
bool p2_roll_paralysis(P2Context *, P2Ref member);
bool p2_treat_poison(P2Context *);
bool p2_treat_blindness(P2Context *);
bool p2_treat_stone(P2Context *);
bool p2_append_keyed_effect(P2Context *, uint8_t key, uint16_t word,
                           uint8_t byte_3, uint8_t byte_4);
bool p2_queue_spell(P2Context *);
bool p2_spell_capacity_remaining(P2Context *, uint8_t row, uint8_t column, uint16_t *);
bool p2_mark_spell_for_scribing(P2Context *);
bool p2_complete_memorization(P2Context *, P2Ref member, P2Ref flag, uint8_t *);
bool p2_invisibility_notice(P2Context *, uint8_t spell);
bool p2_curse_target_filter(P2Context *);
bool p2_rolled_spell_notice(P2Context *, uint8_t spell);
bool p2_spell_roll_value(P2Context *, uint8_t spell, uint16_t *);
bool p2_bestow_curse_notice(P2Context *, uint8_t spell);
bool p2_resist_cold_notice(P2Context *, uint8_t spell);
bool p2_ray_of_enfeeblement_notice(P2Context *, uint8_t spell);

#endif
