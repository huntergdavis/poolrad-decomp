/* OVL_009E_1656, GAME.OVR unit 9Eh [1656h,173Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(02FA)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_NEAR(0026)
DOS16_CALL_NEAR(0E52)
DOS16_CALL_FAR(00BA, 1FEB)
DOS16_CALL_FAR(00BA, 17E3)

/* Stack frame offsets relative to BP. */
enum {
    ARG_SRC_PTR = 0x06,
    ARG_FLAG_A = 0x0A,
    ARG_FLAG_B = 0x0C,
    ARG_VAL_E = 0x0E,
    ARG_VAL_10 = 0x10,
    ARG_WORD_12 = 0x12,
    ARG_MODE = 0x14,
    ARG_OBJ_PTR = 0x16,
    LOCAL_BUF_29 = 0x29,
    LOCAL_OUT_SEG = 0x2B,
    LOCAL_OUT_OFF = 0x2D,
    LOCAL_BUF_3C = 0x3C
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_frame_ptr(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

static bool body(machine *m, cpu *c)
{
    /* 165C..166F */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - LOCAL_BUF_29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x166F)) /* 166A LCALL 0AF8:0B25 */
        return false;

    /* 166F..1682 */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE)));
    wr8(m, c->ds, 0x6817, get_al(c));
    push_al(m, c, 9);
    push_frame_ptr(m, c, ARG_OBJ_PTR);
    if (!call_near_02FA(m, c, 0x1682)) /* 167E PUSH CS; 167F CALL 02FA */
        return false;

    /* 1682..1695 */
    bool show_msg = false;
    cmp8(c, rd8(m, c->ds, 0x6817), 0);
    if (flag_z(c)) { /* 1687 JE 1695 */
        show_msg = true;
    } else {
        cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_A)), 0);
        if (!flag_z(c)) { /* 168D JE 16B8 */
            cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_B)), 1);
            if (flag_z(c)) /* 1693 JNE 16B8 */
                show_msg = true;
        }
    }

    if (show_msg) {
        /* 1695..16B5 */
        push_frame_ptr(m, c, ARG_OBJ_PTR);
        c->di = (uint16_t)(c->bp - LOCAL_BUF_3C);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x1648;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x16AA)) /* 16A5 LCALL 0AF8:0B0B */
            return false;
        push_al(m, c, 0x0A);
        push_al(m, c, 1);
        return call_00BA_16EC(m, c, 0x16B5); /* 16B0 LCALL 00BA:16EC */
    }

    /* 16B8..16CE */
    push_frame_ptr(m, c, ARG_OBJ_PTR);
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE)));
    c->di = (uint16_t)(c->bp - LOCAL_OUT_OFF);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x16CC)) /* 16C7 LCALL 00BA:2199 */
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (!flag_z(c)) { /* 16CE JE 1700 */
        bool do_call = false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_OUT_OFF));
        cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 1)), 0);
        if (!flag_c(c) && !flag_z(c)) { /* 16D8 JBE 16E6 */
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_WORD_12));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_OUT_OFF));
            cmp16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 1)));
            if (!flag_c(c) && !flag_z(c)) /* 16E4 JA 16EC */
                do_call = true;
        }
        if (!do_call) {
            cmp16(c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_WORD_12)), 0);
            if (flag_z(c)) /* 16EA JNE 1700 */
                do_call = true;
        }
        if (do_call) {
            push_frame_ptr(m, c, ARG_OBJ_PTR);
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_OUT_SEG)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_OUT_OFF)));
            if (!call_near_0026(m, c, 0x1700)) /* 16FC PUSH CS; 16FD CALL 0026 */
                return false;
        }
    }

    /* 1700..1719 */
    push_frame_ptr(m, c, ARG_OBJ_PTR);
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_WORD_12)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_VAL_10)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_VAL_E)));
    if (!call_near_0E52(m, c, 0x1719)) /* 1715 PUSH CS; 1716 CALL 0E52 */
        return false;

    /* 1719..1737 */
    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_BUF_29)), 0);
    if (!flag_z(c)) { /* 171D JE 1737 */
        push_frame_ptr(m, c, ARG_OBJ_PTR);
        push_al(m, c, 1);
        c->di = (uint16_t)(c->bp - LOCAL_BUF_29);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_00BA_1FEB(m, c, 0x1732)) /* 172D LCALL 00BA:1FEB */
            return false;
        return call_00BA_17E3(m, c, 0x1737); /* 1732 LCALL 00BA:17E3 */
    }
    return true;
}

static void ovl_009e_1656(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x3C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x14);
}

DOS16_HANDLER(pr_ovl_009e_1656, 0x1656u, ovl_009e_1656)
