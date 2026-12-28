/* OVL_0031_000F, GAME.OVR unit 31h [000Fh,0203h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0FC1)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(10D7)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(03E4)
DOS16_CALL_FAR(0096, 0039)
DOS16_CALL_NEAR(0203)
DOS16_CALL_NEAR(0545)
DOS16_CALL_NEAR(13CA)
DOS16_CALL_FAR(0068, 0089)
DOS16_CALL_NEAR(0B3C)
DOS16_CALL_NEAR(0F4F)

enum {
    REC_PTR_108  = 0x0108,
    REC_BYTE_10D = 0x010D,
    SUB_BYTE_00  = 0x0000,
    SUB_BYTE_03  = 0x0003,
    SUB_BYTE_10  = 0x0010,
    SUB_BYTE_14  = 0x0014,
    SUB_BYTE_15  = 0x0015,
    STR_OFF_0000 = 0x0000,
};

static const uint16_t ARG_REC      = 0x0006;
static const uint16_t LOCAL_STATE  = (uint16_t)(-0x0001);
static const uint16_t LOCAL_DONE   = (uint16_t)(-0x0002);
static const uint16_t LOCAL_BUF    = (uint16_t)(-0x0011);

static void push_rec(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC)));
}

static uint16_t load_sub(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    return les(m, c, c->es, (uint16_t)(c->di + REC_PTR_108));
}

static bool roll_state(machine *m, cpu *c)
{
    c->di = load_sub(m, c);
    uint8_t st = rd8(m, c->es, (uint16_t)(c->di + SUB_BYTE_15));
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_STATE), st);

    bool need_reroll = false;
    cmp8(c, st, 0);
    if (st == 0) {
        need_reroll = true;
    } else {
        cmp8(c, st, 4);
        if (st > 4) {
            need_reroll = true;
        } else {
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 4);
            if (!call_00B0_0048(m, c, 0x006B))
                return false;
            cmp8(c, get_al(c), 1);
            if (get_al(c) == 1)
                need_reroll = true;
        }
    }

    if (need_reroll) {
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 8);
        if (!call_00B0_0048(m, c, 0x007A))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_STATE), get_al(c));
        st = get_al(c);
        cmp8(c, st, 8);
        if (st == 8) {
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 2);
            if (!call_00B0_0048(m, c, 0x008E))
                return false;
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 4);
            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_STATE), get_al(c));
        } else {
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 4);
            if (!call_00B0_0048(m, c, 0x00A3))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_STATE), get_al(c));
        }
    }

    uint8_t new_st = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_STATE));
    set_al(c, new_st);
    c->di = load_sub(m, c);
    wr8(m, c->es, (uint16_t)(c->di + SUB_BYTE_15), new_st);
    return true;
}

static bool try_actions(machine *m, cpu *c)
{
    push_rec(m, c);
    if (!call_near_03E4(m, c, 0x0119))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_rec(m, c);
        if (!call_00BA_2637(m, c, 0x0128))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE), get_al(c));
        return true;
    }

    c->di = load_sub(m, c);
    uint8_t b0 = rd8(m, c->es, (uint16_t)(c->di + SUB_BYTE_00));
    cmp8(c, b0, 0);
    if (b0 > 0) {
        c->di = load_sub(m, c);
        push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + SUB_BYTE_00)));
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 1);
        c->di = (uint16_t)(c->bp + LOCAL_DONE);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_0096_0039(m, c, 0x0158))
            return false;
        push_rec(m, c);
        if (!call_00BA_2637(m, c, 0x0163))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE), get_al(c));
        return true;
    }

    push_rec(m, c);
    if (!call_near_0203(m, c, 0x0173))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_rec(m, c);
        if (!call_00BA_2637(m, c, 0x0182))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE), get_al(c));
        return true;
    }

    push_rec(m, c);
    if (!call_near_0545(m, c, 0x0191))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE), 1);
        return true;
    }

    push_rec(m, c);
    if (!call_near_13CA(m, c, 0x01A5))
        return false;
    push_rec(m, c);
    if (!call_near_0FC1(m, c, 0x01AF))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE), get_al(c));

    for (;;) {
        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;

        push_rec(m, c);
        push_byte_arg(m, c, 0xFF);
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 0);
        if (!call_0068_0089(m, c, 0x01CC))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        bool use_b3c = false;
        if (get_al(c) != 0) {
            c->di = load_sub(m, c);
            int8_t b3 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + SUB_BYTE_03));
            cmp8(c, (uint8_t)b3, 0);
            if (b3 > 0)
                use_b3c = true;
        }
        push_rec(m, c);
        if (use_b3c) {
            if (!call_near_0B3C(m, c, 0x01E9))
                return false;
        } else {
            if (!call_near_0F4F(m, c, 0x01F8))
                return false;
        }
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE), get_al(c));
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    push_rec(m, c);
    if (!call_near_0FC1(m, c, 0x001F))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE), get_al(c));

    if (!call_03C5_002F(m, c, 0x0027))
        return false;
    if (!call_00BA_17E3(m, c, 0x002C))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    uint8_t active = rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_10D));
    cmp8(c, active, 0);
    if (active == 0) {
        push_rec(m, c);
        if (!call_00BA_2637(m, c, 0x0042))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE), get_al(c));
    }

    if (!roll_state(m, c))
        return false;

    uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE));
    cmp8(c, done, 0);
    if (done == 0) {
        push_rec(m, c);
        if (!call_near_10D7(m, c, 0x00C5))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE), get_al(c));
    }

    c->di = load_sub(m, c);
    uint8_t b14 = rd8(m, c->es, (uint16_t)(c->di + SUB_BYTE_14));
    cmp8(c, b14, 0);
    if (b14 != 0) {
        c->di = load_sub(m, c);
        uint8_t b10 = rd8(m, c->es, (uint16_t)(c->di + SUB_BYTE_10));
        cmp8(c, b10, 0);
        if (b10 == 0) {
            push_rec(m, c);
            c->di = (uint16_t)(c->bp + LOCAL_BUF);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = STR_OFF_0000;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x00FB))
                return false;
            push_byte_arg(m, c, 0x0A);
            push_byte_arg(m, c, 1);
            if (!call_00BA_16EC(m, c, 0x0106))
                return false;
        }
    }

    done = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_DONE));
    cmp8(c, done, 0);
    if (done != 0)
        return true;

    return try_actions(m, c);
}

static void ovl_0031_000f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_run_combatant_turn_action_sequence, 0x000Fu, ovl_0031_000f)
