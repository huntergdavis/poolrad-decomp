/* OVL_005E_1884, GAME.OVR unit 5Eh [1884h,1B1Eh).
 * Written by Gemini Helium (a rewrite of Qwen3.8-Flash-Next Coder's C) from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(263D)
DOS16_CALL_FAR(03E0, 004D)
DOS16_CALL_FAR(03E0, 0057)
DOS16_CALL_FAR(00BA, 09E3)
DOS16_CALL_FAR(0A40, 029C)
DOS16_CALL_NEAR(26B0)
DOS16_CALL_NEAR(1406)
DOS16_CALL_FAR(00BA, 2E46)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(00BA, 1509)
DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(00BA, 2637)

/* Positive stack-frame argument offsets. */
enum {
    ARG_FLAG_6 = 0x06,
    ARG_NODE_A = 0x0A,
    ARG_BYTE_E = 0x0E,
    ARG_REC_10 = 0x10,
    ARG_REC_14 = 0x14
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_NEW_OFF = 0x04,
    LOC_NEW_SEG = 0x02,
    LOC_SAVED_5D92 = 0x08,
    LOC_SAVED_5D94 = 0x06,
    LOC_VAL_9 = 0x09
};

static void les_sub_ptr(machine *m, cpu *c, uint16_t arg_off, uint16_t field_off)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + arg_off));
    c->di = les(m, c, c->es, (uint16_t)(c->di + field_off));
}

static bool update_first_record(machine *m, cpu *c)
{
    les_sub_ptr(m, c, ARG_REC_10, 0x108);
    uint8_t val = rd8(m, c->es, (uint16_t)(c->di + 0x0F));
    cmp8(c, val, 3);
    if (val >= 3)
        return true;

    uint8_t arg_e = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_E));
    cmp8(c, arg_e, 0);
    if (arg_e != 0)
        return true;

    push_frame_far_pointer(m, c, ARG_REC_10);
    push_frame_far_pointer(m, c, ARG_REC_14);
    if (!call_near_263D(m, c, 0x18AF))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_VAL_9), get_al(c));

    push_frame_far_pointer(m, c, ARG_REC_10);
    push_byte_arg(m, c, 0);
    if (!call_03E0_004D(m, c, 0x18C0))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_frame_far_pointer(m, c, ARG_REC_10);
        push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_VAL_9)));
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        return call_03E0_0057(m, c, 0x18D9);
    }

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_VAL_9)));
    les_sub_ptr(m, c, ARG_REC_10, 0x108);
    wr8(m, c->es, (uint16_t)(c->di + 9), get_al(c));
    return true;
}

static bool handle_node_removal(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_NODE_A));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + ARG_NODE_A + 2)));
    if (c->ax == 0)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_NODE_A));
    uint8_t val = rd8(m, c->es, (uint16_t)(c->di + 0x39));
    cmp8(c, val, 0);
    if (val > 0) {
        set_al(c, rd8(m, c->ds, 0x6E2D));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_NODE_A));
        uint8_t next = sub8(c, rd8(m, c->es, (uint16_t)(c->di + 0x39)), get_al(c));
        wr8(m, c->es, (uint16_t)(c->di + 0x39), next);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_NODE_A));
    val = rd8(m, c->es, (uint16_t)(c->di + 0x39));
    cmp8(c, val, 0);
    if (val != 0)
        return true;

    push_frame_far_pointer(m, c, ARG_REC_14);
    if (!call_00BA_2E46(m, c, 0x1A10))
        return false;

    bool clone_to_list = false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_NODE_A));
        uint8_t kind = rd8(m, c->es, (uint16_t)(c->di + 0x3E));
        cmp8(c, kind, 0x89);
        if (kind != 0x89)
            clone_to_list = true;
    }

    if (clone_to_list) {
        c->ax = 0x003F;
        push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, 0x1A27))
            return false;
        wr16(m, c->ss, frame_below(c, LOC_NEW_OFF), c->ax);
        wr16(m, c->ss, frame_below(c, LOC_NEW_SEG), c->dx);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_NODE_A));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->di = les(m, c, c->ss, frame_below(c, LOC_NEW_OFF));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x003F;
        push16(m, c, c->ax);
        if (!call_0AF8_1685(m, c, 0x1A40))
            return false;

        c->ax = rd16(m, c->ds, 0x6810);
        c->dx = rd16(m, c->ds, 0x6812);
        c->di = les(m, c, c->ss, frame_below(c, LOC_NEW_OFF));
        wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->dx);

        c->ax = rd16(m, c->ss, frame_below(c, LOC_NEW_OFF));
        c->dx = rd16(m, c->ss, frame_below(c, LOC_NEW_SEG));
        wr16(m, c->ds, 0x6810, c->ax);
        wr16(m, c->ds, 0x6812, c->dx);

        c->di = les(m, c, c->ss, frame_below(c, LOC_NEW_OFF));
        wr8(m, c->es, (uint16_t)(c->di + 0x34), 0);

        push_frame_far_pointer(m, c, ARG_REC_14);
        push_frame_far_pointer(m, c, ARG_NODE_A);
        if (!call_00BA_1509(m, c, 0x1A78))
            return false;

        c->ax = rd16(m, c->ss, frame_below(c, LOC_NEW_OFF));
        c->dx = rd16(m, c->ss, frame_below(c, LOC_NEW_SEG));
        wr16(m, c->ds, 0x5D9A, c->ax);
        wr16(m, c->ds, 0x5D9C, c->dx);
        return true;
    }

    push_frame_far_pointer(m, c, ARG_REC_14);
    push_frame_far_pointer(m, c, ARG_NODE_A);
    return call_00BA_1509(m, c, 0x1A98);
}

