#include "dos16.h" /* OVL_009E_115C: Step 4 stable address. */
DOS16_CALL_NEAR(10E4)
DOS16_CALL_NEAR(110D)
DOS16_CALL_FAR(00BA, 0BB8)

static bool should_skip_update(machine *m, cpu *c)
{
    uint8_t arg_c = rd8(m, c->ss, (uint16_t)(c->bp + 0x0c));
    uint8_t local_a = rd8(m, c->ss, (uint16_t)(c->bp - 0x0a));
    cmp8(c, arg_c, local_a);
    if (arg_c < local_a) {
        return true;
    }

    arg_c = rd8(m, c->ss, (uint16_t)(c->bp + 0x0c));
    cmp8(c, arg_c, 0x12);
    if (arg_c != 0x12) {
        return false;
    }

    uint8_t arg_a = rd8(m, c->ss, (uint16_t)(c->bp + 0x0a));
    uint8_t local_b = rd8(m, c->ss, (uint16_t)(c->bp - 0x0b));
    cmp8(c, arg_a, local_b);
    return arg_a < local_b;
}

static void find_matching_node(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 9), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 7), c->ax);

    uint16_t ptr_e = les(m, c, c->ss, (uint16_t)(c->bp + 0x0e));
    c->di = ptr_e;
    c->ax = rd16(m, c->es, (uint16_t)(ptr_e + 0x7f));
    c->dx = rd16(m, c->es, (uint16_t)(ptr_e + 0x81));
    wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 3), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 5));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 3)));
        if (c->ax == 0) {
            break;
        }
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 9));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
        if (c->ax != 0) {
            break;
        }

        uint16_t cur = les(m, c, c->ss, (uint16_t)(c->bp - 5));
        c->di = cur;
        uint8_t node_byte = rd8(m, c->es, cur);
        cmp8(c, node_byte, 0x0c);
        bool match = node_byte == 0x0c;
        if (!match) {
            cur = les(m, c, c->ss, (uint16_t)(c->bp - 5));
            c->di = cur;
            node_byte = rd8(m, c->es, cur);
            cmp8(c, node_byte, 0x26);
            match = node_byte == 0x26;
        }

        if (match) {
            cur = les(m, c, c->ss, (uint16_t)(c->bp - 5));
            c->di = cur;
            uint8_t byte_3 = rd8(m, c->es, (uint16_t)(cur + 3));
            cmp8(c, byte_3, 0x80);
            if (byte_3 < 0x80) {
                c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 5));
                c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 3));
                wr16(m, c->ss, (uint16_t)(c->bp - 9), c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp - 7), c->dx);
            }
        }

        cur = les(m, c, c->ss, (uint16_t)(c->bp - 5));
        c->di = cur;
        c->ax = rd16(m, c->es, (uint16_t)(cur + 5));
        c->dx = rd16(m, c->es, (uint16_t)(cur + 7));
        wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 3), c->dx);
    }
}

static void ovl_009e_115c(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0c);

    uint16_t ptr_e = les(m, c, c->ss, (uint16_t)(c->bp + 0x0e));
    c->di = ptr_e;
    set_al(c, rd8(m, c->es, (uint16_t)(ptr_e + 0x10)));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0a), get_al(c));

    ptr_e = les(m, c, c->ss, (uint16_t)(c->bp + 0x0e));
    c->di = ptr_e;
    set_al(c, rd8(m, c->es, (uint16_t)(ptr_e + 0x16)));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0b), get_al(c));

    if (should_skip_update(m, c)) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0c)));
        push16(m, c, c->ax);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0a)));
        push16(m, c, c->ax);
        if (!call_near_10E4(m, c, 0x119c)) {
            return;
        }
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 0x80);
        uint16_t ptr_6 = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        c->di = ptr_6;
        wr8(m, c->es, ptr_6, get_al(c));
    } else {
        find_matching_node(m, c);

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 9));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
        if (c->ax != 0) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0a)));
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0b)));
            push16(m, c, c->ax);
            if (!call_near_10E4(m, c, 0x1223)) {
                return;
            }
            wr8(m, c->ss, (uint16_t)(c->bp - 0x0c), get_al(c));

            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 9)));
            c->di = (uint16_t)(c->bp - 0x0a);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = (uint16_t)(c->bp - 0x0b);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            if (!call_near_110D(m, c, 0x123a)) {
                return;
            }

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0c)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 0x80);
            uint16_t found = les(m, c, c->ss, (uint16_t)(c->bp - 9));
            c->di = found;
            wr8(m, c->es, (uint16_t)(found + 3), get_al(c));
        }

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0c)));
        ptr_e = les(m, c, c->ss, (uint16_t)(c->bp + 0x0e));
        c->di = ptr_e;
        wr8(m, c->es, (uint16_t)(ptr_e + 0x10), get_al(c));

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0a)));
        ptr_e = les(m, c, c->ss, (uint16_t)(c->bp + 0x0e));
        c->di = ptr_e;
        wr8(m, c->es, (uint16_t)(ptr_e + 0x16), get_al(c));

        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0e)));
        if (!call_00BA_0BB8(m, c, 0x1268)) {
            return;
        }

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0a)));
        push16(m, c, c->ax);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0b)));
        push16(m, c, c->ax);
        if (!call_near_10E4(m, c, 0x1274)) {
            return;
        }

        uint16_t ptr_6 = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        c->di = ptr_6;
        wr8(m, c->es, ptr_6, get_al(c));
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0c);
}

DOS16_HANDLER(pr_update_character_byte_pair_and_encode_displaced_value, 0x115Cu, ovl_009e_115c)
