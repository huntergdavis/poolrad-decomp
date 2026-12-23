/* SUPERSEDED for OVL_0086_2E02 by overlay_u86_handler_2e02_dos16.c; kept for its own tests and audits. */ /* GAME.OVR U86 [2e02,2E43); docs/re/U86_SPEEDY_2E02_CPU.md. */
#include "poolrad/recovered/overlay_u86_speedy_2e02_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_2e02_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_2e02_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_2e02_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void push_target(uint8_t *ram, pr_u86_2e02_cpu *cpu, uint8_t argument)
{
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C97u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C95u)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | argument);
    push_word(ram, cpu, cpu->ax);
}

static int enter_far(uint8_t *ram, pr_u86_2e02_cpu *cpu, uint16_t site, uint16_t ip)
{
    const size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != ip)
        return 0;
    segment = word_at(ram, (at + 3u) & MASK);
    push_word(ram, cpu, cpu->cs);
    push_word(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = ip;
    return 1;
}

static int test_al(pr_u86_2e02_cpu *cpu)
{
    const uint8_t al = (uint8_t)cpu->ax;

    /* OR AL,AL uses the same SZP as subtracting zero and clears CF/OF.
     * The pinned stored logic flag convention clears AF. */
    subtract_flags(cpu, al, 0u, 0xFFu, 0x80u);
    return al != 0u;
}

pr_u86_2e02_status pr_u86_speedy_2e02_cpu(
    uint8_t *ram, size_t size, pr_u86_2e02_cpu *cpu, pr_u86_2e02_host host, void *context)
{
    uint16_t caller, ip, cs;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x2e02u ||
        cpu->sp < 0x0022u || cpu->sp > 0xFFFCu)
        return PR_U86_2E02_ARGUMENT;

    caller = cpu->cs;
    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 10u, 0xFFFFu, 0x8000u);
    push_target(ram, cpu, 0x2Au);
    if (!enter_far(ram, cpu, 0x2E13u, 0x006Bu))
        return PR_U86_2E02_CODE;
    if (!host || host(context, PR_U86_2E02_LOOKUP, ram, size, cpu))
        return PR_U86_2E02_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x2E18u)
        return PR_U86_2E02_TRANSFER;

    if (!test_al(cpu)) {
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | ram[physical(cpu->ds, 0x681Bu)]);
        push_word(ram, cpu, cpu->ax);
        cpu->ax &= 0xFF00u;
        for (unsigned option = 0; option < 4u; ++option)
            push_word(ram, cpu, cpu->ax);
        cpu->di = (uint16_t)(cpu->bp - 10u);
        push_word(ram, cpu, cpu->ss);
        push_word(ram, cpu, cpu->di);
        cpu->di = 0x2DF8u;
        push_word(ram, cpu, cpu->cs);
        push_word(ram, cpu, cpu->di);
        if (!enter_far(ram, cpu, 0x2E36u, 0x0B0Bu))
            return PR_U86_2E02_CODE;
        if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
            return PR_U86_2E02_CALLEE_STOP;
        if (cpu->cs != caller || cpu->ip != 0x2E3Bu)
            return PR_U86_2E02_TRANSFER;

        push_word(ram, cpu, cpu->cs);
        cpu->ip = 0x2E3Cu;
        const size_t at = physical(cpu->cs, cpu->ip);
        if (ram[at] != 0xE8u || word_at(ram, (at + 1u) & MASK) != 0xDA84u)
            return PR_U86_2E02_CODE;
        push_word(ram, cpu, 0x2E3Fu);
        cpu->ip = 0x08C3u;
        if (host(context, PR_U86_2E02_WORKER, ram, size, cpu))
            return PR_U86_2E02_HOST_STOP;
        if (cpu->cs != caller || cpu->ip != 0x2E3Fu)
            return PR_U86_2E02_TRANSFER;
    }

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cs = pop_word(ram, cpu);
    cpu->ip = ip;
    cpu->cs = cs;
    return PR_U86_2E02_RETURNED;
}
