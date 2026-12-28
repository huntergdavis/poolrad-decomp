/* OVL_009E_1344, GAME.OVR unit 9Eh [1344h,1648h).
 * Written by Gemini Helium (a rewrite of Qwen3.8-Flash-Next Coder's C) from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(02FA)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 1FEB)
DOS16_CALL_FAR(00BA, 2228)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 148B)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_NEAR(100A)
DOS16_CALL_FAR(03E0, 0075)
DOS16_CALL_FAR(00BA, 17E3)

/* Stack frame offsets. */
enum {
    ARG_FLAG_06  = 0x006,
    ARG_MODE_08  = 0x008,
    ARG_VAL_0A   = 0x00A,
    ARG_TGT      = 0x00C,
    LOC_MSG_100  = 0x100,
    LOC_HDR_10D  = 0x10D,
    LOC_BUF_200  = 0x200,
    LOC_BUF_300  = 0x300,
    FRAME_SIZE   = 0x300
};

/* Global addresses in DS. */
enum {
    DS_5E25 = 0x5E25,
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

static bool append_cs_to_msg(machine *m, cpu *c, uint16_t cs_off,
                             uint16_t r1, uint16_t r2, uint16_t r3)
{
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_200));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_100));
    if (!call_0AF8_0B0B(m, c, r1)) return false;
    push_ptr(m, c, c->cs, cs_off);
    if (!call_0AF8_0B98(m, c, r2)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_100));
    c->ax = 0xFF;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, r3);
}

static bool copy_cs_to_msg(machine *m, cpu *c, uint16_t cs_off, uint16_t ret_ip)
{
    push_ptr(m, c, c->cs, cs_off);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_100));
    c->ax = 0xFF;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool build_damage_message(machine *m, cpu *c)
{
    uint8_t dmg = rd8(m, c->ds, PR_PENDING_DAMAGE);
    cmp8(c, dmg, 1);
    if (dmg == 1) {
        if (!copy_cs_to_msg(m, c, 0x12A1, 0x13E4)) return false;
    } else {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_300));
        push_ptr(m, c, c->cs, 0x1287);
        if (!call_0AF8_0B0B(m, c, 0x13A1)) return false;
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_200));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PENDING_DAMAGE));
        if (!call_00BA_1037(m, c, 0x13B0)) return false;
        if (!call_0AF8_0B98(m, c, 0x13B5)) return false;
        push_ptr(m, c, c->cs, 0x128E);
        if (!call_0AF8_0B98(m, c, 0x13BF)) return false;
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_100));
        c->ax = 0xFF;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x13CE)) return false;
    }

    set_al(c, and8(c, rd8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS), 0xF7));
    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1) {
        if (!append_cs_to_msg(m, c, 0x12BA, 0x13FE, 0x1408, 0x1417)) return false;
    } else if (cmp8(c, get_al(c), 2), get_al(c) == 2) {
        if (!append_cs_to_msg(m, c, 0x12C4, 0x142F, 0x1439, 0x1448)) return false;
    } else if (cmp8(c, get_al(c), 4), get_al(c) == 4) {
        if (!append_cs_to_msg(m, c, 0x12CE, 0x145F, 0x1469, 0x1478)) return false;
    } else if (cmp8(c, get_al(c), 0x10), get_al(c) == 0x10) {
        if (!append_cs_to_msg(m, c, 0x12DF, 0x148F, 0x1499, 0x14A8)) return false;
    }

    set_al(c, and8(c, rd8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS), 8));
    uint8_t f = rd8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS);
    cmp8(c, get_al(c), f);
    if (get_al(c) == f) {
        if (!append_cs_to_msg(m, c, 0x12E9, 0x14C4, 0x14CE, 0x14DD)) return false;
    }
    return true;
}

static bool handle_death(machine *m, cpu *c)
{
    if (!copy_cs_to_msg(m, c, 0x1301, 0x1582)) return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
    uint8_t st = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
    cmp8(c, st, 5);
    if (st == 5) {
        if (!append_cs_to_msg(m, c, 0x130B, 0x159E, 0x15A8, 0x15B7)) return false;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)));
    push_ptr(m, c, c->cs, 0x131A);
    if (!call_0AF8_0DC0(m, c, 0x15CA)) return false;
    if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
        if (!copy_cs_to_msg(m, c, 0x133A, 0x15E0)) return false;
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_100));
    set_al(c, rd8(m, c->ds, DS_5E25));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_00BA_16EC(m, c, 0x15FB)) return false;

    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 5);
    if (mode != 5)
        return call_0709_0DBE(m, c, 0x1607);

    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    if (!call_near_100A(m, c, 0x1613)) return false;
    push_byte_arg(m, c, 0x0D);
    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    if (!call_near_02FA(m, c, 0x1620)) return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
    uint8_t alive = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, alive, 0);
    if (alive == 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
        return call_03E0_0075(m, c, 0x1636);
    }
    return call_0709_0DBE(m, c, 0x163D);
}

static bool body(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_VAL_0A)));
    wr8(m, c->ds, PR_PENDING_DAMAGE, get_al(c));
    push_byte_arg(m, c, 6);
    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    if (!call_near_02FA(m, c, 0x135E)) return false;

    uint8_t f06 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_06));
    cmp8(c, f06, 0);
    if (f06 != 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE_08)));
        cmp8(c, get_al(c), 1);
        if (get_al(c) == 1) {
            wr8(m, c->ds, PR_PENDING_DAMAGE, 0);
        } else {
            cmp8(c, get_al(c), 2);
            if (get_al(c) == 2) {
                set_al(c, rd8(m, c->ds, PR_PENDING_DAMAGE));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = shr16(c, c->ax, 1);
                wr8(m, c->ds, PR_PENDING_DAMAGE, get_al(c));
            }
        }
    }

    uint8_t dmg = rd8(m, c->ds, PR_PENDING_DAMAGE);
    cmp8(c, dmg, 0);
    if (dmg == 0)
        return true;

    if (!build_damage_message(m, c))
        return false;

    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    push_byte_arg(m, c, 0);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_100));
    if (!call_00BA_1FEB(m, c, 0x14F1)) return false;

    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PENDING_DAMAGE));
    if (!call_00BA_2228(m, c, 0x1500)) return false;

    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 5);
    if (mode == 5) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 1), 0);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        uint8_t b0 = rd8(m, c->es, c->di);
        cmp8(c, b0, 0);
        if (b0 > 0) {
            push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HDR_10D));
            push_ptr(m, c, c->cs, 0x12F4);
            if (!call_0AF8_0B0B(m, c, 0x1538)) return false;
            push_byte_arg(m, c, 0x0C);
            push_byte_arg(m, c, 1);
            if (!call_00BA_16EC(m, c, 0x1543)) return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            push_byte_arg(m, c, rd8(m, c->es, c->di));
            if (!call_00BA_148B(m, c, 0x1554)) return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            wr8(m, c->es, c->di, 0);
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
    uint8_t alive = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, alive, 0);
    if (alive == 0) {
        if (!handle_death(m, c))
            return false;
    }
    return call_00BA_17E3(m, c, 0x1642);
}

static void ovl_009e_1344(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_apply_and_report_effect_scaled_damage, 0x1344u, ovl_009e_1344)
