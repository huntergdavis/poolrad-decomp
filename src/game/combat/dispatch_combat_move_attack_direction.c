/* OVL_002F_09DF, GAME.OVR unit 2Fh [09DFh,0D30h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(03E0, 006B)
DOS16_CALL_FAR(03E0, 0043)
DOS16_CALL_FAR(03E0, 007A)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(03E0, 0057)
DOS16_CALL_FAR(03E0, 0070)
DOS16_CALL_NEAR(0D45)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(0068, 0039)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0068, 0034)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_FAR(0068, 002F)
DOS16_CALL_FAR(00B0, 0034)
DOS16_CALL_FAR(00BA, 0B73)

/* Stack frame offsets. */
enum {
    ARG_OUT_FLAG  = 0x006,
    ARG_REC       = 0x00A,
    LOC_SAVED_6   = 0x001,
    LOC_SAVED_9   = 0x002,
    LOC_X         = 0x003,
    LOC_Y         = 0x004,
    LOC_DIR       = 0x007,
    LOC_HIT_IDX   = 0x008,
    LOC_TILE      = 0x009,
    LOC_KEY       = 0x00A,
    LOC_ASK_BUF   = 0x010,
    LOC_ERR_BUF   = 0x012,
    LOC_NUM_BUF   = 0x10A,
    LOC_PROMPT    = 0x20A,
    LOC_HDR_BUF   = 0x20B,
    FRAME_SIZE    = 0x20C
};

/* Global addresses in DS. */
enum {
    DS_2744 = 0x2744,
    DS_65B9 = 0x65B9,
    DS_65BB = 0x65BB,
    DS_6E31 = 0x6E31
};

static void push_fp(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static bool prompt_direction(machine *m, cpu *c)
{
    push_byte_arg(m, c, 0x18);
    push_byte_arg(m, c, 0x18);
    push_byte_arg(m, c, 0x27);
    push_byte_arg(m, c, 0x18);
    if (!call_03F1_0137(m, c, 0x0A64)) return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_PROMPT));
    push_ptr(m, c, c->cs, 0x09B4);
    if (!call_0AF8_0B0B(m, c, 0x0A74)) return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_NUM_BUF));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 6)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    push16(m, c, c->ax);
    if (!call_00BA_1037(m, c, 0x0A90)) return false;
    if (!call_0AF8_0B98(m, c, 0x0A95)) return false;
    push_ptr(m, c, c->cs, 0x09CE);
    if (!call_0AF8_0B98(m, c, 0x0A9F)) return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HDR_BUF));
    push_ptr(m, c, c->cs, 0x09D0);
    if (!call_0AF8_0B0B(m, c, 0x0AAF)) return false;

    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0);
    push_ptr(m, c, c->ds, DS_6E31);
    if (!call_03C5_002A(m, c, 0x0AC8)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));
    return true;
}

static bool handle_cancel_key(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_6)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 6), get_al(c));

    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_03E0_006B(m, c, 0x0AF5)) return false;
    push16(m, c, c->ax);
    if (!call_03E0_0043(m, c, 0x0AFB)) return false;

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_X)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y)));
    push_byte_arg(m, c, 0);
    if (!call_03E0_007A(m, c, 0x0B11)) return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    set_al(c, get_al(c) == 0 ? (uint8_t)inc16(c, (uint16_t)(c->ax & 0xFF00)) : 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    wr8(m, c->es, c->di, get_al(c));

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_03E0_005C(m, c, 0x0B29)) return false;
    push16(m, c, c->ax);
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_03E0_0061(m, c, 0x0B35)) return false;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 8);
    if (!call_03E0_0052(m, c, 0x0B41)) return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_9)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 9), get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIR), 8);
    return true;
}

