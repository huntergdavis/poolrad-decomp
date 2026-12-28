#ifndef PRIVATE_TYPED_PILOT_H
#define PRIVATE_TYPED_PILOT_H
#include <stdbool.h>
#include "effects_types.h"

/* Logical helper requests. Only the adapter binds these to DOS. */
enum pilot_operation {
    COUNT_PARTY=1, LOOKUP_37, TEXT_0775, NOTICE_0775, DISPATCH_0775,
    TEXT_0C4B, NOTICE_0C4B, GATE_12FB, APPLY_12FB, TAIL_12FB,
    FOLLOW_1490, REQUEST_28BF, TEXT_28BF, NOTICE_28BF,
    LEVEL_14C7=16, ROLL_14C7=18, TEXT_14C7=20, APPLY_14C7,
    TEXT_2892=23, APPLY_2892,
    REQUEST_2E02, TEXT_2E02, APPLY_2E02, QUERY_2EE5, TEXT_2EE5,
    NOTICE_2EE5, COMPUTE_2EE5, ATTACH_2EE5
};
enum pilot_binding {
    MEMBER_SIDE_R=1, MEMBER_SIDE_W, MEMBER_MORALE_R, MEMBER_MORALE_W,
    MEMBER_OPAQUE_W, CHARM_R, CHARM_W, ARG03_R, ARG03_W,
    SAVING_WINDOW=12, EFFECT_OUT_R
};
enum pilot_origin { CHARACTER_ARG=1, TARGET_GLOBAL };
typedef struct {
    pr_effect_far subject;
    uint16_t amount;
    uint8_t id, a, b, c;
} pilot_request;
typedef struct {
    uint16_t value;
    uint16_t amount_after_service;
} pilot_reply;
typedef bool (*pilot_invoke_fn)(void *, unsigned, const pilot_request *, pilot_reply *);
/* Bound views and entry views are borrowed until the next context operation.
 * Take scalars by value before borrowing again; never retain a native view
 * over another binding, helper, or return. DOS far tokens are not pointers. */
typedef void *(*pilot_bind_fn)(void *, unsigned);
typedef bool (*pilot_resolve_fn)(void *, unsigned, pr_effect_far *);
typedef bool (*pilot_link_clear_fn)(void *);
typedef bool (*pilot_word_at_30_fn)(void *, pr_effect_far, bool, uint16_t *);
struct pr_effect_context {
    void *user;
    pilot_invoke_fn invoke;
    pilot_bind_fn bind;
    pilot_resolve_fn resolve;
    pilot_link_clear_fn clear_pair;
    pilot_word_at_30_fn opaque_word;
};

bool pilot_0038_0400(pr_effect_context *, pr_effect_member *, pr_effect_charm_prefix *, uint8_t);
bool pilot_0038_0775(pr_effect_context *, pr_effect_far);
bool pilot_0038_0c4b(pr_effect_context *, pr_effect_far, uint8_t *);
bool pilot_0038_12fb(pr_effect_context *, pr_effect_far, uint8_t);
bool pilot_0038_1490(pr_effect_context *, pr_effect_ds_6816 *);
bool pilot_0038_28bf(pr_effect_context *, pr_effect_far, uint8_t *);
bool pilot_0086_14c7(pr_effect_context *, uint8_t);
bool pilot_0086_2892(pr_effect_context *, const pr_effect_member *);
bool pilot_0086_2e02(pr_effect_context *, pr_effect_far);
bool pilot_0086_2ee5(pr_effect_context *);
#endif
