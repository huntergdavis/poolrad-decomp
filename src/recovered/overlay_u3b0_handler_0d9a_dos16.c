/* OVL_03B0_0D9A, GAME.OVR unit 3B0h [0D9Ah,10AAh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(0067)
DOS16_CALL_NEAR(0CC5)
DOS16_CALL_NEAR(07A4)
DOS16_CALL_NEAR(0969)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_NEAR(03BD)
DOS16_CALL_NEAR(0A08)
DOS16_CALL_NEAR(0C33)
DOS16_CALL_NEAR(0000)

enum {
    DS_TOP_INDEX = 0x6B29u,
    DS_ACTIVE_FLAG = 0x6B2Bu,

    CS_TAG_DOWN = 0x0D88u,
    CS_TAG_UP = 0x0D8Eu,
    CS_TAG_EXTRA = 0x0D94u,

    ARG_OUT_NODE_PTR = 0x0006u,
    ARG_SEL_PTR = 0x000Au,
    ARG_DIRTY_PTR = 0x000Eu,
    ARG_EXTRA_TAG_FLAG = 0x0012u,
    ARG_HEAD_OFF = 0x0014u,
    ARG_HEAD_SEG = 0x0016u,
    ARG_Y2 = 0x0018u,
    ARG_X2 = 0x001Au,
    ARG_Y1 = 0x001Cu,
    ARG_X1 = 0x001Eu,
    ARG_OPT_20 = 0x0020u,
    ARG_OPT_22 = 0x0022u,
    ARG_OPT_24 = 0x0024u,
    ARG_STR2_PTR = 0x0026u,
    ARG_STR1_PTR = 0x002Au,

    FRAME_RET_VAL = 0x0001u,
    FRAME_STR1 = 0x002Au,
    FRAME_STR2 = 0x0053u,
    FRAME_SPAN1 = 0x0054u,
    FRAME_TOTAL_ITEMS = 0x0056u,
    FRAME_EXT_FLAG = 0x0057u,
    FRAME_SPAN2 = 0x0059u,
    FRAME_KEY = 0x005Au,
    FRAME_DISP_STR = 0x0083u,
    FRAME_CAN_PGDN = 0x0084u,
    FRAME_CAN_PGUP = 0x0085u,
    FRAME_NODE_SEG = 0x0087u,
    FRAME_NODE_OFF = 0x0089u,
    FRAME_ENABLED_COUNT = 0x008Bu,
    FRAME_NODE_COUNT = 0x008Du,
    FRAME_TEMP_STR = 0x018Du,
    FRAME_SIZE = 0x018Eu,

    NODE_FLAG = 0x0029u,
    NODE_NEXT_OFF = 0x002Au,
    NODE_NEXT_SEG = 0x002Cu,

    STR_COPY_LEN = 0x0028u,
    RET_ARGS_BYTES = 0x0028u,

    KEY_NUL = 0x00u,
    KEY_ESC = 0x1Bu,
    KEY_EXIT = 0x45u,
    KEY_EXT_HOME = 0x47u,
    KEY_EXT_PGUP = 0x49u,
    KEY_NEXT = 0x4Eu,
    KEY_EXT_END = 0x4Fu,
    KEY_PREV = 0x50u,
    KEY_EXT_PGDN = 0x51u
};

/* Pushes the far pointer ss:(bp - neg_off) and leaves its offset in DI. */
static void push_ss_off(machine *m, cpu *c, uint16_t neg_off) {
    c->di = (uint16_t)(c->bp - neg_off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Copies a STR_COPY_LEN-byte string from the far pointer at [bp + src_disp]
 * into ss:(bp - dst_neg_off) via 0AF8:0B25. */
static bool copy_frame_str(machine *m, cpu *c, uint16_t src_disp,
                           uint16_t dst_neg_off, uint16_t ret_ip) {
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + src_disp));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_ss_off(m, c, dst_neg_off);
    c->ax = STR_COPY_LEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

/* Appends the CS-relative tag string at tag_off onto the display buffer
 * at ss:(bp - FRAME_DISP_STR) using FRAME_TEMP_STR as scratch. */
static bool append_cs_tag(machine *m, cpu *c, uint16_t tag_off,
                          uint16_t ret_b0b, uint16_t ret_b98, uint16_t ret_b25) {
    push_ss_off(m, c, FRAME_TEMP_STR);
    push_ss_off(m, c, FRAME_DISP_STR);
    if (!call_0AF8_0B0B(m, c, ret_b0b)) {
        return false;
    }
    c->di = tag_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, ret_b98)) {
        return false;
    }
    push_ss_off(m, c, FRAME_DISP_STR);
    c->ax = STR_COPY_LEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_b25);
}

