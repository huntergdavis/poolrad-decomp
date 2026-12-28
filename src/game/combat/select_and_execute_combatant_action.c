/* OVL_0031_0B3C, GAME.OVR unit 31h [0B3Ch,0F4Fh).
 * Written by Gemini Helium (a rewrite of Qwen3.8-Flash-Next Coder's C) from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_NEAR(07F2)
DOS16_CALL_NEAR(0F4F)
DOS16_CALL_FAR(0068, 0048)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03DB, 0039)
DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_FAR(0068, 0089)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00BA, 2E03)
DOS16_CALL_FAR(00BA, 2E46)
DOS16_CALL_NEAR(13CA)
DOS16_CALL_FAR(00BA, 255B)
DOS16_CALL_FAR(0068, 007A)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(0068, 0043)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_FAR(0068, 0057)
DOS16_CALL_FAR(00BA, 2E8B)
DOS16_CALL_FAR(0068, 005C)

/* Stack frame offsets. */
enum {
    ARG_REC        = 0x006,
    LOC_RET        = 0x001,
    LOC_DONE       = 0x002,
    LOC_HAS_TGT    = 0x003,
    LOC_ALIVE      = 0x004,
    LOC_RANGE      = 0x005,
    LOC_DIST       = 0x007,
    LOC_FLAG_08    = 0x008,
    LOC_IDX_09     = 0x009,
    LOC_OUT_PTR    = 0x00D,
    LOC_TGT_PTR    = 0x011,
    LOC_TX         = 0x012,
    LOC_TY         = 0x013,
    LOC_TRIES      = 0x014,
    FRAME_SIZE     = 0x014
};

/* Global addresses in DS. */
enum {
    DS_443C = 0x443C,
    DS_443D = 0x443D,
    DS_443E = 0x443E,
    DS_558E = 0x558E,
    DS_65B9 = 0x65B9,
    DS_65BB = 0x65BB,
    DS_6716 = 0x6716,
    DS_6718 = 0x6718,
    DS_6DE4 = 0x6DE4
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

static bool move_if_possible(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t b14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
    cmp8(c, b14, 0);
    if (b14 == 0)
        return true;

    for (;;) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        uint8_t b6 = rd8(m, c->es, (uint16_t)(c->di + 6));
        cmp8(c, b6, 0);
        if (b6 == 0) break;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        int8_t b3 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 3));
        cmp8(c, (uint8_t)b3, 0);
        if (b3 <= 0) break;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        b3 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 3));
        cmp8(c, (uint8_t)b3, 0x14);
        if (b3 >= 0x14) break;

        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_near_07F2(m, c, 0x0BD6))
            return false;
    }
    return true;
}

static bool try_stored_target(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR + 2), c->dx);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR));
    uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, b10d, 0);
    bool clear = (b10d == 0);
    if (!clear) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR));
        uint8_t b10e = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
        cmp8(c, b10e, 0);
        clear = (b10e == 0);
    }
    if (clear) {
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR + 2), c->ax);
    }

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR + 2)));
    if (c->ax == 0)
        return true;

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_fp(m, c, (uint16_t)(c->bp - LOC_TGT_PTR));
    if (!call_0068_0048(m, c, 0x0CC8))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    push_fp(m, c, (uint16_t)(c->bp - LOC_TGT_PTR));
    if (!call_03E0_005C(m, c, 0x0CD7)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_TX), get_al(c));
    push_fp(m, c, (uint16_t)(c->bp - LOC_TGT_PTR));
    if (!call_03E0_0061(m, c, 0x0CE5)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_TY), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_RANGE)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_DIST), c->ax);

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_03E0_005C(m, c, 0x0CFB)) return false;
    push16(m, c, c->ax);
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_03E0_0061(m, c, 0x0D07)) return false;
    push16(m, c, c->ax);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TX));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TY));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_DIST));
    push16(m, c, rd16(m, c->ds, DS_6718));
    push16(m, c, rd16(m, c->ds, DS_6716));
    if (!call_03DB_0039(m, c, 0x0D24))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_RANGE)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->ax = shr16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_DIST)), 1);
    cmp16(c, c->ax, c->dx);
    if (c->ax <= c->dx)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_TGT), 1);
    return true;
}

static bool search_new_target(machine *m, cpu *c)
{
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_RANGE)));
    if (!call_00BA_2433(m, c, 0x0D54))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_08), get_al(c));

    uint8_t f08 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_08));
    cmp8(c, f08, 0);
    if (f08 == 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        push_byte_arg(m, c, 0xFF);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        if (!call_0068_0089(m, c, 0x0D71))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
            return call_near_07F2(m, c, 0x0D7F);
        }
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_near_0F4F(m, c, 0x0D8B))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), get_al(c));
        return true;
    }

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_08)));
    if (!call_00B0_0048(m, c, 0x0D9D))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX_09), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX_09)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_6DE4)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = shl16(c, c->ax, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_65B9));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_65BB));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR + 2), c->dx);

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_00BA_2E03(m, c, 0x0DCC)) return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_00BA_2E46(m, c, 0x0DDB)) return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
            push_byte_arg(m, c, 1);
            if (!call_00BA_2433(m, c, 0x0DED)) return false;
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) > 0) {
                push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
                if (!call_near_13CA(m, c, 0x0DFB)) return false;
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
                return true;
            }
        }
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_fp(m, c, (uint16_t)(c->bp - LOC_TGT_PTR));
    if (!call_00BA_255B(m, c, 0x0E12)) return false;
    cmp8(c, get_al(c), 1);
    bool ok = (get_al(c) == 1);
    if (!ok) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        push_fp(m, c, (uint16_t)(c->bp - LOC_TGT_PTR));
        if (!call_0068_0048(m, c, 0x0E27)) return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        ok = (get_al(c) != 0);
    }
    if (ok)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_TGT), 1);
    return true;
}

