/* OVL_005E_3558, GAME.OVR unit 5Eh [3558h,37E4h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 1892)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(32E6)
DOS16_CALL_NEAR(3389)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_NEAR(1085)
DOS16_CALL_NEAR(2AA0)
DOS16_CALL_NEAR(2DFA)
DOS16_CALL_NEAR(2C3D)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(03E0, 0034)
DOS16_CALL_FAR(03F1, 0137)

/* Positive stack-frame argument offsets. */
enum {
    ARG_BUF_6 = 0x06,
    ARG_FLAG_A = 0x0A,
    ARG_BYTE_E = 0x0E,
    ARG_BYTE_10 = 0x10,
    ARG_BYTE_12 = 0x12,
    ARG_REC_14 = 0x14,
    ARG_REC_16 = 0x16
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_COUNT = 0xD9,
    LOC_INIT_DB = 0xDB,
    LOC_DIR = 0xDC,
    LOC_STEP = 0xDD,
    LOC_NODE_OFF = 0xE5,
    LOC_NODE_SEG = 0xE3,
    LOC_KEY = 0xE6
};

static uint16_t frame_off(cpu *c, uint16_t neg)
{
    return (uint16_t)(c->bp - neg);
}

static void push_al(machine *m, cpu *c, uint8_t val)
{
    set_al(c, val);
    push16(m, c, c->ax);
}

static void push_arg_far(machine *m, cpu *c, uint16_t arg_off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + arg_off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + arg_off)));
}

static void push_node(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
    push16(m, c, rd16(m, c->ss, frame_off(c, LOC_NODE_OFF)));
}

static void push_les_arg(machine *m, cpu *c, uint16_t arg_off)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + arg_off));
    push16(m, c, c->es);
    push16(m, c, c->di);
}

static bool call_1892_zeros(machine *m, cpu *c, uint16_t ret_ip)
{
    push_al(m, c, 0x19);
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, 0);
    return call_00BA_1892(m, c, ret_ip);
}

static bool call_32e6_rec(machine *m, cpu *c, uint16_t ret_ip)
{
    push_arg_far(m, c, ARG_REC_14);
    push16(m, c, c->bp);
    return call_near_32E6(m, c, ret_ip);
}

static bool call_3389_step(machine *m, cpu *c, uint8_t dir, uint8_t flag, uint16_t ret_ip)
{
    push_al(m, c, dir);
    push_al(m, c, flag);
    push16(m, c, c->bp);
    if (!call_near_3389(m, c, ret_ip))
        return false;
    wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    return true;
}

