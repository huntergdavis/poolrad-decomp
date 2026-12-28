/* OVL_03B4_00C7, GAME.OVR [00C7h,00FBh). Byte map and frame:
 * docs/re/U3B4_CASE_MAPS.md. */
#include "dos16.h"

enum { ARG_BYTE = 8, LOCAL_RESULT = 1 };

static uint8_t map_byte(cpu *c, uint8_t value)
{
    cmp8(c, value, 0x08);
    if (value == 0x08)
        return 0;
    cmp8(c, value, 0x41);
    if (value == 0x41)
        return 0;

    /* E8h and the default have the same result but different return FLAGS. */
    cmp8(c, value, 0xE8);
    return 0x0F;
}

/* U3B4_CASE_MAPS.md tests odd stacks too: a word at FFFFh and the
 * far return frame are physically contiguous, unlike two offset reads. */
static uint16_t stack_word(machine *m, size_t address)
{
    const size_t mask = PR_DOS16_RAM_SIZE - 1u;
    return (uint16_t)(m->ram[address & mask] | m->ram[(address + 1u) & mask] << 8);
}

static void ovl_03b4_00c7(machine *m, cpu *c)
{
    c->sp = (uint16_t)(c->sp - 2u);
    size_t saved_bp = dos16_at(c->ss, c->sp);
    m->ram[saved_bp] = (uint8_t)c->bp;
    m->ram[(saved_bp + 1u) & (PR_DOS16_RAM_SIZE - 1u)] = (uint8_t)(c->bp >> 8);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    uint8_t value = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE));
    uint8_t result = map_byte(c, value);
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT), result);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT)));

    c->sp = (uint16_t)(c->bp + 2u);
    c->bp = stack_word(m, saved_bp);
    size_t frame = dos16_at(c->ss, c->sp);
    c->ip = stack_word(m, frame);
    c->cs = stack_word(m, frame + 2u);
    c->sp = (uint16_t)(c->sp + 8u);
}

DOS16_HANDLER(pr_map_byte_for_view_parameter_6a61, 0x00C7u, ovl_03b4_00c7)
