/* SUPERSEDED for OVL_0086_136E by src/game/spells/show_reduction_notice_after_target_checks.c; kept for its own tests and audits. */ /* GAME.OVR U86 [136E,13CC); docs/re/U86_REDUCE_136E_CPU.md. */
#include "poolrad/recovered/overlay_u86_reduce_136e_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_136e_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_136e_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_136e_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void push_target(uint8_t *ram, pr_u86_136e_cpu *cpu)
{
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C97u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C95u)));
}

static int enter_far(uint8_t *ram, pr_u86_136e_cpu *cpu, uint16_t site, uint16_t ip)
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

static int test_al(pr_u86_136e_cpu *cpu)
{
    const uint8_t al = (uint8_t)cpu->ax;

    /* OR AL,AL uses the same SZP as subtracting zero and clears CF/OF.
     * The pinned stored logic flag convention clears AF. */
    subtract_flags(cpu, al, 0u, 0xFFu, 0x80u);
    return al != 0u;
}


static void push_byte_argument(uint8_t *ram, pr_u86_136e_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static pr_u86_136e_status call_host(
    uint8_t *ram, size_t size, pr_u86_136e_cpu *cpu,
    uint16_t site, uint16_t target, pr_u86_136e_boundary boundary,
    pr_u86_136e_host host, void *context)
{
    const uint16_t caller = cpu->cs;

    if (!enter_far(ram, cpu, site, target))
        return PR_U86_136E_CODE;
    if (!host || host(context, boundary, ram, size, cpu))
        return PR_U86_136E_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_136E_RETURNED : PR_U86_136E_TRANSFER;
}

static pr_u86_136e_status attempt_reduction(
    uint8_t *ram, size_t size, pr_u86_136e_cpu *cpu,
    pr_u86_136e_host host, void *context)
{
    const uint16_t caller = cpu->cs;
    pr_u86_136e_status status;

    push_target(ram, cpu);
    push_byte_argument(ram, cpu, 4u);
    push_byte_argument(ram, cpu, 0u);
    status = call_host(ram, size, cpu, 0x1389u, 0x0043u, PR_U86_136E_SAVE, host, context);
    if (status != PR_U86_136E_RETURNED || test_al(cpu))
        return status;

    cpu->ip = 0x1392u;
    if (cpu->sp < 10u)
        return PR_U86_136E_FRAME;
    push_target(ram, cpu);
    push_byte_argument(ram, cpu, 0x0Cu);
    status = call_host(ram, size, cpu, 0x139Du, 0x006Bu, PR_U86_136E_LOOKUP, host, context);
    if (status != PR_U86_136E_RETURNED || !test_al(cpu))
        return status;

    cpu->ip = 0x13A6u;
    if (cpu->sp < 16u || cpu->bp < 17u)
        return PR_U86_136E_FRAME;
    push_target(ram, cpu);
    cpu->di = (uint16_t)(cpu->bp - 17u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x135Du;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far(ram, cpu, 0x13B8u, 0x0B0Bu))
        return PR_U86_136E_CODE;
    if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_136E_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x13BDu)
        return PR_U86_136E_TRANSFER;
    push_byte_argument(ram, cpu, 10u);
    push_byte_argument(ram, cpu, 1u);
    return call_host(ram, size, cpu, 0x13C3u, 0x16ECu, PR_U86_136E_DISPLAY, host, context);
}

pr_u86_136e_status pr_u86_reduce_136e_cpu(
    uint8_t *ram, size_t size, pr_u86_136e_cpu *cpu, pr_u86_136e_host host, void *context)
{
    uint16_t ip;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x136Eu ||
        cpu->sp < 0x0028u || cpu->sp > 0xFFFCu)
        return PR_U86_136E_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 18u, 0xFFFFu, 0x8000u);
    if (subtract_flags(cpu, ram[physical(cpu->ds, 0x6C94u)], 0u, 0xFFu, 0x80u)) {
        const pr_u86_136e_status status = attempt_reduction(ram, size, cpu, host, context);
        if (status != PR_U86_136E_RETURNED)
            return status;
    }

    cpu->ip = 0x13C8u;
    if (cpu->bp > 0xFFFAu)
        return PR_U86_136E_FRAME;
    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    return PR_U86_136E_RETURNED;
}
