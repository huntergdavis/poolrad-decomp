/* U009E [1041,1078). See docs/re/U9E_EFFECT_PAIR_RELEASE_1041_CPU.md. */
#include "poolrad/recovered/overlay_u9e_effect_pair_release_1041_cpu.h"

#define MASK (PR_U9E_0026_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4) + offset) & MASK;
}

static uint16_t read16(const uint8_t *ram, uint16_t segment, uint16_t offset)
{
    size_t at = physical(segment, offset);
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8));
}

static void push16(uint8_t *ram, pr_u9e_0026_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8);
}

static void compare_counter(pr_u9e_0026_cpu *cpu, uint8_t value)
{
    uint8_t result = (uint8_t)(value - 2u);
    uint8_t parity = result;

    parity ^= (uint8_t)(parity >> 4);
    parity ^= (uint8_t)(parity >> 2);
    parity ^= (uint8_t)(parity >> 1);
    cpu->flags &= (uint16_t)~0x08D5u;
    if (value < 2u) cpu->flags |= 0x0001u;
    if (!(parity & 1u)) cpu->flags |= 0x0004u;
    if ((value ^ 2u ^ result) & 0x10u) cpu->flags |= 0x0010u;
    if (result == 0u) cpu->flags |= 0x0040u;
    if (result & 0x80u) cpu->flags |= 0x0080u;
    if ((value ^ 2u) & (value ^ result) & 0x80u) cpu->flags |= 0x0800u;
}

pr_u9e_1041_status pr_u9e_effect_pair_release_1041_cpu(
    uint8_t *ram, size_t size, pr_u9e_0026_cpu *cpu,
    const pr_u9e_0026_limits *limits, unsigned max_calls,
    pr_u9e_0026_diagnostic *release_diagnostic)
{
    uint16_t caller_cs, return_ip;
    size_t counter;

    if (!ram || !cpu || !limits || size != PR_U9E_0026_RAM_SIZE ||
        cpu->ip != 0x1041u || cpu->sp < 0x12u || cpu->sp > 0xFFF8u)
        return PR_U9E_1041_ARGUMENT;

    caller_cs = cpu->cs;
    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = 1u;

    for (;;) {
        push16(ram, cpu, read16(ram, cpu->ss, (uint16_t)(cpu->bp + 8u)));
        push16(ram, cpu, read16(ram, cpu->ss, (uint16_t)(cpu->bp + 6u)));
        cpu->di = ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))];
        push16(ram, cpu, ram[physical(cpu->ds, (uint16_t)(0x0C23u + cpu->di))]);
        cpu->ax = 0u;
        cpu->dx = 0u;
        /* XOR DX,DX overwrites the SUB/INC/XOR AH flags before this boundary. */
        cpu->flags = (uint16_t)((cpu->flags & ~0x08D5u) | 0x0044u);
        push16(ram, cpu, cpu->dx);
        push16(ram, cpu, cpu->ax);
        push16(ram, cpu, cpu->cs);
        cpu->ip = 0x1069u;
        if (ram[physical(cpu->cs, cpu->ip)] != 0xE8u ||
            read16(ram, cpu->cs, 0x106Au) != 0xEFBAu)
            return PR_U9E_1041_CODE;
        if (max_calls == 0u) return PR_U9E_1041_LIMIT;
        if (cpu->sp < 0x0042u || cpu->sp > 0xFFF4u)
            return PR_U9E_1041_FRAME;

        --max_calls;
        push16(ram, cpu, 0x106Cu);
        cpu->ip = 0x0026u;
        pr_u9e_0026_status status = pr_u9e_list_release_0026_cpu(
            ram, size, cpu, limits, release_diagnostic);
        if (status == PR_U9E_0026_PENDING) return PR_U9E_1041_PENDING;
        if (status != PR_U9E_0026_OK) return PR_U9E_1041_CALLEE;
        if (cpu->cs != caller_cs || cpu->ip != 0x106Cu)
            return PR_U9E_1041_TRANSFER;

        counter = physical(cpu->ss, (uint16_t)(cpu->bp - 1u));
        compare_counter(cpu, ram[counter]);
        if (cpu->flags & 0x0040u) break;
        ++ram[counter];
    }

    cpu->sp = cpu->bp;
    cpu->ip = 0x1074u;
    if (cpu->sp > 0xFFF6u) return PR_U9E_1041_FRAME;
    cpu->bp = read16(ram, cpu->ss, cpu->sp);
    return_ip = read16(ram, cpu->ss, (uint16_t)(cpu->sp + 2u));
    cpu->cs = read16(ram, cpu->ss, (uint16_t)(cpu->sp + 4u));
    cpu->ip = return_ip;
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U9E_1041_RETURNED;
}
