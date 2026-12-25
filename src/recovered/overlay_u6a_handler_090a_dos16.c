/* OVL_006A_090A, GAME.OVR unit 6Ah [090Ah,0AB9h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(036C)
DOS16_CALL_FAR(0085, 005C)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_NEAR(0159)
DOS16_CALL_NEAR(05A4)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(025C)
DOS16_CALL_NEAR(0824)
DOS16_CALL_FAR(00BA, 27D9)

/* Data-segment and code-segment addresses. */
enum {
    DS_TBL_31FA = 0x31FA,
    DS_TBL_31FB = 0x31FB,
    DS_PTR_5D92 = 0x5D92,
    CS_STR_08BF = 0x08BF,
    CS_STR_08D7 = 0x08D7,
    CS_STR_08F2 = 0x08F2,
    FRAME_SZ    = 0x22,
    ANSWER_NO   = 0x4E
};

/* Push the address of local variable ss:(bp - disp). */
static void push_local_addr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Push the far pointer stored at DS:5D92 (segment word first, then offset word). */
static void push_ds_5d92(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, (uint16_t)(DS_PTR_5D92 + 2)));
    push16(m, c, rd16(m, c->ds, DS_PTR_5D92));
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Call 0085:005C(a, b, &[bp - 7], &[bp - 2]) and store AL in [bp - 4]. */
static bool call_005c(machine *m, cpu *c, uint8_t a, uint8_t b, uint16_t ret_ip)
{
    push_al(m, c, a);
    push_al(m, c, b);
    push_local_addr(m, c, 7);
    push_local_addr(m, c, 2);
    if (!call_0085_005C(m, c, ret_ip))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 4), get_al(c));
    return true;
}

/* Copy CS:cs_off into [bp - 0x1F] and call 03C5:0039(0x0E, 0x0A, 0x0F); returns true on 'N'. */
static bool ask_no(machine *m, cpu *c, uint16_t cs_off, uint16_t ret_copy, uint16_t ret_ask, bool *ok)
{
    push_local_addr(m, c, 0x1F);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_copy)) {
        *ok = false;
        return false;
    }
    push_al(m, c, 0x0E);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    if (!call_03C5_0039(m, c, ret_ask)) {
        *ok = false;
        return false;
    }
    *ok = true;
    cmp8(c, get_al(c), ANSWER_NO);
    return get_al(c) == ANSWER_NO;
}

/* Compute table index DI = [bp - 4] * 16. */
static uint16_t slot_table_off(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return c->di;
}

/* Store ([bp - 4] + 0x80) into the first zero byte at [5D92] + 0x17 + i, then call near 0824. */
static bool record_selection(machine *m, cpu *c)
{
    uint16_t off = slot_table_off(m, c);
    push_al(m, c, rd8(m, c->ds, (uint16_t)(off + DS_TBL_31FB)));
    off = slot_table_off(m, c);
    push_al(m, c, rd8(m, c->ds, (uint16_t)(off + DS_TBL_31FA)));
    if (!call_near_025C(m, c, 0x0A15))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp - 5), 0);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ds, DS_PTR_5D92);
        c->di = add16(c, c->di, c->ax);
        uint8_t cur = rd8(m, c->es, (uint16_t)(c->di + 0x17));
        cmp8(c, cur, 0);
        if (cur == 0)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - 5),
            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 5))));
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0x0080);
    set_dl(c, get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, DS_PTR_5D92);
    c->di = add16(c, c->di, c->ax);
    wr8(m, c->es, (uint16_t)(c->di + 0x17), get_dl(c));
    return call_near_0824(m, c, 0x0A51);
}

/* Main loop while [bp - 1] == 0. */
static bool run_loop(machine *m, cpu *c)
{
    for (;;) {
        uint8_t stop = rd8(m, c->ss, (uint16_t)(c->bp - 1));
        cmp8(c, stop, 0);
        if (stop != 0)
            return true;

        if (!call_near_05A4(m, c, 0x0994))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        bool nz = (get_al(c) != 0);
        set_al(c, 0);
        if (!nz)
            c->ax = inc16(c, c->ax);
        wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

        stop = rd8(m, c->ss, (uint16_t)(c->bp - 1));
        cmp8(c, stop, 0);
        if (stop != 0) {
            push_ds_5d92(m, c);
            push_local_addr(m, c, 0x22);
            c->di = CS_STR_08D7;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x09BB))
                return false;
            push_al(m, c, 0x0A);
            push_al(m, c, 1);
            if (!call_00BA_16EC(m, c, 0x09C6))
                return false;
            continue;
        }

        if (!call_005c(m, c, 1, 2, 0x09DE))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 3), 1);

        uint8_t sel = rd8(m, c->ss, (uint16_t)(c->bp - 4));
        cmp8(c, sel, 0);
        if (sel == 0) {
            wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
            continue;
        }
        if (!record_selection(m, c))
            return false;
    }
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    push_al(m, c, 2);
    if (!call_near_036C(m, c, 0x0917))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
    wr16(m, c->ss, (uint16_t)(c->bp - 7), 0xFFFF);
    if (!call_005c(m, c, 5, 0, 0x093C))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 3), 1);

    bool ok = true;
    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    cmp8(c, flag, 0);
    if (flag != 0) {
        if (ask_no(m, c, CS_STR_08BF, 0x0958, 0x0966, &ok)) {
            push_ds_5d92(m, c);
            if (!call_near_0159(m, c, 0x0976))
                return false;
        } else {
            if (!ok)
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
        }
    } else {
        wr8(m, c->ss, (uint16_t)(c->bp - 3), 0);
    }

    wr16(m, c->ss, (uint16_t)(c->bp - 7), 0xFFFF);
    if (!run_loop(m, c))
        return false;

    uint16_t w7 = rd16(m, c->ss, (uint16_t)(c->bp - 7));
    cmp16(c, w7, 0xFFFF);
    if (w7 != 0xFFFF) {
        wr16(m, c->ss, (uint16_t)(c->bp - 7), 0xFFFF);
        if (!call_005c(m, c, 5, 0, 0x0A74))
            return false;
        flag = rd8(m, c->ss, (uint16_t)(c->bp - 2));
        cmp8(c, flag, 0);
        if (flag != 0) {
            if (ask_no(m, c, CS_STR_08F2, 0x0A8C, 0x0A9A, &ok)) {
                push_ds_5d92(m, c);
                if (!call_near_0159(m, c, 0x0AAA))
                    return false;
            } else if (!ok) {
                return false;
            }
        }
    }

    uint8_t dirty = rd8(m, c->ss, (uint16_t)(c->bp - 3));
    cmp8(c, dirty, 0);
    if (dirty != 0)
        return call_00BA_27D9(m, c, 0x0AB5);
    return true;
}

static void ovl_006a_090a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_006a_090a, 0x090Au, ovl_006a_090a)
