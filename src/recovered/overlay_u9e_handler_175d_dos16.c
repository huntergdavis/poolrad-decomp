/* OVL_009E_175D, GAME.OVR unit 9Eh [175Dh,1848h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_NEAR(0000)

/* Stack frame offsets relative to BP. */
enum {
    ARG_FLAG = 0x06,
    ARG_AMOUNT = 0x08,
    ARG_PTR = 0x0A,
    LOCAL_RESULT = 0x01,
    LOCAL_BUF = 0x05
};

static void push_frame_ptr(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

static bool body(machine *m, cpu *c)
{
    /* 1763..177C */
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)));
    push16(m, c, c->ax);
    c->di = 0x173D;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0DC0(m, c, 0x177A)) /* 1775 LCALL 0AF8:0DC0 */
        return false;
    if (flag_z(c)) /* 177A JNE 177F; 177C JMP 183F */
        goto finish;

    /* 177F..1794 */
    bool check_call = false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    cmp8(c, get_al(c), rd8(m, c->es, (uint16_t)(c->di + 0x32)));
    if (!flag_c(c)) { /* 178E JAE 1796 */
        check_call = true;
    } else {
        cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG)), 0);
        if (flag_z(c)) /* 1794 JNE 17B9 */
            check_call = true;
    }

    if (check_call) {
        /* 1796..17B6 */
        push_frame_ptr(m, c, ARG_PTR);
        set_al(c, 0x32);
        push16(m, c, c->ax);
        c->di = (uint16_t)(c->bp - LOCAL_BUF);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_00BA_2199(m, c, 0x17A9)) /* 17A4 LCALL 00BA:2199 */
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (!flag_z(c)) /* 17AB JE 17B0; 17AD JMP 183F */
            goto finish;
        cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG)), 0);
        if (!flag_z(c)) /* 17B4 JE 17B9; 17B6 JMP 183F */
            goto finish;
    }

    /* 17B9..17D4 */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, c->dx);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    wr8(m, c->es, (uint16_t)(c->di + 0x11B), get_al(c));

    /* 17D4..17F4 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    cmp8(c, get_al(c), rd8(m, c->es, (uint16_t)(c->di + 0x32)));
    if (!flag_c(c) && !flag_z(c)) { /* 17E3 JBE 17F4 */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        wr8(m, c->es, (uint16_t)(c->di + 0x11B), get_al(c));
    }

    /* 17F4..183B */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x10D)), 0);
    if (flag_z(c)) { /* 17FD JNE 183B */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)), 5);
        if (flag_z(c)) { /* 1808 JNE 1813 */
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            wr8(m, c->es, (uint16_t)(c->di + 0x10C), 4);
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)), 4);
        if (flag_z(c)) { /* 181C JNE 183B */
            cmp8(c, rd8(m, c->ds, 0x49F3), 5);
            if (!flag_z(c)) { /* 1823 JE 183B */
                set_al(c, 0x4E);
                push16(m, c, c->ax);
                push_frame_ptr(m, c, ARG_PTR);
                c->ax = xor16(c, c->ax, c->ax);
                c->dx = xor16(c, c->dx, c->dx);
                push16(m, c, c->dx);
                push16(m, c, c->ax);
                set_al(c, 1);
                push16(m, c, c->ax);
                if (!call_near_0000(m, c, 0x183B)) /* 1837 PUSH CS; 1838 CALL 0 */
                    return false;
            }
        }
    }

    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT), 1);

finish:
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT)));
    return true;
}

static void ovl_009e_175d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_009e_175d, 0x175Du, ovl_009e_175d)
