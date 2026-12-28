/* OVL_0038_1AAA, GAME.OVR unit 38h [1AAAh,1B91h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 23B7)
DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00B0, 0084)

/* Positive stack frame offsets (relative to BP). */
enum {
    ARG_PTR = 0x0C,
};

/* Negative stack frame offsets (subtracted from BP). */
enum {
    NODE_SEG  = 0x02,
    NODE_OFF  = 0x04,
    FLAG_BYTE = 0x05,
    STR_BUF_B = 0x19,
    STR_BUF_A = 0x1C,
};

/* Push a far pointer from ss:(bp - neg_off): segment first, then offset. */
static void push_local_ptr(machine *m, cpu *c, uint16_t seg_neg, uint16_t off_neg)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - seg_neg)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - off_neg)));
}

/* MOV AL, value; PUSH AX (preserving AH). */
/* Shared body for the two call_0AF8_0B0B / call_00B0_0084 branches. */
static bool invoke_action(machine *m, cpu *c, uint8_t action_code,
                          uint16_t buf_neg, uint16_t src_off,
                          uint16_t ret_ip_copy, uint16_t ret_ip_action)
{
    push_local_ptr(m, c, NODE_SEG, NODE_OFF);
    push_byte_arg(m, c, action_code);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0x0C);
    push_byte_arg(m, c, 0x00);
    push_byte_arg(m, c, 0x01);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - FLAG_BYTE)));
    c->di = (uint16_t)(c->bp - buf_neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = src_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_ip_copy))
        return false;
    return call_00B0_0084(m, c, ret_ip_action);
}

static bool body(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - NODE_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - NODE_SEG), c->dx);

    for (;;) {
        /* 1ABD: stop when node far pointer is NULL. */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - NODE_SEG)));
        if (c->ax == 0)
            return true;

        /* 1AC8: skip if node+0x10D == 0. */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - NODE_OFF));
        uint8_t node_flag = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
        cmp8(c, node_flag, 0);
        if (node_flag != 0) {
            /* 1AD6: check matching byte via 00BA:23B7. */
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR + 2)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR)));
            if (!call_00BA_23B7(m, c, 0x1AE1))
                return false;

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - NODE_OFF));
            uint8_t match = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
            cmp8(c, get_al(c), match);
            if (get_al(c) == match) {
                /* 1AEE: query flag byte via 00B0:0043. */
                push_local_ptr(m, c, NODE_SEG, NODE_OFF);
                push_byte_arg(m, c, 4);
                push_byte_arg(m, c, 0);
                if (!call_00B0_0043(m, c, 0x1AFF))
                    return false;
                wr8(m, c->ss, (uint16_t)(c->bp - FLAG_BYTE), get_al(c));

                /* 1B02: dispatch on signed byte at node+0x73. */
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - NODE_OFF));
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x73)));
                int8_t kind = (int8_t)get_al(c);
                cmp8(c, get_al(c), 0);
                bool in_0_3 = kind >= 0;
                if (in_0_3) {
                    cmp8(c, get_al(c), 3);
                    in_0_3 = kind <= 3;
                }

                if (in_0_3) {
                    /* 1B11: kind 0..3 -> action 0x34, string 1A7F, buf bp-0x1C. */
                    if (!invoke_action(m, c, 0x34, STR_BUF_A, 0x1A7F, 0x1B39, 0x1B3E))
                        return false;
                } else {
                    /* 1B40: kind 4 or 5 -> action 0x02, string 1A96, buf bp-0x19. */
                    cmp8(c, get_al(c), 4);
                    bool is_4_5 = kind == 4;
                    if (!is_4_5) {
                        cmp8(c, get_al(c), 5);
                        is_4_5 = kind == 5;
                    }
                    if (is_4_5) {
                        if (!invoke_action(m, c, 0x02, STR_BUF_B, 0x1A96, 0x1B70, 0x1B75))
                            return false;
                    }
                }
            }
        }

        /* 1B75: advance to next node at node+0x104. */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - NODE_OFF), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - NODE_SEG), c->dx);
    }
}

static void ovl_0038_1aaa(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x1C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_dispatch_effect_variants_to_matching_party_records, 0x1AAAu, ovl_0038_1aaa)
