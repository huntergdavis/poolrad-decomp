/* SUPERSEDED for OVL_0086_228A by overlay_u86_handler_228a_dos16.c; kept for its own tests and audits. */ /* GAME.OVR U86 [228A,232F); docs/re/U86_DISEASE_REMOVAL_228A_CPU.md. */
#include "poolrad/recovered/overlay_u86_disease_removal_228a_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_228a_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_228a_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_228a_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void push_target(uint8_t *ram, pr_u86_228a_cpu *cpu)
{
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C97u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C95u)));
}

static int enter_far(uint8_t *ram, pr_u86_228a_cpu *cpu, uint16_t site, uint16_t ip)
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

static int test_al(pr_u86_228a_cpu *cpu)
{
    const uint8_t al = (uint8_t)cpu->ax;

    /* OR AL,AL uses the same SZP as subtracting zero and clears CF/OF.
     * The pinned stored logic flag convention clears AF. */
    subtract_flags(cpu, al, 0u, 0xFFu, 0x80u);
    return al != 0u;
}


static void push_byte_argument(uint8_t *ram, pr_u86_228a_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}


static pr_u86_228a_status call_effect(
    uint8_t *ram, size_t size, pr_u86_228a_cpu *cpu,
    uint16_t start, uint16_t site, uint8_t key, pr_u86_228a_boundary boundary,
    pr_u86_228a_host host, void *context)
{
    const uint16_t caller = cpu->cs;
    const int release = boundary == PR_U86_228A_RELEASE;

    cpu->ip = start;
    if (cpu->sp < (release ? 14u : 10u))
        return PR_U86_228A_FRAME;
    push_target(ram, cpu);
    push_byte_argument(ram, cpu, key);
    if (release) {
        cpu->ax = 0u;
        cpu->dx = 0u;
        subtract_flags(cpu, 0u, 0u, 0xFFFFu, 0x8000u);
        push_word(ram, cpu, cpu->dx);
        push_word(ram, cpu, cpu->ax);
    }
    if (!enter_far(ram, cpu, site, release ? 0x002Au : 0x006Bu))
        return PR_U86_228A_CODE;
    if (!host || host(context, boundary, ram, size, cpu))
        return PR_U86_228A_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_228A_RETURNED : PR_U86_228A_TRANSFER;
}

pr_u86_228a_status pr_u86_disease_removal_228a_cpu(
    uint8_t *ram, size_t size, pr_u86_228a_cpu *cpu, pr_u86_228a_host host, void *context)
{
    pr_u86_228a_status status;
    uint16_t ip;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x228Au ||
        cpu->sp < 0x0012u || cpu->sp > 0xFFFCu)
        return PR_U86_228A_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 2u, 0xFFFFu, 0x8000u);
    ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = 0u;
    ram[physical(cpu->ds, 0x681Fu)] = 1u;

    status = call_effect(ram, size, cpu, 0x2299u, 0x22A4u, 0x22u,
                         PR_U86_228A_LOOKUP, host, context);
    if (status != PR_U86_228A_RETURNED)
        return status;
    if (test_al(cpu))
        ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = 1u;

    status = call_effect(ram, size, cpu, 0x22B1u, 0x22BCu, 0x2Bu,
                         PR_U86_228A_LOOKUP, host, context);
    if (status != PR_U86_228A_RETURNED)
        return status;
    if (test_al(cpu)) {
        ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = 1u;
        status = call_effect(ram, size, cpu, 0x22C9u, 0x22DAu, 0x2Cu,
                             PR_U86_228A_RELEASE, host, context);
        if (status != PR_U86_228A_RETURNED)
            return status;
        status = call_effect(ram, size, cpu, 0x22DFu, 0x22F0u, 0x1Fu,
                             PR_U86_228A_RELEASE, host, context);
        if (status != PR_U86_228A_RETURNED)
            return status;
    }

    status = call_effect(ram, size, cpu, 0x22F5u, 0x2300u, 0x32u,
                         PR_U86_228A_LOOKUP, host, context);
    if (status != PR_U86_228A_RETURNED)
        return status;
    if (test_al(cpu)) {
        ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = 1u;
        status = call_effect(ram, size, cpu, 0x230Du, 0x231Eu, 0x39u,
                             PR_U86_228A_RELEASE, host, context);
        if (status != PR_U86_228A_RETURNED)
            return status;
    }

    ram[physical(cpu->ds, 0x681Fu)] = 0u;
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |
                        ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))]);
    cpu->ip = 0x232Bu;
    if (cpu->bp > 0xFFFAu)
        return PR_U86_228A_FRAME;
    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    return PR_U86_228A_RETURNED;
}
