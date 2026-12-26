/* OVL_0077_24A7, GAME.OVR unit 77h [24A7h,275Bh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(050D)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 0034)
DOS16_CALL_FAR(008F, 0039)
DOS16_CALL_FAR(008F, 003E)
DOS16_CALL_FAR(008F, 0048)
DOS16_CALL_FAR(03C5, 0043)

/* Negative offsets from BP used more than once. */
static const uint16_t FRAME_IDX      = 0x01;
static const uint16_t FRAME_SEL      = 0x02;
static const uint16_t FRAME_PAD_LEN  = 0x03;
static const uint16_t FRAME_PAD_IDX  = 0x04;
static const uint16_t FRAME_COUNT    = 0x06;
static const uint16_t FRAME_ARG_W8   = 0x08;
static const uint16_t FRAME_HEAD     = 0x0C;
static const uint16_t FRAME_NODE     = 0x10;
static const uint16_t FRAME_SAVED    = 0x14;
static const uint16_t FRAME_DONE     = 0x15;
static const uint16_t FRAME_FLAG16   = 0x16;
static const uint16_t FRAME_NUM_STR  = 0x26;
static const uint16_t FRAME_PAD_STR  = 0x2B;
static const uint16_t FRAME_TMP_STR  = 0x12B;
static const uint16_t FRAME_CALL_RES = 0x12C;
static const uint16_t FRAME_WORD_12E = 0x12E;
static const uint16_t FRAME_PAD_LIM  = 0x12F;
static const uint16_t FRAME_STR_142  = 0x142;
static const uint16_t FRAME_STR_143  = 0x143;
static const uint16_t FRAME_LINE_STR = 0x22E;

/* DS addresses used more than once. */
static const uint16_t DS_PTR_5D92    = 0x5D92;
static const uint16_t DS_TABLE_0FFA  = 0x0FFA;

static uint16_t frame_off(cpu *c, uint16_t neg)
{
    return (uint16_t)(c->bp - neg);
}

static void wr_frame_ptr(machine *m, cpu *c, uint16_t neg, uint16_t off, uint16_t seg)
{
    wr16(m, c->ss, frame_off(c, neg), off);
    wr16(m, c->ss, (uint16_t)(frame_off(c, neg) + 2), seg);
}

static void push_ss_off(machine *m, cpu *c, uint16_t neg)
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

static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* Load ES:DI from DS:5D92 plus (byte at FRAME_IDX) * 2. */
static uint16_t load_entry_ptr(machine *m, cpu *c, uint16_t idx_neg)
{
    set_al(c, rd8(m, c->ss, frame_off(c, idx_neg)));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ds, DS_PTR_5D92);
    c->di = add16(c, c->di, c->ax);
    return (uint16_t)(c->di + 0x88);
}

/* Compute (byte at FRAME_IDX) * 0x0B + DS_TABLE_0FFA into DI. */
static void load_table_off(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame_off(c, FRAME_IDX)));
    cbw(c);
    c->dx = 0x000B;
    mul16(c, c->dx);
    c->di = c->ax;
}

static bool copy_cs_str(machine *m, cpu *c, uint16_t dst_neg, uint16_t cs_off, uint16_t ret_ip)
{
    push_ss_off(m, c, dst_neg);
    push_cs_off(m, c, cs_off);
    return call_0AF8_0B0B(m, c, ret_ip);
}

