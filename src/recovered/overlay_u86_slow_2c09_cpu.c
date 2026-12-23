/* SUPERSEDED for OVL_0086_2C09 by overlay_u86_handler_2c09_dos16.c; kept for its own tests and audits. */ /* GAME.OVR U86 [2C09,2C37); docs/re/U86_SLOW_2C09_CPU.md. */
#include "poolrad/recovered/overlay_u86_slow_2c09_cpu.h"

#include "poolrad/recovered/resident_00ba_zero_test_23b7_cpu.h"

#include <string.h>

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_2c09_cpu *cpu, uint16_t left, uint16_t right,
                               uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right) & mask);
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);
    uint8_t parity = (uint8_t)result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u) flags |= 0x0004u;
    if (left < right) flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & sign) != 0u) flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & sign) != 0u) flags |= 0x0800u;
    cpu->flags = flags;
    return result;
}

static void push_word(uint8_t *ram, pr_u86_2c09_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_2c09_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static pr_u86_2c09_status test_active_member(uint8_t *ram, size_t ram_size,
                                             pr_u86_2c09_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x2C1Au);
    pr_res_23b7_cpu inner;
    pr_res_23b7_status status;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x27u);
    push_word(ram, cpu, cpu->ax);
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x5D94u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x5D92u)));

    cpu->ip = 0x2C1Au;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != 0x23B7u)
        return PR_U86_2C09_CODE;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, 0x2C1Fu);
    cpu->cs = word_at(ram, (at + 3u) & MASK);
    cpu->ip = 0x23B7u;

    _Static_assert(sizeof(inner) == sizeof(*cpu), "raw CPU state size");
    memcpy(&inner, cpu, sizeof(inner));
    status = pr_res_00ba_zero_test_23b7_cpu(ram, ram_size, &inner);
    memcpy(cpu, &inner, sizeof(inner));
    if (status == PR_RES_23B7_ARGUMENT)
        return PR_U86_2C09_CALLEE_STOP;
    if (status == PR_RES_23B7_TRANSFER || cpu->cs != caller || cpu->ip != 0x2C1Fu)
        return PR_U86_2C09_TRANSFER;
    return PR_U86_2C09_RETURNED;
}

static pr_u86_2c09_status load_message(uint8_t *ram, size_t ram_size,
                                       pr_u86_2c09_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x2C2Au);
    uint16_t segment;

    cpu->di = (uint16_t)(cpu->bp - 0x0Au);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x2BFFu;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);

    cpu->ip = 0x2C2Au;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != 0x0B0Bu)
        return PR_U86_2C09_CODE;
    segment = word_at(ram, (at + 3u) & MASK);
    push_word(ram, cpu, caller);
    push_word(ram, cpu, 0x2C2Fu);
    cpu->cs = segment;
    cpu->ip = 0x0B0Bu;
    if (pr_system_strload_0b0b(ram, ram_size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_2C09_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x2C2Fu ? PR_U86_2C09_RETURNED : PR_U86_2C09_TRANSFER;
}

pr_u86_2c09_status pr_u86_slow_2c09_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2c09_cpu *cpu,
    pr_u86_2c09_host host, void *context)
{
    pr_u86_2c09_status status;
    uint16_t caller, ret_ip, ret_cs;
    size_t site;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x2C09u || cpu->sp < 0x0020u || cpu->sp > 0xFFFCu)
        return PR_U86_2C09_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x0Au, 0xFFFFu, 0x8000u);

    status = test_active_member(ram, ram_size, cpu);
    if (status != PR_U86_2C09_RETURNED)
        return status;
    push_word(ram, cpu, cpu->ax);
    status = load_message(ram, ram_size, cpu);
    if (status != PR_U86_2C09_RETURNED)
        return status;

    caller = cpu->cs;
    push_word(ram, cpu, caller);
    cpu->ip = 0x2C30u;
    site = physical(caller, cpu->ip);
    if (ram[site] != 0xE8u || word_at(ram, (site + 1u) & MASK) != 0xFB31u)
        return PR_U86_2C09_CODE;
    push_word(ram, cpu, 0x2C33u);
    cpu->ip = 0x2764u;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_2C09_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x2C33u)
        return PR_U86_2C09_TRANSFER;

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ret_ip = pop_word(ram, cpu);
    ret_cs = pop_word(ram, cpu);
    cpu->ip = ret_ip;
    cpu->cs = ret_cs;
    return PR_U86_2C09_RETURNED;
}
