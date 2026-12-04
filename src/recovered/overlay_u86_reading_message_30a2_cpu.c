/* GAME.OVR U86 [30A2,30CF); docs/re/U86_READING_MESSAGE_30A2_CPU.md. */
#include "poolrad/recovered/overlay_u86_reading_message_30a2_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_30a2_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_30a2_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_30a2_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static pr_u86_30a2_status load_message(uint8_t *ram, size_t ram_size,
                                       pr_u86_30a2_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x30C2u);
    uint16_t segment;

    cpu->di = (uint16_t)(cpu->bp - 0x0Bu);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x3097u;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);

    cpu->ip = 0x30C2u;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != 0x0B0Bu)
        return PR_U86_30A2_CODE;
    segment = word_at(ram, (at + 3u) & MASK);
    push_word(ram, cpu, caller);
    push_word(ram, cpu, 0x30C7u);
    cpu->cs = segment;
    cpu->ip = 0x0B0Bu;
    if (pr_system_strload_0b0b(ram, ram_size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_30A2_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x30C7u ? PR_U86_30A2_RETURNED : PR_U86_30A2_TRANSFER;
}

pr_u86_30a2_status pr_u86_reading_message_30a2_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_30a2_cpu *cpu,
    pr_u86_30a2_host host, void *context)
{
    pr_u86_30a2_status status;
    uint16_t caller, ret_ip, ret_cs;
    size_t site;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x30A2u || cpu->sp < 0x0024u || cpu->sp > 0xFFFCu)
        return PR_U86_30A2_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x0Cu, 0xFFFFu, 0x8000u);

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | ram[physical(cpu->ds, 0x681Bu)]);
    push_word(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0xFFu);
    push_word(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 1u);
    push_word(ram, cpu, cpu->ax);
    cpu->ax &= 0xFF00u;
    push_word(ram, cpu, cpu->ax);
    push_word(ram, cpu, cpu->ax);
    status = load_message(ram, ram_size, cpu);
    if (status != PR_U86_30A2_RETURNED)
        return status;

    caller = cpu->cs;
    push_word(ram, cpu, caller);
    cpu->ip = 0x30C8u;
    site = physical(caller, cpu->ip);
    if (ram[site] != 0xE8u || word_at(ram, (site + 1u) & MASK) != 0xD7F8u)
        return PR_U86_30A2_CODE;
    push_word(ram, cpu, 0x30CBu);
    cpu->ip = 0x08C3u;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_30A2_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x30CBu)
        return PR_U86_30A2_TRANSFER;

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ret_ip = pop_word(ram, cpu);
    ret_cs = pop_word(ram, cpu);
    cpu->ip = ret_ip;
    cpu->cs = ret_cs;
    return PR_U86_30A2_RETURNED;
}