static bool handle_step(machine *m, cpu *c)
{
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    if (!call_03E0_0057(m, c, 0x0BC8)) return false;

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HIT_IDX));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TILE));
    if (!call_03E0_0070(m, c, 0x0BE1)) return false;

    uint8_t hit = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HIT_IDX));
    cmp8(c, hit, 0);
    if (hit > 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        set_al(c, hit);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = shl16(c, c->ax, 1);
        c->di = shl16(c, c->di, 1);
        push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + DS_65BB)));
        push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + DS_65B9)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
        push16(m, c, c->es);
        push16(m, c, c->di);
        return call_near_0D45(m, c, 0x0C09);
    }

    uint8_t tile = rd8(m, c->ss, (uint16_t)(c->bp - LOC_TILE));
    cmp8(c, tile, 0);
    if (tile == 0) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_ASK_BUF));
        push_ptr(m, c, c->cs, 0x09D1);
        if (!call_0AF8_0B0B(m, c, 0x0C21)) return false;
        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0x0F);
        if (!call_03C5_0039(m, c, 0x0C2F)) return false;
        cmp8(c, get_al(c), 0x59);
        if (get_al(c) == 0x59) {
            push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
            if (!call_0068_0039(m, c, 0x0C3E)) return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
            wr8(m, c->es, c->di, get_al(c));
        } else {
            cmp8(c, get_al(c), 0x4E);
            if (get_al(c) == 0x4E) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
                wr8(m, c->es, c->di, 0);
            }
        }
        return true;
    }

    set_al(c, tile);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = shl16(c, c->ax, 1);
    c->di = shl16(c, c->di, 1);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_2744)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t moves = rd8(m, c->es, (uint16_t)(c->di + 6));
    cmp8(c, get_al(c), moves);
    if (get_al(c) > moves) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_ERR_BUF));
        push_ptr(m, c, c->cs, 0x09D7);
        if (!call_0AF8_0B0B(m, c, 0x0C80)) return false;
        return call_00BA_1693(m, c, 0x0C85);
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    if (!call_0068_0034(m, c, 0x0C97)) return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    uint8_t alive = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, alive, 0);
    if (alive == 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_00BA_2637(m, c, 0x0CAD)) return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
        wr8(m, c->es, c->di, get_al(c));
        return true;
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    if (!call_0068_002F(m, c, 0x0CC4)) return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    alive = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, alive, 0);
    if (alive == 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_00BA_2637(m, c, 0x0CDA)) return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
        wr8(m, c->es, c->di, get_al(c));
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_00B0_0034(m, c, 0x0CEB)) return false;
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_00BA_0B73(m, c, 0x0CF6)) return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_00BA_2637(m, c, 0x0D05)) return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
        wr8(m, c->es, c->di, get_al(c));
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 6)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_6), get_al(c));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 9)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_9), get_al(c));

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_03E0_005C(m, c, 0x0A0F)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_X), get_al(c));
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_03E0_0061(m, c, 0x0A1D)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_Y), get_al(c));

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    wr8(m, c->es, c->di, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIR), 8);

    for (;;) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        uint8_t m6 = rd8(m, c->es, (uint16_t)(c->di + 6));
        cmp8(c, m6, 1);
        if (m6 <= 1) break;

        uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
        cmp8(c, key, 0);
        if (key == 0) break;
        cmp8(c, key, 0x0D);
        if (key == 0x0D) break;

        if (!prompt_direction(m, c))
            return false;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
        cmp8(c, get_al(c), 0);
        if (get_al(c) == 0) {
            if (!handle_cancel_key(m, c))
                return false;
        } else {
            static const uint8_t dir_keys[8] = { 0x48, 0x49, 0x4D, 0x51, 0x50, 0x4F, 0x4B, 0x47 };
            uint8_t dir = 8;
            for (uint8_t i = 0; i < 8; i++) {
                cmp8(c, get_al(c), dir_keys[i]);
                if (get_al(c) == dir_keys[i]) {
                    dir = i;
                    break;
                }
            }
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIR), dir);
        }

        uint8_t dir = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR));
        cmp8(c, dir, 8);
        if (dir < 8) {
            if (!handle_step(m, c))
                return false;
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t m6 = rd8(m, c->es, (uint16_t)(c->di + 6));
    cmp8(c, m6, 2);
    if (m6 < 2) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 6), 0);
    }
    return true;
}

static void ovl_002f_09df(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_dispatch_combat_move_attack_direction, 0x09DFu, ovl_002f_09df)
