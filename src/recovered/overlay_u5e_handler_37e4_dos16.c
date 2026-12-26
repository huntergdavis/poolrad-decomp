/* OVL_005E_37E4, GAME.OVR unit 5Eh [37E4h,39C9h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(1085)
DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_FAR(00B0, 0048)

enum {
    ARG_FLAG_6 = 0x06,
    ARG_FLAG_8 = 0x08,
    ARG_BYTE_A = 0x0A,
    ARG_REC = 0x0C,
    LOC_RET = 0x01,
    LOC_COUNT = 0x02,
    LOC_TRIES = 0x03,
    LOC_IDX = 0x04,
    LOC_TRIED_PASS = 0x05,
    LOC_FOUND = 0x06,
    LOC_PASS = 0x07,
    LOC_CAND = 0x0B,
    LOC_LIMIT = 0x0C
};

static void push_far_at(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static uint16_t load_rec_108(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    return c->di;
}

static bool validate_existing(machine *m, cpu *c)
{
    load_rec_108(m, c);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_CAND), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - (LOC_CAND - 2)), c->dx);

    uint8_t flag6 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
    cmp8(c, flag6, 0);
    bool keep = false;
    if (flag6 == 0) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_CAND));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - (LOC_CAND - 2))));
        if (c->ax == 0) {
            keep = true;
        } else {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_CAND));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10E)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            uint8_t other = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
            cmp8(c, get_al(c), other);
            if (get_al(c) != other) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_CAND));
                uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
                cmp8(c, b10d, 0);
                if (b10d != 0) {
                    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
                    push_far_at(m, c, c->ss, (uint16_t)(c->bp - LOC_CAND));
                    if (!call_near_1085(m, c, 0x3847))
                        return false;
                    set_al(c, or8(c, get_al(c), get_al(c)));
                    if (get_al(c) != 0)
                        keep = true;
                }
            }
        }
    }

    if (!keep) {
        load_rec_108(m, c);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->ax);
    }

    load_rec_108(m, c);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x0C)));
    if (c->ax != 0)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND), 1);
    return true;
}

static void mark_remaining_entries(machine *m, cpu *c)
{
    uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    wr8(m, c->ds, (uint16_t)(c->di + 0x6DE4), 0);

    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT));
    set_al(c, limit);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT), limit);

    set_al(c, 1);
    cmp8(c, 1, limit);
    if (1 <= limit) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1);
        for (;;) {
            idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
            set_al(c, idx);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            uint8_t entry = rd8(m, c->ds, (uint16_t)(c->di + 0x6DE4));
            cmp8(c, entry, 0);
            if (entry > 0)
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND), 1);
            idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
            set_al(c, idx);
            limit = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT));
            cmp8(c, idx, limit);
            if (idx == limit)
                break;
            uint8_t next = inc8(c, idx);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), next);
        }
    }

    uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND));
    cmp8(c, found, 0);
    if (found != 0)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND), 0);
    else
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT), 0);
}

static bool try_candidate(machine *m, cpu *c)
{
    uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    uint8_t entry = rd8(m, c->ds, (uint16_t)(c->di + 0x6DE4));
    cmp8(c, entry, 0);
    if (entry == 0)
        return true;

    idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6DE4)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x65B9));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x65BB));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_CAND), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - (LOC_CAND - 2)), c->dx);

    bool accept = false;
    uint8_t flag8 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_8));
    cmp8(c, flag8, 0);
    if (flag8 != 0) {
        c->di = les(m, c, c->ds, 0x6716);
        uint8_t g6 = rd8(m, c->es, (uint16_t)(c->di + 6));
        cmp8(c, g6, 0);
        if (g6 != 0)
            accept = true;
    }

    if (!accept) {
        push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        push_far_at(m, c, c->ss, (uint16_t)(c->bp - LOC_CAND));
        if (!call_near_1085(m, c, 0x3936))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0)
            accept = true;
    }

    if (accept) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND), 1);
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_CAND));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - (LOC_CAND - 2)));
        load_rec_108(m, c);
        wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->dx);
        return true;
    }

    mark_remaining_entries(m, c);
    return true;
}

static bool search_candidates(machine *m, cpu *c)
{
    for (;;) {
        uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND));
        cmp8(c, found, 0);
        if (found != 0)
            break;
        uint8_t tried = rd8(m, c->ss, (uint16_t)(c->bp - LOC_TRIED_PASS));
        cmp8(c, tried, 0);
        if (tried != 0)
            break;

        uint8_t pass = rd8(m, c->ss, (uint16_t)(c->bp - LOC_PASS));
        set_al(c, pass);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_TRIED_PASS), pass);
        cmp8(c, pass, 0);
        if (pass != 0) {
            uint8_t flag6 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
            cmp8(c, flag6, 0);
            if (flag6 == 0) {
                c->di = les(m, c, c->ds, 0x6716);
                wr8(m, c->es, (uint16_t)(c->di + 6), 1);
            }
        }

        wr8(m, c->ss, (uint16_t)(c->bp - LOC_TRIES), 0x14);
        push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_A)));
        if (!call_00BA_2433(m, c, 0x38B3))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT), get_al(c));

        for (;;) {
            uint8_t tries = rd8(m, c->ss, (uint16_t)(c->bp - LOC_TRIES));
            cmp8(c, tries, 0);
            if (tries == 0)
                break;
            found = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND));
            cmp8(c, found, 0);
            if (found != 0)
                break;
            uint8_t count = rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT));
            cmp8(c, count, 0);
            if (count == 0)
                break;

            wr8(m, c->ss, (uint16_t)(c->bp - LOC_TRIES), dec8(c, tries));
            push_al(m, c, 1);
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT)));
            if (!call_00B0_0048(m, c, 0x38E0))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), get_al(c));
            if (!try_candidate(m, c))
                return false;
        }

        pass = rd8(m, c->ss, (uint16_t)(c->bp - LOC_PASS));
        cmp8(c, pass, 0);
        if (pass == 0)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_PASS), 1);
    }
    return true;
}

static void ovl_005e_37e4(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0C);

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_PASS), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_TRIED_PASS), 0);

    if (!validate_existing(m, c))
        return;
    if (!search_candidates(m, c))
        return;

    c->di = les(m, c, c->ds, 0x6716);
    wr8(m, c->es, (uint16_t)(c->di + 6), 0);
    uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND));
    set_al(c, found);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_RET), found);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_RET)));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_ovl_005e_37e4, 0x37E4u, ovl_005e_37e4)
