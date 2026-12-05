/* RES_00BA [148B,14CE). See docs/re/RES_00BA_SPELL_SLOT_CLEAR_148B_CPU.md. */
#include "poolrad/recovered/resident_00ba_spell_slot_clear_148b_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4) + offset) & MASK;
}

static uint16_t read_word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8));
}

static size_t current_slot(const uint8_t *ram, pr_system_leaf_cpu *cpu)
{
    size_t pointer = physical(cpu->ds, 0x5D92u);

    cpu->di = (uint16_t)(read_word(ram, pointer) + cpu->ax);
    cpu->es = read_word(ram, (pointer + 2u) & MASK);
    return physical(cpu->es, (uint16_t)(cpu->di + 0x17u));
}

pr_system_leaf_status pr_res_00ba_spell_slot_clear_148b_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu)
{
    size_t saved_bp, counter, argument;
    uint16_t ret_ip;

    if (!ram || !cpu || size != PR_SYSTEM_LEAF_RAM_SIZE ||
        cpu->ip != 0x148Bu || cpu->sp < 4u || cpu->sp > 0xFFF9u)
        return PR_SYSTEM_LEAF_ARGUMENT;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    saved_bp = physical(cpu->ss, cpu->sp);
    ram[saved_bp] = (uint8_t)cpu->bp;
    ram[(saved_bp + 1u) & MASK] = (uint8_t)(cpu->bp >> 8);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    counter = physical(cpu->ss, (uint16_t)(cpu->bp - 1u));
    argument = physical(cpu->ss, (uint16_t)(cpu->bp + 6u));
    ram[counter] = 0u;

    while (ram[counter] <= 0x14u) {
        cpu->ax = ram[counter];
        cpu->ax = ram[current_slot(ram, cpu)];
        if ((uint8_t)cpu->ax == ram[argument]) {
            cpu->ax = ram[counter];
            ram[current_slot(ram, cpu)] = 0u;
            ram[counter] = 0x15u;
        }
        ++ram[counter];
    }

    /* The last CMP is 15h-14h or 16h-14h. Both clear all six arithmetic flags. */
    cpu->flags &= (uint16_t)~0x08D5u;
    cpu->sp = cpu->bp;
    cpu->bp = read_word(ram, saved_bp);
    ret_ip = read_word(ram, physical(cpu->ss, (uint16_t)(cpu->sp + 2u)));
    cpu->cs = read_word(ram, physical(cpu->ss, (uint16_t)(cpu->sp + 4u)));
    cpu->ip = ret_ip;
    cpu->sp = (uint16_t)(cpu->sp + 8u);
    return PR_SYSTEM_LEAF_RETURNED;
}
