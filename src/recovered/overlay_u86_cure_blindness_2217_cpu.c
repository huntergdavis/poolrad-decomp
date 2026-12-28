/* SUPERSEDED for OVL_0086_2217 by src/game/spells/spell_cure_blindness.c; kept for its own tests and audits. */ /* GAME.OVR U86 [2217,2254); docs/re/U86_CURE_BLINDNESS_2217_CPU.md. */
#include "poolrad/recovered/overlay_u86_cure_blindness_2217_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_2217_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_2217_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_2217_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void push_target(uint8_t *ram, pr_u86_2217_cpu *cpu, uint8_t argument)
{
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C97u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C95u)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | argument);
    push_word(ram, cpu, cpu->ax);
}

static int enter_far(uint8_t *ram, pr_u86_2217_cpu *cpu, uint16_t site, uint16_t ip)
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

static int test_al(pr_u86_2217_cpu *cpu)
{
    const uint8_t al = (uint8_t)cpu->ax;

    /* OR AL,AL uses the same SZP as subtracting zero and clears CF/OF.
     * The pinned stored logic flag convention clears AF. */
    subtract_flags(cpu, al, 0u, 0xFFu, 0x80u);
    return al != 0u;
}

pr_u86_2217_status pr_u86_cure_blindness_2217_cpu(
    uint8_t *ram, size_t size, pr_u86_2217_cpu *cpu, pr_u86_2217_host host, void *context)
{
    uint16_t caller, ip, cs;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x2217u ||
        cpu->sp < 0x001Cu || cpu->sp > 0xFFFCu)
        return PR_U86_2217_ARGUMENT;

    caller = cpu->cs;
    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 8u, 0xFFFFu, 0x8000u);
    push_target(ram, cpu, 0x21u);
    if (!enter_far(ram, cpu, 0x2228u, 0x006Bu))
        return PR_U86_2217_CODE;
    if (!host || host(context, PR_U86_2217_LOOKUP, ram, size, cpu))
        return PR_U86_2217_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x222Du)
        return PR_U86_2217_TRANSFER;

    if (test_al(cpu)) {
        push_target(ram, cpu, 1u);
        cpu->di = (uint16_t)(cpu->bp - 8u);
        push_word(ram, cpu, cpu->ss);
        push_word(ram, cpu, cpu->di);
        cpu->di = 0x220Fu;
        push_word(ram, cpu, cpu->cs);
        push_word(ram, cpu, cpu->di);
        if (!enter_far(ram, cpu, 0x2246u, 0x0B0Bu))
            return PR_U86_2217_CODE;
        if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
            return PR_U86_2217_CALLEE_STOP;
        if (cpu->cs != caller || cpu->ip != 0x224Bu)
            return PR_U86_2217_TRANSFER;

        if (!enter_far(ram, cpu, 0x224Bu, 0x1FEBu))
            return PR_U86_2217_CODE;
        if (host(context, PR_U86_2217_DISPLAY, ram, size, cpu))
            return PR_U86_2217_HOST_STOP;
        if (cpu->cs != caller || cpu->ip != 0x2250u)
            return PR_U86_2217_TRANSFER;
    }

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cs = pop_word(ram, cpu);
    cpu->ip = ip;
    cpu->cs = cs;
    return PR_U86_2217_RETURNED;
}