/* Calls a near helper taking (byte value in AL/stack, caller BP). */
static bool call_with_bp_byte(machine *m, cpu *c, uint8_t value,
                              bool (*fn)(machine *, cpu *, uint16_t),
                              uint16_t ret_ip) {
    set_al(c, value);
    push16(m, c, c->ax);
    push16(m, c, c->bp);
    return fn(m, c, ret_ip);
}

/* Calls a near helper taking (word value, caller BP). */
static bool call_with_bp_word(machine *m, cpu *c, uint16_t value,
                              bool (*fn)(machine *, cpu *, uint16_t),
                              uint16_t ret_ip) {
    push16(m, c, value);
    push16(m, c, c->bp);
    return fn(m, c, ret_ip);
}

/* Returns true if the far pointer at ss:lo_addr / ss:hi_addr is non-null,
 * updating AX and CPU flags via OR as in the original. */
static bool is_ptr_nonzero(machine *m, cpu *c, uint16_t lo_addr, uint16_t hi_addr) {
    c->ax = rd16(m, c->ss, lo_addr);
    c->ax = or16(c, c->ax, rd16(m, c->ss, hi_addr));
    return c->ax != 0u;
}

/* Copies the list head pointer [bp + ARG_HEAD_OFF/SEG] into the cursor
 * at [bp - FRAME_NODE_OFF/SEG] and zeroes AX. */
static void init_node_cursor(machine *m, cpu *c) {
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_HEAD_OFF));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_HEAD_SEG));
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_SEG), c->dx);
    c->ax = xor16(c, c->ax, c->ax);
}

/* Advances the cursor far pointer at [bp - FRAME_NODE_OFF/SEG] to node->next. */
static void advance_node(machine *m, cpu *c) {
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - FRAME_NODE_OFF));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + NODE_NEXT_OFF));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + NODE_NEXT_SEG));
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_SEG), c->dx);
}

/* Computes (int8_t)[bp + end_disp] - (int8_t)[bp + start_disp] + 1 in AX. */
static void compute_signed_span(machine *m, cpu *c, uint16_t start_disp, uint16_t end_disp) {
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + start_disp)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + end_disp)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = inc16(c, c->ax);
}

/* Writes a null far pointer to *ARG_OUT_NODE_PTR and sets FRAME_RET_VAL to 0. */
static void clear_out_node_and_ret_zero(machine *m, cpu *c) {
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_NODE_PTR));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2u), c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_RET_VAL), 0u);
}

/* Sets *ARG_DIRTY_PTR to 1. */
static void mark_dirty(machine *m, cpu *c) {
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_DIRTY_PTR));
    wr8(m, c->es, c->di, 1u);
}

