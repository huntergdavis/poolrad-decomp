/* Scoped C11 views for the unregistered pilot; evidence and limits are in
 * tests/experimental/spells_pilot1/README.md. No DOS memory overlay:
 * gather/scatter bytes with an adapter, memcpy into a declared object.
 * pad_* means opaque, not disposable. Never clear it on import or export. */
#ifndef POOLRAD_EFFECTS_TYPES_H
#define POOLRAD_EFFECTS_TYPES_H

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

_Static_assert(CHAR_BIT == 8, "DOS octets");

/* Byte order in memory, not the argument push order. No host addresses. */
typedef struct {
    uint8_t off[2];
    uint8_t seg[2];
} pr_effect_far;

static inline uint16_t pr_effect_get16(const uint8_t p[static 2])
{
    return (uint16_t)((unsigned)p[0] | ((unsigned)p[1] << 8));
}

static inline void pr_effect_put16(uint8_t p[static 2], uint16_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
}

/* docs/formats/DOS_CHARACTER.md; docs/re/EFFECT_LIST_NODE.md.
 * 0x30..31 singled out only as opaque bytes for OVL_0038_0C4B.
 * No generic HP, movement, side, or +108 pointer claim. */
typedef struct {
    uint8_t pad_000_02f[0x30];
    uint8_t pad_030_031[2];
    uint8_t pad_032_07e[0x4d];
    pr_effect_far CHAR_EFFECT_LIST_HEAD;
    uint8_t pad_083_11c[0x9a];
} pr_effect_character;

/* Same 285-byte span, restricted to the proven receivers FIELD:DS:5D92
 * and FIELD:OVL_0038_0400:ARG:BP+C. These are NOT generic C+ names.
 * Keep the raw side byte (sign extension is use-specific).
 * +108..10b and +10f are neutral storage even in this view. */
typedef struct {
    uint8_t pad_000_083[0x84];
    uint8_t CHARACTER_NPC_MORALE;
    uint8_t pad_085_107[0x83];
    uint8_t pad_108_10b[4];
    uint8_t pad_10c_10d[2];
    uint8_t CHARACTER_COMBAT_SIDE;
    uint8_t pad_10f;
    uint8_t pad_110_11c[0x0d];
} pr_effect_member;

/* Only a proved list node. N+1 and N+3 have known widths, not meanings.
 * BP+8 alone does not establish this type. +4 is a byte, not C bool. */
typedef struct {
    uint8_t NODE_EFFECT_NUMBER;
    uint8_t pad_001_002[2];
    uint8_t pad_003;
    uint8_t NODE_DISPATCH_ON_REMOVE;
    pr_effect_far NODE_NEXT;
} pr_effect_node;

/* OVL_0038_0400 BP+8 only: accessed prefix, NOT an allocation size. */
typedef struct {
    uint8_t pad_000_002[3];
    uint8_t EFFECT_CHARM_SIDE_STATE;
} pr_effect_charm_prefix;

/* DS window [6816h,6826h), not an inferred DOS record. */
typedef struct {
    uint8_t SAVING_THROW_ROLL;
    uint8_t pad_6817;
    uint8_t PENDING_DAMAGE;
    uint8_t DAMAGE_EFFECT_FLAGS;
    uint8_t pad_681a;
    uint8_t CURRENT_SPELL_ID;
    uint8_t DAMAGE_DICE_COUNT;
    uint8_t pad_681d_681e[2];
    uint8_t REMOVAL_FLAG;
    uint8_t pad_6820_6824[5];
    uint8_t MORALE_SCORE;
} pr_effect_ds_6816;

/* Adapter-owned, opaque here. No CPU, stack or host layout in DOS types. */
typedef struct pr_effect_context pr_effect_context;

#define PR_EFF_SIZE(t, n) \
    _Static_assert(sizeof(t) == (n) && _Alignof(t) == 1, #t " layout")
#define PR_EFF_AT(t, m, pos, n) \
    _Static_assert(offsetof(t, m) == (pos) && sizeof(((t *)0)->m) == (n), #t "." #m)
PR_EFF_SIZE(pr_effect_far, 4);
PR_EFF_AT(pr_effect_far, off, 0, 2);
PR_EFF_AT(pr_effect_far, seg, 2, 2);
PR_EFF_SIZE(pr_effect_character, 0x11d);
PR_EFF_AT(pr_effect_character, pad_030_031, 0x30, 2);
PR_EFF_AT(pr_effect_character, CHAR_EFFECT_LIST_HEAD, 0x7f, 4);
PR_EFF_SIZE(pr_effect_member, 0x11d);
PR_EFF_AT(pr_effect_member, CHARACTER_NPC_MORALE, 0x84, 1);
PR_EFF_AT(pr_effect_member, pad_108_10b, 0x108, 4);
PR_EFF_AT(pr_effect_member, CHARACTER_COMBAT_SIDE, 0x10e, 1);
PR_EFF_AT(pr_effect_member, pad_10f, 0x10f, 1);
PR_EFF_SIZE(pr_effect_node, 9);
PR_EFF_AT(pr_effect_node, NODE_EFFECT_NUMBER, 0, 1);
PR_EFF_AT(pr_effect_node, pad_001_002, 1, 2);
PR_EFF_AT(pr_effect_node, pad_003, 3, 1);
PR_EFF_AT(pr_effect_node, NODE_DISPATCH_ON_REMOVE, 4, 1);
PR_EFF_AT(pr_effect_node, NODE_NEXT, 5, 4);
PR_EFF_SIZE(pr_effect_charm_prefix, 4);
PR_EFF_AT(pr_effect_charm_prefix, EFFECT_CHARM_SIDE_STATE, 3, 1);
PR_EFF_SIZE(pr_effect_ds_6816, 0x10);
PR_EFF_AT(pr_effect_ds_6816, SAVING_THROW_ROLL, 0, 1);
PR_EFF_AT(pr_effect_ds_6816, PENDING_DAMAGE, 2, 1);
PR_EFF_AT(pr_effect_ds_6816, DAMAGE_EFFECT_FLAGS, 3, 1);
PR_EFF_AT(pr_effect_ds_6816, pad_681a, 4, 1);
PR_EFF_AT(pr_effect_ds_6816, CURRENT_SPELL_ID, 5, 1);
PR_EFF_AT(pr_effect_ds_6816, DAMAGE_DICE_COUNT, 6, 1);
PR_EFF_AT(pr_effect_ds_6816, REMOVAL_FLAG, 9, 1);
PR_EFF_AT(pr_effect_ds_6816, MORALE_SCORE, 15, 1);
#undef PR_EFF_AT
#undef PR_EFF_SIZE

#endif