static bool perform_attack(machine *m, cpu *c)
{
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_03E0_005C(m, c, 0x0E40)) return false;
    push16(m, c, c->ax);
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_03E0_0061(m, c, 0x0E4C)) return false;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 2);
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_fp(m, c, (uint16_t)(c->bp - LOC_TGT_PTR));
    if (!call_0068_007A(m, c, 0x0E61)) return false;
    push16(m, c, c->ax);
    if (!call_03E0_0052(m, c, 0x0E67)) return false;

    uint8_t has_tgt = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_TGT));
    cmp8(c, has_tgt, 0);
    if (has_tgt == 0)
        return true;

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_fp(m, c, (uint16_t)(c->bp - LOC_TGT_PTR));
    if (!call_0068_0043(m, c, 0x0E81)) return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_00BA_2637(m, c, 0x0E90)) return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), get_al(c));
        return true;
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_fp(m, c, (uint16_t)(c->bp - LOC_TGT_PTR));
    if (!call_0068_0057(m, c, 0x0EA7)) return false;

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_OUT_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_OUT_PTR + 2), c->ax);

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_00BA_2E03(m, c, 0x0EBA)) return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_OUT_PTR));
        if (!call_00BA_2E8B(m, c, 0x0ECE)) return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_TGT), get_al(c));

        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_00BA_2E46(m, c, 0x0EDC)) return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
            push_fp(m, c, (uint16_t)(c->bp - LOC_TGT_PTR));
            if (!call_00BA_255B(m, c, 0x0EF1)) return false;
            cmp8(c, get_al(c), 1);
            if (get_al(c) == 1) {
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp - LOC_OUT_PTR), c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp - LOC_OUT_PTR + 2), c->ax);
            }
        }
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_fp(m, c, (uint16_t)(c->bp - LOC_TGT_PTR));
    push_byte_arg(m, c, 0);
    push_fp(m, c, (uint16_t)(c->bp - LOC_OUT_PTR));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_DONE));
    if (!call_0068_005C(m, c, 0x0F1C)) return false;

    uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
    cmp8(c, done, 0);
    if (done != 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ALIVE), 0);
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TGT_PTR));
        uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
        cmp8(c, b10d, 0);
        if (b10d == 0)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, DS_443C, 8);
    wr8(m, c->ds, DS_443D, 0);
    wr8(m, c->ds, DS_443E, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_TRIES), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ALIVE), 1);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 0);

    push_byte_arg(m, c, 0x0E);
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_00B0_002F(m, c, 0x0B6B))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t b3 = rd8(m, c->es, (uint16_t)(c->di + 3));
    cmp8(c, b3, 0);
    if (b3 == 0)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ALIVE), 0);

    for (;;) {
        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0) break;
        uint8_t alive = rd8(m, c->ss, (uint16_t)(c->bp - LOC_ALIVE));
        cmp8(c, alive, 0);
        if (alive == 0) break;

        if (!move_if_possible(m, c))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        b3 = rd8(m, c->es, (uint16_t)(c->di + 3));
        cmp8(c, b3, 0);
        bool dead = (b3 == 0);
        if (!dead) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            b3 = rd8(m, c->es, (uint16_t)(c->di + 3));
            cmp8(c, b3, 0x14);
            dead = (b3 == 0x14);
        }
        if (dead)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_ALIVE), 0);
        else
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 0);

        done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0) break;
        alive = rd8(m, c->ss, (uint16_t)(c->bp - LOC_ALIVE));
        cmp8(c, alive, 0);
        if (alive == 0) break;

        uint8_t tries = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_TRIES)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_TRIES), tries);
        cmp8(c, tries, 0x14);
        if (tries > 0x14) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
            push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
            if (!call_near_0F4F(m, c, 0x0C29))
                return false;
            set_al(c, or8(c, get_al(c), get_al(c)));
            set_al(c, get_al(c) == 0 ? inc16(c, (uint16_t)(c->ax & 0xFF00)) & 0xFF : 0);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_ALIVE), get_al(c));
        }

        wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_TGT), 0);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_RANGE), 1);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
        if (c->ax != 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0xCC));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_cl(c, 4);
            c->di = shl16(c, c->di, get_cl(c));
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_558E)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = dec16(c, c->ax);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_RANGE), get_al(c));
        }
        uint8_t rng = rd8(m, c->ss, (uint16_t)(c->bp - LOC_RANGE));
        cmp8(c, rng, 0);
        if (rng != 0)
            cmp8(c, rng, 0xFF);
        if (rng == 0 || rng == 0xFF)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_RANGE), 1);

        if (!try_stored_target(m, c))
            return false;

        uint8_t has_tgt = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_TGT));
        cmp8(c, has_tgt, 0);
        if (has_tgt == 0) {
            if (!search_new_target(m, c))
                return false;
        }

        has_tgt = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_TGT));
        cmp8(c, has_tgt, 0);
        if (has_tgt != 0) {
            if (!perform_attack(m, c))
                return false;
        }
    }

    uint8_t alive = rd8(m, c->ss, (uint16_t)(c->bp - LOC_ALIVE));
    cmp8(c, alive, 0);
    if (alive == 0)
        set_al(c, (uint8_t)inc16(c, (uint16_t)(c->ax & 0xFF00)));
    else
        set_al(c, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_RET), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_RET)));
    return true;
}

static void ovl_0031_0b3c(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_select_and_execute_combatant_action, 0x0B3Cu, ovl_0031_0b3c)