static bool handle_secondary_effects(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_14));
    uint8_t b113 = rd8(m, c->es, (uint16_t)(c->di + 0x113));
    bool active = false;
    cmp8(c, b113, 0);
    if (b113 > 0) {
        active = true;
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_14));
        uint8_t b114 = rd8(m, c->es, (uint16_t)(c->di + 0x114));
        cmp8(c, b114, 0);
        if (b114 > 0)
            active = true;
    }
    if (!active)
        return true;

    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ss, frame_below(c, LOC_SAVED_5D92), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_SAVED_5D94), c->dx);

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC_14));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC_14 + 2));
    wr16(m, c->ds, 0x5D92, c->ax);
    wr16(m, c->ds, 0x5D94, c->dx);

    push_frame_far_pointer(m, c, ARG_REC_14);
    push_frame_far_pointer(m, c, ARG_REC_10);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_E)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    if (!call_near_1406(m, c, 0x19D9))
        return false;

    if (!handle_node_removal(m, c))
        return false;

    push_frame_far_pointer(m, c, ARG_REC_14);
    if (!call_00BA_0BB8(m, c, 0x1AA3))
        return false;

    c->ax = rd16(m, c->ss, frame_below(c, LOC_SAVED_5D92));
    c->dx = rd16(m, c->ss, frame_below(c, LOC_SAVED_5D94));
    wr16(m, c->ds, 0x5D92, c->ax);
    wr16(m, c->ds, 0x5D94, c->dx);
    return true;
}

static bool body(machine *m, cpu *c)
{
    if (!update_first_record(m, c))
        return false;

    push_frame_far_pointer(m, c, ARG_REC_14);
    push_frame_far_pointer(m, c, ARG_REC_10);
    if (!call_near_263D(m, c, 0x18FA))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_VAL_9), get_al(c));

    push_frame_far_pointer(m, c, ARG_REC_14);
    if (!call_00BA_09E3(m, c, 0x1908))
        return false;

    push_frame_far_pointer(m, c, ARG_REC_14);
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_VAL_9)));
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0);
    if (!call_03E0_0057(m, c, 0x191D))
        return false;

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC_10));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC_10 + 2));
    les_sub_ptr(m, c, ARG_REC_14, 0x108);
    wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->dx);

    c->ax = 0x0064;
    push16(m, c, c->ax);
    if (!call_0A40_029C(m, c, 0x193C))
        return false;

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_NODE_A));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + ARG_NODE_A + 2)));
    if (c->ax != 0) {
        push_frame_far_pointer(m, c, ARG_REC_14);
        push_frame_far_pointer(m, c, ARG_REC_10);
        push_frame_far_pointer(m, c, ARG_NODE_A);
        if (!call_near_26B0(m, c, 0x195A))
            return false;
    }

    les_sub_ptr(m, c, ARG_REC_14, 0xCC);
    uint8_t b2e = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
    cmp8(c, b2e, 0x2F);
    if (b2e == 0x2F) {
        push_frame_far_pointer(m, c, ARG_REC_14);
        push_frame_far_pointer(m, c, ARG_REC_10);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_14));
        push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
        push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xCC)));
        if (!call_near_26B0(m, c, 0x1986))
            return false;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
    wr8(m, c->es, c->di, 1);

    if (!handle_secondary_effects(m, c))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
    uint8_t flag = rd8(m, c->es, c->di);
    cmp8(c, flag, 0);
    if (flag != 0) {
        push_frame_far_pointer(m, c, ARG_REC_14);
        if (!call_00BA_2637(m, c, 0x1AC4))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
        wr8(m, c->es, c->di, get_al(c));
    }

    push_frame_far_pointer(m, c, ARG_REC_14);
    push_byte_arg(m, c, 0);
    if (!call_03E0_004D(m, c, 0x1AD8))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    push_frame_far_pointer(m, c, ARG_REC_14);
    les_sub_ptr(m, c, ARG_REC_14, 0x108);
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 9)));
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    if (!call_03E0_0057(m, c, 0x1AFA))
        return false;

    push_frame_far_pointer(m, c, ARG_REC_14);
    les_sub_ptr(m, c, ARG_REC_14, 0x108);
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 9)));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    return call_03E0_0057(m, c, 0x1B18);
}

static void ovl_005e_1884(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x12);
}

DOS16_HANDLER(pr_resolve_combat_weapon_attack, 0x1884u, ovl_005e_1884)
