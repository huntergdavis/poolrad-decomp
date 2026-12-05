/* RES_0802 [095D,0968). See docs/re/RES_0802_SELECTOR_RESTORE_095D_CPU.md. */
#include "poolrad/recovered/resident_0802_selector_restore_095d_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4) + offset) & MASK;
}

static uint16_t read_word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8));
}

pr_system_leaf_status pr_res_0802_selector_restore_095d_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu)
{
    size_t saved_bp;
    uint16_t result_ip;

    if (!ram || !cpu || size != PR_SYSTEM_LEAF_RAM_SIZE ||
        cpu->ip != 0x095Du || cpu->sp < 2u || cpu->sp > 0xFFFBu)
        return PR_SYSTEM_LEAF_ARGUMENT;

    saved_bp = physical(cpu->ss, (uint16_t)(cpu->sp - 2u));
    ram[saved_bp] = (uint8_t)cpu->bp;
    ram[(saved_bp + 1u) & MASK] = (uint8_t)(cpu->bp >> 8);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | ram[physical(cpu->ds, 0x5377u)]);
    ram[physical(cpu->ds, 0x5376u)] = (uint8_t)cpu->ax;
    cpu->bp = read_word(ram, saved_bp);
    result_ip = read_word(ram, physical(cpu->ss, cpu->sp));
    cpu->cs = read_word(ram, physical(cpu->ss, (uint16_t)(cpu->sp + 2u)));
    cpu->ip = result_ip;
    cpu->sp = (uint16_t)(cpu->sp + 4u);
    return PR_SYSTEM_LEAF_RETURNED;
}