static bool key_in_set(machine *m, cpu *c, uint16_t ret_ip, bool *in_set)
{
    push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_KEY)));
    c->di = 0x3538;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0DC0(m, c, ret_ip))
        return false;
    *in_set = /* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ flag_z(c);
    return true;
}

static bool push_node_coords(machine *m, cpu *c, uint16_t r_5c, uint16_t r_61)
{
    push_node(m, c);
    if (!call_03E0_005C(m, c, r_5c))
        return false;
    push16(m, c, c->ax);
    push_node(m, c);
    if (!call_03E0_0061(m, c, r_61))
        return false;
    push16(m, c, c->ax);
    return true;
}

static void init_count(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_12)));
    wr8(m, c->ss, frame_off(c, LOC_COUNT), get_al(c));
    uint8_t cnt = rd8(m, c->ss, frame_off(c, LOC_COUNT));
    cmp8(c, cnt, 0xFF);
    if (cnt == 0xFF) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_14));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
        if (c->ax != 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_14));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0xCC));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
            set_ah(c, 0);
            c->di = c->ax;
            set_cl(c, 4);
            c->di = shl16(c, c->di, get_cl(c));
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x558E)));
            set_ah(c, 0);
            c->ax = dec16(c, c->ax);
            wr8(m, c->ss, frame_off(c, LOC_COUNT), get_al(c));
        } else {
            wr8(m, c->ss, frame_off(c, LOC_COUNT), 1);
        }
    }

    cnt = rd8(m, c->ss, frame_off(c, LOC_COUNT));
    cmp8(c, cnt, 0);
    if (cnt == 0 || (cmp8(c, cnt, 0xFF), cnt == 0xFF))
        wr8(m, c->ss, frame_off(c, LOC_COUNT), 1);
}

static bool handle_key(machine *m, cpu *c)
{
    uint8_t key = rd8(m, c->ss, frame_off(c, LOC_KEY));
    set_al(c, key);
    cmp8(c, key, 'N');
    if (key == 'N') {
        wr8(m, c->ss, frame_off(c, LOC_DIR), 1);
        wr8(m, c->ss, frame_off(c, LOC_STEP), 1);
        return true;
    }
    cmp8(c, key, 'P');
    if (key == 'P') {
        wr8(m, c->ss, frame_off(c, LOC_DIR), 0xFF);
        wr8(m, c->ss, frame_off(c, LOC_STEP), 0xFF);
        return true;
    }
    cmp8(c, key, 'M');
    if (key == 'M') {
        push_arg_far(m, c, ARG_REC_14);
        push_node(m, c);
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_COUNT)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_10)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_E)));
        push_les_arg(m, c, ARG_FLAG_A);
        push_les_arg(m, c, ARG_BUF_6);
        if (!call_near_2DFA(m, c, 0x36D6))
            return false;
        if (!call_1892_zeros(m, c, 0x36E7))
            return false;
        if (!call_32e6_rec(m, c, 0x36F2))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_STEP), 0);
        return true;
    }
    cmp8(c, key, 'T');
    if (key == 'T') {
        push_arg_far(m, c, ARG_REC_14);
        push_node(m, c);
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_10)));
        push_les_arg(m, c, ARG_FLAG_A);
        push_les_arg(m, c, ARG_BUF_6);
        if (!call_near_2C3D(m, c, 0x371D))
            return false;
        if (!call_1892_zeros(m, c, 0x372E))
            return false;
        if (!call_32e6_rec(m, c, 0x3739))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_STEP), 0);
        return true;
    }
    cmp8(c, key, 'C');
    if (key == 'C') {
        if (!push_node_coords(m, c, 0x3751, 0x375F))
            return false;
        push_al(m, c, 0);
        push_al(m, c, 8);
        if (!call_03E0_0052(m, c, 0x376B))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_STEP), 0);
        return true;
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    if (!call_1892_zeros(m, c, 0x3570))
        return false;

    push_les_arg(m, c, ARG_BUF_6);
    c->ax = 7;
    push16(m, c, c->ax);
    push_al(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x3581))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG_A));
    wr8(m, c->es, c->di, 0);

    init_count(m, c);
    if (!call_32e6_rec(m, c, 0x35E9))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_INIT_DB), 1);
    wr8(m, c->ss, frame_off(c, LOC_DIR), 0);
    if (!call_3389_step(m, c, 0, 1, 0x3600))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_DIR), 1);
    wr8(m, c->ss, frame_off(c, LOC_KEY), 0x20);

    for (;;) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG_A));
        uint8_t flag_a = rd8(m, c->es, c->di);
        cmp8(c, flag_a, 0);
        if (flag_a != 0)
            break;

        bool in_set = false;
        if (!key_in_set(m, c, 0x362D, &in_set))
            return false;
        if (!in_set)
            break;

        push_arg_far(m, c, ARG_REC_14);
        push_node(m, c);
        if (!call_near_1085(m, c, 0x3644))
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            if (!call_3389_step(m, c, rd8(m, c->ss, frame_off(c, LOC_DIR)), 0, 0x3655))
                return false;
            continue;
        }

        push_arg_far(m, c, ARG_REC_14);
        push_node(m, c);
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_COUNT)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_10)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_E)));
        if (!call_near_2AA0(m, c, 0x367F))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_KEY), get_al(c));

        if (!handle_key(m, c))
            return false;

        if (!push_node_coords(m, c, 0x377D, 0x378B))
            return false;
        if (!call_03E0_0034(m, c, 0x3791))
            return false;

        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_STEP)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_FLAG_A));
        flag_a = rd8(m, c->es, c->di);
        uint8_t next_flag = 0;
        cmp8(c, flag_a, 0);
        if (flag_a == 0) {
            bool keep = false;
            if (!key_in_set(m, c, 0x37AE, &keep))
                return false;
            if (keep)
                next_flag = 1;
        }
        set_al(c, next_flag);
        push16(m, c, c->ax);
        push16(m, c, c->bp);
        if (!call_near_3389(m, c, 0x37BC))
            return false;
        wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    }

    uint8_t b10 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_10));
    cmp8(c, b10, 0);
    if (b10 != 0) {
        push_al(m, c, 0);
        push_al(m, c, 0x17);
        push_al(m, c, 0x27);
        push_al(m, c, 0x17);
        return call_03F1_0137(m, c, 0x37DE);
    }
    return true;
}

static void ovl_005e_3558(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0xE6);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x12);
}

DOS16_HANDLER(pr_ovl_005e_3558, 0x3558u, ovl_005e_3558)