/* Main body of OVL_03B0_0D9A; returns false if any outside call is refused. */
static bool ovl_03b0_0d9a_body(machine *m, cpu *c) {
    if (!copy_frame_str(m, c, ARG_STR1_PTR, FRAME_STR1, 0x0DB4u)) {
        return false;
    }
    if (!copy_frame_str(m, c, ARG_STR2_PTR, FRAME_STR2, 0x0DC7u)) {
        return false;
    }

    if (!is_ptr_nonzero(m, c, (uint16_t)(c->bp + ARG_HEAD_OFF), (uint16_t)(c->bp + ARG_HEAD_SEG))) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SEL_PTR));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, c->di, c->ax);
        clear_out_node_and_ret_zero(m, c);
        return true;
    }

    wr8(m, c->ds, DS_ACTIVE_FLAG, 1u);
    compute_signed_span(m, c, ARG_X1, ARG_X2);
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_SPAN1), get_al(c));

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_HEAD_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_HEAD_OFF)));
    if (!call_near_0067(m, c, 0x0E09u)) {
        return false;
    }
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_TOTAL_ITEMS), c->ax);

    compute_signed_span(m, c, ARG_Y1, ARG_Y2);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_SPAN2), c->ax);

    /* Count leading enabled nodes into [bp - FRAME_ENABLED_COUNT]. */
    init_node_cursor(m, c);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_ENABLED_COUNT), c->ax);
    while (is_ptr_nonzero(m, c, (uint16_t)(c->bp - FRAME_NODE_OFF),
                          (uint16_t)(c->bp - FRAME_NODE_SEG))) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - FRAME_NODE_OFF));
        {
            uint8_t node_flag = rd8(m, c->es, (uint16_t)(c->di + NODE_FLAG));
            cmp8(c, node_flag, 0u);
            if (node_flag == 0u) {
                break;
            }
        }
        advance_node(m, c);
        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_ENABLED_COUNT),
             inc16(c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_ENABLED_COUNT))));
    }

    /* Count all nodes into [bp - FRAME_NODE_COUNT]. */
    init_node_cursor(m, c);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_COUNT), c->ax);
    while (is_ptr_nonzero(m, c, (uint16_t)(c->bp - FRAME_NODE_OFF),
                          (uint16_t)(c->bp - FRAME_NODE_SEG))) {
        advance_node(m, c);
        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_COUNT),
             inc16(c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_COUNT))));
    }

    /* Clamp DS_TOP_INDEX to *ARG_SEL_PTR and FRAME_NODE_COUNT. */
    c->ax = rd16(m, c->ds, DS_TOP_INDEX);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SEL_PTR));
    {
        uint16_t sel = rd16(m, c->es, c->di);
        cmp16(c, c->ax, sel);
        if ((int16_t)c->ax > (int16_t)sel) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SEL_PTR));
            c->ax = rd16(m, c->es, c->di);
            wr16(m, c->ds, DS_TOP_INDEX, c->ax);
            mark_dirty(m, c);
        }
    }

    c->ax = rd16(m, c->ds, DS_TOP_INDEX);
    {
        uint16_t node_count = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_COUNT));
        cmp16(c, c->ax, node_count);
        if ((int16_t)c->ax > (int16_t)node_count) {
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->ds, DS_TOP_INDEX, c->ax);
            mark_dirty(m, c);
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SEL_PTR));
    wr16(m, c->es, c->di, inc16(c, rd16(m, c->es, c->di)));

    if (!call_with_bp_byte(m, c, 0u, call_near_0CC5, 0x0ED5u)) {
        return false;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_DIRTY_PTR));
    {
        uint8_t dirty = rd8(m, c->es, c->di);
        cmp8(c, dirty, 0u);
        if (dirty != 0u) {
            if (!call_with_bp_word(m, c, rd16(m, c->ds, DS_TOP_INDEX), call_near_07A4, 0x0EE7u)) {
                return false;
            }
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_DIRTY_PTR));
    wr8(m, c->es, c->di, 0u);

    for (;;) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SEL_PTR));
        if (!call_with_bp_word(m, c, rd16(m, c->es, c->di), call_near_0969, 0x0EF9u)) {
            return false;
        }

        push_ss_off(m, c, FRAME_STR2);
        push_ss_off(m, c, FRAME_DISP_STR);
        c->ax = STR_COPY_LEN;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x0F0Du)) {
            return false;
        }

        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CAN_PGDN), 0u);
        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CAN_PGUP), 0u);

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_TOTAL_ITEMS));
        c->ax = sub16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_SPAN2)));
        {
            uint16_t top = rd16(m, c->ds, DS_TOP_INDEX);
            cmp16(c, c->ax, top);
            if ((int16_t)c->ax > (int16_t)top) {
                if (!append_cs_tag(m, c, CS_TAG_DOWN, 0x0F34u, 0x0F3Eu, 0x0F4Du)) {
                    return false;
                }
                wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CAN_PGDN), 1u);
            }
        }

        c->ax = rd16(m, c->ds, DS_TOP_INDEX);
        {
            uint16_t enabled = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_ENABLED_COUNT));
            cmp16(c, c->ax, enabled);
            if ((int16_t)c->ax > (int16_t)enabled) {
                if (!append_cs_tag(m, c, CS_TAG_UP, 0x0F6Cu, 0x0F76u, 0x0F85u)) {
                    return false;
                }
                wr8(m, c->ss, (uint16_t)(c->bp - FRAME_CAN_PGUP), 1u);
            }
        }

        {
            uint8_t extra_flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_EXTRA_TAG_FLAG));
            cmp8(c, extra_flag, 0u);
            if (extra_flag != 0u) {
                if (!append_cs_tag(m, c, CS_TAG_EXTRA, 0x0FA1u, 0x0FABu, 0x0FBAu)) {
                    return false;
                }
            }
        }

        push_ss_off(m, c, FRAME_STR1);
        push_ss_off(m, c, FRAME_DISP_STR);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_OPT_24)));
        push16(m, c, c->ax);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_OPT_22)));
        push16(m, c, c->ax);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_OPT_20)));
        push16(m, c, c->ax);
        set_al(c, 1u);
        push16(m, c, c->ax);
        set_al(c, 0u);
        push16(m, c, c->ax);
        push_ss_off(m, c, FRAME_EXT_FLAG);
        if (!call_near_03BD(m, c, 0x0FE0u)) {
            return false;
        }
        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_KEY), get_al(c));

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SEL_PTR));
        if (!call_with_bp_word(m, c, rd16(m, c->es, c->di), call_near_0A08, 0x0FEEu)) {
            return false;
        }

        {
            uint8_t ext_flag = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_EXT_FLAG));
            cmp8(c, ext_flag, 0u);
            if (ext_flag != 0u) {
                uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_KEY));
                set_al(c, key);
                cmp8(c, key, KEY_EXT_HOME);
                if (key == KEY_EXT_HOME) {
                    if (!call_with_bp_byte(m, c, 0u, call_near_0CC5, 0x1003u)) {
                        return false;
                    }
                    continue;
                }
                cmp8(c, key, KEY_EXT_END);
                if (key == KEY_EXT_END) {
                    if (!call_with_bp_byte(m, c, 1u, call_near_0CC5, 0x1011u)) {
                        return false;
                    }
                    continue;
                }
                cmp8(c, key, KEY_EXT_PGUP);
                if (key == KEY_EXT_PGUP) {
                    uint8_t can_pgup = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CAN_PGUP));
                    cmp8(c, can_pgup, 0u);
                    if (can_pgup != 0u) {
                        if (!call_with_bp_byte(m, c, 0u, call_near_0C33, 0x1026u)) {
                            return false;
                        }
                    }
                    continue;
                }
                cmp8(c, key, KEY_EXT_PGDN);
                if (key == KEY_EXT_PGDN) {
                    uint8_t can_pgdn = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_CAN_PGDN));
                    cmp8(c, can_pgdn, 0u);
                    if (can_pgdn != 0u) {
                        if (!call_with_bp_byte(m, c, 1u, call_near_0C33, 0x103Bu)) {
                            return false;
                        }
                    }
                }
                continue;
            }
        }

        {
            uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_KEY));
            set_al(c, key);
            cmp8(c, key, KEY_PREV);
            if (key == KEY_PREV) {
                if (!call_with_bp_byte(m, c, 0u, call_near_0C33, 0x104Cu)) {
                    return false;
                }
                continue;
            }
            cmp8(c, key, KEY_NEXT);
            if (key == KEY_NEXT) {
                if (!call_with_bp_byte(m, c, 1u, call_near_0C33, 0x105Au)) {
                    return false;
                }
                continue;
            }
            cmp8(c, key, KEY_ESC);
            if (key != KEY_ESC) {
                cmp8(c, key, KEY_EXIT);
                if (key != KEY_EXIT) {
                    cmp8(c, key, KEY_NUL);
                    if (key != KEY_NUL) {
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SEL_PTR));
                        push16(m, c, rd16(m, c->es, c->di));
                        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_HEAD_SEG)));
                        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_HEAD_OFF)));
                        if (!call_near_0000(m, c, 0x108Cu)) {
                            return false;
                        }
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_NODE_PTR));
                        wr16(m, c->es, c->di, c->ax);
                        wr16(m, c->es, (uint16_t)(c->di + 2u), c->dx);
                        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_KEY)));
                        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_RET_VAL), get_al(c));
                        break;
                    }
                }
            }
        }

        clear_out_node_and_ret_zero(m, c);
        break;
    }

    return true;
}

static void ovl_03b0_0d9a(machine *m, cpu *c) {
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);

    if (!ovl_03b0_0d9a_body(m, c)) {
        return;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_RET_VAL)));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, RET_ARGS_BYTES);
}

DOS16_HANDLER(pr_ovl_03b0_0d9a, 0x0D9Au, ovl_03b0_0d9a)
