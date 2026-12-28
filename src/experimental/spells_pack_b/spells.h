#ifndef POOLRAD_EXPERIMENTAL_SPELLS_PACK_B_H
#define POOLRAD_EXPERIMENTAL_SPELLS_PACK_B_H
#include <stdbool.h>
#include <stdint.h>

/* A role-scoped reference supplied by the host. Zero is nil. */
typedef struct { uint32_t identity; } BRef;
typedef enum { B_OK, B_STOPPED, B_UNSUPPORTED } BStatus;
typedef enum {
    B_MEMBER, B_ITEM, B_ACTIVE, B_TARGET, B_FOUND, B_SAVED, B_VISITOR, B_PARTY,
    B_STATUS_10, B_STATUS_16, B_BYTE_2C, B_BYTE_2E, B_BYTE_32, B_BYTE_34, B_BYTE_73,
    B_BYTE_96, B_BYTE_9F, B_BYTE_10C, B_BYTE_10D, B_BYTE_10E, B_BYTE_11B, B_BYTE_11C,
    B_FLAG_WORD, B_PAYLOAD, B_PAYLOAD_FLAG, B_NODE_KEY, B_NODE_WORD, B_NODE_NEXT,
    B_EFFECT_HEAD, B_PARTY_NEXT, B_INVENTORY_HEAD, B_INVENTORY_NEXT, B_INVENTORY_MARK,
    B_DAMAGE_FLAGS, B_PENDING_DAMAGE, B_PENDING_EFFECT, B_CHECK_COUNTER, B_CHECK_PARTNER,
    B_GAME_MODE, B_SPELL_ID, B_EFFECT_BUSY, B_IN_PROGRESS, B_PAIR_FIRST, B_PAIR_SECOND,
    B_SELECTOR, B_GATE, B_INPUT_A, B_INPUT_B, B_INPUT_C, B_INPUT_D, B_INPUT_KEY,
    B_INPUT_VALUE, B_INPUT_TEXT, B_OUTPUT_REF, B_LOCAL_BIT, B_REPLY_BYTE, B_SAVED_BYTE,
    B_LOCAL_A, B_LOCAL_B, B_LOCAL_RESULT, B_LOCAL_OLD_CODE, B_LOCAL_TEXT_LEN,
    B_PROMPT_AUX, B_ANSWER, B_WALK_FOUND, B_POSITION_X, B_POSITION_Y, B_CANDIDATE_COUNT,
    B_CANDIDATE_CODE, B_CANDIDATE_REF, B_TARGET_COUNT, B_TARGET_SLOT,
    B_SCAN_INDEX, B_SCAN_COUNT, B_OBJECT, B_ITEM_GATE, B_CAT_INDEX, B_CATEGORY,
    B_ITEM_CODE, B_OBJECT_COUNT, B_OBJECT_SLOT, B_CONFIG, B_ADJUSTMENT,
    B_ADJUSTED_VALUE, B_ADJUST_FLAG, B_RECORD_DELAY, B_EMPTY,
    B_RAY_CX, B_RAY_CY, B_RAY_STEP, B_RAY_DISTANCE, B_RAY_SOURCE_X, B_RAY_SOURCE_Y,
    B_RAY_PREV_X, B_RAY_PREV_Y, B_RAY_DIRECTION, B_RAY_HIT, B_RAY_OK, B_RAY_FLAG,
    B_RAY_CELL_A, B_RAY_CELL_B, B_RAY_CELL_CODE, B_RAY_REMAINING, B_RAY_CATEGORY,
    B_RAY_OUTBOUND, B_RAY_INBOUND
} BField;
typedef struct { BRef object; int32_t index; BField field; } BPlace;
typedef struct { BRef ref; uint16_t word; uint8_t byte, reserved; } BCell;

