/* OVL_006A_0B5B, GAME.OVR unit 6Ah [0B5Bh,0E37h).
 * Written by Gemini Helium (a rewrite of Qwen3.8-Flash-Next Coder's C) from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(036C)
DOS16_CALL_FAR(0085, 005C)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_NEAR(019C)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0096, 003E)
DOS16_CALL_FAR(00BA, 27D9)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_DONE = 0x01,
    LOC_CONFIRM_FLAG = 0x02,
    LOC_DIRTY = 0x03,
    LOC_SLOT = 0x04,
    LOC_IDX = 0x06,
    LOC_ARG_8 = 0x08,
    LOC_NODE_OFF = 0x0C,
    LOC_NODE_SEG = 0x0A,
    LOC_FOUND = 0x0D,
    LOC_STR_23 = 0x23,
    LOC_STR_25 = 0x25,
    LOC_STR_29 = 0x29,
    LOC_STR_2C = 0x2C,
    LOC_STR_30 = 0x30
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

static void push_ss_local(machine *m, cpu *c, uint16_t neg)
{
    c->di = frame_off(c, neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static bool show_msg_1693(machine *m, cpu *c, uint16_t loc_neg, uint16_t cs_off,
                          uint16_t r_b0b, uint16_t r_1693)
{
    push_ss_local(m, c, loc_neg);
    push_cs_off(m, c, cs_off);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    return call_00BA_1693(m, c, r_1693);
}

static bool select_slot(machine *m, cpu *c, uint8_t a1, uint8_t a2, uint16_t ret_ip)
{
    push_al(m, c, a1);
    push_al(m, c, a2);
    push_ss_local(m, c, LOC_ARG_8);
    push_ss_local(m, c, LOC_CONFIRM_FLAG);
    if (!call_0085_005C(m, c, ret_ip))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_SLOT), get_al(c));
    return true;
}

static bool ask_yes_no(machine *m, cpu *c, uint16_t cs_off, uint16_t r_b0b, uint16_t r_39)
{
    push_ss_local(m, c, LOC_STR_23);
    push_cs_off(m, c, cs_off);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    push_al(m, c, 0x0E);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    return call_03C5_0039(m, c, r_39);
}

static bool check_already_equipped(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x5D92);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
    wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    wr8(m, c->ss, frame_off(c, LOC_FOUND), 0);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        if (c->ax == 0)
            break;
        uint8_t found = rd8(m, c->ss, frame_off(c, LOC_FOUND));
        cmp8(c, found, 0);
        if (found != 0)
            break;

        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        push16(m, c, rd16(m, c->ss, frame_off(c, LOC_NODE_OFF)));
        if (!call_0096_003E(m, c, 0x0C92))
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            wr8(m, c->ss, frame_off(c, LOC_IDX), 1);
            for (;;) {
                set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
                set_ah(c, 0);
                c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
                c->di = add16(c, c->di, c->ax);
                uint8_t b3b = rd8(m, c->es, (uint16_t)(c->di + 0x3B));
                cmp8(c, b3b, 0x7F);
                if (b3b > 0x7F) {
                    set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
                    set_ah(c, 0);
                    c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
                    c->di = add16(c, c->di, c->ax);
                    set_al(c, and8(c, rd8(m, c->es, (uint16_t)(c->di + 0x3B)), 0x7F));
                    uint8_t slot = rd8(m, c->ss, frame_off(c, LOC_SLOT));
                    cmp8(c, get_al(c), slot);
                    if (get_al(c) == slot) {
                        if (!show_msg_1693(m, c, LOC_STR_30, 0x0B03, 0x0CD4, 0x0CD9))
                            return false;
                        wr8(m, c->ss, frame_off(c, LOC_FOUND), 1);
                    }
                }
                uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
                cmp8(c, idx, 3);
                if (idx == 3)
                    break;
                wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, idx));
            }
        }

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    }
    return true;
}

static bool mark_slot_in_nodes(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame_off(c, LOC_SLOT)));
    set_ah(c, 0);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x31FB)));
    cbw(c);
    c->dx = c->ax;

    set_al(c, rd8(m, c->ss, frame_off(c, LOC_SLOT)));
    set_ah(c, 0);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x31FA)));
    cbw(c);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    c->di = les(m, c, c->ds, 0x5D92);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->dx);
    uint8_t avail = rd8(m, c->es, (uint16_t)(c->di + 0xB1));
    cmp8(c, avail, 0);
    if (avail == 0)
        return show_msg_1693(m, c, LOC_STR_2C, 0x0B26, 0x0DCA, 0x0DCF);

    c->di = les(m, c, c->ds, 0x5D92);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
    wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        if (c->ax == 0)
            break;
        uint8_t found = rd8(m, c->ss, frame_off(c, LOC_FOUND));
        cmp8(c, found, 0);
        if (found != 0)
            break;

        wr8(m, c->ss, frame_off(c, LOC_IDX), 1);
        for (;;) {
            set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
            set_ah(c, 0);
            c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
            c->di = add16(c, c->di, c->ax);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x3B)));
            uint8_t slot = rd8(m, c->ss, frame_off(c, LOC_SLOT));
            cmp8(c, get_al(c), slot);
            if (get_al(c) == slot) {
                set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
                set_ah(c, 0);
                c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
                c->di = add16(c, c->di, c->ax);
                set_al(c, or8(c, rd8(m, c->es, (uint16_t)(c->di + 0x3B)), 0x80));
                set_dl(c, get_al(c));
                set_al(c, rd8(m, c->ss, frame_off(c, LOC_IDX)));
                set_ah(c, 0);
                c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
                c->di = add16(c, c->di, c->ax);
                wr8(m, c->es, (uint16_t)(c->di + 0x3B), get_dl(c));
                wr8(m, c->ss, frame_off(c, LOC_FOUND), 1);
            }
            wr8(m, c->ss, frame_off(c, LOC_IDX), inc8(c, rd8(m, c->ss, frame_off(c, LOC_IDX))));
            uint8_t idx = rd8(m, c->ss, frame_off(c, LOC_IDX));
            cmp8(c, idx, 3);
            if (idx > 3)
                break;
            found = rd8(m, c->ss, frame_off(c, LOC_FOUND));
            cmp8(c, found, 0);
            if (found != 0)
                break;
        }

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    push_al(m, c, 3);
    if (!call_near_036C(m, c, 0x0B68))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    wr8(m, c->ss, frame_off(c, LOC_DONE), 0);
    wr16(m, c->ss, frame_off(c, LOC_ARG_8), 0xFFFF);
    if (!select_slot(m, c, 6, 0, 0x0B8D))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_DIRTY), 1);

    uint8_t confirm = rd8(m, c->ss, frame_off(c, LOC_CONFIRM_FLAG));
    cmp8(c, confirm, 0);
    if (confirm != 0) {
        if (!ask_yes_no(m, c, 0x0AB9, 0x0BA9, 0x0BB7))
            return false;
        cmp8(c, get_al(c), 'N');
        if (get_al(c) == 'N') {
            push16(m, c, rd16(m, c->ds, 0x5D94));
            push16(m, c, rd16(m, c->ds, 0x5D92));
            if (!call_near_019C(m, c, 0x0BC7))
                return false;
        } else {
            wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
        }
    } else {
        wr8(m, c->ss, frame_off(c, LOC_DIRTY), 0);
    }

    wr16(m, c->ss, frame_off(c, LOC_ARG_8), 0xFFFF);
    for (;;) {
        uint8_t done = rd8(m, c->ss, frame_off(c, LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;

        if (!select_slot(m, c, 3, 3, 0x0BF6))
            return false;
        uint8_t slot = rd8(m, c->ss, frame_off(c, LOC_SLOT));
        cmp8(c, slot, 0);
        if (slot == 0) {
            wr8(m, c->ss, frame_off(c, LOC_DONE), 1);
            confirm = rd8(m, c->ss, frame_off(c, LOC_CONFIRM_FLAG));
            cmp8(c, confirm, 0);
            if (confirm == 0) {
                push16(m, c, rd16(m, c->ds, 0x5D94));
                push16(m, c, rd16(m, c->ds, 0x5D92));
                push_ss_local(m, c, LOC_STR_25);
                push_cs_off(m, c, 0x0ACF);
                if (!call_0AF8_0B0B(m, c, 0x0C20))
                    return false;
                push_al(m, c, 0x0A);
                push_al(m, c, 1);
                if (!call_00BA_16EC(m, c, 0x0C2B))
                    return false;
            } else {
                wr8(m, c->ss, frame_off(c, LOC_DIRTY), 1);
            }
            continue;
        }

        wr8(m, c->ss, frame_off(c, LOC_DIRTY), 1);
        set_al(c, slot);
        set_ah(c, 0);
        c->di = les(m, c, c->ds, 0x5D92);
        c->di = add16(c, c->di, c->ax);
        uint8_t b32 = rd8(m, c->es, (uint16_t)(c->di + 0x32));
        cmp8(c, b32, 0);
        if (b32 != 0) {
            if (!show_msg_1693(m, c, LOC_STR_29, 0x0AE7, 0x0C59, 0x0C5E))
                return false;
            continue;
        }

        if (!check_already_equipped(m, c))
            return false;
        uint8_t found = rd8(m, c->ss, frame_off(c, LOC_FOUND));
        cmp8(c, found, 0);
        if (found != 0)
            continue;

        if (!mark_slot_in_nodes(m, c))
            return false;
    }

    uint16_t w8 = rd16(m, c->ss, frame_off(c, LOC_ARG_8));
    cmp16(c, w8, 0xFFFF);
    if (w8 != 0xFFFF) {
        wr16(m, c->ss, frame_off(c, LOC_ARG_8), 0xFFFF);
        if (!select_slot(m, c, 6, 0, 0x0DF2))
            return false;
        confirm = rd8(m, c->ss, frame_off(c, LOC_CONFIRM_FLAG));
        cmp8(c, confirm, 0);
        if (confirm != 0) {
            if (!ask_yes_no(m, c, 0x0B45, 0x0E0A, 0x0E18))
                return false;
            cmp8(c, get_al(c), 'N');
            if (get_al(c) == 'N') {
                push16(m, c, rd16(m, c->ds, 0x5D94));
                push16(m, c, rd16(m, c->ds, 0x5D92));
                if (!call_near_019C(m, c, 0x0E28))
                    return false;
            }
        }
    }

    uint8_t dirty = rd8(m, c->ss, frame_off(c, LOC_DIRTY));
    cmp8(c, dirty, 0);
    if (dirty != 0)
        return call_00BA_27D9(m, c, 0x0E33);
    return true;
}

static void ovl_006a_0b5b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x30);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_006a_0b5b, 0x0B5Bu, ovl_006a_0b5b)
