#ifndef POOLRAD_EXPERIMENTAL_SPELLS_PACK_E_H
#define POOLRAD_EXPERIMENTAL_SPELLS_PACK_E_H

#include <stdint.h>

typedef enum { PE_OK, PE_STOP, PE_REFUSED } PeStatus;
typedef enum {
    PE_SCALAR, PE_MEMBER, PE_ITEM, PE_NODE, PE_FLAG,
    PE_LINK, PE_TEXT, PE_LIST, PE_PROCEDURE
} PeRole;
/* A nil reference has token zero but still has a role. Tokens are host-local. */
typedef struct { uint32_t token; PeRole role; } PeRef;
typedef struct { uint16_t value; uint8_t present; } PeScalar;

typedef enum {
    PE_SPELL, PE_PENDING, PE_DAMAGE_FLAGS, PE_DICE_COUNT, PE_CALL_MEMBER,
    PE_MATCHED_NODE, PE_ADJUSTMENT, PE_BASE, PE_THRESHOLD, PE_COUNT_ARG,
    PE_RANGE_ARG, PE_RESULT, PE_CURRENT, PE_HEAD, PE_NEXT,
    PE_BUDGET, PE_LEVEL, PE_TYPE, PE_TARGET_COUNT, PE_TARGET,
    PE_TARGETS, PE_CURSOR, PE_BUSY, PE_POISON_TARGET, PE_ITEM_HEAD,
    PE_ITEM_CURSOR, PE_CURSED, PE_ITEM_NEXT, PE_FOUND, PE_OWNER_LINK,
    PE_LINK_TARGET, PE_POISON_RECORD, PE_SAVE_MODIFIER, PE_KEY_OVERRIDE, PE_ROW,
    PE_RANGE_STEP, PE_RANGE_BASE, PE_TARGET_MODE, PE_COMPUTED, PE_INSTALLATION,
    PE_REMOVAL, PE_REDRAW, PE_HANDLER, PE_LAST_HANDLER, PE_CHOICE_MODE,
    PE_CHOICE_HEAD, PE_CHOICE_BYTES, PE_INDEX, PE_PREPARED, PE_KNOWN,
    PE_GROUP, PE_SUBGROUP, PE_PERMISSION, PE_COUNTER, PE_COUNTER_VALUE,
    PE_TICK, PE_TIMER_FLAG, PE_VALUE, PE_DELAY, PE_TARGET_REF,
    PE_OUT, PE_OUT_VALUE, PE_SELECTOR, PE_WANTED, PE_GAME_MODE,
    PE_READY, PE_COUNT, PE_CAPTION, PE_X, PE_Y,
    PE_INPUT_FLAG, PE_AREA_LIST, PE_AREA_COUNT, PE_AREA_KEY, PE_AREA_MEMBER,
    PE_LIMIT, PE_REMAINING, PE_CANDIDATE, PE_SCAN
} PeField;
typedef enum {
    PE_CLASS_VALUE, PE_EFFECT_QUERY, PE_REMOVE_EFFECT, PE_ROLL, PE_CLEAR_PENDING,
    PE_LATCH_ROLL, PE_SAVE, PE_HAS_KEY, PE_POISON_TEXT, PE_POISON_SHOW,
    PE_PAUSE, PE_APPLY_POISON, PE_LAST_TEXT, PE_LAST_SHOW, PE_SLOW_TEXT,
    PE_SLOW_SHOW, PE_HEAL_EFFECT, PE_MIRROR_ROLL, PE_WORKER_ROLL, PE_NOTICE_TEXT,
    PE_NOTICE_SHOW, PE_CURSE_TEXT, PE_CURSE_SHOW, PE_REDUCTION_TEXT, PE_REDUCTION_SHOW,
    PE_SAME_REFERENCE, PE_ADD_PREPARED, PE_ADD_EXPENDED, PE_ADD_KNOWN, PE_ADD_AVAILABLE,
    PE_INVENTORY, PE_SPELLS, PE_ADVANCE_TIME, PE_ADVANCE_OTHER, PE_SELECT_RESET,
    PE_SELECT_TEXT, PE_SELECT_TARGET, PE_COPY_TITLE, PE_TEST_TARGET, PE_FILTER_SHOW,
    PE_FIRST_X, PE_FIRST_Y, PE_PICK_LINK, PE_PICK_AREA, PE_PICK_NEXT,
    PE_AREA_LINKED, PE_AREA_RANGE, PE_DUPLICATE_TEXT, PE_DUPLICATE_SHOW, PE_MARK_X,
    PE_MARK_Y, PE_MARK_POSITION, PE_INSTALL
} PeService;
typedef enum {
    PE_NO_LABEL, PE_MIRROR, PE_WORKER, PE_MISSILE, PE_CHARM,
    PE_SILENCE, PE_READING, PE_KNOCK, PE_CURSE, PE_ITEM_CURSE
} PeLabel;
typedef struct {
    PeRef object, other;
    PeScalar key, amount, first, second, third, fourth;
    PeLabel label;
} PeRequest;
typedef struct { PeRef ref; PeScalar scalar; } PeValue;
typedef struct {
    void *user;
    PeStatus (*read)(void *, PeField, PeRef, uint16_t, PeValue *);
    PeStatus (*write)(void *, PeField, PeRef, uint16_t, const PeValue *);
    PeStatus (*service)(void *, PeService, const PeRequest *, PeValue *);
    PeStatus (*step)(void *);
    PeStatus status;
} PeHost;

typedef enum {
    PE_9E_0FD2, PE_86_1A8A, PE_38_2915, PE_86_190F, PE_86_136E,
    PE_86_30A2, PE_86_059C, PE_86_10A7, PE_7D_0BB2, PE_86_185B,
    PE_86_2540, PE_86_1822, PE_86_0A91, PE_9E_0E2E, PE_5E_20C3,
    PE_86_1439, PE_86_0F4F, PE_86_3413, PE_86_0729, PE_38_1545,
    PE_86_1A4F
} PeRoutine;

/* Only experimental callers. SUPPLIED field/service capabilities are scoped
 * to the selected routine. Any stop or refusal is sticky for this invocation.
 * A returning procedure leaves result absent; functions set present even at 0. */
PeStatus pe_run(PeHost *host, PeRoutine routine, PeScalar *result);
#endif
