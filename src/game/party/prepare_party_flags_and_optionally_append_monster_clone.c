/* OVL_0025_1A6F, GAME.OVR unit 25h [1A6Fh,1CC3h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03E9, 0034)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_FAR(0AF8, 0B25)

enum {
    ARG_MODE = 0x0006u,
    ARG_BYTES = 0x0002u,
    FRAME_SIZE = 0x001Eu,
    FRAME_CUR_OFF = 0x0004u,
    FRAME_NEW_OFF = 0x0008u,
    FRAME_HEAD_OFF = 0x000Cu,
    FRAME_SRC_ITEM_OFF = 0x0010u,
    FRAME_PREV_ITEM_OFF = 0x0014u,
    FRAME_BUF = 0x001Du,

    DS_49D6 = 0x49D6u,
    DS_5D92 = 0x5D92u,
    DS_5D96 = 0x5D96u,
    DS_84D4 = 0x84D4u,
    EXT_5CC = 0x05CCu,

    CS_STR_1A65 = 0x1A65u,
    CS_STR_1A6A = 0x1A6Au,

    NODE_SIZE = 0x011Du,
    NODE_FIELD_7F = 0x007Fu,
    NODE_FIELD_84 = 0x0084u,
    NODE_FIELD_BF = 0x00BFu,
    NODE_SUBLIST_OFF = 0x00C8u,
    NODE_NEXT_OFF = 0x0104u,
    NODE_FLAG_10D = 0x010Du,
    NODE_FLAG_10E = 0x010Eu,
    NODE_FLAG_10F = 0x010Fu,

    ITEM_SIZE = 0x003Fu,
    ITEM_NEXT_OFF = 0x002Au,

    INIT_0B = 0x0Bu,
    INIT_84 = 0xB2u,
    INIT_NAME_LEN = 0x0Fu
};

/* Loads a far pointer from ss:[bp - frame_off] into es:di. */
static uint16_t load_frame_ptr(machine *m, cpu *c, uint16_t frame_off)
{
    return les(m, c, c->ss, (uint16_t)(c->bp - frame_off));
}

/* Copies a far pointer from seg:off into ax:dx and stores it at ss:[bp - frame_off]. */
static void copy_far_ptr_to_frame(machine *m, cpu *c, uint16_t src_seg,
                                  uint16_t src_off, uint16_t frame_off)
{
    c->ax = rd16(m, src_seg, src_off);
    c->dx = rd16(m, src_seg, (uint16_t)(src_off + 2u));
    wr16(m, c->ss, (uint16_t)(c->bp - frame_off), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - frame_off + 2u), c->dx);
}

/* ORs the offset and segment words of a far pointer into ax and returns true if NULL. */
static bool is_far_ptr_null(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->ax = rd16(m, seg, off);
    c->ax = or16(c, c->ax, rd16(m, seg, (uint16_t)(off + 2u)));
    return c->ax == 0u;
}

/* Clears ax via XOR and writes a NULL far pointer at es:[di + off]. */
static void write_zero_far_ptr(machine *m, cpu *c, uint16_t off)
{
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + off), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + off + 2u), c->ax);
}

/* Allocates a sublist item (0x3F bytes), stores it in cur->0xC8, and copies src_item into it. */
static bool alloc_and_copy_sublist_item(machine *m, cpu *c, uint16_t alloc_ret,
                                        uint16_t copy_ret)
{
    c->ax = ITEM_SIZE;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, alloc_ret))
        return false;
    c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
    wr16(m, c->es, (uint16_t)(c->di + NODE_SUBLIST_OFF), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NODE_SUBLIST_OFF + 2u), c->dx);

    c->di = load_frame_ptr(m, c, FRAME_SRC_ITEM_OFF);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
    c->di = les(m, c, c->es, (uint16_t)(c->di + NODE_SUBLIST_OFF));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = ITEM_SIZE;
    push16(m, c, c->ax);
    return call_0AF8_0A3F(m, c, copy_ret);
}

