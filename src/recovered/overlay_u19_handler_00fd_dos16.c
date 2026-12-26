/* OVL_0019_00FD: Gemini Helium draft with DOS16 harness integration. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 11C0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0709, 01DF)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0899, 0104)
DOS16_CALL_FAR(0709, 09E3)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0C10)

static void push_byte(machine *m, cpu *c, uint8_t value) {
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_ss_local(machine *m, cpu *c, uint16_t neg_off) {
    c->di = (uint16_t)(c->bp - neg_off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off) {
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static void select_row(machine *m, cpu *c) {
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2Au)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 0x15u;
    mul16(c, c->dx);
    c->di = c->ax;
}

static bool draw_row_char(machine *m, cpu *c, uint8_t col, uint8_t row,
                          uint8_t field_off, uint16_t ret_ip) {
    push_byte(m, c, col);
    push_byte(m, c, row);
    push_byte(m, c, 0x0Cu);
    push_byte(m, c, 1u);
    select_row(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + field_off)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0x40u);
    push16(m, c, c->ax);
    push_byte(m, c, 0u);
    return call_0709_01DF(m, c, ret_ip);
}

static bool load_and_print(machine *m, cpu *c, uint8_t col, uint8_t row,
                           uint8_t attr, uint16_t buf_neg_off, uint16_t str_off,
                           uint16_t ret_b0b, uint16_t ret_626) {
    push_byte(m, c, col);
    push_byte(m, c, row);
    push_byte(m, c, attr);
    push_ss_local(m, c, buf_neg_off);
    push_cs_off(m, c, str_off);
    if (!call_0AF8_0B0B(m, c, ret_b0b)) {
        return false;
    }
    return call_0709_0626(m, c, ret_626);
}

static void ovl_0019_00fd(machine *m, cpu *c) {
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x142u);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x2Bu), 1u);

    c->ax = 0x0Du;
    push16(m, c, c->ax);
    if (!call_0AF8_11C0(m, c, 0x0116u)) {
        return;
    }
    wr8(m, c->ss, (uint16_t)(c->bp - 0x2Au), get_al(c));

    push_byte(m, c, 1u);
    push_byte(m, c, 1u);
    push_byte(m, c, 0x26u);
    push_byte(m, c, 0x16u);
    push_byte(m, c, 0u);
    push_byte(m, c, 0u);
    push_ss_local(m, c, 0x2Cu);
    push_cs_off(m, c, 0x0000u);
    if (!call_0AF8_0B0B(m, c, 0x013Au)) {
        return;
    }
    if (!call_03F1_02E8(m, c, 0x013Fu)) {
        return;
    }

    if (!load_and_print(m, c, 1u, 1u, 0x0Au, 0x51u, 0x0001u, 0x0157u, 0x015Cu)) {
        return;
    }
    if (!load_and_print(m, c, 1u, 2u, 0x0Au, 0x3Au, 0x0027u, 0x0174u, 0x0179u)) {
        return;
    }
    if (!load_and_print(m, c, 1u, 5u, 0x0Au, 0x4Fu, 0x0036u, 0x0191u, 0x0196u)) {
        return;
    }

    if (!draw_row_char(m, c, 8u, 6u, 0x09u, 0x01C0u)) {
        return;
    }
    if (!draw_row_char(m, c, 9u, 6u, 0x0Au, 0x01EAu)) {
        return;
    }

    if (!load_and_print(m, c, 1u, 8u, 0x0Au, 0x4Du, 0x005Au, 0x0202u, 0x0207u)) {
        return;
    }
    if (!draw_row_char(m, c, 8u, 9u, 0x0Bu, 0x0231u)) {
        return;
    }

    select_row(m, c);
    uint8_t row_byte = rd8(m, c->ds, (uint16_t)(c->di + 0x0Cu));
    cmp8(c, row_byte, 0xFFu);
    if (row_byte != 0xFFu) {
        if (!draw_row_char(m, c, 9u, 9u, 0x0Cu, 0x026Eu)) {
            return;
        }
    }

    if (!load_and_print(m, c, 1u, 0x0Bu, 0x0Au, 0x52u, 0x007Cu, 0x0286u, 0x028Bu)) {
        return;
    }

    push_byte(m, c, 1u);
    push_byte(m, c, 0x0Du);
    push_byte(m, c, 0x0Cu);
    push_ss_local(m, c, 0x12Bu);
    push_cs_off(m, c, 0x00A3u);
    if (!call_0AF8_0B0B(m, c, 0x02A4u)) {
        return;
    }
    select_row(m, c);
    c->di = add16(c, c->di, 0x0Du);
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x02BBu)) {
        return;
    }
    if (!call_0709_0626(m, c, 0x02C0u)) {
        return;
    }

    if (!load_and_print(m, c, 1u, 0x0Eu, 0x0Au, 0x50u, 0x00A9u, 0x02D8u, 0x02DDu)) {
        return;
    }
    if (!call_0899_0104(m, c, 0x02E2u)) {
        return;
    }

    push_ss_local(m, c, 0x141u);
    push_ss_local(m, c, 0x41u);
    push_cs_off(m, c, 0x00CEu);
    if (!call_0AF8_0B0B(m, c, 0x02F7u)) {
        return;
    }

    push_byte(m, c, 0x0Du);
    push_byte(m, c, 6u);
    if (!call_0709_09E3(m, c, 0x0302u)) {
        return;
    }

    push_ss_local(m, c, 0x29u);
    c->ax = 0x28u;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0310u)) {
        return;
    }

    push_ss_local(m, c, 0x29u);
    select_row(m, c);
    c->di = add16(c, c->di, 2u);
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0C10(m, c, 0x032Cu)) {
        return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_ovl_0019_00fd, 0x00FDu, ovl_0019_00fd)