typedef enum {
    B_ROLL, B_CLEAR_KEY, B_CLASS_ROLL, B_AVOIDANCE, B_SELECT_TARGET, B_QUERY_GET_UP,
    B_REQUEST_EFFECT, B_APPEND_EFFECT, B_ROLL_FOR_APPEND, B_APPLY_PARALYSIS,
    B_INCREMENT_CHECKS, B_COMPARE_LITERAL, B_CHANGE_LINKED_STATE, B_REFRESH_LINKED_STATE,
    B_PROBE_EFFECT, B_LOAD_NOTICE, B_DISPLAY_STANDARD, B_DISPLAY_NOTICE, B_RUN_NOTICE_EFFECT,
    B_READ_ANSWER, B_CONFIRM_COST, B_FINISH_TREATMENT, B_INSTALL_HANDLER,
    B_SPELL_MULTIPLIER, B_LOAD_DISPATCH_NOTICE, B_DISPATCH_NOTICE, B_FIND_FIREBALL_TARGETS,
    B_SHOW_AREA, B_ROLL_SPELL_NOTICE, B_SPELL_VALUE_FOR_APPEND, B_APPLY_PAIR,
    B_APPEND_ITEM, B_COPY_ATTACH_TEXT, B_PREPARE_ATTACHMENT, B_REMOVE_EFFECT,
    B_REPORT_ATTACHMENT, B_FINISH_ATTACHMENT, B_ENCODE_PAIR, B_RESTORE_PAIR,
    B_REFRESH_CHARACTER, B_DISPATCH_PAIR_EFFECTS, B_SCRIBE_NEXT, B_MEMORIZE_NEXT,
    B_BEGIN_LINE, B_SAMPLE_CELL, B_CASTING_X, B_CASTING_Y, B_CLEAR_LINE,
    B_OPEN_LINE, B_ADVANCE_LINE, B_SHOW_LINE, B_APPLY_LINE
} BService;
typedef enum {
    B_NO_LABEL, B_TRAINING, B_GATED_CLEANUP, B_FALL, B_MATCH_FIRST, B_MATCH_SECOND,
    B_CURSE_PROMPT, B_CURSE_CONFIRM, B_DETECTION, B_PARALYSIS, B_PAIR_NOTICE,
    B_RESULT_NOTICE, B_FIREBALL_NOTICE, B_SLEEP_NOTICE, B_ATTACHED_NOTICE,
    B_OUTBOUND, B_INBOUND, B_ORIGIN, B_ENCODE_REJECT, B_ENCODE_DISPLACED, B_ENCODE_OUTPUT
} BLabel;
typedef struct {
    BRef subject, other;
    uint16_t value, amount;
    uint8_t key, a, b, c, d;
    BLabel label;
} BRequest;
typedef struct {
    BRef subject;
    uint16_t word;
    uint8_t byte;
    bool equal;
    BRequest carried;
} BReply;
typedef struct {
    void *user;
    bool (*access)(void *, BPlace, BCell *, bool);
    BStatus (*invoke)(void *, BService, const BRequest *, BReply *);
    bool (*continue_walk)(void *);
    BStatus status;
} BContext;

bool bp_38_2de4(BContext *);
bool bp_38_017f(BContext *, BRef);
bool bp_38_1472(BContext *, BRef);
bool bp_38_3134(BContext *);
bool bp_38_2866(BContext *, BRef);
bool bp_38_27d9(BContext *);
bool bp_38_12b2(BContext *);
bool bp_38_1086(BContext *);
bool bp_38_2976(BContext *);
bool bp_38_1699(BContext *, BRef);
bool bp_38_2ae6(BContext *);
bool bp_38_1168(BContext *, BRef);
bool bp_38_2992(BContext *);
bool bp_38_1276(BContext *);
bool bp_38_2610(BContext *, BRef);
bool bp_1e_083a(BContext *);
bool bp_86_10e9(BContext *, uint8_t spell);
bool bp_38_31a2(BContext *);
bool bp_86_295b(BContext *);
bool bp_86_266b(BContext *);
bool bp_86_2f99(BContext *, uint8_t spell);
bool bp_86_12a5(BContext *);
bool bp_9e_1656(BContext *, BRef text);
bool bp_86_044e(BContext *);
bool bp_86_1190(BContext *, uint8_t spell);
bool bp_9e_10e4(BContext *, uint8_t alternate, uint8_t selector, uint16_t *);
bool bp_5e_0123(BContext *, BRef member, uint8_t *);
bool bp_9e_115c(BContext *, uint8_t *);
bool bp_86_151b(BContext *);
bool bp_7d_0b0a(BContext *);
#endif