/* Body of OVL_0025_1A6F; returns false if an outside call is refused. */
static bool ovl_0025_1a6f_body(machine *m, cpu *c)
{
    uint8_t mode;

    wr8(m, c->ds, DS_84D4, 1u);

    /* Sign-extend byte arg at [bp + 6] into word at [0x49D6]:0x5CC (cwde on 16-bit is cbw). */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE)));
    cbw(c);
    c->di = les(m, c, c->ds, DS_49D6);
    wr16(m, c->es, (uint16_t)(c->di + EXT_5CC), c->ax);

    copy_far_ptr_to_frame(m, c, c->ds, DS_5D92, FRAME_HEAD_OFF);
    copy_far_ptr_to_frame(m, c, c->ds, DS_5D96, FRAME_CUR_OFF);

    /* Clear flag 0x10D on nodes not matching head. */
    while (!is_far_ptr_null(m, c, c->ss, (uint16_t)(c->bp - FRAME_CUR_OFF))) {
        c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->di = load_frame_ptr(m, c, FRAME_HEAD_OFF);
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0AF8_0C10(m, c, 0x1AB8u))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ !flag_z(c)) {
            c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
            wr8(m, c->es, (uint16_t)(c->di + NODE_FLAG_10D), 0u);
        }
        c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
        copy_far_ptr_to_frame(m, c, c->es, (uint16_t)(c->di + NODE_NEXT_OFF),
                              FRAME_CUR_OFF);
    }

    mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE));
    cmp8(c, mode, 0u);
    if (mode == 0u)
        return true;

    c->di = (uint16_t)(c->bp - FRAME_BUF);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = CS_STR_1A65;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1AF0u))
        return false;

    set_al(c, INIT_0B);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, PR_MONSTER_PICTURE_SLOT));
    push16(m, c, c->ax);
    if (!call_03E9_0034(m, c, 0x1AFCu))
        return false;

    /* Find tail of linked list. */
    copy_far_ptr_to_frame(m, c, c->ds, DS_5D96, FRAME_CUR_OFF);
    for (;;) {
        c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
        if (is_far_ptr_null(m, c, c->es, (uint16_t)(c->di + NODE_NEXT_OFF)))
            break;
        c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
        copy_far_ptr_to_frame(m, c, c->es, (uint16_t)(c->di + NODE_NEXT_OFF),
                              FRAME_CUR_OFF);
    }

    /* Allocate and initialize new node (0x11D bytes). */
    c->ax = NODE_SIZE;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x1B36u))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NEW_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NEW_OFF + 2u), c->dx);

    c->di = load_frame_ptr(m, c, FRAME_HEAD_OFF);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = load_frame_ptr(m, c, FRAME_NEW_OFF);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = NODE_SIZE;
    push16(m, c, c->ax);
    if (!call_0AF8_0A3F(m, c, 0x1B4Fu))
        return false;

    c->di = load_frame_ptr(m, c, FRAME_NEW_OFF);
    wr8(m, c->es, (uint16_t)(c->di + NODE_FLAG_10D), 1u);
    c->di = load_frame_ptr(m, c, FRAME_NEW_OFF);
    write_zero_far_ptr(m, c, NODE_NEXT_OFF);

    c->di = CS_STR_1A6A;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    c->di = load_frame_ptr(m, c, FRAME_NEW_OFF);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = INIT_NAME_LEN;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x1B7Au))
        return false;

    c->di = load_frame_ptr(m, c, FRAME_NEW_OFF);
    wr8(m, c->es, (uint16_t)(c->di + NODE_FLAG_10F), 1u);
    c->di = load_frame_ptr(m, c, FRAME_NEW_OFF);
    wr8(m, c->es, (uint16_t)(c->di + NODE_FLAG_10E), 1u);
    c->di = load_frame_ptr(m, c, FRAME_NEW_OFF);
    wr8(m, c->es, (uint16_t)(c->di + NODE_FIELD_84), INIT_84);
    set_al(c, rd8(m, c->ds, PR_MONSTER_PICTURE_SLOT));
    c->di = load_frame_ptr(m, c, FRAME_NEW_OFF);
    wr8(m, c->es, (uint16_t)(c->di + NODE_FIELD_BF), get_al(c));
    c->di = load_frame_ptr(m, c, FRAME_NEW_OFF);
    write_zero_far_ptr(m, c, NODE_FIELD_7F);
    c->di = load_frame_ptr(m, c, FRAME_NEW_OFF);
    write_zero_far_ptr(m, c, NODE_SUBLIST_OFF);

    /* Link new node to tail and advance cur to it. */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NEW_OFF));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NEW_OFF + 2u));
    c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
    wr16(m, c->es, (uint16_t)(c->di + NODE_NEXT_OFF), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NODE_NEXT_OFF + 2u), c->dx);
    c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
    copy_far_ptr_to_frame(m, c, c->es, (uint16_t)(c->di + NODE_NEXT_OFF),
                          FRAME_CUR_OFF);

    /* Copy sublist from head->0xC8 to new_node->0xC8. */
    c->di = load_frame_ptr(m, c, FRAME_HEAD_OFF);
    copy_far_ptr_to_frame(m, c, c->es, (uint16_t)(c->di + NODE_SUBLIST_OFF),
                          FRAME_SRC_ITEM_OFF);

    while (!is_far_ptr_null(m, c, c->ss, (uint16_t)(c->bp - FRAME_SRC_ITEM_OFF))) {
        c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
        if (is_far_ptr_null(m, c, c->es, (uint16_t)(c->di + NODE_SUBLIST_OFF))) {
            if (!alloc_and_copy_sublist_item(m, c, 0x1C19u, 0x1C3Eu))
                return false;
            c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
            c->di = les(m, c, c->es, (uint16_t)(c->di + NODE_SUBLIST_OFF));
            write_zero_far_ptr(m, c, ITEM_NEXT_OFF);
        } else {
            c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
            copy_far_ptr_to_frame(m, c, c->es, (uint16_t)(c->di + NODE_SUBLIST_OFF),
                                  FRAME_PREV_ITEM_OFF);
            if (!alloc_and_copy_sublist_item(m, c, 0x1C6Eu, 0x1C93u))
                return false;
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_PREV_ITEM_OFF));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_PREV_ITEM_OFF + 2u));
            c->di = load_frame_ptr(m, c, FRAME_CUR_OFF);
            c->di = les(m, c, c->es, (uint16_t)(c->di + NODE_SUBLIST_OFF));
            wr16(m, c->es, (uint16_t)(c->di + ITEM_NEXT_OFF), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + ITEM_NEXT_OFF + 2u), c->dx);
        }

        c->di = load_frame_ptr(m, c, FRAME_SRC_ITEM_OFF);
        copy_far_ptr_to_frame(m, c, c->es, (uint16_t)(c->di + ITEM_NEXT_OFF),
                              FRAME_SRC_ITEM_OFF);
    }

    return true;
}

static void ovl_0025_1a6f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);

    if (!ovl_0025_1a6f_body(m, c))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, ARG_BYTES);
}

DOS16_HANDLER(pr_prepare_party_flags_and_optionally_append_monster_clone, 0x1A6Fu, ovl_0025_1a6f)
