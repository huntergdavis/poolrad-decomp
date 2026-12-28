/* OVL_009E_110D, GAME.OVR [110Dh,115Ch). A, B and C and the
 * contiguous pointer boundary cases: docs/re/U9E_ENTRY17_110D.md. */
#include "dos16.h"

enum { ARG_A = 6, ARG_B = 10, ARG_C = 14 };

/* A single operand is contiguous even when it spans offset FFFFh.
 * The next stack operand starts at a freshly wrapped offset. */
static uint16_t word_at(machine *m, size_t address)
{
    const size_t mask = PR_DOS16_RAM_SIZE - 1u;
    return (uint16_t)(m->ram[address & mask] | m->ram[(address + 1u) & mask] << 8);
}

static void load_pointer(machine *m, cpu *c, uint16_t arg)
{
    size_t at = dos16_at(c->ss, (uint16_t)(c->bp + arg));
    c->di = word_at(m, at);
    c->es = word_at(m, at + 2u);
}

static void store_byte(machine *m, cpu *c, uint16_t arg, uint8_t value)
{
    load_pointer(m, c, arg);
    wr8(m, c->es, c->di, value);
}

static void convert_byte(machine *m, cpu *c)
{
    store_byte(m, c, ARG_A, 0);
    load_pointer(m, c, ARG_C);
    uint8_t source = rd8(m, c->es, (uint16_t)(c->di + 3u));
    set_al(c, and8(c, source, 0x7F));
    store_byte(m, c, ARG_B, get_al(c));

    /* B may point at its own argument. Compare the byte at the new target. */
    load_pointer(m, c, ARG_B);
    uint8_t value = rd8(m, c->es, c->di);
    cmp8(c, value, 0x65);
    load_pointer(m, c, ARG_B);
    set_al(c, rd8(m, c->es, c->di));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    if (value <= 0x65) {
        c->ax = dec16(c, c->ax);
        store_byte(m, c, ARG_A, get_al(c));
        store_byte(m, c, ARG_B, 0x12);
    } else {
        c->ax = sub16(c, c->ax, 0x64);
        store_byte(m, c, ARG_B, get_al(c));
    }
}

static void ovl_009e_110d(machine *m, cpu *c)
{
    c->sp = (uint16_t)(c->sp - 2u);
    size_t saved_bp = dos16_at(c->ss, c->sp);
    m->ram[saved_bp] = (uint8_t)c->bp;
    m->ram[(saved_bp + 1u) & (PR_DOS16_RAM_SIZE - 1u)] = (uint8_t)(c->bp >> 8);
    c->bp = c->sp;

    convert_byte(m, c);

    c->bp = word_at(m, saved_bp);
    c->ip = word_at(m, dos16_at(c->ss, (uint16_t)(c->sp + 2u)));
    c->cs = word_at(m, dos16_at(c->ss, (uint16_t)(c->sp + 4u)));
    c->sp = (uint16_t)(c->sp + 2u + 4u + 12u);
}

DOS16_HANDLER(pr_decode_node_byte_into_two_output_bytes, 0x110Du, ovl_009e_110d)
