/* OVL_0020_12E8, GAME.OVR unit 20h [12E8h,14CEh).
 * Written by Gemini Helium from the disassembly, then made more readable;
 * checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0A76)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(03C5, 002A)

enum {
    DS_PARTY_HEAD = 0x5D96,
    DS_COUNTS_LO  = 0x67F4,
    DS_COUNTS_HI  = 0x67F6,

    REC_BYTE_84   = 0x0084,
    REC_BYTE_85   = 0x0085,
    REC_NEXT_104  = 0x0104,
    REC_BYTE_10C  = 0x010C,

    STR_EMPTY     = 0x12A8,
    STR_HIDES     = 0x12A9,
    STR_PRESS     = 0x12C5,
};

static const uint16_t LOCAL_PTR     = (uint16_t)(-0x0004);
static const uint16_t LOCAL_SHARES  = (uint16_t)(-0x0005);
static const uint16_t LOCAL_TOTAL   = (uint16_t)(-0x0006);
static const uint16_t LOCAL_TAKE    = (uint16_t)(-0x0007);
static const uint16_t LOCAL_ROW     = (uint16_t)(-0x0008);
static const uint16_t LOCAL_IDX     = (uint16_t)(-0x0009);
static const uint16_t LOCAL_CHANGED = (uint16_t)(-0x0013);
static const uint16_t LOCAL_KEYFLAG = (uint16_t)(-0x0014);
static const uint16_t LOCAL_KEY     = (uint16_t)(-0x0015);
static const uint16_t LOCAL_STR1    = (uint16_t)(-0x0016);
static const uint16_t LOCAL_STR2    = (uint16_t)(-0x0039);
static const uint16_t LOCAL_LINE    = (uint16_t)(-0x0115);

static void tally_party_shares(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_PARTY_HEAD);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PARTY_HEAD + 2));
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_SHARES), 0);
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_TOTAL), 0);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2)));
        if (c->ax == 0)
            break;

        bool matched = false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
        uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_84));
        cmp8(c, b84, 0x7F);
        if (b84 > 0x7F) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
            uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_10C));
            cmp8(c, b10c, 0);
            if (b10c == 0)
                matched = true;
        }

        if (matched) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_85)));
            set_al(c, and8(c, get_al(c), 7));
            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_SHARES),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_SHARES)), get_al(c)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_85)));
            set_al(c, and8(c, get_al(c), 7));
            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_TOTAL),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_TOTAL)), get_al(c)));
        } else {
            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_TOTAL),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_TOTAL))));
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + REC_NEXT_104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + REC_NEXT_104 + 2));
        wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2), c->dx);
    }
}

static bool subtract_shares(machine *m, cpu *c)
{
    uint8_t shares = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_SHARES));
    cmp8(c, shares, 0);
    if (shares == 0)
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX), 0);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX)));
        cbw(c);
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);

        int16_t hi = (int16_t)rd16(m, c->ds, (uint16_t)(c->di + DS_COUNTS_HI));
        bool positive = false;
        cmp16(c, (uint16_t)hi, 0);
        if (hi > 0) {
            positive = true;
        } else if (hi == 0) {
            uint16_t lo = rd16(m, c->ds, (uint16_t)(c->di + DS_COUNTS_LO));
            cmp16(c, lo, 0);
            if (lo > 0)
                positive = true;
        }

        if (positive) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_TOTAL)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->dx = xor16(c, c->dx, c->dx);
            c->cx = c->ax;
            c->bx = c->dx;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX)));
            cbw(c);
            c->di = c->ax;
            c->di = shl16(c, c->di, 1);
            c->di = shl16(c, c->di, 1);
            c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_COUNTS_LO));
            c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_COUNTS_HI));
            if (!call_0AF8_0A76(m, c, 0x13A5))
                return false;

            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_TAKE), get_al(c));
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_TAKE)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->dx = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_SHARES)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            mul16(c, c->dx);
            cwd(c);
            c->cx = c->ax;
            c->bx = c->dx;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX)));
            cbw(c);
            c->di = c->ax;
            c->di = shl16(c, c->di, 1);
            c->di = shl16(c, c->di, 1);
            wr16(m, c->ds, (uint16_t)(c->di + DS_COUNTS_LO),
                 sub16(c, rd16(m, c->ds, (uint16_t)(c->di + DS_COUNTS_LO)), c->cx));
            wr16(m, c->ds, (uint16_t)(c->di + DS_COUNTS_HI),
                 sbb16(c, rd16(m, c->ds, (uint16_t)(c->di + DS_COUNTS_HI)), c->bx));
            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_CHANGED), 1);
        }

        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX));
        cmp8(c, idx, 6);
        if (idx == 6)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX), inc8(c, idx));
    }
    return true;
}

static bool print_messages(machine *m, cpu *c)
{
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0x26);
    push16(m, c, c->ax);
    set_al(c, 0x16);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x0F);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp + LOCAL_STR1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = STR_EMPTY;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1401))
        return false;
    if (!call_03F1_02E8(m, c, 0x1406))
        return false;

    c->ax = rd16(m, c->ds, DS_PARTY_HEAD);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PARTY_HEAD + 2));
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_ROW), 0);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2)));
        if (c->ax == 0)
            break;

        bool print = false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
        uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_84));
        cmp8(c, b84, 0x7F);
        if (b84 > 0x7F) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
            uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_10C));
            cmp8(c, b10c, 0);
            if (b10c == 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
                uint8_t b85 = rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_85));
                cmp8(c, b85, 0);
                if (b85 > 0)
                    print = true;
            }
        }

        if (print) {
            set_al(c, 5);
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_ROW)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 5);
            push16(m, c, c->ax);
            set_al(c, 0x22);
            push16(m, c, c->ax);
            set_al(c, 0x16);
            push16(m, c, c->ax);
            set_al(c, 0x0A);
            push16(m, c, c->ax);
            set_al(c, 1);
            push16(m, c, c->ax);
            c->di = (uint16_t)(c->bp + LOCAL_LINE);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x1468))
                return false;
            c->di = STR_HIDES;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x1472))
                return false;
            if (!call_0709_0768(m, c, 0x1477))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_ROW),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_ROW)), 2));
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + REC_NEXT_104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + REC_NEXT_104 + 2));
        wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2), c->dx);
    }

    c->di = (uint16_t)(c->bp + LOCAL_STR1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = STR_EMPTY;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x149F))
        return false;

    c->di = (uint16_t)(c->bp + LOCAL_STR2);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = STR_PRESS;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x14AE))
        return false;

    set_al(c, 0x0F);
    push16(m, c, c->ax);
    set_al(c, 0x0F);
    push16(m, c, c->ax);
    set_al(c, 0x0F);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp + LOCAL_KEYFLAG);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_002A(m, c, 0x14C7))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_KEY), get_al(c));
    return true;
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_CHANGED), 0);
    tally_party_shares(m, c);
    if (!subtract_shares(m, c))
        return false;
    uint8_t changed = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_CHANGED));
    cmp8(c, changed, 0);
    if (changed == 0)
        return true;
    return print_messages(m, c);
}

static void ovl_0020_12e8(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x116);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_subtract_party_shares_from_pool, 0x12E8u, ovl_0020_12e8)