static bool build_list(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    wr_frame_ptr(m, c, FRAME_HEAD, c->ax, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr_frame_ptr(m, c, FRAME_NODE, c->ax, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr_frame_ptr(m, c, FRAME_SAVED, c->ax, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, frame_off(c, FRAME_COUNT), c->ax);
    wr8(m, c->ss, frame_off(c, FRAME_IDX), 0);

    for (;;) {
        uint16_t val_off = load_entry_ptr(m, c, FRAME_IDX);
        uint16_t val = rd16(m, c->es, val_off);
        cmp16(c, val, 0);
        if (val != 0) {
            uint16_t cnt = rd16(m, c->ss, frame_off(c, FRAME_COUNT));
            wr16(m, c->ss, frame_off(c, FRAME_COUNT), inc16(c, cnt));

            /* Allocate a 0x2E-byte node and link it at FRAME_HEAD. */
            c->ax = rd16(m, c->ss, frame_off(c, FRAME_HEAD));
            c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(frame_off(c, FRAME_HEAD) + 2)));
            if (c->ax == 0) {
                c->ax = 0x002E;
                push16(m, c, c->ax);
                if (!call_0AF8_023F(m, c, 0x2503))
                    return false;
                wr_frame_ptr(m, c, FRAME_HEAD, c->ax, c->dx);
                c->di = les(m, c, c->ss, frame_off(c, FRAME_HEAD));
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->ax);
            } else {
                c->ax = rd16(m, c->ss, frame_off(c, FRAME_HEAD));
                c->dx = rd16(m, c->ss, (uint16_t)(frame_off(c, FRAME_HEAD) + 2));
                wr_frame_ptr(m, c, FRAME_NODE, c->ax, c->dx);
                c->ax = 0x002E;
                push16(m, c, c->ax);
                if (!call_0AF8_023F(m, c, 0x252D))
                    return false;
                wr_frame_ptr(m, c, FRAME_HEAD, c->ax, c->dx);
                c->ax = rd16(m, c->ss, frame_off(c, FRAME_NODE));
                c->dx = rd16(m, c->ss, (uint16_t)(frame_off(c, FRAME_NODE) + 2));
                c->di = les(m, c, c->ss, frame_off(c, FRAME_HEAD));
                wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->dx);
            }

            /* Format the 16-bit value into FRAME_NUM_STR. */
            val_off = load_entry_ptr(m, c, FRAME_IDX);
            c->ax = rd16(m, c->es, val_off);
            c->dx = xor16(c, c->dx, c->dx);
            push16(m, c, c->dx);
            push16(m, c, c->ax);
            c->ax = xor16(c, c->ax, c->ax);
            push16(m, c, c->ax);
            push_ss_off(m, c, FRAME_NUM_STR);
            c->ax = 0x000F;
            push16(m, c, c->ax);
            if (!call_0AF8_1366(m, c, 0x256A))
                return false;

            /* Build space padding string of length 8 - table[idx]. */
            load_table_off(m, c);
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TABLE_0FFA)));
            set_ah(c, 0);
            c->dx = c->ax;
            c->ax = sub16(c, 8, c->dx);
            wr8(m, c->ss, frame_off(c, FRAME_PAD_LEN), get_al(c));
            wr8(m, c->ss, frame_off(c, FRAME_PAD_STR), 0);
            set_al(c, rd8(m, c->ss, frame_off(c, FRAME_PAD_LEN)));
            wr8(m, c->ss, frame_off(c, FRAME_PAD_STR), get_al(c));
            set_al(c, rd8(m, c->ss, frame_off(c, FRAME_PAD_LEN)));
            wr8(m, c->ss, frame_off(c, FRAME_PAD_LIM), get_al(c));

            set_al(c, 1);
            uint8_t lim = rd8(m, c->ss, frame_off(c, FRAME_PAD_LIM));
            cmp8(c, 1, lim);
            if (1 <= lim) {
                wr8(m, c->ss, frame_off(c, FRAME_PAD_IDX), 1);
                for (;;) {
                    set_al(c, rd8(m, c->ss, frame_off(c, FRAME_PAD_IDX)));
                    set_ah(c, 0);
                    c->di = c->ax;
                    wr8(m, c->ss, (uint16_t)(c->bp + c->di - FRAME_PAD_STR), 0x20);
                    uint8_t cur = rd8(m, c->ss, frame_off(c, FRAME_PAD_IDX));
                    set_al(c, cur);
                    uint8_t end = rd8(m, c->ss, frame_off(c, FRAME_PAD_LIM));
                    cmp8(c, cur, end);
                    if (cur == end)
                        break;
                    wr8(m, c->ss, frame_off(c, FRAME_PAD_IDX), inc8(c, cur));
                }
            }

            /* Concatenate pad, table name, cs:2476, and formatted number into node+0. */
            push_ss_off(m, c, FRAME_LINE_STR);
            push_ss_off(m, c, FRAME_PAD_STR);
            if (!call_0AF8_0B0B(m, c, 0x25CA))
                return false;

            load_table_off(m, c);
            c->di = add16(c, c->di, DS_TABLE_0FFA);
            push16(m, c, c->ds);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x25E0))
                return false;

            push_cs_off(m, c, 0x2476);
            if (!call_0AF8_0B98(m, c, 0x25EA))
                return false;

            push_ss_off(m, c, FRAME_NUM_STR);
            if (!call_0AF8_0B98(m, c, 0x25F4))
                return false;

            c->di = les(m, c, c->ss, frame_off(c, FRAME_HEAD));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = 0x0028;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x2602))
                return false;

            c->di = les(m, c, c->ss, frame_off(c, FRAME_HEAD));
            wr8(m, c->es, (uint16_t)(c->di + 0x29), 0);
        }

        uint8_t idx = rd8(m, c->ss, frame_off(c, FRAME_IDX));
        cmp8(c, idx, 6);
        if (idx == 6)
            break;
        wr8(m, c->ss, frame_off(c, FRAME_IDX), inc8(c, idx));
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    for (;;) {
        if (!call_near_050D(m, c, 0x24B2))
            return false;
        if (!build_list(m, c))
            return false;

        c->ax = rd16(m, c->ss, frame_off(c, FRAME_HEAD));
        c->dx = rd16(m, c->ss, (uint16_t)(frame_off(c, FRAME_HEAD) + 2));
        wr_frame_ptr(m, c, FRAME_SAVED, c->ax, c->dx);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, frame_off(c, FRAME_ARG_W8), c->ax);
        wr8(m, c->ss, frame_off(c, FRAME_FLAG16), 1);

        if (!copy_cs_str(m, c, FRAME_STR_142, 0x2478, 0x2638))
            return false;
        if (!copy_cs_str(m, c, FRAME_STR_143, 0x248C, 0x2648))
            return false;

        /* Arguments for call_03C5_0034. */
        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 0x0C);
        push_al(m, c, 0x07);
        push_al(m, c, 0x19);
        push_al(m, c, 0x0D);
        push16(m, c, rd16(m, c->ss, (uint16_t)(frame_off(c, FRAME_HEAD) + 2)));
        push16(m, c, rd16(m, c->ss, frame_off(c, FRAME_HEAD)));
        push_al(m, c, 0x01);
        push_ss_off(m, c, FRAME_FLAG16);
        push_ss_off(m, c, FRAME_ARG_W8);
        push_ss_off(m, c, FRAME_NODE);
        if (!call_03C5_0034(m, c, 0x267A))
            return false;
        wr8(m, c->ss, frame_off(c, FRAME_CALL_RES), get_al(c));

        c->ax = rd16(m, c->ss, frame_off(c, FRAME_NODE));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(frame_off(c, FRAME_NODE) + 2)));
        if (c->ax == 0) {
            wr8(m, c->ss, frame_off(c, FRAME_DONE), 1);
        } else {
            wr8(m, c->ss, frame_off(c, FRAME_TMP_STR), 0);
            c->di = les(m, c, c->ss, frame_off(c, FRAME_NODE));
            push16(m, c, c->es);
            push16(m, c, c->di);
            push_ss_off(m, c, FRAME_TMP_STR);
            if (!call_008F_0039(m, c, 0x26A2))
                return false;
            wr8(m, c->ss, frame_off(c, FRAME_SEL), get_al(c));

            if (!copy_cs_str(m, c, FRAME_LINE_STR, 0x248D, 0x26B5))
                return false;
            push_ss_off(m, c, FRAME_TMP_STR);
            if (!call_0AF8_0B98(m, c, 0x26C0))
                return false;
            push_cs_off(m, c, 0x2497);
            if (!call_0AF8_0B98(m, c, 0x26CA))
                return false;
            push_ss_off(m, c, FRAME_TMP_STR);
            c->ax = 0x00FF;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x26D9))
                return false;

            uint16_t sel_off = load_entry_ptr(m, c, FRAME_SEL);
            push16(m, c, rd16(m, c->es, sel_off));
            push_ss_off(m, c, FRAME_TMP_STR);
            push_al(m, c, 0x0A);
            if (!call_008F_003E(m, c, 0x26F8))
                return false;
            wr16(m, c->ss, frame_off(c, FRAME_WORD_12E), c->ax);

            push16(m, c, rd16(m, c->ds, (uint16_t)(DS_PTR_5D92 + 2)));
            push16(m, c, rd16(m, c->ds, DS_PTR_5D92));
            push16(m, c, rd16(m, c->ss, frame_off(c, FRAME_WORD_12E)));
            push_al(m, c, rd8(m, c->ss, frame_off(c, FRAME_SEL)));
            if (!call_008F_0048(m, c, 0x2711))
                return false;

            wr8(m, c->ss, frame_off(c, FRAME_DONE), 1);
            wr8(m, c->ss, frame_off(c, FRAME_IDX), 0);
            for (;;) {
                uint16_t val_off = load_entry_ptr(m, c, FRAME_IDX);
                uint16_t val = rd16(m, c->es, val_off);
                cmp16(c, val, 0);
                if (val > 0)
                    wr8(m, c->ss, frame_off(c, FRAME_DONE), 0);
                uint8_t idx = rd8(m, c->ss, frame_off(c, FRAME_IDX));
                cmp8(c, idx, 6);
                if (idx == 6)
                    break;
                wr8(m, c->ss, frame_off(c, FRAME_IDX), inc8(c, idx));
            }
        }

        c->ax = rd16(m, c->ss, frame_off(c, FRAME_SAVED));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(frame_off(c, FRAME_SAVED) + 2)));
        if (c->ax != 0) {
            push_ss_off(m, c, FRAME_SAVED);
            if (!call_03C5_0043(m, c, 0x274E))
                return false;
        }

        uint8_t done = rd8(m, c->ss, frame_off(c, FRAME_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }
    return true;
}

static void ovl_0077_24a7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x022E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0077_24a7, 0x24A7u, ovl_0077_24a7)
