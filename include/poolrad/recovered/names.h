/* Address constants and routine aliases taken from #2382 on 2026-12-26.
 * Maintained by hand until the naming tool is merged. Proven labels have
 * existing evidence; derived labels are not established meanings. An
 * address-only name does not assert a meaning. */
#ifndef POOLRAD_RECOVERED_NAMES_H
#define POOLRAD_RECOVERED_NAMES_H

/* Data segment cells (DS offsets) */
enum {
    PR_TARGET_PTR = 0x6C95, /* proven */
    PR_LIVE_MEMBER_PTR = 0x5D92, /* proven */
    PR_REMOVAL_FLAG = 0x681F, /* proven */
    PR_DS_681A = 0x681A, /* unknown */
    PR_DS_681D = 0x681D, /* unknown */
    PR_DS_49D6 = 0x49D6, /* unknown; far pointer; the word at +06E4h behind it is read */
};

/* Character record fields (C+offset) */
enum {
    PR_CHAR_EFFECT_LIST_HEAD = 0x7F, /* proven */
    PR_CHAR_FIELD_10Eh = 0x10E, /* unknown */
    PR_CHAR_FIELD_11Ch = 0x11C, /* unknown */
    PR_CHAR_FIELD_11Bh = 0x11B, /* conflict; two merged documents disagree; kept as an address */
};

/* Effect list node fields (N+offset) */
enum {
    PR_NODE_EFFECT_NUMBER = 0, /* proven */
    PR_NODE_FIELD_1 = 1, /* unknown */
    PR_NODE_FIELD_3 = 3, /* unknown */
    PR_NODE_DISPATCH_ON_REMOVE = 4, /* proven */
    PR_NODE_NEXT = 5, /* proven */
};

/* Effect numbers */
enum {
    PR_EFFECT_21H = 0x21, /* proven */
    PR_EFFECT_37H = 0x37, /* proven */
    PR_EFFECT_16H = 0x16, /* proven */
    PR_EFFECT_BLINDNESS = 0x21, /* derived; OVL_0086_2217 and OVL_001E_0249 both remove effect 21h */
    PR_EFFECT_POISON = 0x37, /* derived; derived from callers: OVL_001E_0751 (Neutralize Poison) and OVL_0086_185B (Slow Poison caller) both use effect 37h; no document states the meaning */
};

/* Constants */
enum {
    PR_ANSWER_YES = 0x59, /* proven */
    PR_CURE_PRICE = 1000, /* proven */
};

/* Literals in the code segment (CS offsets) */
enum {
    PR_LITERAL_1078h = 0x1078, /* proven */
    PR_LITERAL_220Fh = 0x220F, /* proven */
    PR_LITERAL_2E43h = 0x2E43, /* proven */
    PR_LITERAL_022Ch = 0x022C, /* unknown; the text is not quoted here */
    PR_LITERAL_023Ah = 0x023A, /* unknown; the text is not quoted here */
};

/* Routines */
/* effect_list_find             RES_00BA_2199 (proven) */
#define call_effect_list_find call_00BA_2199
/* effect_list_remove           OVL_009E_0026 (proven) */
#define call_effect_list_remove call_00B0_002A
#define call_near_effect_list_remove call_near_0026
/* effect_list_append           OVL_009E_0E52 (proven) */
#define call_effect_list_append call_00B0_0052
/* effect_dispatch              OVL_009E_0000 (proven) */
#define call_effect_dispatch call_00B0_0025
/* remove_effect_with_message   OVL_009E_1081 (proven) */
#define call_remove_effect_with_message call_00B0_006B
/* str_load                     RES_0AF8_0B0B (proven) */
#define call_str_load call_0AF8_0B0B
/* display_message              RES_00BA_1FEB (proven) */
#define call_display_message call_00BA_1FEB
/* apply_healing                OVL_009E_175D (proven) */
#define call_apply_healing call_00B0_0089
/* roll_dice                    00B0:0048 (proven) */
#define call_roll_dice call_00B0_0048
/* cure_confirm                 OVL_001E_0013 (proven) */
#define call_near_cure_confirm call_near_0013
/* cure_payment                 OVL_001E_00BF (proven) */
#define call_near_cure_payment call_near_00BF
/* remove_disease               OVL_0086_228A (proven) */
#define call_near_remove_disease call_near_228A
/* temple_cure_blindness        OVL_001E_0249 (proven) */
/* spell_cure_blindness         OVL_0086_2217 (proven) */
/* spell_healing                OVL_0086_2E4D (proven) */

#endif
