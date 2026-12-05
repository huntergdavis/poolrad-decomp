/* RES_00BA [0B73,0BB8). See docs/re/RES_00BA_HELPLESS_0B73_CPU.md. */
#include "poolrad/recovered/resident_00ba_helpless_0b73_cpu.h"

#define MASK (PR_RES_2199_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4) + offset) & MASK;
}

static uint16_t read_word(const uint8_t *ram, uint16_t segment, uint16_t offset)
{
    size_t at = physical(segment, offset);
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8));
}

static void push_word(uint8_t *ram, pr_res_2199_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8);
}

static void zero_flags(pr_res_2199_cpu *cpu)
{
    cpu->flags = (uint16_t)((cpu->flags & ~0x08D5u) | 0x0044u);
}

pr_res_0b73_status pr_res_00ba_helpless_0b73_cpu(
    uint8_t *ram, size_t size, pr_res_2199_cpu *cpu,
    unsigned max_lookup_loopbacks)
{
    uint16_t caller, ret_ip;
    size_t result, index;

    if (!ram || !cpu || size != PR_RES_2199_RAM_SIZE ||
        cpu->ip != 0x0B73u || cpu->sp < 0x1Au || cpu->sp > 0xFFF7u)
        return PR_RES_0B73_ARGUMENT;

    caller = cpu->cs;
    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 6u);
    result = physical(cpu->ss, (uint16_t)(cpu->bp - 1u));
    index = physical(cpu->ss, (uint16_t)(cpu->bp - 2u));
    ram[result] = 0u;
    ram[index] = 1u;

    for (;;) {
        pr_res_2199_status status;

        push_word(ram, cpu, read_word(ram, cpu->ss, (uint16_t)(cpu->bp + 8u)));
        push_word(ram, cpu, read_word(ram, cpu->ss, (uint16_t)(cpu->bp + 6u)));
        cpu->di = ram[index];
        /* XOR AH,AH overwrites SUB/INC flags before the reached call. */
        zero_flags(cpu);
        cpu->ax = ram[physical(cpu->ds, (uint16_t)(0x286Bu + cpu->di))];
        push_word(ram, cpu, cpu->ax);
        cpu->di = (uint16_t)(cpu->bp - 6u);
        push_word(ram, cpu, cpu->ss);
        push_word(ram, cpu, cpu->di);
        push_word(ram, cpu, cpu->cs);
        cpu->ip = 0x0B9Eu;
        if (ram[physical(cpu->cs, cpu->ip)] != 0xE8u ||
            read_word(ram, cpu->cs, 0x0B9Fu) != 0x15F8u)
            return PR_RES_0B73_CODE;

        push_word(ram, cpu, 0x0BA1u);
        cpu->ip = 0x2199u;
        status = pr_res_00ba_2199_cpu(ram, size, cpu, max_lookup_loopbacks);
        if (status == PR_RES_2199_LIMIT) return PR_RES_0B73_LIMIT;
        if (cpu->cs != caller || cpu->ip != 0x0BA1u)
            return PR_RES_0B73_TRANSFER;
        if ((uint8_t)cpu->ax != 0u) ram[result] = 1u;
        if (ram[index] == 4u) break;
        ++ram[index];
    }

    /* The equal CMP at +0BA9 overwrites OR AL,AL before the return. */
    zero_flags(cpu);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | ram[result]);
    cpu->sp = cpu->bp;
    cpu->bp = read_word(ram, cpu->ss, cpu->sp);
    ret_ip = read_word(ram, cpu->ss, (uint16_t)(cpu->sp + 2u));
    cpu->cs = read_word(ram, cpu->ss, (uint16_t)(cpu->sp + 4u));
    cpu->ip = ret_ip;
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_RES_0B73_RETURNED;
}
